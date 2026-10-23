/*
 * The number helpers fn_800AC2F0 (colour) and fn_800AC410 (alpha) take the colour or alpha and the format before the floats in their
 * definitions (unit_800A9AB8.h), but the original's calls evaluate the float arguments first: their literals enter the .rodata pool before
 * the format strings (4.0 before "%2d", 6.0 before "/%4d"). So the console build declares them with the floats first (same registers:
 * floats in f1-f5, colour/alpha in r4, format in r5) and the calls are written BATTLE_NUM_C/_A(flags, x, y, w, h, spacing, colour, fmt, ...),
 * like HUD_TEXT in unit_80026718.c. On PC the real prototypes are used and the macros put the arguments back in the definition's order.
 */
#ifndef TARGET_PC
#define UNIT_800A9AB8_TEXT_FLOAT_FIRST
/* fn_800B9698 passes its frame count to cam_fx_start as a full int (camera.h says u16): the console build sees an s32 view, see below. */
#define cam_fx_start cam_fx_start_hdr
#endif
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <game/battle.h>
#include <game/gdiv.h>
#include <game/asset_path.h>
#include <game/camera.h>
#include <game/card_data.h>
#include <game/dvd_file.h>
#include <game/gxstate.h>
#include <game/light.h>
#include <game/effect.h>
#include <game/effect_module.h>
#include <game/fog.h>
#include <game/unit_800C204C.h>
#include <game/unit_800CFFBC.h>
#include <game/math.h>
#include <game/model.h>
#include <game/sound_if.h>
#include <game/sys_init.h>
#include <game/text.h>
#include <game/unit_80026718.h>
#include <game/unit_800A9AB8.h>
#include <game/unit_800A99F4.h>
#include <game/unit_8009C110.h>
#include <game/unit_80094AD8.h>
#include <sysdolphin/baselib/cobj.h>
#include <sysdolphin/baselib/random.h>
#ifdef TARGET_PC
#define BATTLE_NUM_C(flags, x, y, w, h, sp, color, fmt, ...) fn_800AC2F0(flags, color, fmt, x, y, w, h, sp, ##__VA_ARGS__)
#define BATTLE_NUM_A(flags, x, y, w, h, sp, alpha, fmt, ...) fn_800AC410(flags, alpha, fmt, x, y, w, h, sp, ##__VA_ARGS__)
#else
int fn_800AC2F0(int flags, f32 x, f32 y, f32 w, f32 h, f32 spacing, GXColor* color, const char* fmt, ...);
int fn_800AC410(int flags, f32 x, f32 y, f32 w, f32 h, f32 spacing, u8 alpha, const char* fmt, ...);
#define BATTLE_NUM_C fn_800AC2F0
#define BATTLE_NUM_A fn_800AC410
/* Console view of cam_fx_start with the frame count as s32: the original passes fn_800B9698's count without the u16 truncation the
   camera.h prototype would add (no clrlwi before the call); camera.c truncates it itself (clrlwi where it stores it), so both views
   behave the same. */
#undef cam_fx_start
int cam_fx_start(s32 slot, s8 tag, s32 mode, s32 frames, Vec* target);
#endif

/* Pad queries (defined in pad.c, see game/pad.h). The battle code reads the stick as a plain int and sign-extends at the use, so a pad.h s8 prototype
   (extsb right after the call) would not match here. */
int game_pad_get_stick(s32 port, s32 kind);
u32 game_pad_query(s32 port, s32 kind, u32 bits);
#ifdef TARGET_PC
/* PC: where the target marker of monster `mon` of `side` was drawn (prim units, port/src/port_mouse_ui.c). */
void port_battle_marker_note(s32 side, s32 mon, s32 x, s32 y);
#endif

/* One popup that passed the visibility test in fn_800ADE38: its index and its position in camera space. */
/* A 4-vertex textured prim with a colour per vertex (tag 0x78, vtx_prog 0x9DB9DB9DB9DB), the layout fn_800AF7EC and fn_800B0110 build. */
typedef struct FeatherVert {
    GXColor color;
    GfxUV uv;
    GfxPos pos;
} FeatherVert; /* size 0x18 */

typedef struct FeatherPrim {
    GfxPrim hdr;
    FeatherVert v[4];
    GfxPrimTex tex;
} FeatherPrim; /* size 0x78 */

/* A 4-vertex untextured prim with a colour per vertex (tag 0x58, vtx_prog 0x9B9B9B9B), the layout of fn_800B07F0. */
typedef struct BarVert {
    GXColor color;
    GfxPos pos;
} BarVert; /* size 0x10 */

typedef struct BarPrim {
    GfxPrim hdr;
    BarVert v[4];
    GfxPrimTex tex;
} BarPrim; /* size 0x58 */

/* Clamp helpers the HUD code expanded inline (the second evaluation of the inner expression is not shared). */
#define EFFECT_MAX(a, b) ((a) > (b) ? (a) : (b))
#define EFFECT_MIN(a, b) ((a) < (b) ? (a) : (b))
#define EFFECT_MAX0(x) ((x) > 0 ? (x) : 0)
#define EFFECT_ABS(x) ((x) >= 0 ? (x) : -(x))

typedef struct BattleStatusTint {
    u8 blend;  /* blend mode of model_set_color_b */
    u8 rgb[3]; /* colour, scaled by BattleState.hud_dim / 128 */
    u8 pad;
} BattleStatusTint; /* size 5 */

typedef struct PopupSort {
    s32 index;
    Vec view;
} PopupSort;

/*
 * Layout placeholders for the unit's data in front of the code's own objects (to be split into the real objects by the
 * workers who match their users, then replaced by typed definitions):
 *  - .rodata 0x8017A6C0..0x8017A8C4: the file-scope tables and strings (three u8 tables, ten Shift-JIS menu strings, the
 *    command table's constants), then the aggregate templates of the functions after fn_800AD6E4 in reverse function
 *    order. Everything the code reaches through the unit's pool anchor (0x8017A6C0) has its offset from here.
 *  - .data 0x8018C3E8: a 0x150 byte table of 12 byte records {u16, u16, const char*, u16, u16} (command menu entries:
 *    bit mask, flags, name, message index); the first jump tables follow it. It is defined below (`battle_menu`) with
 *    the original's contents.
 * Their bytes are the original's .rodata contents.
 */
/* The first object of the unit's .rodata (the pool anchor 0x8017A6C0): the display row of each monster index. */
static const u8 battle_hud_slot[4] = { 1, 0, 2, 0 };

/* Monster pairs that make a combination (two monster ids, the combination that results), fn_800B9D88. */
static const u8 battle_combo_pair[9][3] = {
    { 0x0C, 0x13, 0x0F }, { 0x52, 0x06, 0x07 }, { 0x06, 0x0B, 0x09 }, { 0x35, 0x05, 0x0E }, { 0x41, 0x4A, 0x45 },
    { 0x86, 0x6E, 0x87 }, { 0x50, 0x4F, 0x4E }, { 0x12, 0x1E, 0x1C }, { 0x4C, 0xB0, 0x4D },
};

/* Monster trios that make a combination (three monster ids, the combination that results), fn_800B9C60. */
static const u8 battle_combo_trio[3][4] = {
    { 0x00, 0xAC, 0xAD, 0x02 },
    { 0x85, 0x24, 0x8C, 0x30 },
    { 0x9A, 0x9B, 0x9C, 0xA0 },
};

static const u8 effect_rodata_head[0x6C] = {
    0x82, 0xB1, 0x82, 0xA4, 0x82, 0xB0, 0x82, 0xAB, 0x00, 0x00, 0x00, 0x00, 0x83, 0x58, 0x83, 0x79,
    0x83, 0x56, 0x83, 0x83, 0x83, 0x8B, 0x00, 0x00, 0x83, 0x41, 0x83, 0x43, 0x83, 0x65, 0x83, 0x80,
    0x00, 0x00, 0x00, 0x00, 0x82, 0xB6, 0x82, 0xE5, 0x82, 0xA4, 0x82, 0xD9, 0x82, 0xA4, 0x00, 0x00,
    0x82, 0xC9, 0x82, 0xB0, 0x82, 0xE9, 0x00, 0x00, 0x82, 0xDA, 0x82, 0xA4, 0x82, 0xAC, 0x82, 0xE5,
    0x00, 0x00, 0x00, 0x00, 0x83, 0x45, 0x83, 0x46, 0x83, 0x43, 0x83, 0x67, 0x00, 0x00, 0x00, 0x00,
    0x82, 0xE0, 0x82, 0xC7, 0x82, 0xE9, 0x00, 0x00, 0x82, 0xDD, 0x82, 0xE9, 0x00, 0x00, 0x00, 0x00,
    0x82, 0xD6, 0x82, 0xF1, 0x82, 0xB1, 0x82, 0xA4, 0x00, 0x00, 0x00, 0x00,
};

/*
 * The command menu: the original's .data table at 0x8018C3E8 (0x150 bytes on the console), 4 rows of 7 entries
 * { button mask, enabled, kind, pad, name, message index, pad }. `name` is the Shift-JIS label of the entry (a string of
 * effect_rodata_head; only its being non-NULL matters while a message index is set) or, in row 1, the glyph buffer of
 * the skill (lbl_801BF6F0[i], filled by fn_800B2CEC); an unused entry has no name and the message index 0x8000.
 * The braces name the fields, so the bit-field byte (enabled, kind) is right under either bit order; the console's
 * table has 0x80 | kind in that byte. (A zero table never lets the player choose a command: fn_800BC070 takes a
 * button only for entries with a name, so the battle would wait in phase 5 for ever.)
 */
extern u16 lbl_801BF6F0[3][0x28];
#define effect_menu_str(off) ((void*) &effect_rodata_head[off])
static BattleMenuRow battle_menu[4] = {
    { {
        { 0x0100, 1, 0, 0x00, effect_menu_str(0x00), 0x0035, 0x0000 },
        { 0x0010, 1, 4, 0x00, effect_menu_str(0x0C), 0x0036, 0x0000 },
        { 0x0400, 1, 2, 0x00, effect_menu_str(0x18), 0x0037, 0x0000 },
        { 0x0800, 1, 3, 0x00, effect_menu_str(0x24), 0x0038, 0x0000 },
        { 0x0040, 1, 5, 0x00, effect_menu_str(0x30), 0x0039, 0x0000 },
        { 0x0020, 1, 6, 0x00, effect_menu_str(0x38), 0x003A, 0x0000 },
        { 0x0200, 1, 1, 0x00, effect_menu_str(0x44), 0x003B, 0x0000 },
    } },
    { {
        { 0x0100, 1, 0, 0x00, (u16*)lbl_801BF6F0[0], 0x4000, 0x0000 },
        { 0x0800, 1, 3, 0x00, (u16*)lbl_801BF6F0[1], 0x4000, 0x0000 },
        { 0x0400, 1, 2, 0x00, (u16*)lbl_801BF6F0[2], 0x4000, 0x0000 },
        { 0x0200, 1, 1, 0x00, effect_menu_str(0x50), 0x003C, 0x0000 },
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
    } },
    { {
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { 0x0100, 1, 0, 0x00, effect_menu_str(0x58), 0x003D, 0x0000 },
        { 0x0800, 1, 3, 0x00, effect_menu_str(0x60), 0x003E, 0x0000 },
        { 0x0200, 1, 1, 0x00, effect_menu_str(0x50), 0x003F, 0x0000 },
    } },
    { {
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { 0x0200, 1, 1, 0x00, effect_menu_str(0x50), 0x0040, 0x0000 },
    } },
};
#undef effect_menu_str

BattleState lbl_801BF7E0;
u16 lbl_801BF6F0[3][0x28];

/* @fn fn_800C1D08 */
void fn_800C1D08(s32 flags, s32 arena, s32 story)
{
    BattleState* b = &lbl_801BF7E0;
    BattleSide* bs;
    s32 i;
    s32 terrain;

    for (i = 0, bs = b->side; i < 2; i++, bs++) {
        bs->unkD5 = 0;
        bs->unkD6 = 0;
        bs->unk104 = 0;
        bs->unk108 = 0;
        bs->unk10C = 0;
        bs->unk_b2 = 0;
        fn_800C096C(i);
    }
    b->popup[0].kind = BATTLE_POPUP_FREE;
    b->popup[1].kind = BATTLE_POPUP_FREE;
    b->popup[2].kind = BATTLE_POPUP_FREE;
    b->popup[3].kind = BATTLE_POPUP_FREE;
    b->popup[4].kind = BATTLE_POPUP_FREE;
    b->popup[5].kind = BATTLE_POPUP_FREE;
    b->popup[6].kind = BATTLE_POPUP_FREE;
    b->popup[7].kind = BATTLE_POPUP_FREE;
    b->popup[8].kind = BATTLE_POPUP_FREE;
    b->popup[9].kind = BATTLE_POPUP_FREE;
    b->popup[10].kind = BATTLE_POPUP_FREE;
    b->popup[11].kind = BATTLE_POPUP_FREE;
    b->popup[12].kind = BATTLE_POPUP_FREE;
    b->popup[13].kind = BATTLE_POPUP_FREE;
    b->popup[14].kind = BATTLE_POPUP_FREE;
    b->popup[15].kind = BATTLE_POPUP_FREE;
    b->popup[16].kind = BATTLE_POPUP_FREE;
    b->popup[17].kind = BATTLE_POPUP_FREE;
    b->acting = 0;
    b->acting_latch = 0;
    b->unk3D8 = 0;
    b->unk3DC = 0;
    b->unk3E0 = 0;
    b->skill_slot = 0;
    b->unk3E8 = 0;
    b->unk3EC = 0;
    b->unk3F0 = -1;
    b->unk3F4 = 0;
    b->unk3F8 = 0;
    b->unk3FC = 0;
    b->unk3FD = 0;
    b->arena = arena;
    b->story = story;
    b->order_head = 0;
    b->order_pos = 6;
    b->timer = 0;
    b->phase = 0;
    b->unk404[0] = 3;
    b->unk404[1] = 4;
    b->unk404[2] = 0;
    b->hud_407 = 0x80;
    b->hud_408 = 0;
    b->unk409 = -0x10;
    b->hud_40A = 0;
    b->hud_40B = 0;
    b->hud_40C = 0;
    b->hud_40D = 0;
    b->hud_40E = 0;
    b->hud_40F = 0;
    b->unk410 = 0;
    b->banner = 4;
    b->unk412 = 0;
    b->hud_dim = 0x80;
    b->icon_style = 4;
    b->unk415 = 2;
    b->unk41B = dbg_overlay_get();
    dbg_overlay_set(0);
    b->fl.slow = 0;
    b->fl.hud6 = sys_step_get();
    sys_step_set(0);
    b->fl.go_done = 0;
    b->fl.hud4 = 1;
    b->fl.init_done = 0;
    b->fl.go_pending = 0;
    b->fl.wait_load = 0;
    terrain = 7;
    switch (arena) {
    case 0:
        terrain = 0;
        break;
    case 1:
        terrain = 3;
        break;
    case 2:
        terrain = 5;
        break;
    case 3:
        terrain = 5;
        break;
    case 4:
        terrain = 2;
        break;
    case 5:
        terrain = 4;
        break;
    case 6:
        terrain = 6;
        break;
    case 7:
        terrain = 6;
        break;
    case 8:
        terrain = 6;
        break;
    case 9:
        terrain = 6;
        break;
    case 10:
        terrain = 7;
        break;
    case 11:
        terrain = 6;
        break;
    case 12:
        terrain = 6;
        break;
    case 13:
        terrain = 6;
        break;
    case 14:
        terrain = 7;
        break;
    case 15:
        terrain = 2;
        break;
    case 16:
        terrain = 1;
        break;
    }
    fn_800A7124(terrain);
    fn_800AE578(flags);
    fn_800C0DE8(flags);
    fn_800C1BC0(flags);
    if (flags & 0x10) {
        fn_800C13C4(flags);
    }
    fn_800C159C(arena, story);
    fn_800C1178();
    fn_800ACC30(0, -1, -1, -1, -1);
    fn_800ACC30(1, -1, -1, -1, -1);
    fn_800ACC30(2, -1, -1, -1, -1);
    fn_800AC5FC(0, -1, -1, -1);
    fn_800AA4B0();
    cam_fx_clear_all();
    fn_800C0F4C();
}

/* @fn fn_800C1BC0 */
void fn_800C1BC0(s32 flags)
{
    BattleState* b = &lbl_801BF7E0;
    Formation* f;
    s32 scene;
    s32 side;
    s32 mon;
    BattleMonster* bm;

    scene = sys_scene_get(-1);
    asset_load(4, 0, 0);
    if (scene == 8) {
        asset_load(0, 6, 0);
        fn_800C23A4();
    }
    if (flags & 4) {
        for (side = 0; side < 2; side++) {
            int slot = fn_800AE6DC(side);
            ArmySlot* as = fn_800A67E8(side, slot);

            f = fn_800A6A88(side, as->id & 0xF);
            if (f != NULL && f->marshal < 0x39) {
                asset_load(5, f->marshal, f->marshal);
            }
        }
        for (side = 0; side < 2; side++) {
            bm = b->side[side].monster;
            for (mon = 0; mon < 3; mon++, bm++) {
                if (bm->slot != NULL && bm->slot->id < MONSTER_NONE) {
                    asset_load(1, bm->slot->id, fn_800A5580(bm->slot->id));
                }
            }
        }
    }
}

/* @fn fn_800C159C */
void fn_800C159C(s32 arena_id, s32 story)
{
    ArenaDef* arena = (ArenaDef*) fn_800A592C(arena_id);
    GXColor c;
    GXColor t = { 0, 0, 0, 0x80 };
    Vec far = { 0.0f, 100000.0f, 0.0f };
    static const BattleStatusTint tint[2][3][2] = {
        {
            { { 4, { 0, 0, 0 }, 0 }, { 4, { 0, 0, 0 }, 0 } },
            { { 0, { 28, 255, 45 }, 0 }, { 0, { 0, 95, 255 }, 0 } },
            { { 2, { 255, 0, 0 }, 0 }, { 4, { 0, 0, 0 }, 0 } },
        },
        {
            { { 4, { 0, 0, 0 }, 0 }, { 4, { 0, 0, 0 }, 0 } },
            { { 0, { 28, 255, 45 }, 0 }, { 4, { 0, 0, 0 }, 0 } },
            { { 2, { 255, 0, 0 }, 0 }, { 4, { 0, 0, 0 }, 0 } },
        },
    };
    Vec pos;
    Vec rot;
    u8 mask[0x20];
    ModelPlacement* p = arena->place;
    SceneLight* l;
    s32 pending = 0;
    s32 has_a = 0;
    s32 has_b = 0;
    s32 i;
    s32 k;
    s32 slot;
    s32 vis;
    s32 v;
    s32 id;
    s32 lf;
    u8 low;
    const BattleStatusTint* tp;

    t.r = lbl_801BF7E0.hud_dim;
    t.g = lbl_801BF7E0.hud_dim;
    c = t;
    for (i = 0, l = arena->env[story].light; i < 8; i++, l++) {
        lf = 0;
        low = l->flags & 0xF;
        if (low & 1) {
            lf |= 4;
        }
        if (low & 2) {
            lf |= 8;
        }
        if (low & 4) {
            lf |= 0x10;
        }
        if (low & 8) {
            lf |= 0x8000;
        }
        switch (SCENE_LIGHT_TYPE(l)) {
        case 0:
            fn_800A4B94(i);
            break;
        case 1:
            fn_800A4A68(i, lf, &l->color);
            break;
        case 2:
            fn_800A48BC(i, lf, &l->color, (Vec3*) &l->pos);
            break;
        case 3:
            fn_800A46E4(i, lf, &l->color, (Vec3*) &l->pos, (HSD_LightPointDesc*) l->desc);
            break;
        case 4:
            fn_800A44F4(i, lf, &l->color, (Vec3*) &l->pos, (HSD_LightAttn*) l->desc);
            break;
        case 5:
            fn_800A4294(i, lf, &l->color, (Vec3*) &l->pos, (Vec3*) &l->interest, (HSD_LightSpotDesc*) l->desc);
            break;
        case 6:
            fn_800A402C(i, lf, &l->color, (Vec3*) &l->pos, (Vec3*) &l->interest, (HSD_LightAttn*) l->desc);
            break;
        }
    }
    {
        SceneEnv* e = &arena->env[story];

        fog_set_simple(e->fog_type, &e->fog_color, e->fog_start, e->fog_end);
    }
    for (i = 0; i < 20; i++, p++) {
        slot = i + 0x14;
        id = p->model_id;
        vis = 0;
        v = (p->flags_e >> 1) & 0x7F;
        if (v & (1 << (story * 2))) {
            vis = 1;
        }
        if ((v & (2 << (story * 2))) && (s32) (10.0f * ((f32) HSD_Rand() / 65536.0f)) == 0) {
            vis = 1;
        }
        fn_80096FB8(slot, vis);
        if (PLACE_FOG_BITS(p) & (1 << story)) {
            fn_80096D20(slot, 1);
            has_a = 1;
        } else {
            fn_80096D20(slot, 0);
        }
        if ((p->flags_f >> 3) & 7 & (1 << story)) {
            fn_80096D74(slot, 1);
            has_b = 1;
        } else {
            fn_80096D74(slot, 0);
        }
        if (p->joint_mask[story] != 0) {
            game_memset(mask, 0, 0x20); /* x64-safe: pointer-free */
            for (k = 0; k < 32; k++) {
                if (p->joint_mask[story] & (1 << k)) {
                    mask[k / 8] |= 1 << (k % 8);
                }
            }
            model_set_pobj_mask(slot, mask);
        } else {
            model_set_pobj_mask(slot, NULL);
        }
        if (id != model_get_id(slot)) {
            if (asset_load_mode.mode != 0) {
                pending = 1;
            } else {
                model_load(slot, id);
            }
        }
        pos.x = p->pos[0];
        pos.y = p->pos[1];
        pos.z = p->pos[2];
        model_set_pos(slot, &pos);
        rot.x = 3.14159274f * (f32) p->rot_deg[0] / 180.0f;
        rot.y = 3.14159274f * (f32) p->rot_deg[1] / 180.0f;
        rot.z = 3.14159274f * (f32) p->rot_deg[2] / 180.0f;
        model_set_rot(slot, &rot);
    }
    if (pending != 0) {
        model_load_scene(0, arena_id, 0);
    }
    for (i = 0; i < 20; i++) {
        fn_80096D20(i, has_a);
        fn_80096E18(i, has_b);
    }
    if (arena_id == 0xE || arena_id == 0x11 || arena_id == 0x12) {
        for (i = 0; i < 2; i++) {
            tp = &tint[arena_id == 0x12][story][i];
            model_set_color_b(i + 0x14, tp->blend, (GXColor*) tp->rgb);
        }
    }
    model_set_color_b(0x27, 1, &c);
    model_set_pos(0x27, &far);
    fn_80096FB8(0x27, 0);
}

/* @fn fn_800C13C4 */
void fn_800C13C4(s32 flags)
{
    Vec rot = { 0.0f, 3.14159274f, 0.0f };
    BattleSide* bs;
    s32 side;
    s32 mon;
    BattleMonster* bm;
    s32 ms;
    s32 id;
    s32 frames;

    for (side = 0; side < 2; side++) {
        bs = &lbl_801BF7E0.side[side];
        bm = bs->monster;
        for (mon = 0; mon < 3; mon++, bm++) {
            ms = fn_800AE52C(side, mon);
            if (bm->slot != NULL && bm->slot->id < MONSTER_NONE) {
                id = fn_800A5580(bm->slot->id);
                frames = model_get_anim_length(ms, -1);
                fn_80096FB8(ms, 1);
                fn_80096F14(ms, 1);
                if (id != model_get_id(ms)) {
                    model_load(ms, id);
                }
                model_set_rot(ms, side == 0 ? &rot : 0);
                fn_80096418(ms, (f32) (s32) ((f32) frames * ((f32) HSD_Rand() / 65536.0f)));
            } else {
                model_empty(ms, 0x270F);
            }
        }
    }
    for (side = 0; side < 2; side++) {
        for (mon = 0; mon < 3; mon++) {
            fn_800AD684(side, mon);
        }
    }
    if (flags & 4) {
        fn_800C0B8C(0xFFFF);
    }
}

/* @fn fn_800C1178 */
void fn_800C1178(void)
{
    BattleState* b = &lbl_801BF7E0;
    ArenaDef* arena = (ArenaDef*) fn_800A592C(b->arena);
    s32 n1;
    s32 n2;
    s32 i;
    s32 j;

    b->unk416[0] = 3;
    b->unk416[1] = 1;
    b->unk416[2] = 0;
    b->unk416[3] = 0;
    b->cam_min = 140.0f;
    {
        Vec c = { 0.0f, 15.0f, 0.0f };
        b->cam_center = c;
    }
    if (b->arena == 0xE || b->arena == 0x11 || b->arena == 0x12) {
        switch (b->arena) {
        case 0xE:
            b->cam_min = 220.0f;
            {
                Vec c = { 0.0f, 60.0f, -60.0f };
                b->cam_center = c;
            }
            break;
        case 0x11:
            b->cam_min = 220.0f;
            {
                Vec c = { 0.0f, 60.0f, 60.0f };
                b->cam_center = c;
            }
            break;
        case 0x12:
            b->cam_min = 500.0f;
            {
                Vec c = { 0.0f, 95.0f, 0.0f };
                b->cam_center = c;
            }
            break;
        }
        b->unk416[0] = 2;
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 3; j++) {
            b->cam[i][j] = PSVECDistance(&arena->cam_pos_a[i][j], &b->cam_center);
        }
    }
    n1 = (s32) (10.0f * ((f32) HSD_Rand() / 65536.0f));
    n2 = (s32) (3.0f * ((f32) HSD_Rand() / 65536.0f));
    while (n1-- != 0) {
        fn_800B9024(0, 1, 0);
    }
    while (n2-- != 0) {
        fn_800B9024(0, 0, 1);
    }
    fn_800B9698(0, 0, 0);
}

/* @fn fn_800C10B4 */
void fn_800C10B4(void)
{
    const ArenaDef* arena = fn_800A592C(lbl_801BF7E0.arena);
    Vec eye;
    Vec interest;
    s32 i;
    s32 j;

    cam_get_eye(0, &eye);
    cam_get_interest(0, &interest);
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 3; j++) {
            cam_set_eye(0, (Vec*) &arena->cam_pos_a[i][j]);
            fn_800B8DD8(i, j, -1000.0f);
            fn_800B8DD8(i, j, 20.0f);
        }
    }
    cam_set_eye(0, &eye);
}

/* @fn fn_800C0F4C */
void fn_800C0F4C(void)
{
    static const u16 battle_bgm[3][2] = { { 0x1016, 0x1019 }, { 0x1020, 0x1022 }, { 0x1029, 0x102B } };
    BattleState* b = &lbl_801BF7E0;
    ArmySlot* as = fn_800A67E8(1, b->side[1].army_slot);
    Formation* f = fn_800A6A88(1, as->id & 0xF);
    s32 scene = sys_scene_get(-1);
    const u16* row = battle_bgm[fn_800A7218()];
    s32 cue = row[b->side[1].army_slot == 0];

    if (scene != 8) {
        if (f != NULL) {
            if (scene == 2) {
                if (dbg_var_get(2) >= 5) {
                    cue = row[0];
                    switch (f->marshal) {
                    case 0x30:
                    case 0x1C:
                        cue = 0x1032;
                        break;
                    case 0x1D:
                        cue = 0x1033;
                        break;
                    }
                } else {
                    cue = 0x103F;
                }
            } else {
                switch (f->marshal) {
                case 0x11:
                case 0x14:
                case 0x1B:
                case 0x2F:
                    cue = 0x1031;
                    break;
                case 0x1C:
                    cue = 0x1032;
                    break;
                case 0x1D:
                case 0x30:
                    cue = 0x1033;
                    break;
                default:
                    if (f->marshal >= 0x38) {
                        cue = 0x1018;
                    }
                    break;
                }
            }
        }
        snd_play(0x1009);
        snd_play(cue);
    }
}

/* @fn fn_800C0F48 */
void fn_800C0F48(s32 side, s32 mon, s32 v)
{
}

/* @fn fn_800C0DE8 */
void fn_800C0DE8(s32 flags)
{
    BattleSide* bs;
    BattleMonster* bm;
    BattleState* b = &lbl_801BF7E0;
    s32 ms;
    ArmySlotMonster* from;
    s32 side;
    s32 mon;
    s32 id;

    for (side = 0; side < 2; side++) {
        bs = &b->side[side];
        bm = bs->monster;
        from = &fn_800A69F4(side, bs->army_slot, -1, 0)->monster[0];
        for (mon = 0; mon < 3; mon++) {
            fn_800C0B00(bm++, from++);
        }
    }
    if (flags & 8) {
        for (side = 0; side < 2; side++) {
            bs = &b->side[side];
            bm = bs->monster;
            for (mon = 0; mon < 3; mon++, bm++) {
                if (bm->slot != NULL) {
                    ms = fn_800AE52C(side, mon);
                    id = fn_800A5580(bm->slot->id);
                    if (model_get_id(ms) != id || model_is_loaded(ms) == 0 || fn_800B799C(side, mon) == 0) {
                        model_set_alpha(ms, 0);
                    }
                }
            }
        }
    }
    for (side = 0; side < 2; side++) {
        for (mon = 0; mon < 3; mon++) {
            fn_800C068C(3, side, mon);
        }
    }
}

/* @fn fn_800C0CF4 */
void fn_800C0CF4(s32 flags, s32 mask)
{
    BattleState* b = &lbl_801BF7E0;
    s32 mk;
    s32 s;
    s32 m;
    BattleSide* bs;
    BattleMonster* bm;
    ArmySlot* as;
    ArmySlotMonster* from;

    mk = mask;
    while (fn_800AE47C(&mk, &s, &m) != 0) {
        bs = &b->side[s];
        bm = &bs->monster[m];
        as = fn_800A69F4(s, bs->army_slot, -1, 0);
        if ((flags & 2) != 0) {
            from = NULL;
        } else {
            from = &as->monster[m];
        }
        fn_800C0A0C(bm, from);
    }
    if (flags & 8) {
        mk = mask;
        while (fn_800AE47C(&mk, &s, &m) != 0) {
            fn_800C068C(3, s, m);
        }
    }
    if (flags & 4) {
        fn_800C0B8C(mask);
    }
}

/* @fn fn_800C0B8C */
void fn_800C0B8C(s32 mask)
{
    BattleState* b = &lbl_801BF7E0;
    s32 mk;
    s32 s;
    s32 m;
    BattleMonster* bm;

    mk = mask;
    while (fn_800AE47C(&mk, &s, &m) != 0) {
        fn_800B9BBC(s, m, 0);
    }
    mk = mask;
    while (fn_800AE47C(&mk, &s, &m) != 0) {
        bm = &b->side[s].monster[m];
        if (bm->slot != NULL && bm->slot->id < MONSTER_NONE) {
            effect_module_revive(0, MON_FX_B(bm->slot->id));
            if (bm->slot->def->fxm.w.fx_module < 0xFFF) {
                effect_module_revive(1, bm->slot->def->fxm.w.fx_module);
            }
        }
    }
    mk = mask;
    while (fn_800AE47C(&mk, &s, &m) != 0) {
        bm = &b->side[s].monster[m];
        if (bm->slot != NULL && bm->slot->id < MONSTER_NONE) {
            effect_module_load(0, MON_FX_B(bm->slot->id), 2, 0);
            if (bm->slot->def->fxm.w.fx_module < 0xFFF) {
                effect_module_load(1, bm->slot->def->fxm.w.fx_module, 1, 0);
            }
        }
    }
}

/* @fn fn_800C0B00 */
void fn_800C0B00(BattleMonster* m, ArmySlotMonster* from)
{
    if (m != NULL) {
        game_memset(m, 0, sizeof(BattleMonster));
        if (from != NULL && from->id < MONSTER_NONE) {
            m->slot = from;
            m->hp_shown = from->stats.hp;
            m->energy = from->stats.energy_max;
        }
        m->f29.link_a = 3;
        m->f29.link_b = 3;
    }
}

/* @fn fn_800C0A0C */
void fn_800C0A0C(BattleMonster* m, ArmySlotMonster* from)
{
    if (m != NULL) {
        if (from != NULL) {
            m->slot = NULL;
            if (from->id < MONSTER_NONE) {
                m->slot = from;
                m->hp_shown = from->stats.hp;
                m->energy = from->stats.energy_max;
            }
        }
        m->power = 0;
        m->f29.link_a = 3;
        m->f29.link_b = 3;
        m->f29.guard = 0;
        m->sa.timer0 = 0;
        m->sa.s1 = 0;
        m->sa.s2 = 0;
        m->sa.s3 = 0;
        m->sb.timer4 = 0;
        m->sb.s5 = 0;
        m->sb.s6 = 0;
        m->sb.s7 = 0;
        m->sb.active = 0;
        m->f2C.immune = 0;
        m->f2C.reduced = 0;
    }
}

/* @fn fn_800C096C */
void fn_800C096C(s32 side)
{
    BattleSide* bs = &lbl_801BF7E0.side[side];
    ArmySlot* as = fn_800A67E8(side, bs->army_slot);
    const MarshalDef* md;

    bs->marshal_active = 0;
    if (as == NULL || (md = as->marshal_def) == NULL) {
        return;
    }
    if (md->ability_level != 0 && md->ability_level <= as->marshal.level) {
        switch (md->ability) {
        case 4:
            bs->marshal_active = 1;
            break;
        }
    }
}

/* @fn fn_800C068C */
void fn_800C068C(s32 flags, s32 side, s32 mon)
{
    s32 i;
    s32 n1;
    ArmySlotMonster* m1;
    s32 n2;
    BattleSide* bs;
    ArmySlotMonster* m2;
    BattleMonster* bm;
    const MonsterDef* def;
    ArmySlotMonster* sl;
    MonsterStats* st;
    u8 lo;
    s32 v;
    u8 hi;

    bs = &lbl_801BF7E0.side[side];
    bm = &bs->monster[mon];
    sl = bm->slot;

    if (sl != NULL) {
        def = sl->def;
        st = &sl->stats;
        if (flags & 1) {
            for (i = 0; i < 3; i++) {
                if (def->trait[i].req_level != 0 && def->trait[i].req_level <= st->level) {
                    switch (def->trait[i].kind) {
                    case 1:
                        fn_800B81C0(bm, 0, def->trait[i].value);
                        break;
                    case 2:
                        bm->f2C.immune = 1;
                        break;
                    case 3:
                        bm->power += def->trait[i].value;
                        break;
                    case 0x15:
                        bm->f2C.reduced = 1;
                        break;
                    }
                }
            }
        }
        if ((flags & 2) && def->fx.req_level != 0 && def->fx.req_level <= st->level) {
            switch (def->fx.target_kind) {
            case 1:
                n1 = (mon + 1) % 3;
                n2 = (mon + 2) % 3;
                m1 = bs->monster[n1].slot;
                m2 = bs->monster[n2].slot;
                if (def->fx.eff_up != 0) {
                    v = def->fx.eff_val2;
                    hi = v >> 8;
                    lo = v & 0xFF;
                    if (m1 != NULL && m2 != NULL) {
                        if (m1->id == hi && m2->id == lo) {
                            bm->f29.link_a = n1;
                            bm->f29.link_b = n2;
                            bm->sb.active = 1;
                            return;
                        }
                        if (m1->id == lo && m2->id == hi) {
                            bm->f29.link_b = n1;
                            bm->f29.link_a = n2;
                            bm->sb.active = 1;
                            return;
                        }
                    }
                } else {
                    lo = def->fx.eff_val2;
                    if (m1 != NULL && m1->id == lo) {
                        bm->f29.link_a = n1;
                        bm->sb.active = 1;
                        return;
                    }
                    if (m2 != NULL && m2->id == lo) {
                        bm->f29.link_a = n2;
                        bm->sb.active = 1;
                        return;
                    }
                }
                break;
            case 8:
                if (fn_800C0604(st) != 0) {
                    bm->sb.active = 1;
                    return;
                }
                break;
            default:
                bm->sb.active = 1;
                break;
            }
        }
    }
}

/* @fn fn_800C0604 */
s32 fn_800C0604(MonsterStats* st)
{
    const SkillDef* sk;
    s32 i;

    if (st == NULL) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        sk = fn_800A5660(st->skill[i].id);
        if (sk != NULL && sk->category == 0 && sk->sub_effect == 2) {
            return 1;
        }
    }
    return 0;
}

/* @fn fn_800C0590 */
void fn_800C0590(void)
{
    BattleState* b = &lbl_801BF7E0;
    s32 scene = sys_scene_get(-1);

    asset_release(4, 0);
    if (scene == 8) {
        asset_release(0, 6);
    }
    dbg_overlay_set(b->unk41B);
    sys_step_set(b->fl.hud6);
}

/* @fn fn_800BF650 */
void fn_800BF650(void)
{
    BattleState* b = &lbl_801BF7E0;
    s32 scene = sys_scene_get(-1);
    s32 dbg = dbg_overlay_get();
    s32 popups = fn_800AE080();
    Vec bb[2];
    Vec pos;
    s32 side = 0;
    s32 mon = 0;
    s32 sel;
    s32 out;
    s32 held_start = 0;
    s32 fl_a = 0;
    s32 fl_b = 0;
    s32 fl_c = 0;
    s32 fl_d = 0;
    s32 fl_e = 0;
    s32 ai = 2;
    u32 pressed;
    u32 held;
    s32 anyfx;
    s32 t;
    s32 i;
    s32 j;
    s32 ms;
    s32 delay;
    s32 bonus;
    s32 count;
    s32 full;
    s32 energy;
    s32 d1;
    s32 d2;
    s32 res;
    BattleSide* bs;
    BattleMonster* bm;
    ArmySlot* as;
    ArmySlot* as1;
    u8 u;

    pressed = game_pad_query(0, 1, -1);
    game_pad_query(0, 2, -1);
    held = game_pad_query(0, 0, -1);
    if (scene == 8) {
        if ((pressed & 0x1000) || b->order_head > 2) {
            scene_request_pop();
            return;
        }
        if (b->phase == 5) {
            fn_800B9024(0, 1, 1);
        }
    } else {
        t = cam_is_model_cam_playing() == 0;
        if (b->fl.wait_load) {
            t = 0;
        }
        fn_80096FB8(0x27, t);
    }
    fn_800AA484();
    anyfx = cam_fx_update(0, 0);
    anyfx = anyfx | cam_fx_update(0, 1);
    if (anyfx != 0) {
        if (b->fl.slow && dbg < 6) {
            dbg_overlay_set(dbg + 1);
        }
    } else if (dbg > 0) {
        dbg_overlay_set(dbg - 1);
    } else {
        b->fl.slow = 0;
    }
    if (b->hud_407 != 0 && (pressed & 0x300000)) {
        if (pressed & 0x100000) {
            b->unk409 = 0x10;
        } else {
            b->unk409 = -0x10;
        }
        snd_play(0x9004);
    }
    if (held & 0x1000) {
        held_start = 1;
    }
    if (b->hud_dim <= 0x40 || b->hud_dim >= 0x80) {
        b->icon_style = b->icon_style * -1;
    }
    t = b->hud_dim + b->icon_style;
    b->hud_dim = EFFECT_MIN(EFFECT_MAX(t, 0x40), 0x80);
    b->acting = fn_800B899C();
    if (b->phase >= 2 && b->phase <= 5) {
        if (b->acting <= 0) {
            b->phase = 0x7F;
        }
        b->acting_latch = b->acting;
    }
    if (b->acting_latch > 0 || b->acting > 0) {
        if (b->acting_latch > 0) {
            sel = b->acting_latch;
        } else {
            sel = b->acting;
        }
        if (fn_800AE47C(&sel, &side, &mon) != 0) {
            ms = fn_800AE52C(side, mon);
            if (model_get_center(ms, &pos) != 0 && model_get_bounds_recorded(ms, bb) != 0) {
                pos.y = 5.0f + bb[1].y;
                model_set_pos(0x27, &pos);
            } else {
                fn_80096FB8(0x27, 0);
            }
            ai = fn_800AE5FC(side);
        }
    }
    if (b->acting > 0) {
        if (ai == 0) {
            if (b->phase >= 2 && b->phase <= 5) {
                if (popups == 0) {
                    b->unk3DC = b->acting;
                }
                fl_a = 1;
            }
            if (b->phase == 8 || b->phase == 0xD) {
                fl_b = 1;
            }
            if (b->phase == 0x7D) {
                fl_c = 1;
            }
            if (b->phase == 0x7E) {
                fl_c = 1;
                fl_d = 1;
            }
        }
        if (b->phase >= 0x12 && b->phase < 0x7D && b->phase != 0x68 && b->phase != 0x69 && b->phase != 0x6A && b->phase != 0x6D && b->phase != 0x6E
            && b->phase != 0x6F && b->phase != 0x70) {
            fl_e = 1;
            b->unk3E0 = b->acting_latch;
        }
    }
    t = b->hud_408 + b->unk409;
    b->hud_408 = EFFECT_MIN(EFFECT_MAX0(t), 0x80);
    if (b->unk404[2] != 0) {
        b->unk404[2] = b->unk404[2] - 1;
    } else if (b->fl.hud4) {
        if (b->hud_407 < 0x80) {
            u = b->hud_407 + 0x10;
            b->hud_407 = u;
            if (u == 0x80 && ai != 0) {
                b->unk404[2] = 0xA;
            }
        }
    } else if (b->hud_407 != 0) {
        u = b->hud_407 - 0x10;
        b->hud_407 = u;
        if (u == 0 && ai != 0) {
            b->unk404[2] = 0xA;
        }
    }
    if (held_start != 0) {
        if (b->hud_40B < 0x80) {
            b->hud_40B = b->hud_40B + 0x10;
        }
    } else if (b->hud_40B != 0) {
        b->hud_40B = b->hud_40B - 0x10;
    }
    if (fl_a != 0 && popups == 0) {
        if (b->hud_40C < 0x80) {
            b->hud_40C = b->hud_40C + 0x10;
        }
    } else if (b->hud_40C != 0) {
        b->hud_40C = b->hud_40C - 0x10;
    }
    if (fl_b != 0) {
        if (b->hud_40D < 0x80) {
            b->hud_40D = b->hud_40D + 0x10;
        }
    } else if (b->hud_40D != 0) {
        b->hud_40D = b->hud_40D - 0x10;
    }
    if (fl_c != 0) {
        if (b->hud_40E < 0x80) {
            b->hud_40E = b->hud_40E + 0x10;
        }
    } else if (b->hud_40E != 0) {
        b->hud_40E = b->hud_40E - 0x10;
    }
    if (fl_d != 0) {
        if (b->hud_40F < 0x80) {
            b->hud_40F = b->hud_40F + 0x10;
        }
    } else if (b->hud_40F != 0) {
        b->hud_40F = b->hud_40F - 0x10;
    }
    if (fl_e != 0) {
        if (b->unk412 < 0x80) {
            b->unk412 = b->unk412 + 0x10;
        }
    } else if (b->unk412 != 0) {
        b->unk412 = b->unk412 - 0x10;
    }
    fn_800BA268();
    if (b->hud_407 >= 0x80) {
        fn_800BA1D8();
    }
    if (b->fl.wait_load) {
        if (!b->fl.go_pending) {
            if (dvd_request_find(0, 1) != NULL) {
                return;
            }
            b->fl.go_pending = 1;
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                if (fn_800B799C(i, j) != 0) {
                    ms = fn_800AE52C(i, j);
                    dbg = model_get_alpha(ms);
                    if (snd_group_loaded(i * 3 + j + 1) == 0 || dbg < 0x80) {
                        return;
                    }
                }
            }
        }
        if (dvd_any_pending() != 0) {
            return;
        }
        b->fl.wait_load = 0;
    }
    switch (b->phase) {
    case 0:
        b->phase = 1;
        b->timer = 0;
        /* fallthrough */
    case 1:
        if (b->hud_407 >= 0x80) {
            if (b->timer != 0) {
                b->timer = b->timer - 1;
                return;
            }
            b->phase = 3;
        }
        return;
    case 0x7F:
        delay = 0;
        bonus = -1;
        if (scene == 8) {
            scene_request_pop();
            return;
        }
        res = fn_800BA01C(&out);
        b->unk415 = res;
        if (res == 0) {
            s32 score[2] = { 0, 0 };

            full = 0;
            count = 0;
            energy = 0;
            d1 = 0;
            for (i = 0, bs = b->side; i < 2; i++, bs++) {
                for (j = 0, bm = bs->monster; j < 3; j++, bm++) {
                    if (bm->slot != NULL) {
                        score[i] += bm->slot->stats.rating;
                        if (i == 0) {
                            if (bm->slot->stats.hp >= bm->slot->stats.hp_max) {
                                full++;
                            }
                            count++;
                            energy += bm->energy;
                        }
                    }
                }
            }
            fn_800BA658(0, 0x14);
            if (out == 0) {
                fn_800BA658(0, 0xA);
                fn_800C0F48(0, 0, 6);
                delay = 0x1E;
            }
            if (full >= count) {
                fn_800BA658(0, 0x14);
            }
            if (out != 0 && b->side[0].unk104 >= (b->side[1].unk104 >> 1)) {
                fn_800BA658(0, 0x14);
            }
            if (energy != 0) {
                fn_800BA658(0, energy * 5);
            }
            as = fn_800A67E8(0, b->side[0].army_slot);
            as1 = fn_800A67E8(1, b->side[1].army_slot);
            if (as != NULL && as1 != NULL) {
                d1 = as1->marshal.level - as->marshal.level;
                if (d1 > 0) {
                    fn_800BA658(0, d1);
                }
            }
            d2 = score[1] - score[0];
            if (d2 > 0) {
                fn_800BA658(0, (score[1] - score[0]) / 50);
            }
            for (i = 0; i < 3; i++) {
                if (fn_800B799C(0, i) != 0) {
                    fn_800BA728(0, i, 1, 1);
                }
            }
            bonus = 6;
            if (out != 0) {
                bonus = 4;
            }
            if (scene == 2) {
                if (out != 0) {
                    fn_800BA328(0, 0x1F4);
                } else {
                    fn_800BA328(0, 0x3E8);
                }
                if (d1 > 0) {
                    fn_800BA328(0, d1 * 0x32);
                }
                if (d2 > 0) {
                    fn_800BA328(0, d2);
                }
                if (full >= count) {
                    fn_800BA328(0, 0x1F4);
                }
            }
            model_set_default_set(0x27, 1);
            fn_80096B14(0x27, 1);
        } else if (res == 2) {
            fn_800BA658(0, 5);
            bonus = 2;
        } else {
            if (out == 0) {
                for (i = 0; i < 3; i++) {
                    fn_800BA728(0, i, 0, -1);
                }
                fn_800C0F48(0, 0, 5);
                delay = 0x1E;
            }
            model_set_default_set(0x27, 2);
            fn_80096B14(0x27, 2);
        }
        if (bonus > 0) {
            for (i = 0; i < 3; i++) {
                if (fn_800B799C(0, i) != 0) {
                    fn_800BA474(0, i, bonus);
                }
            }
        }
        b->acting_latch = 0;
        b->phase = 0x80;
        b->timer = delay + 0x1E;
        b->fl.hud4 = 0;
        b->unk3F4 = out;
        return;
    case 0x80:
        delay = 0xD;
        if (b->timer != 0) {
            b->timer = b->timer - 1;
            return;
        }
        for (i = 0; i < 2; i++) {
            if (b->unk415 != 2) {
                t = 0xC;
                if (b->unk415 == i) {
                    t = 0xB;
                }
                delay = t;
            }
            for (j = 0; j < 3; j++) {
                if (fn_800B799C(i, j) != 0) {
                    fn_800AE1F0(delay, fn_800AE52C(i, j), 0, 0, 0x1E, 10, 10);
                }
            }
        }
        for (i = 0; i < 2; i++) {
            fn_800BAA78(i);
        }
        for (i = 0, bs = b->side; i < 2; i++, bs++) {
            as = fn_800A67E8(i, bs->army_slot);
            if (as != NULL) {
                if (as->marshal_rec != NULL) {
                    bs->exp_step_marshal = (as->marshal.exp - as->marshal_rec->exp) / 90;
                    if (bs->exp_step_marshal == 0) {
                        bs->exp_step_marshal = 1;
                    }
                    bs->marshal = *as->marshal_rec;
                }
            }
            for (j = 0; j < 3; j++) {
                ArmySlotMonster* sl = bs->monster[j].slot;
                if (sl != NULL) {
                    if (sl->roster != NULL) {
                        bs->exp_step[j] = (sl->stats.exp - sl->roster->exp) / 90;
                        if (bs->exp_step[j] == 0) {
                            bs->exp_step[j] = 1;
                        }
                        bs->roster_before[j] = *sl->roster;
                    }
                }
            }
        }
        snd_play(0x1039);
        b->phase = 0x81;
        return;
    case 0x81:
        if (popups == 0) {
            if (b->unk3F4 != 0) {
                snd_play(0x8700);
                snd_play(0x8701);
                snd_play(0x103A);
            } else if (b->unk415 == 0) {
                snd_play(0x8704);
                snd_play(0x8705);
                snd_play(0x1041);
            } else {
                snd_play(0x8702);
                snd_play(0x8703);
                snd_play(0x103A);
            }
            b->phase = 0x82;
    case 0x82:
            delay = 0;
            if (b->hud_40A < 0x80) {
                b->hud_40A = b->hud_40A + 0x10;
                return;
            }
            if (fn_800BA5F4(0) != 0) {
                if (fn_800BA6C4(0) != 0) {
                    snd_play(0x9007);
                }
                delay = 1;
            }
            for (i = 0; i < 3; i++) {
                if (fn_800BA40C(0, i) != 0) {
                    if (fn_800BA594(0, i) != 0) {
                        snd_play(0x9007);
                    }
                    delay = 1;
                }
            }
            if (delay == 0) {
                b->phase = 0x83;
                b->timer = 0x3C;
                return;
            }
        }
        break;
    case 0x83:
        if (b->timer != 0) {
            b->timer = b->timer - 1;
            return;
        }
        scene_request_pop();
        return;
    default:
        if ((b->phase != 5 || popups == 0) && (b->phase < 0x17 || (popups == 0 && anyfx == 0)) && (b->hud_40E == 0 || b->hud_40E >= 0x80)
            && (ai != 1
                || (b->unk404[2] == 0 && (b->hud_407 == 0 || b->hud_407 >= 0x80) && (b->hud_40C == 0 || b->hud_40C >= 0x80)
                    && (b->unk412 == 0 || b->unk412 >= 0x80)))) {
            fn_800BC070(side, mon);
        }
        break;
    }
}

/* @fn fn_800BC070 */
/* The shared tails of the attack phases (the original had them written out in every phase). */
#define BC_WAIT()                \
    do {                         \
        if (b->timer != 0) {     \
            b->timer = b->timer - 1; \
            return;              \
        }                        \
    } while (0)

void fn_800BC070(s32 side, s32 mon)
{
    BattleState* b = &lbl_801BF7E0;
    BattleSide* bs = &b->side[side];
    BattleMonster* bm = &bs->monster[mon];
    s32 ai = fn_800AE5FC(side);
    u32 pressed = game_pad_query(0, 1, -1);
    u32 rep = game_pad_query(0, 2, -1);
    const MonsterDef* def;
    MonsterStats* st;
    BattleMenuEntry* e;
    const SkillDef* sk;
    s32 i;
    s32 handled;
    s32 dx;
    s32 dy;
    s32 stick;
    u32 lk;
    s32 ms;
    SkillSlot* ent;
    s32 t;
    s32 tm;
    s32 cur;
    s32 v;
    s32 kind;
    s32 all;
    s32 mask;
    s32 combo;
    s32 tside;
    s32 bit;
    f32 f;

    if (bm->slot != NULL) {
        def = bm->slot->def;
        st = &bm->slot->stats;
        fn_800C0F48(side, mon, 0xA);
        switch (b->phase) {
        case 0x2:
        case 0x4:
            fn_800B9698(0, b->acting, b->phase == 4);
            b->phase = 5;
            return;
        case 0x3:
            b->phase = 5;
            return;
        case 0x5:
            if (fn_800AE5FC(side) == 0) {
                e = battle_menu[0].e;
                handled = 0;
                fn_800B2CEC(NULL, side, mon, 0, 0, 0);
                for (i = 0; i < 7; i++, e++) {
                    if (e->name != NULL && (pressed & e->unk0) != 0) {
                        if (e->enabled) {
                            switch (e->unk0) {
                            case 0x100:
                                b->phase = 6;
                                break;
                            case 0x10:
                                b->phase = 7;
                                break;
                            case 0x400:
                                b->phase = 8;
                                break;
                            case 0x40:
                                b->phase = 0xA;
                                break;
                            case 0x20:
                                b->phase = 0xB;
                                break;
                            case 0x200:
                                b->phase = 0xC;
                                break;
                            case 0x800:
                                b->phase = 9;
                                break;
                            }
                            snd_play(0x9002);
                        } else {
                            snd_play(0x900A);
                        }
                        handled = 1;
                        break;
                    }
                }
                if (handled == 0 && dbg_overlay_get() == 0) {
                    stick = game_pad_get_stick(0, 1);
                    dx = 0;
                    dy = 0;
                    if (rep & 2) {
                        dx = -1;
                    } else if (rep & 1) {
                        dx = 1;
                    }
                    if (rep & 8) {
                        dy = 1;
                    } else if (rep & 4) {
                        dy = -1;
                    }
                    if (dx != 0 || dy != 0) {
                        fn_800B9024(0, dx, dy);
                        b->phase = 4;
                        snd_play(0x9006);
                        return;
                    }
                    if ((s8) stick != 0) {
                        fn_800B8FF4(-((4.0f * (f32) (s8) stick) / 72.0f));
                        fn_800B9698(0, 0, 0);
                        return;
                    }
                }
            } else {
                b->phase = 0x10;
                b->timer = 0;
                return;
            }
            break;
        case 0x10:
            BC_WAIT();
            b->phase = 0x11;
            /* fallthrough */
        case 0x11:
            fn_800BBF48(side, mon);
            return;
        case 0x12:
            if (b->unk412 >= 0x80) {
                BC_WAIT();
                b->phase = b->unk404[0];
                return;
            }
            break;
        case 0x13:
        case 0x14:
            t = b->phase != 0x13;
            b->unk3F4 = fn_800AE304(b->unk3FC, 0xFF << ((side ^ t) * 8));
            if (b->unk3FC & 4) {
                b->unk3F4 = b->unk3F4 & ~((1 << mon) << (side * 8));
            }
            fn_800B9698(t + 1, b->unk3F4, 1);
            b->phase = t + 0x15;
            /* fallthrough */
        case 0x15:
        case 0x16:
            t = b->phase != 0x15;
            tside = side ^ t;
            if (pressed & 0x200) {
                b->phase = b->unk404[1];
                snd_play(0x9001);
                return;
            }
            if (dbg_overlay_get() == 0 && (rep & 3)) {
                v = -1;
                if (rep & 1) {
                    v = 1;
                }
                fn_800B9024(t + 1, v, 0);
                b->phase = t + 0x13;
                snd_play(0x9006);
                return;
            }
            if (pressed & 0x100) {
                v = 0;
                goto select_target;
            }
            if (pressed & 0x800) {
                v = 1;
                goto select_target;
            }
            if (pressed & 0x400) {
                v = 2;
            select_target:
                bit = (1 << v) << (tside * 8);
                if (!(b->unk3F4 & bit)) {
                    snd_play(0x900A);
                    return;
                }
                b->unk3D8 = bit;
                b->phase = b->unk404[0];
                snd_play(0x9002);
                return;
            }
            break;
        case 0x6:
            b->unk3F4 = 0;
            b->unk3F8 = 0;
            b->banner = 0;
            b->unk3FC = 1;
            b->phase = 0x14;
            b->unk404[0] = 0x17;
            b->unk404[1] = 4;
            return;
        case 0x17: {
            Vec va;
            Vec vb;
            all = b->acting_latch | b->unk3D8;
            fn_800ACFE0(b->acting_latch, &va);
            fn_800ACFE0(b->unk3D8, &vb);
            if (ai == 0) {
                fn_800B9698(0, all, 1);
            }
            vb.y = 0.0f;
            va.y = 0.0f;
            PSVECSubtract(&vb, &va, &b->look_dir);
            PSVECNormalize(&b->look_dir, &b->look_dir);
            v = bm->energy - 1;
            bm->energy = EFFECT_MAX0(v);
            fn_800C0F48(side, mon, 0);
            fn_800BA474(side, mon, 4);
            fn_800BA328(side, 0x64);
            effect_module_load(0, MON_FX_B(bm->slot->id), 2, 0);
            b->phase = 0x18;
            b->timer = 6;
            b->fl.hud4 = 0;
            return;
        }
        case 0x18:
            f = (f32) (6 - b->timer) * 0.25f;
            fn_800B3AB0(side, mon, f < 1.0f ? f : 1.0f);
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = 0x19;
        case 0x19: {
                s32 sel;
                s32 s;
                s32 m;
                ms = fn_800AE52C(side, mon);
                sel = b->unk3D8;
                fn_80096B14(ms, 1);
                b->unk3F0 = effect_start_simple(0, MON_FX_B(bm->slot->id), 0, b->unk3D8, b->acting_latch);
                effect_set_delay(b->unk3F0, 1);
                b->unk3EC = 0;
                while (fn_800AE47C(&sel, &s, &m) != 0) {
                    if (fn_800B76F0(side, mon, s, m) != 0) {
                        b->unk3EC = b->unk3EC | ((1 << m) << (s * 8));
                    }
                }
                b->phase = 0x1A;
                return;
            }
            }
            break;
        case 0x1A:
            if (fn_800B7578(side, mon, b->unk3D8, b->unk3EC) != 0) {
                b->phase = 0x1B;
                b->timer = 6;
                b->fl.hud4 = 1;
                return;
            }
            break;
        case 0x1B:
            f = (f32) (6 - b->timer) * 0.25f;
            fn_800B3AB0(side, mon, 1.0f - (f < 1.0f ? f : 1.0f));
            BC_WAIT();
            fn_800B8918();
            b->phase = 2;
            return;

        case 0x7:
            kind = def->fx.target_kind;
            if (kind == 8) {
                kind = 0;
            }
            b->unk3F4 = 0;
            b->unk3F8 = 0;
            b->banner = 1;
            b->unk3E8 = 0;
            tm = def->fx.target_mode;
            switch (tm) {
            case 0:
                b->unk3FC = 1;
                if (kind == 4) {
                    b->unk3FC = 2;
                }
                b->phase = 0x13;
                b->unk404[0] = kind + 0x1C;
                b->unk404[1] = 4;
                return;
            case 1:
                t = 1;
                if (kind == 4) {
                    t = 2;
                }
                b->unk3D8 = fn_800AE304(t, 0xFF << (side * 8));
                b->phase = kind + 0x1C;
                return;
            case 2:
                b->phase = kind + 0x1C;
                b->unk3D8 = b->acting_latch;
                return;
            case 3:
                b->unk3FC = 1;
                if (kind == 4) {
                    b->unk3FC = 2;
                }
                b->phase = 0x14;
                b->unk404[0] = kind + 0x1C;
                b->unk404[1] = 4;
                return;
            case 4:
                t = 1;
                if (kind == 4) {
                    t = 2;
                }
                b->unk3D8 = fn_800AE304(t, 0xFF << ((side ^ 1) * 8));
                b->phase = kind + 0x1C;
                return;
            case 5:
                t = 1;
                if (kind == 4) {
                    t = 2;
                }
                b->unk3D8 = fn_800AE304(t, 0xFFFF);
                b->phase = kind + 0x1C;
                return;
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
                t = 1;
                if (kind == 4) {
                    t = 2;
                }
                b->unk3E8 = fn_800AE304(t, 0xFFFF);
                t |= 1 << (tm - 3);
                v = fn_800AE304(t, 0xFFFF);
                b->unk3D8 = v;
                b->unk3E8 = b->unk3E8 & ~v;
                b->phase = kind + 0x1C;
                return;
            case 13:
                t = 1;
                if (kind == 4) {
                    t = 2;
                }
                b->unk3E8 = fn_800AE304(t, 0xFFFF);
                v = fn_800AE304(t | 0x400, 0xFFFF);
                b->unk3D8 = v;
                b->unk3E8 = b->unk3E8 & ~v;
                b->phase = kind + 0x1C;
                return;
            default:
                b->phase = 4;
                return;
            }
            break;
        case 0x1C:
            all = b->unk3E8 | (b->acting_latch | b->unk3D8);
            if (ai == 0) {
                fn_800B9698(0, all, 1);
            }
            v = bm->energy - 2;
            bm->energy = EFFECT_MAX0(v);
            fn_800C0F48(side, mon, 1);
            fn_800BA474(side, mon, 6);
            fn_800BA328(side, 0x1F4);
            if (def->fx.target_mode == 4) {
                fn_800BA328(side, 0x64);
            }
            effect_module_load(1, def->fxm.w.fx_module, 1, 0);
            b->phase = 0x25;
            b->timer = 0;
            b->fl.hud4 = 0;
            return;
        case 0x25:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = 0x26;
        case 0x26:
                {
                    s32 all;
                    s32 s;
                    s32 m;
                    ms = fn_800AE52C(side, mon);
                    all = b->unk3D8;
                    fn_80096B14(ms, 3);
                    b->unk3F0 = effect_start_simple(1, def->fxm.w.fx_module, def->fxm.b.fx_arg, b->unk3D8, b->acting_latch);
                    effect_set_delay(b->unk3F0, 1);
                    b->unk3EC = 0;
                    while (fn_800AE47C(&all, &s, &m) != 0) {
                        if (fn_800B6A4C(side, mon, s, m) != 0) {
                            b->unk3EC = b->unk3EC | ((1 << m) << (s * 8));
                        }
                    }
                    b->phase = 0x27;
                    return;
                }
            }
            break;
        case 0x27:
            if (fn_800B68A0(side, mon, b->unk3D8, b->unk3EC) != 0) {
                b->phase = 0x28;
                b->timer = 0;
                b->fl.hud4 = 1;
                return;
            }
            break;
        case 0x28:
            BC_WAIT();
            fn_800B8918();
            b->phase = 2;
            return;
        case 0x1D:
            all = b->unk3E8 | (b->acting_latch | b->unk3D8);
            if (ai == 0) {
                fn_800B9698(0, all, 1);
            }
            v = bm->energy - 2;
            bm->energy = EFFECT_MAX0(v);
            fn_800C0F48(side, mon, 1);
            fn_800BA474(side, mon, 6);
            fn_800BA328(side, 0x1F4);
            if (def->fx.target_mode == 4) {
                fn_800BA328(side, 0x64);
            }
            lk = bm->f29.link_a;
            if (lk < 3) {
                v = bs->monster[lk].energy - 2;
                bs->monster[lk].energy = EFFECT_MAX0(v);
                fn_800BA474(side, bm->f29.link_a, 6);
                fn_800BA328(side, 0x1F4);
                if (def->fx.target_mode == 4) {
                    fn_800BA328(side, 0x64);
                }
                fn_800B8938(side, bm->f29.link_a);
            }
            lk = bm->f29.link_b;
            if (lk < 3) {
                v = bs->monster[lk].energy - 2;
                bs->monster[lk].energy = EFFECT_MAX0(v);
                fn_800BA474(side, bm->f29.link_b, 6);
                fn_800BA328(side, 0x1F4);
                if (def->fx.target_mode == 4) {
                    fn_800BA328(side, 0x64);
                }
                fn_800B8938(side, bm->f29.link_b);
            }
            effect_module_load(1, def->fxm.w.fx_module, 1, 0);
            b->phase = 0x29;
            b->timer = 0;
            b->fl.hud4 = 0;
            return;
        case 0x29:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = 0x2A;
        case 0x2A:
                fn_800AE52C(side, mon);
                lk = bm->f29.link_a;
                mask = b->acting_latch | (b->acting_latch << 16);
                if (lk < 3) {
                    mask |= (1 << lk) << (side * 8);
                }
                lk = bm->f29.link_b;
                if (lk < 3) {
                    mask |= (1 << lk) << (side * 8);
                }
                b->unk3F0 = effect_start_simple(1, def->fxm.w.fx_module, def->fxm.b.fx_arg, b->unk3D8, mask);
                effect_set_delay(b->unk3F0, 1);
                b->phase = 0x2B;
        case 0x2B:
                if (fn_800B62F8(side, mon, b->unk3D8) != 0) {
                    b->phase = 0x2C;
                    b->timer = 0;
                    b->fl.hud4 = 1;
                    return;
                }
            }
            break;
        case 0x2C:
            BC_WAIT();
            fn_800B8918();
            b->phase = 2;
            return;
        case 0x1E:
            all = b->unk3E8 | (b->acting_latch | b->unk3D8);
            if (ai == 0) {
                fn_800B9698(0, all, 1);
            }
            v = bm->energy - 2;
            bm->energy = EFFECT_MAX0(v);
            fn_800C0F48(side, mon, 1);
            fn_800BA474(side, mon, 6);
            fn_800BA328(side, 0x1F4);
            if (def->fx.target_mode == 4) {
                fn_800BA328(side, 0x64);
            }
            effect_module_load(1, def->fxm.w.fx_module, 1, 0);
            b->phase = 0x2D;
            b->timer = 0;
            b->fl.hud4 = 0;
            return;
        case 0x2D:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = 0x2E;
        case 0x2E:
                ms = fn_800AE52C(side, mon);
                fn_80096B14(ms, 3);
                b->unk3F0 = effect_start_simple(1, def->fxm.w.fx_module, def->fxm.b.fx_arg, b->unk3D8, b->acting_latch);
                effect_set_delay(b->unk3F0, 1);
                b->phase = 0x2F;
        case 0x2F:
                if (fn_800B5E0C(side, mon, b->unk3D8) != 0) {
                    b->phase = 0x30;
                    b->timer = 0;
                    b->fl.hud4 = 1;
                    return;
                }
            }
            break;
        case 0x30:
            BC_WAIT();
            fn_800B8918();
            b->phase = 2;
            return;
        case 0x1F:
            all = b->unk3E8 | (b->acting_latch | b->unk3D8);
            if (ai == 0) {
                fn_800B9698(0, all, 1);
            }
            v = bm->energy - 2;
            bm->energy = EFFECT_MAX0(v);
            fn_800C0F48(side, mon, 1);
            fn_800BA474(side, mon, 6);
            fn_800BA328(side, 0x1F4);
            if (def->fx.target_mode == 4) {
                fn_800BA328(side, 0x64);
            }
            effect_module_load(1, def->fxm.w.fx_module, 1, 0);
            b->phase = 0x31;
            b->timer = 0;
            b->fl.hud4 = 0;
            return;
        case 0x31:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = 0x32;
        case 0x32:
                {
                    s32 all;
                    s32 s;
                    s32 m;
                    ms = fn_800AE52C(side, mon);
                    all = b->unk3D8;
                    fn_80096B14(ms, 3);
                    b->unk3F0 = effect_start_simple(1, def->fxm.w.fx_module, def->fxm.b.fx_arg, b->unk3D8, b->acting_latch);
                    effect_set_delay(b->unk3F0, 1);
                    b->unk3EC = 0;
                    while (fn_800AE47C(&all, &s, &m) != 0) {
                        if (fn_800B5C1C(side, mon, s, m) != 0) {
                            b->unk3EC = b->unk3EC | ((1 << m) << (s * 8));
                        }
                    }
                    b->phase = 0x33;
                    return;
                }
            }
            break;
        case 0x33:
            if (fn_800B5AE4(side, mon, b->unk3D8, b->unk3EC) != 0) {
                b->phase = 0x34;
                b->timer = 0;
                b->fl.hud4 = 1;
                return;
            }
            break;
        case 0x34:
            BC_WAIT();
            fn_800B8918();
            b->phase = 2;
            return;
        case 0x20:
            all = b->unk3E8 | (b->acting_latch | b->unk3D8);
            if (ai == 0) {
                fn_800B9698(0, all, 1);
            }
            v = bm->energy - 2;
            bm->energy = EFFECT_MAX0(v);
            fn_800C0F48(side, mon, 1);
            fn_800BA474(side, mon, 6);
            fn_800BA328(side, 0x1F4);
            if (def->fx.target_mode == 4) {
                fn_800BA328(side, 0x64);
            }
            effect_module_load(1, def->fxm.w.fx_module, 1, 0);
            b->phase = 0x35;
            b->timer = 0;
            b->fl.hud4 = 0;
            return;
        case 0x35:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = 0x36;
        case 0x36:
                ms = fn_800AE52C(side, mon);
                fn_80096B14(ms, 3);
                b->unk3F0 = effect_start_simple(1, def->fxm.w.fx_module, def->fxm.b.fx_arg, b->unk3D8, b->acting_latch);
                effect_set_delay(b->unk3F0, 1);
                b->phase = 0x37;
        case 0x37:
                if (fn_800B5918(side, mon, b->unk3D8) != 0) {
                    b->phase = 0x38;
                    b->timer = 0;
                    b->fl.hud4 = 1;
                    return;
                }
            }
            break;
        case 0x38:
            BC_WAIT();
            fn_800B8918();
            b->phase = 2;
            return;
        case 0x21:
            all = b->unk3E8 | (b->acting_latch | b->unk3D8);
            if (ai == 0) {
                fn_800B9698(0, all, 1);
            }
            v = bm->energy - 2;
            bm->energy = EFFECT_MAX0(v);
            fn_800C0F48(side, mon, 1);
            fn_800BA474(side, mon, 6);
            fn_800BA328(side, 0x1F4);
            if (def->fx.target_mode == 4) {
                fn_800BA328(side, 0x64);
            }
            effect_module_load(1, def->fxm.w.fx_module, 1, 0);
            b->phase = 0x39;
            b->timer = 0;
            b->fl.hud4 = 0;
            return;
        case 0x39:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = 0x3A;
        case 0x3A:
                ms = fn_800AE52C(side, mon);
                fn_80096B14(ms, 3);
                b->unk3F0 = effect_start_simple(1, def->fxm.w.fx_module, def->fxm.b.fx_arg, b->unk3D8, b->acting_latch);
                effect_set_delay(b->unk3F0, 1);
                b->phase = 0x3B;
        case 0x3B:
                if (fn_800B5730(side, mon, b->unk3D8) != 0) {
                    b->phase = 0x3C;
                    b->timer = 0;
                    b->fl.hud4 = 1;
                    return;
                }
            }
            break;
        case 0x3C:
            BC_WAIT();
            fn_800B8918();
            b->phase = 2;
            return;
        case 0x22:
            all = b->unk3E8 | (b->acting_latch | b->unk3D8);
            if (ai == 0) {
                fn_800B9698(0, all, 1);
            }
            v = bm->energy - 2;
            bm->energy = EFFECT_MAX0(v);
            fn_800C0F48(side, mon, 1);
            fn_800BA474(side, mon, 6);
            fn_800BA328(side, 0x1F4);
            if (def->fx.target_mode == 4) {
                fn_800BA328(side, 0x64);
            }
            effect_module_load(1, def->fxm.w.fx_module, 1, 0);
            b->phase = 0x3D;
            b->timer = 0;
            b->fl.hud4 = 0;
            return;
        case 0x3D:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = 0x3E;
        case 0x3E:
                ms = fn_800AE52C(side, mon);
                fn_80096B14(ms, 3);
                b->unk3F0 = effect_start_simple(1, def->fxm.w.fx_module, def->fxm.b.fx_arg, b->unk3D8, b->acting_latch);
                effect_set_delay(b->unk3F0, 1);
                b->phase = 0x3F;
        case 0x3F:
                if (fn_800B55C4(side, mon, b->unk3D8) != 0) {
                    b->phase = 0x40;
                    b->timer = 0;
                    b->fl.hud4 = 1;
                    return;
                }
            }
            break;
        case 0x40:
            BC_WAIT();
            fn_800B8918();
            b->phase = 2;
            return;
        case 0x23:
            all = b->unk3E8 | (b->acting_latch | b->unk3D8);
            if (ai == 0) {
                fn_800B9698(0, all, 1);
            }
            v = bm->energy - 2;
            bm->energy = EFFECT_MAX0(v);
            fn_800C0F48(side, mon, 1);
            fn_800BA474(side, mon, 6);
            fn_800BA328(side, 0x1F4);
            if (def->fx.target_mode == 4) {
                fn_800BA328(side, 0x64);
            }
            effect_module_load(1, def->fxm.w.fx_module, 1, 0);
            b->phase = 0x41;
            b->timer = 0;
            b->fl.hud4 = 0;
            return;
        case 0x41:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = 0x42;
        case 0x42:
                ms = fn_800AE52C(side, mon);
                fn_80096B14(ms, 3);
                b->unk3F0 = effect_start_simple(1, def->fxm.w.fx_module, def->fxm.b.fx_arg, b->unk3D8, b->acting_latch);
                effect_set_delay(b->unk3F0, 1);
                b->phase = 0x43;
        case 0x43:
                if (fn_800B5458(side, mon, b->unk3D8) != 0) {
                    b->phase = 0x44;
                    b->timer = 0;
                    b->fl.hud4 = 1;
                    return;
                }
            }
            break;
        case 0x44:
            BC_WAIT();
            fn_800B8918();
            b->phase = 2;
            return;
        case 0xD:
            fn_800B9698(0, b->acting_latch, 1);
            b->phase = 8;
            /* fallthrough */
        case 0x8:
            b->unk3F4 = 0;
            b->unk3F8 = 0;
            e = battle_menu[1].e;
            handled = 0;
            b->banner = 2;
            fn_800B2CEC(NULL, side, mon, 1, 0, 0);
            for (i = 0; i < 7; i++, e++) {
                if (e->name != NULL && (pressed & e->unk0) != 0) {
                    if (e->enabled) {
                        switch (e->unk0) {
                        case 0x400:
                        case 0x800:
                        case 0x100:
                            b->skill_slot = i;
                            b->phase = 0xF;
                            snd_play(0x9002);
                            break;
                        case 0x200:
                            b->phase = 5;
                            snd_play(0x9001);
                            break;
                        }
                    } else {
                        snd_play(0x900A);
                    }
                    handled = 1;
                    break;
                }
            }
            if (handled == 0 && dbg_overlay_get() == 0) {
                stick = game_pad_get_stick(0, 1);
                dx = 0;
                dy = 0;
                if (rep & 2) {
                    dx = -1;
                } else if (rep & 1) {
                    dx = 1;
                }
                if (rep & 8) {
                    dy = 1;
                } else if (rep & 4) {
                    dy = -1;
                }
                if (dx != 0 || dy != 0) {
                    fn_800B9024(0, dx, dy);
                    b->phase = 0xD;
                    snd_play(0x9006);
                    return;
                }
                if ((s8) stick != 0) {
                    fn_800B8FF4(-((4.0f * (f32) (s8) stick) / 72.0f));
                    fn_800B9698(0, 0, 0);
                    return;
                }
            }
            break;
        case 0xF:
            sk = fn_800A5660(st->skill[b->skill_slot].id);
            kind = sk->effect;
            if (kind == 6) {
                combo = fn_800B9C60(side);
                if (combo >= 0) {
                    v = 0xFF << (side * 8);
                    b->unk3E8 = 0;
                    b->unk3D8 = v;
                    b->unk3F4 = v;
                    b->unk3F8 = combo;
                    b->unk3FC = 0;
                    b->phase = 0x4D;
                    return;
                }
            }
            b->unk3E8 = 0;
            tm = sk->target_mode;
            switch (tm) {
            case 0:
                b->unk3FC = 1;
                if (kind == 1) {
                    b->unk3FC = 2;
                }
                if (kind == 6) {
                    b->unk3FC = b->unk3FC | 4;
                }
                b->phase = 0x13;
                b->unk404[0] = kind + 0x45;
                b->unk404[1] = 0xD;
                return;
            case 1:
                t = 1;
                if (kind == 1) {
                    t = 2;
                }
                b->unk3D8 = fn_800AE304(t, 0xFF << (side * 8));
                b->phase = kind + 0x45;
                return;
            case 2:
                b->phase = kind + 0x45;
                b->unk3D8 = b->acting_latch;
                return;
            case 3:
                b->unk3FC = 1;
                if (kind == 1) {
                    b->unk3FC = 2;
                }
                b->phase = 0x14;
                b->unk404[0] = kind + 0x45;
                b->unk404[1] = 0xD;
                return;
            case 4:
                t = 1;
                if (kind == 1) {
                    t = 2;
                }
                b->unk3D8 = fn_800AE304(t, 0xFF << ((side ^ 1) * 8));
                b->phase = kind + 0x45;
                return;
            case 5:
                t = 1;
                if (kind == 1) {
                    t = 2;
                }
                b->unk3D8 = fn_800AE304(t, 0xFFFF);
                b->phase = kind + 0x45;
                return;
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
                t = 1;
                if (kind == 1) {
                    t = 2;
                }
                b->unk3E8 = fn_800AE304(t, 0xFFFF);
                t |= 1 << (tm - 3);
                v = fn_800AE304(t, 0xFFFF);
                b->unk3D8 = v;
                b->unk3E8 = b->unk3E8 & ~v;
                b->phase = kind + 0x45;
                return;
            case 13:
                t = 1;
                if (kind == 1) {
                    t = 2;
                }
                b->unk3E8 = fn_800AE304(t, 0xFFFF);
                v = fn_800AE304(t | 0x400, 0xFFFF);
                b->unk3D8 = v;
                b->unk3E8 = b->unk3E8 & ~v;
                b->phase = kind + 0x45;
                return;
            default:
                b->phase = 4;
                return;
            }
            break;
        case 0x45:
            all = b->unk3E8 | (b->acting_latch | b->unk3D8);
            sk = fn_800A5660(st->skill[b->skill_slot].id);
            if (ai == 0) {
                fn_800B9698(0, all, 1);
            }
            v = bm->energy - 1;
            bm->energy = EFFECT_MAX0(v);
            v = st->skill[b->skill_slot].uses - 1;
            st->skill[b->skill_slot].uses = EFFECT_MAX0(v);
            fn_800BA328(side, 0x96);
            if (sk->target_mode == 4) {
                fn_800BA328(side, 0x64);
            }
            effect_module_load(1, sk->fxm.w.fx_module, 0, 0);
            b->phase = 0x4E;
            b->timer = 0;
            b->fl.hud4 = 0;
            return;
        case 0x4E:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = 0x4F;
        case 0x4F:
                sk = fn_800A5660(st->skill[b->skill_slot].id);
                b->unk3F0 = effect_start_simple(1, sk->fxm.w.fx_module, sk->fxm.b.fx_arg, b->unk3D8, b->acting_latch);
                effect_set_delay(b->unk3F0, 1);
                b->phase = 0x50;
        case 0x50:
                if (fn_800B52E4(side, mon, b->unk3D8) != 0) {
                    b->phase = 0x51;
                    b->timer = 0;
                    b->fl.hud4 = 1;
                    return;
                }
            }
            break;
        case 0x51:
            BC_WAIT();
            fn_800B8918();
            b->phase = 2;
            return;
        case 0x46:
            all = b->unk3E8 | (b->acting_latch | b->unk3D8);
            sk = fn_800A5660(st->skill[b->skill_slot].id);
            if (ai == 0) {
                fn_800B9698(0, all, 1);
            }
            v = bm->energy - 1;
            bm->energy = EFFECT_MAX0(v);
            v = st->skill[b->skill_slot].uses - 1;
            st->skill[b->skill_slot].uses = EFFECT_MAX0(v);
            fn_800BA328(side, 0x96);
            if (sk->target_mode == 4) {
                fn_800BA328(side, 0x64);
            }
            effect_module_load(1, sk->fxm.w.fx_module, 0, 0);
            b->phase = 0x52;
            b->timer = 0;
            b->fl.hud4 = 0;
            return;
        case 0x52:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = 0x53;
        case 0x53:
                sk = fn_800A5660(st->skill[b->skill_slot].id);
                b->unk3F0 = effect_start_simple(1, sk->fxm.w.fx_module, sk->fxm.b.fx_arg, b->unk3D8, b->acting_latch);
                effect_set_delay(b->unk3F0, 1);
                b->phase = 0x54;
        case 0x54:
                if (fn_800B50CC(side, mon, b->unk3D8) != 0) {
                    b->phase = 0x55;
                    b->timer = 0;
                    b->fl.hud4 = 1;
                    return;
                }
            }
            break;
        case 0x55:
            BC_WAIT();
            fn_800B8918();
            b->phase = 2;
            return;
        case 0x47:
            all = b->unk3E8 | (b->acting_latch | b->unk3D8);
            sk = fn_800A5660(st->skill[b->skill_slot].id);
            if (ai == 0) {
                fn_800B9698(0, all, 1);
            }
            v = bm->energy - 1;
            bm->energy = EFFECT_MAX0(v);
            v = st->skill[b->skill_slot].uses - 1;
            st->skill[b->skill_slot].uses = EFFECT_MAX0(v);
            fn_800BA328(side, 0x96);
            if (sk->target_mode == 4) {
                fn_800BA328(side, 0x64);
            }
            effect_module_load(1, sk->fxm.w.fx_module, 0, 0);
            b->phase = 0x56;
            b->timer = 0;
            b->fl.hud4 = 0;
            return;
        case 0x56:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = 0x57;
        case 0x57:
                sk = fn_800A5660(st->skill[b->skill_slot].id);
                b->unk3F0 = effect_start_simple(1, sk->fxm.w.fx_module, sk->fxm.b.fx_arg, b->unk3D8, b->acting_latch);
                effect_set_delay(b->unk3F0, 1);
                b->phase = 0x58;
        case 0x58:
                if (fn_800B4E44(side, mon, b->unk3D8) != 0) {
                    b->phase = 0x59;
                    b->timer = 0;
                    b->fl.hud4 = 1;
                    return;
                }
            }
            break;
        case 0x59:
            BC_WAIT();
            fn_800B8918();
            b->phase = 2;
            return;
        case 0x48:
            all = b->unk3E8 | (b->acting_latch | b->unk3D8);
            sk = fn_800A5660(st->skill[b->skill_slot].id);
            if (ai == 0) {
                fn_800B9698(0, all, 1);
            }
            v = bm->energy - 1;
            bm->energy = EFFECT_MAX0(v);
            v = st->skill[b->skill_slot].uses - 1;
            st->skill[b->skill_slot].uses = EFFECT_MAX0(v);
            fn_800BA328(side, 0x96);
            if (sk->target_mode == 4) {
                fn_800BA328(side, 0x64);
            }
            effect_module_load(1, sk->fxm.w.fx_module, 0, 0);
            b->phase = 0x5A;
            b->timer = 0;
            b->fl.hud4 = 0;
            return;
        case 0x5A:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = 0x5B;
        case 0x5B:
                sk = fn_800A5660(st->skill[b->skill_slot].id);
                b->unk3F0 = effect_start_simple(1, sk->fxm.w.fx_module, sk->fxm.b.fx_arg, b->unk3D8, b->acting_latch);
                effect_set_delay(b->unk3F0, 1);
                b->phase = 0x5C;
        case 0x5C:
                if (fn_800B494C(side, mon, b->unk3D8) != 0) {
                    b->phase = 0x5D;
                    b->timer = 0;
                    b->fl.hud4 = 1;
                    return;
                }
            }
            break;
        case 0x5D:
            BC_WAIT();
            fn_800B8918();
            b->phase = 2;
            return;
        case 0x49:
            all = b->unk3E8 | (b->acting_latch | b->unk3D8);
            sk = fn_800A5660(st->skill[b->skill_slot].id);
            if (ai == 0) {
                fn_800B9698(0, all, 1);
            }
            v = bm->energy - 1;
            bm->energy = EFFECT_MAX0(v);
            v = st->skill[b->skill_slot].uses - 1;
            st->skill[b->skill_slot].uses = EFFECT_MAX0(v);
            fn_800BA328(side, 0x96);
            if (sk->target_mode == 4) {
                fn_800BA328(side, 0x64);
            }
            effect_module_load(1, sk->fxm.w.fx_module, 0, 0);
            b->phase = 0x5E;
            b->timer = 0;
            b->fl.hud4 = 0;
            return;
        case 0x5E:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = 0x5F;
        case 0x5F:
                mask = b->unk3D8;
                sk = fn_800A5660(st->skill[b->skill_slot].id);
                if (sk->sub_effect == 5) {
                    t = (mon + 1) % 3;
                    v = (mon + 2) % 3;
                    if (fn_800B799C(side, t) != 0) {
                        mask |= (1 << t) << (side * 8);
                    }
                    if (fn_800B799C(side, v) != 0) {
                        mask |= (1 << v) << (side * 8);
                    }
                }
                b->unk3F0 = effect_start_simple(1, sk->fxm.w.fx_module, sk->fxm.b.fx_arg, mask, b->acting_latch);
                effect_set_delay(b->unk3F0, 1);
                b->phase = 0x60;
        case 0x60:
                if (fn_800B4760(side, mon, b->unk3D8) != 0) {
                    b->phase = 0x61;
                    b->timer = 0;
                    b->fl.hud4 = 1;
                    return;
                }
            }
            break;
        case 0x61:
            BC_WAIT();
            fn_800B8918();
            b->phase = 2;
            return;
        case 0x4A:
            all = b->unk3E8 | (b->acting_latch | b->unk3D8);
            sk = fn_800A5660(st->skill[b->skill_slot].id);
            if (ai == 0) {
                fn_800B9698(0, all, 1);
            }
            v = bm->energy - 1;
            bm->energy = EFFECT_MAX0(v);
            v = st->skill[b->skill_slot].uses - 1;
            st->skill[b->skill_slot].uses = EFFECT_MAX0(v);
            fn_800BA328(side, 0x96);
            if (sk->target_mode == 4) {
                fn_800BA328(side, 0x64);
            }
            effect_module_load(1, sk->fxm.w.fx_module, 0, 0);
            b->phase = 0x62;
            b->timer = 0;
            b->fl.hud4 = 0;
            return;
        case 0x62:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = 0x63;
        case 0x63:
                sk = fn_800A5660(st->skill[b->skill_slot].id);
                b->unk3F0 = effect_start_simple(1, sk->fxm.w.fx_module, sk->fxm.b.fx_arg, b->unk3D8, b->acting_latch);
                effect_set_delay(b->unk3F0, 1);
                b->phase = 0x64;
        case 0x64:
                if (fn_800B43F0(side, mon, b->unk3D8) != 0) {
                    b->phase = 0x65;
                    b->timer = 0;
                    b->fl.hud4 = 1;
                    return;
                }
            }
            break;
        case 0x65:
            BC_WAIT();
            fn_800B8918();
            b->phase = 2;
            return;
        case 0x4B:
            {
            s32 all;
            s32 s;
            s32 m;
            s32 mask;
            all = b->unk3E8 | (b->acting_latch | b->unk3D8);
            sk = fn_800A5660(st->skill[b->skill_slot].id);
            combo = -1;
            fn_800B9698(side + 1, all, 1);
            v = bm->energy - 1;
            bm->energy = EFFECT_MAX0(v);
            v = st->skill[b->skill_slot].uses - 1;
            st->skill[b->skill_slot].uses = EFFECT_MAX0(v);
            fn_800BA328(side, 0x96);
            all = b->unk3D8;
            while (fn_800AE47C(&all, &s, &m) != 0) {
                combo = fn_800B9D88(side, mon, s, m);
                if (combo >= 0) {
                    break;
                }
            }
            if (combo < 0) {
                mask = b->unk3E8 | (b->acting_latch | b->unk3D8);
                while (fn_800AE47C(&mask, &s, &m) != 0) {
                    fn_800AE1F0(0, fn_800AE52C(s, m), 0, 0, 10, 10, 10);
                }
                b->phase = 0x6A;
                b->timer = 0;
                return;
            }
            effect_module_load(1, sk->fxm.w.fx_module, 0, 0);
            b->unk3F8 = combo;
            b->unk3F4 = b->acting_latch | ((1 << m) << (s * 8));
            b->unk3FC = mon;
            b->phase = 0x66;
            b->timer = 0;
            b->fl.hud4 = 0;
            return;
            }
        case 0x4D:
            all = b->unk3E8 | (b->acting_latch | b->unk3D8);
            sk = fn_800A5660(st->skill[b->skill_slot].id);
            fn_800B9698(side + 1, all, 1);
            v = bm->energy - 1;
            bm->energy = EFFECT_MAX0(v);
            v = st->skill[b->skill_slot].uses - 1;
            st->skill[b->skill_slot].uses = EFFECT_MAX0(v);
            fn_800BA328(side, 0x96);
            effect_module_load(1, sk->fxm.w.fx_module, 0, 0);
            b->phase = 0x66;
            b->timer = 0;
            b->fl.hud4 = 0;
            return;
        case 0x66:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = 0x67;
        case 0x67:
                sk = fn_800A5660(st->skill[b->skill_slot].id);
                b->unk3F0 = effect_start_simple(1, sk->fxm.w.fx_module, sk->fxm.b.fx_arg, b->unk3D8, b->acting_latch);
                effect_set_delay(b->unk3F0, 1);
                b->phase = 0x68;
        case 0x68:
                if (fn_800B4264(side, mon, b->unk3FC) != 0) {
                    t = 1 << b->unk3FC;
                    b->acting_latch = t << (side * 8);
                    fn_800B88D8(side, b->unk3FC);
                    b->phase = 0x69;
                    return;
                }
            }
            break;
        case 0x69:
            if (snd_group_loaded(b->unk3FC + (side * 3 + 1)) != 0 && dvd_any_pending() == 0) {
                effect_slot_set_pause(b->unk3F0, 0);
                fn_800C10B4();
                fn_800B9698(0, 0, 0);
                b->phase = 0x6A;
                b->timer = 0;
                return;
            }
            break;
        case 0x6A:
            if (effect_slot_status(b->unk3F0) == 0) {
                b->fl.hud4 = 1;
                BC_WAIT();
                fn_800B8918();
                b->phase = 2;
                return;
            }
            break;
        case 0x4C:
            {
            s32 s;
            s32 m;
            s32 mask;
            all = b->unk3E8 | (b->acting_latch | b->unk3D8);
            sk = fn_800A5660(st->skill[b->skill_slot].id);
            if (ai == 0) {
                fn_800B9698(0, all, 1);
            }
            v = bm->energy - 1;
            bm->energy = EFFECT_MAX0(v);
            v = st->skill[b->skill_slot].uses - 1;
            st->skill[b->skill_slot].uses = EFFECT_MAX0(v);
            fn_800BA328(side, 0x96);
            if (!bs->marshal_active) {
                mask = b->unk3E8 | (b->acting_latch | b->unk3D8);
                while (fn_800AE47C(&mask, &s, &m) != 0) {
                    fn_800AE1F0(0, fn_800AE52C(s, m), 0, 0, 10, 10, 10);
                }
                b->phase = 0x70;
                b->timer = 0;
                return;
            }
            fn_800C0F48(side, mon, sk->value + 7);
            effect_module_load(1, sk->fxm.w.fx_module, 0, 0);
            v = sk->value;
            b->unk3F4 = v;
            b->phase = 0x6B;
            b->unk3F8 = (v + side * 3) - 0xA1;
            b->timer = 0;
            b->fl.hud4 = 0;
            return;
            }
        case 0x6B:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = 0x6C;
        case 0x6C:
                sk = fn_800A5660(st->skill[b->skill_slot].id);
                b->unk3F0 = effect_start_simple(1, sk->fxm.w.fx_module, sk->fxm.b.fx_arg, b->unk3D8, b->acting_latch);
                effect_set_delay(b->unk3F0, 1);
                b->phase = 0x6D;
        case 0x6D:
                if (fn_800B3FF8(side, mon, 0) != 0) {
                    b->acting_latch = 1 << (side * 8);
                    fn_800B88D8(side, 0);
                    b->phase = 0x6E;
                    return;
                }
            }
            break;
        case 0x6E:
            if (snd_group_loaded(side * 3 + 1) != 0 && dvd_any_pending() == 0) {
                fn_800C159C(b->arena, b->unk3F8);
                b->phase = 0x6F;
                return;
            }
            break;
        case 0x6F:
            if (dvd_any_pending() == 0) {
                fn_800C1178();
                fn_800D378C(b->unk3F8 + 0x055D4A80);
                b->phase = 0x70;
                b->timer = 0;
                return;
            }
            break;
        case 0x70:
            if (effect_slot_status(b->unk3F0) == 0) {
                b->fl.hud4 = 1;
                BC_WAIT();
                fn_800B8918();
                b->phase = 2;
                return;
            }
            break;
        case 0x9:
            v = battle_hud_slot[mon];
            b->unk3F4 = side;
            b->unk3F8 = v;
            b->unk3FC = 2;
            b->hud_rect[0] = v * 0x57 + 0x1D;
            b->hud_rect[1] = 0x15A;
            b->hud_rect[2] = 0x50;
            b->hud_rect[3] = 0x50;
            b->phase = 0x7D;
            b->fl.hud4 = 0;
            return;
        case 0x7D:
            handled = 0;
            e = battle_menu[2].e;
            if (fn_800A9F10(-1) == 0) {
                fn_800B2CEC(NULL, side, mon, 2, 0, 0);
                for (i = 0; i < 7; i++, e++) {
                    if (e->name != NULL && (pressed & e->unk0) != 0) {
                        if (e->enabled) {
                            switch (e->unk0) {
                            case 0x100:
                                b->phase = 0x7E;
                                b->unk410 = 0;
                                snd_play(0x9002);
                                break;
                            case 0x800:
                                b->unk3F4 = (b->unk3F4 + 1) % 2;
                                snd_play(0x9002);
                                break;
                            case 0x200:
                                b->phase = 5;
                                b->fl.hud4 = 1;
                                snd_play(0x9001);
                                break;
                            }
                        } else {
                            snd_play(0x900A);
                        }
                        handled = 1;
                        break;
                    }
                }
                if (handled == 0) {
                    if (rep & 0xC0003) {
                        cur = b->unk3F8;
                        v = 1;
                        if (rep & 0x40001) {
                            v = -1;
                        }
                        t = cur + v;
                        b->unk3F8 = (t + 3) % 3;
                        snd_play(0x9006);
                        return;
                    }
                    if (rep & 0x60) {
                        cur = b->unk3FC;
                        v = 1;
                        if (rep & 0x40) {
                            v = -1;
                        }
                        t = cur + v;
                        b->unk3FC = (t + 3) % 3;
                        snd_play(0x9004);
                        return;
                    }
                }
            }
            break;
        case 0x7E:
            handled = 0;
            e = battle_menu[3].e;
            if (fn_800A9F10(-1) == 0) {
                fn_800B2CEC(NULL, side, mon, 3, 0, 0);
                for (i = 0; i < 7; i++, e++) {
                    if (e->name != NULL && (pressed & e->unk0) != 0) {
                        if (e->enabled) {
                            switch (e->unk0) {
                            case 0x200:
                                b->phase = 0x7D;
                                snd_play(0x9001);
                                break;
                            }
                        } else {
                            snd_play(0x900A);
                        }
                        handled = 1;
                        break;
                    }
                }
                if (handled == 0) {
                    if (rep & 0x3000C) {
                        cur = b->unk3FD;
                        v = 1;
                        if (rep & 0x10008) {
                            v = -1;
                        }
                        t = cur + v;
                        b->unk3FD = (t + 3) % 3;
                        snd_play(0x9006);
                        return;
                    }
                    if (rep & 0x60) {
                        cur = b->unk3FC;
                        v = 1;
                        if (rep & 0x40) {
                            v = -1;
                        }
                        t = cur + v;
                        b->unk3FC = (t + 3) % 3;
                        snd_play(0x9004);
                        return;
                    }
                }
            }
            break;
        case 0xA:
            b->unk3F8 = 0;
            b->banner = 3;
            b->unk3F4 = bm->energy * 0x14 + 0x32;
            bm->energy = 0;
            b->phase = 0x71;
            b->timer = 0x1E;
            /* fallthrough */
        case 0x71:
            BC_WAIT();
            b->phase = 0x72;
        case 0x72:
            b->unk3FC = 0;
            if (fn_800B9EBC(side) != 0) {
                b->unk3FC = 1;
            }
            b->phase = 0x73;
        case 0x73:
            b->phase = 0x74;
        case 0x74:
            if (b->unk3FC != 0) {
                bs->unk_b2 = 1;
                fn_800AE1F0(2, fn_800AE52C(side, mon), 0, 0, 10, 10, 10);
            } else {
                fn_800AE1F0(0, fn_800AE52C(side, mon), 0, 0, 10, 10, 10);
            }
            for (i = 0; i < 3; i++) {
                fn_800BA728(side, i, 0, -1);
            }
            fn_800B8918();
            b->phase = 2;
            return;
        case 0xB:
            v = bm->energy - 1;
            bm->energy = EFFECT_MAX0(v);
            fn_800BA328(side, 0x12C);
            b->phase = 0x75;
            b->timer = 0;
            /* fallthrough */
        case 0x75:
            BC_WAIT();
            b->phase = 0x76;
        case 0x76:
            b->phase = 0x77;
        case 0x77:
            b->phase = 0x78;
        case 0x78:
            bm->f29.guard = 1;
            fn_800AE1F0(1, fn_800AE52C(side, mon), 0, 0, 10, 10, 10);
            fn_800B8918();
            b->phase = 2;
            return;
        case 0xC:
            fn_800BA328(side, -0x32);
            b->phase = 0x79;
            /* fallthrough */
        case 0x79:
            BC_WAIT();
            b->phase = 0x7A;
        case 0x7A:
            b->phase = 0x7B;
        case 0x7B:
            b->phase = 0x7C;
        case 0x7C:
            fn_800AE1F0(3, fn_800AE52C(side, mon), 0, 0, 10, 10, 10);
            fn_800B8918();
            b->phase = 2;
            break;
        }
    }
}

/* @fn fn_800BBF48 */
void fn_800BBF48(s32 side, s32 mon)
{
    BattleState* b = &lbl_801BF7E0;

    if (fn_800B80CC(side, mon) & 0x40) {
        if (fn_800BB64C(side, mon) == 0) {
            goto set_phase;
        }
        return;
    }
    if (fn_800BBDB4(side, mon) == 0 && fn_800BBBB4(side, mon) == 0 && fn_800BB934(side, mon) == 0 && fn_800BB780(side, mon) == 0
        && fn_800BB4EC(side, mon) == 0 && fn_800BB354(side, mon) == 0 && fn_800BB2BC(side, mon) == 0 && fn_800BB224(side, mon) == 0) {
        if (fn_800BB64C(side, mon) == 0) {
            goto set_phase;
        }
    }
    return;
set_phase:
    b->phase = 0xC;
}

/* @fn fn_800BBDB4 */
s32 fn_800BBDB4(s32 side, s32 mon)
{
    BattleState* b = &lbl_801BF7E0;
    BattleSide* bs = &b->side[side];
    MonsterStats* st = &bs->monster[mon].slot->stats;
    const MonsterDef* def;
    const SkillDef* sk;
    s32 targets;
    s32 excluded;
    s32 pick;
    s32 i;

    targets = fn_800AE304(2, 0xFF << (side * 8));
    if (targets == 0) {
        return 0;
    }
    if ((targets & fn_800B7ED4(side, mon, &excluded)) != 0) {
        def = bs->monster[mon].slot->def;
        if (def->fx.target_kind == 4) {
            pick = fn_800BABB8(side, mon, def->fx.target_mode, targets);
            b->unk3D8 = pick;
            b->unk3E8 = excluded & ~pick;
            b->banner = 1;
            b->timer = 0xA;
            b->phase = 0x12;
            b->unk404[0] = 0x20;
            return 1;
        }
    }
    for (i = 0; i < 3; i++) {
        sk = fn_800A5660(st->skill[i].id);
        if (sk != NULL && st->skill[i].uses != 0 && sk->effect == 1 && (targets & fn_800B7A00(side, mon, st->skill[i].id, &excluded)) != 0) {
            pick = fn_800BABB8(side, mon, sk->target_mode, targets);
            b->unk3D8 = pick;
            b->unk3E8 = excluded & ~pick;
            b->skill_slot = i;
            b->banner = 2;
            b->timer = 0xA;
            b->phase = 0x12;
            b->unk404[0] = 0x46;
            return 1;
        }
    }
    return 0;
}

/* @fn fn_800BBBB4 */
s32 fn_800BBBB4(s32 side, s32 mon)
{
    BattleState* b = &lbl_801BF7E0;
    BattleMonster* bm = &b->side[side].monster[mon];
    s32 sm = 0xFF << (side * 8);
    MonsterStats* st = &bm->slot->stats;
    const MonsterDef* def;
    const SkillDef* sk;
    s32 alive;
    s32 excluded;
    s32 i;

    alive = fn_800AE304(1, sm);
    if ((alive & fn_800BADC0(sm, 0, 0, 0x32)) == 0) {
        return 0;
    }
    if ((alive & fn_800B7ED4(side, mon, &excluded)) != 0) {
        def = bm->slot->def;
        if (def->fx.target_kind == 2) {
            if (def->fx.target_mode == 0) {
                b->unk3D8 = fn_800BADC0(sm, 0x80, 0, 0x32);
            } else {
                b->unk3D8 = fn_800BABB8(side, mon, def->fx.target_mode, alive);
            }
            b->unk3E8 = excluded & ~b->unk3D8;
            b->banner = 1;
            b->timer = 0xA;
            b->phase = 0x12;
            b->unk404[0] = 0x1E;
            return 1;
        }
    }
    for (i = 0; i < 3; i++) {
        sk = fn_800A5660(st->skill[i].id);
        if (sk != NULL && st->skill[i].uses != 0 && sk->effect == 0 && (alive & fn_800B7A00(side, mon, st->skill[i].id, &excluded)) != 0) {
            if (sk->target_mode == 0) {
                b->unk3D8 = fn_800BADC0(sm, 0x80, 0, 0x32);
            } else {
                b->unk3D8 = fn_800BABB8(side, mon, sk->target_mode, alive);
            }
            b->skill_slot = i;
            b->unk3E8 = excluded & ~b->unk3D8;
            b->banner = 2;
            b->timer = 0xA;
            b->phase = 0x12;
            b->unk404[0] = 0x45;
            return 1;
        }
    }
    return 0;
}

/* @fn fn_800BB934 */
s32 fn_800BB934(s32 side, s32 mon)
{
    s32 sh;
    s32 n1;
    s32 self;
    s32 n2;
    const SkillDef* sk;
    BattleState* b;
    s32 bit;
    s32 sm;
    s32 i;
    s32 combo;
    MonsterStats* st;

    b = &lbl_801BF7E0;
    st = &b->side[side].monster[mon].slot->stats;
    sh = side * 8;
    self = (1 << mon) << sh;

    sm = 0xFF << sh;
    combo = fn_800BADC0(sm, 0, 0, 0x1E);
    if ((combo & self) == 0) {
        combo = fn_800BADC0(sm, 5, 1, 1);
        if ((combo & self) == 0) {
            return 0;
        }
    }
    n1 = (mon + 1) % 3;
    n2 = (mon + 2) % 3;
    for (i = 0; i < 3; i++) {
        sk = fn_800A5660(st->skill[i].id);
        if (sk != NULL && st->skill[i].uses != 0 && sk->effect == 6) {
            combo = fn_800B9C60(side);
            if (combo >= 0) {
                b->unk3F8 = combo;
                b->unk3E8 = 0;
                b->unk3D8 = sm;
                b->unk3F4 = sm;
                b->unk3FC = 0;
                b->skill_slot = i;
                b->banner = 2;
                b->timer = 0xA;
                b->phase = 0x12;
                b->unk404[0] = 0x4D;
                return 1;
            }
            if (fn_800B799C(side, n1) != 0) {
                combo = fn_800B9D88(side, mon, side, n1);
                if (combo >= 0) {
                    bit = (1 << n1) << sh;
                    b->unk3F8 = combo;
                    b->unk3E8 = 0;
                    b->unk3D8 = bit;
                    b->unk3F4 = b->acting_latch | bit;
                    b->unk3FC = mon;
                    b->skill_slot = i;
                    b->banner = 2;
                    b->timer = 0xA;
                    b->phase = 0x12;
                    b->unk404[0] = 0x4D;
                    return 1;
                }
            }
            if (fn_800B799C(side, n2) != 0) {
                combo = fn_800B9D88(side, mon, side, n2);
                if (combo >= 0) {
                    bit = (1 << n2) << sh;
                    b->unk3F8 = combo;
                    b->unk3E8 = 0;
                    b->unk3D8 = bit;
                    b->unk3F4 = b->acting_latch | bit;
                    b->unk3FC = mon;
                    b->skill_slot = i;
                    b->banner = 2;
                    b->timer = 0xA;
                    b->phase = 0x12;
                    b->unk404[0] = 0x4D;
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* @fn fn_800BB780 */
s32 fn_800BB780(s32 side, s32 mon)
{
    BattleState* b = &lbl_801BF7E0;
    BattleSide* bs = &b->side[side];
    MonsterStats* st = &bs->monster[mon].slot->stats;
    const MonsterDef* def;
    const SkillDef* sk;
    s32 targets;
    s32 excluded;
    s32 pick;
    s32 i;

    targets = fn_800BADC0(0xFF << (side * 8), 4, 4, 4);
    if (targets == 0) {
        return 0;
    }
    if ((targets & fn_800B7ED4(side, mon, &excluded)) != 0) {
        def = bs->monster[mon].slot->def;
        if (def->fx.target_kind == 3 && def->fx.eff_val2 == 0) {
            pick = fn_800BABB8(side, mon, def->fx.target_mode, targets);
            b->unk3D8 = pick;
            b->unk3E8 = excluded & ~pick;
            b->banner = 1;
            b->timer = 0xA;
            b->phase = 0x12;
            b->unk404[0] = 0x1F;
            return 1;
        }
    }
    for (i = 0; i < 3; i++) {
        sk = fn_800A5660(st->skill[i].id);
        if (sk != NULL && st->skill[i].uses != 0 && sk->effect == 3 && sk->value2 == 0
            && (targets & fn_800B7A00(side, mon, st->skill[i].id, &excluded)) != 0) {
            pick = fn_800BABB8(side, mon, sk->target_mode, targets);
            b->unk3D8 = pick;
            b->unk3E8 = excluded & ~pick;
            b->skill_slot = i;
            b->banner = 2;
            b->timer = 0xA;
            b->phase = 0x12;
            b->unk404[0] = 0x48;
            return 1;
        }
    }
    return 0;
}

/* @fn fn_800BB64C */
s32 fn_800BB64C(s32 side, s32 mon)
{
    BattleState* b = &lbl_801BF7E0;
    s32 pick;
    s32 enemies = 0xFF << ((side ^ 1) * 8);

    pick = fn_800BADC0(enemies, 0x80, 0, 0x1E);
    if (pick == 0) {
        if ((s32) (3.0f * ((f32) HSD_Rand() / 65536.0f)) == 0) {
            pick = fn_800BADC0(enemies, 0x81, 5, 0);
        }
        if (pick == 0) {
            pick = fn_800AE304(1, enemies);
            pick = fn_800BABB8(side, mon, 3, pick);
            if (pick == 0) {
                return 0;
            }
        }
    }
    b->unk3D8 = pick;
    b->banner = 0;
    b->timer = 0xA;
    b->phase = 0x12;
    b->unk404[0] = 0x17;
    return 1;
}

/* @fn fn_800BB4EC */
s32 fn_800BB4EC(s32 side, s32 mon)
{
    BattleState* b = &lbl_801BF7E0;
    BattleMonster* bm = &b->side[side].monster[mon];
    const MonsterDef* def;
    s32 kind;
    s32 targets;
    s32 excluded;
    s32 pick;

    targets = fn_800B7ED4(side, mon, &excluded);
    if (targets != 0 && (s32) (3.0f * ((f32) HSD_Rand() / 65536.0f)) == 0) {
        def = bm->slot->def;
        kind = def->fx.target_kind;
        if (kind == 8) {
            kind = 0;
        }
        switch (kind) {
        case 2:
        case 4:
            return 0;
        case 3:
            if ((targets & (0xFF << (side * 8))) != 0 && def->fx.eff_val2 == 0) {
                return 0;
            }
        }
        pick = fn_800BABB8(side, mon, def->fx.target_mode, targets);
        b->unk3D8 = pick;
        b->unk3E8 = excluded & ~pick;
        b->banner = 1;
        b->timer = 0xA;
        b->phase = 0x12;
        b->unk404[0] = kind + 0x1C;
        return 1;
    }
    return 0;
}

/* @fn fn_800BB354 */
s32 fn_800BB354(s32 side, s32 mon)
{
    const SkillDef* def;

    BattleState* b = &lbl_801BF7E0;
    MonsterStats* st = &b->side[side].monster[mon].slot->stats;
    s32 i;
    s32 targets;
    s32 excluded;
    s32 pick;

    for (i = 0; i < 3; i++) {
        targets = fn_800B7A00(side, mon, st->skill[i].id, &excluded);
        if (targets == 0 || st->skill[i].uses == 0) {
            continue;
        }
        def = fn_800A5660(st->skill[i].id);
        if (def == NULL) {
            continue;
        }
        switch (def->effect) {
        case 0:
        case 1:
        case 6:
            continue;
        case 3:
            if ((targets & (0xFF << (side * 8))) != 0 && def->value2 == 0) {
                continue;
            }
            break;
        }
        if ((s32) (3.0f * ((f32) HSD_Rand() / 65536.0f)) == 0) {
            pick = fn_800BABB8(side, mon, def->target_mode, targets);
            b->unk3D8 = pick;
            b->unk3E8 = excluded & ~pick;
            b->skill_slot = i;
            b->banner = 2;
            b->timer = 0xA;
            b->phase = 0x12;
            b->unk404[0] = def->effect + 0x45;
            return 1;
        }
    }
    return 0;
}

/* @fn fn_800BB2BC */
s32 fn_800BB2BC(s32 side, s32 mon)
{
    BattleState* b = &lbl_801BF7E0;

    if ((s32) (6.0f * ((f32) HSD_Rand() / 65536.0f)) == 0) {
        b->phase = 0xB;
        return 1;
    }
    return 0;
}

/* @fn fn_800BB224 */
s32 fn_800BB224(s32 side, s32 mon)
{
    BattleState* b = &lbl_801BF7E0;

    if ((s32) (10.0f * ((f32) HSD_Rand() / 65536.0f)) == 0) {
        b->phase = 0xC;
        return 1;
    }
    return 0;
}

/* @fn fn_800BADC0 */
s32 fn_800BADC0(s32 mask, s32 mode, s32 op, s32 ref)
{
    BattleState* b = &lbl_801BF7E0;
    s32 pick = mode & 0x80;
    s32 result = 0;
    s32 side;
    s32 mon;
    s32 m = mask;
    s32 val;
    s32 st;
    s32 i;
    ArmySlotMonster* slot;
    BattleMonster* bm;

    switch (mode & 0x7F) {
    case 0:
        while (fn_800AE47C(&m, &side, &mon) != 0) {
            if (fn_800B799C(side, mon) != 0) {
                slot = b->side[side].monster[mon].slot;
                val = GAME_DIV(slot->stats.hp * 100, slot->stats.hp_max);
                if (fn_800BAD14(op, val, ref) != 0) {
                    if (pick != 0) {
                        ref = val;
                        result = (1 << mon) << (side * 8);
                    } else {
                        result |= (1 << mon) << (side * 8);
                    }
                }
            }
        }
        break;
    case 1:
        while (fn_800AE47C(&m, &side, &mon) != 0) {
            if (fn_800B799C(side, mon) != 0) {
                slot = b->side[side].monster[mon].slot;
                if (fn_800BAD14(op, slot->stats.atk, ref) != 0) {
                    if (pick != 0) {
                        ref = slot->stats.atk;
                        result = (1 << mon) << (side * 8);
                    } else {
                        result |= (1 << mon) << (side * 8);
                    }
                }
            }
        }
        break;
    case 2:
        while (fn_800AE47C(&m, &side, &mon) != 0) {
            if (fn_800B799C(side, mon) != 0) {
                slot = b->side[side].monster[mon].slot;
                if (fn_800BAD14(op, slot->stats.def, ref) != 0) {
                    if (pick != 0) {
                        ref = slot->stats.def;
                        result = (1 << mon) << (side * 8);
                    } else {
                        result |= (1 << mon) << (side * 8);
                    }
                }
            }
        }
        break;
    case 3:
        while (fn_800AE47C(&m, &side, &mon) != 0) {
            if (fn_800B799C(side, mon) != 0) {
                slot = b->side[side].monster[mon].slot;
                if (fn_800BAD14(op, slot->stats.rating, ref) != 0) {
                    if (pick != 0) {
                        ref = slot->stats.rating;
                        result = (1 << mon) << (side * 8);
                    } else {
                        result |= (1 << mon) << (side * 8);
                    }
                }
            }
        }
        break;
    case 4:
        while (fn_800AE47C(&m, &side, &mon) != 0) {
            if (fn_800B799C(side, mon) != 0) {
                st = fn_800B80CC(side, mon);
                for (i = 0; i < 8; i++) {
                    if ((st & (1 << i)) && fn_800BAD14(op, i, ref) != 0) {
                        result |= (1 << mon) << (side * 8);
                    }
                }
            }
        }
        break;
    case 5:
        while (fn_800AE47C(&m, &side, &mon) != 0) {
            if (fn_800B799C(side, mon) != 0) {
                bm = &b->side[side].monster[mon];
                if (fn_800BAD14(op, bm->energy, ref) != 0) {
                    if (pick != 0) {
                        ref = bm->energy;
                        result = (1 << mon) << (side * 8);
                    } else {
                        result |= (1 << mon) << (side * 8);
                    }
                }
            }
        }
        break;
    }
    return result;
}

/* @fn fn_800BAD14 */
s32 fn_800BAD14(s32 op, s32 a, s32 b)
{
    switch (op) {
    case 0:
        return a < b;
    case 1:
        return a <= b;
    case 2:
        return a == b;
    case 3:
        return a != b;
    case 4:
        return b <= a;
    case 5:
        return b < a;
    case 6:
        return 1;
    default:
        return 0;
    }
}

/* @fn fn_800BABB8 */
s32 fn_800BABB8(s32 side, s32 mon, s32 mode, s32 mask)
{
    s32 bit;
    s32 tside;

    if (mask == 0) {
        return 0;
    }
    switch (mode) {
    case 0:
        if ((s32) (2.0f * ((f32) HSD_Rand() / 65536.0f)) == 0) {
            bit = (1 << mon) << (side * 8);
            if (mask & bit) {
                return bit;
            }
        }
    case 3:
        tside = side ^ 1;
        if (mode == 0) {
            tside = side;
        }
        do {
            bit = (1 << (s32) (3.0f * ((f32) HSD_Rand() / 65536.0f))) << (tside * 8);
        } while ((mask & bit) == 0);
        return bit;
    default:
        return mask;
    }
}

/* @fn fn_800BAA78 */
void fn_800BAA78(s32 side)
{
    BattleState* b = &lbl_801BF7E0;
    s32 s;
    s32 m;
    s32 mask;
    s32 sh;
    BattleSide* bs = &b->side[side];
    s32 lead_exp;
    s32 flag = 0;
    s32 count = 0;
    s32 total = 0;
    s32 diff;
    ArmySlotMonster* lead;
    BattleMonster* bm;

    if (bs->unkD5 != 0) {
        lead = bs->monster[bs->unkD6].slot;
        if (lead != NULL) {
            if (lead->stats.hp == 0) {
                flag = 1;
            }
            sh = side * 8;
            lead_exp = lead->stats.exp;
            fn_800C0CF4(0, 0xFF << sh);
            mask = bs->unkD5 << sh;
            while (fn_800AE47C(&mask, &s, &m) != 0) {
                bm = &b->side[s].monster[m];
                if (bm->slot != NULL) {
                    if (flag != 0) {
                        bm->slot->stats.hp = 0;
                    }
                    count++;
                    total += bm->slot->stats.exp;
                }
            }
            if (count != 0) {
                diff = lead_exp - total / count;
                if (diff > 0) {
                    diff = diff / count;
                    mask = bs->unkD5 << sh;
                    while (fn_800AE47C(&mask, &s, &m) != 0) {
                        fn_800BA474(s, m, diff);
                    }
                }
            }
        }
    }
}

/* @fn fn_800BA728 */
/* The affinity value aff[i] of dst moves towards the one of src by step, but not past it (the original expanded this inline six times). */
#define BOND_MOVE(dst, src, i, step)                          \
    do {                                                      \
        s32 t_ = (src)->aff[i];                               \
        u32 c_ = (dst)->aff[i];                               \
        s32 r_;                                               \
        s32 m_;                                               \
        if (c_ > t_) {                                        \
            r_ = c_ - (step);                                 \
            m_ = EFFECT_MAX(r_, t_);                          \
            if (m_ < 0xFF) {                                  \
                if (r_ > t_) {                                \
                    t_ = r_;                                  \
                }                                             \
            } else {                                          \
                t_ = 0xFF;                                    \
            }                                                 \
            (dst)->aff[i] = t_;                               \
        } else {                                              \
            r_ = c_ + (step);                                 \
            if (EFFECT_MAX0(r_) < t_) {                       \
                t_ = EFFECT_MAX0(r_);                         \
            }                                                 \
            (dst)->aff[i] = t_;                               \
        }                                                     \
    } while (0)

void fn_800BA728(s32 side, s32 mon, s32 marshal_step, s32 monster_step)
{
    BattleSide* bs = &lbl_801BF7E0.side[side];
    ArmySlot* as = fn_800A67E8(side, bs->army_slot);
    BattleMonster* bm = &bs->monster[mon];
    ArmySlotMonster* sl;
    MonsterRoster* ro;

    if (side != 0 || as == NULL || as->marshal_rec == NULL) {
        return;
    }
    sl = bm->slot;
    if (sl == NULL) {
        return;
    }
    ro = sl->roster;
    if (ro == NULL) {
        return;
    }
    if (monster_step != 0) {
        BOND_MOVE(ro, as->marshal_rec, 0, monster_step);
        BOND_MOVE(ro, as->marshal_rec, 1, monster_step);
        BOND_MOVE(ro, as->marshal_rec, 2, monster_step);
    }
    if (marshal_step != 0) {
        BOND_MOVE(as->marshal_rec, ro, 0, marshal_step);
        BOND_MOVE(as->marshal_rec, ro, 1, marshal_step);
        BOND_MOVE(as->marshal_rec, ro, 2, marshal_step);
    }
}

/* @fn fn_800BA6C4 */
s32 fn_800BA6C4(s32 side)
{
    BattleSide* bs = &lbl_801BF7E0.side[side];
    ArmySlot* as = fn_800A67E8(side, bs->army_slot);
    MarshalRec* mr = &bs->marshal;

    if (as != NULL) {
        return fn_800A5A08(mr->exp, as->marshal_def, as->marshal_rec);
    }
    return 0;
}

/* @fn fn_800BA658 */
void fn_800BA658(s32 side, s32 add)
{
    ArmySlot* as = fn_800A67E8(side, lbl_801BF7E0.side[side].army_slot);
    s32 v;
    s32 m;

    if (as != NULL) {
        m = 0xFFFF;
        v = as->marshal.exp + add;
        if (v < 0xFFFF) {
            m = v;
        }
        as->marshal.exp = m;
    }
}

/* @fn fn_800BA5F4 */
s32 fn_800BA5F4(s32 side)
{
    BattleSide* bs = &lbl_801BF7E0.side[side];
    ArmySlot* as = fn_800A67E8(side, bs->army_slot);
    MarshalRec* mr = &bs->marshal;

    if (as != NULL) {
        return fn_800BA11C(bs->exp_step_marshal, &as->marshal.exp, &mr->exp);
    }
    return 0;
}

/* @fn fn_800BA594 */
s32 fn_800BA594(s32 side, s32 mon)
{
    ArmySlotMonster* sl;
    BattleSide* bs;
    MonsterRoster* rb;

    bs = &lbl_801BF7E0.side[side];
    sl = bs->monster[mon].slot;
    rb = &bs->roster_before[mon];

    if (sl != NULL) {
        return fn_800A63AC(rb->exp, sl->def, sl->roster);
    }
    return 0;
}

/* @fn fn_800BA474 */
void fn_800BA474(s32 side, s32 mon, s32 bonus)
{
    BattleSide* bs = &lbl_801BF7E0.side[side];
    ArmySlot* as = fn_800A67E8(side, bs->army_slot);
    BattleMonster* bm = &bs->monster[mon];
    ArmySlotMonster* sl;
    s32 d;
    s32 d0;
    s32 v;
    s32 m;

    if (as != NULL) {
        sl = bm->slot;
        if (sl != NULL) {
            d0 = EFFECT_ABS(sl->stats.aff[0] - as->marshal.aff[0]);
            d0 += EFFECT_ABS(sl->stats.aff[1] - as->marshal.aff[1]);
            d0 += EFFECT_ABS(sl->stats.aff[2] - as->marshal.aff[2]);
            d = d0 / 3;
            if (d < 5) {
                bonus += 6;
            } else if (d < 0xB) {
                bonus += 4;
            } else if (d < 0x15) {
                bonus += 2;
            }
            m = 0xFFFF;
            v = sl->stats.exp + bonus;
            if (v < 0xFFFF) {
                m = v;
            }
            sl->stats.exp = m;
        }
    }
}

/* @fn fn_800BA40C */
s32 fn_800BA40C(s32 side, s32 mon)
{
    ArmySlotMonster* sl;
    BattleSide* bs;
    MonsterRoster* rb;

    bs = &lbl_801BF7E0.side[side];
    sl = bs->monster[mon].slot;
    rb = &bs->roster_before[mon];

    if (sl != NULL) {
        return fn_800BA11C(bs->exp_step[mon], &sl->stats.exp, &rb->exp);
    }
    return 0;
}

/* @fn fn_800BA328 */
void fn_800BA328(s32 side, s32 v)
{
    BattleSide* bs = &lbl_801BF7E0.side[side];
    s32 idx;
    u32 amount;
    u32 room;

    if (sys_scene_get(-1) == 2) {
        idx = model_get_index(fn_800AE52C(side, 0));
        if ((idx >= 0xA1 && idx <= 0xA3) || (idx >= 0xB4 && idx <= 0xB6)) {
            return;
        }
    }
    if (v > 0) {
        amount = v;
        room = 0xFFFFFFFF - bs->unk104;
        if (room < amount) {
            amount = room;
        }
        bs->unk104 += amount;
    } else if (v < 0) {
        amount = -v;
        if (bs->unk104 < amount) {
            amount = bs->unk104;
        }
        bs->unk104 -= amount;
    }
}

/* @fn fn_800BA268 */
void fn_800BA268(void)
{
    BattleSide* s = lbl_801BF7E0.side;
    u32 d;
    s32 i;

    for (i = 0; i < 2; i++, s++) {
        if (s->unk104 != s->unk108) {
            if (s->unk104 > s->unk108) {
                d = s->unk104 - s->unk108;
                s->unk108 += d < 10 ? d : 10;
            } else {
                d = s->unk108 - s->unk104;
                s->unk108 -= d < 10 ? d : 10;
            }
        }
    }
}

/* @fn fn_800BA1D8 */
void fn_800BA1D8(void)
{
    BattleState* b = &lbl_801BF7E0;
    s32 i;
    s32 j;
    BattleMonster* m;

    for (i = 0; i < 2; i++) {
        m = b->side[i].monster;
        for (j = 0; j < 3; j++, m++) {
            if (m->slot != NULL) {
                fn_800BA11C((u32) m->slot->stats.hp_max >> 5, &m->slot->stats.hp, &m->hp_shown);
            }
        }
    }
}

/* @fn fn_800BA11C */
s32 fn_800BA11C(s32 step, u16* target, u16* cur)
{
    u32 c = *cur;
    u32 t = *target;

    if (c != t) {
        if (c < t) {
            s32 v = c + step;
            if (v < (s32) t) {
                t = v;
            }
            *cur = t;
        } else {
            *cur = (s32) EFFECT_MAX((f32) (s32) (c - step), (f32) t);
        }
        return 1;
    }
    return 0;
}

/* @fn fn_800BA01C */
s32 fn_800BA01C(s32* out)
{
    BattleSide* bs;
    BattleState* b = &lbl_801BF7E0;
    s32 alive = 0;
    s32 side;
    s32 mon;

    if (out != NULL) {
        *out = 0;
    }
    bs = b->side;
    for (side = 0; side < 2; side++, bs++) {
        if (bs->unk_b2) {
            return side ^ 1;
        }
        for (mon = 0; mon < 3; mon++) {
            if (fn_800B799C(side, mon) != 0) {
                alive |= 1 << side;
            }
        }
    }
    if (alive == 0 || alive == 3) {
        if (out != NULL) {
            *out = alive == 3 ? 1 : -1;
        }
        if (b->side[0].unk104 > b->side[1].unk104) {
            return 0;
        }
        return b->side[0].unk104 < b->side[1].unk104 ? 1 : 2;
    }
    return !(alive & 1);
}

/* @fn fn_800B9EBC */
s32 fn_800B9EBC(s32 side)
{
    BattleState* b = &lbl_801BF7E0;
    s32 i;
    s32 other = side ^ 1;
    s32 t;
    BattleMonster* m;
    BattleMonster* mb = b->side[other].monster;

    m = b->side[side].monster;
    for (i = 0; i < 3; i++, m++) {
        if (fn_800B799C(side, i) != 0) {
            b->unk3F4 = b->unk3F4 + (0xFF - m->slot->stats.unk4);
        }
    }
    for (i = 0, m = mb; i < 3; i++, m++) {
        if (fn_800B799C(other, i) != 0) {
            b->unk3F4 = b->unk3F4 - (0xFF - m->slot->stats.unk4);
        }
    }
    t = b->unk3F4;
    b->unk3F4 = EFFECT_MAX0(t) < 100 ? EFFECT_MAX0(t) : 100;
    return b->unk3F4 < (s32) (100.0f * ((f32) HSD_Rand() / 65536.0f));
}

/* @fn fn_800B9D88 */
s32 fn_800B9D88(s32 side_a, s32 mon_a, s32 side_b, s32 mon_b)
{
    BattleMonster* ma = &lbl_801BF7E0.side[side_a].monster[mon_a];
    BattleMonster* mb = &lbl_801BF7E0.side[side_b].monster[mon_b];
    s32 k;
    s32 j;
    s32 mask;

    if (fn_800B799C(side_a, mon_a) == 0 || fn_800B799C(side_b, mon_b) == 0) {
        return -1;
    }
    for (k = 0; k < 9; k++) {
        mask = 0;
        for (j = 0; j < 2; j++) {
            if (ma->slot->id == battle_combo_pair[k][j]) {
                mask |= 1 << j;
            }
            if (mb->slot->id == battle_combo_pair[k][j]) {
                mask |= 1 << j;
            }
        }
        if (mask == 3) {
            return battle_combo_pair[k][2];
        }
    }
    return -1;
}

/* @fn fn_800B9C60 */
s32 fn_800B9C60(s32 side)
{
    BattleSide* bs = &lbl_801BF7E0.side[side];
    s32 i = 0;
    s32 k;
    s32 j;
    s32 mask;
    s32 bit;

    for (;;) {
        if (fn_800B799C(side, i) == 0) {
            return -1;
        }
        i++;
        if (i >= 3) {
            break;
        }
    }
    for (k = 0; k < 3; k++) {
        mask = 0;
        for (j = 0; j < 3; j++) {
            bit = 1 << j;
            for (i = 0; i < 3; i++) {
                if (bs->monster[i].slot->id == battle_combo_trio[k][j]) {
                    mask |= bit;
                }
            }
        }
        if (mask == 7) {
            return battle_combo_trio[k][3];
        }
    }
    return -1;
}

/* @fn fn_800B9BBC */
s32 fn_800B9BBC(s32 side, s32 mon, s32 force)
{
    ArmySlotMonster* as = lbl_801BF7E0.side[side].monster[mon].slot;
    u8 id;

    side = mon + side * 3 + 1;

    if (as == NULL) {
        return 0;
    }
    id = as->id;
    if (snd_set_group_bank(side, MON_ART(id) + 1, force) != 0 && (force != 0 || asset_load_mode.mode == 0)) {
        snd_load_cues(0, MON_ART(id), force);
    }
    return 1;
}

/* @fn fn_800B9A90 */
s32 fn_800B9A90(s32 trigger, s32 side, s32 mon)
{
    BattleState* b = &lbl_801BF7E0;
    int i;
    BattleMonster* am;
    SndCue* cue;
    u32 anim;

    am = &b->side[side].monster[mon];
    anim = (u16) effect_slot_age(b->unk3F0);
    side = side * 3 + 1;
    side = mon + side;
    if (am->slot == NULL) {
        return 0;
    }
    if (snd_group_loaded(side) == 0) {
        return 0;
    }
    cue = snd_get_cues(0, MON_ART(am->slot->id));
    if (cue == NULL) {
        return 0;
    }
    for (i = 0; i < 0x40; i++, cue++) {
        if (cue->type == 0xF) {
            break;
        }
        if (cue->type == trigger && cue->anim == anim) {
            switch (cue->mode) {
            case 1:
                if (b->arena == 2) {
                    continue;
                }
                break;
            case 2:
                if (b->arena != 2) {
                    continue;
                }
                break;
            }
            snd_play_in_group(side, cue->sound);
        }
    }
    return 1;
}

/* @fn fn_800B99B0 */
s32 fn_800B99B0(s32 side, s32 mon, s32 skill)
{
    BattleState* b = &lbl_801BF7E0;
    MonsterStats* st = &b->side[side].monster[mon].slot->stats;
    SndCue* cue;
    u16 anim;
    s32 i;

    anim = effect_slot_age(b->unk3F0);
    if (snd_group_loaded(0) == 0) {
        return 0;
    }
    cue = snd_get_cues(1, st->skill[skill].id);
    if (cue == NULL) {
        return 0;
    }
    for (i = 0; i < 0x40; i++, cue++) {
        if (cue->type == 0xF) {
            break;
        }
        if (cue->anim == anim) {
            snd_play_in_group(0, cue->sound);
        }
    }
    return 1;
}

/* @fn fn_800B9698 */
void fn_800B9698(s32 mode, s32 target_mask, s32 slow)
{
    BattleState* b = &lbl_801BF7E0;
    const ArenaDef* arena = fn_800A592C(b->arena);
    Vec eye;
    Vec center = b->cam_center;
    Vec dir;
    Vec fwd;
    Vec dirn;
    s32 mask_a;
    s32 mask_b;
    s32 frames;
    f32 d;

    switch (mode) {
    case 0:
        fn_800AE304(1, 0xFFFF);
        eye = arena->cam_pos_a[b->unk416[0]][b->unk416[1]];
        PSVECSubtract(&center, &eye, &eye);
        PSVECNormalize(&eye, &eye);
        PSVECScale(&eye, &eye, b->cam[b->unk416[0]][b->unk416[1]]);
        PSVECSubtract(&center, &eye, &eye);
        break;
    case 1:
        mask_a = fn_800AE304(1, 0xFF);
        mask_b = fn_800AE304(1, 0xFF00);
        eye = arena->cam_pos_b[b->unk416[2]];
        if (target_mask != 0) {
            fn_800ACFE0(target_mask, &center);
            fn_800B91B4(mask_a, mask_b, &eye, &center, 0.0f);
        }
        break;
    case 2: {
        s32 mb = fn_800AE304(1, 0xFF00);
        s32 ma = fn_800AE304(1, 0xFF);
        eye = arena->cam_pos_c[b->unk416[3]];
        if (target_mask != 0) {
            fn_800ACFE0(target_mask, &center);
            fn_800B91B4(mb, ma, &eye, &center, 0.0f);
        }
        break;
    }
    default:
        return;
    }
    if (target_mask != 0) {
        frames = 0x14;
        cam_get_eye_distance(0, &fwd);
        PSVECNormalize(&fwd, &fwd);
        PSVECSubtract(&center, &eye, &dir);
        PSVECNormalize(&dir, &dirn);
        d = PSVECDotProduct(&fwd, &dirn);
        if (d < 0.0f) {
            d = d >= 0.0f ? d : -d;
            frames = (s32) (20.0f * d) + 0x14;
        }
        cam_fx_cancel(0, 0);
        cam_fx_cancel(0, 1);
        cam_fx_start(0, 0, 1, frames, &center);
        cam_fx_start(0, 1, 2, frames, &dir);
    } else {
        cam_set_eye_interest(0, &eye, &center);
    }
    b->fl.slow = slow;
}

/* @fn fn_800B91B4 */
void fn_800B91B4(s32 mask_a, s32 mask_b, Vec* eye, Vec* target, f32 margin)
{
    BattleState* b = &lbl_801BF7E0;
    const ArenaDef* arena = fn_800A592C(b->arena);
    Vec corners[4];
    Mtx mtx;
    Vec box[2] = { { 3.4028235e+38f, 3.4028235e+38f, 3.4028235e+38f }, { -3.4028235e+38f, -3.4028235e+38f, -3.4028235e+38f } };
    Vec bounds1[2];
    Vec bounds2[2];
    Vec2 rect[4];
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec tpos;
    Vec2 eye_xz;
    Vec2 tgt_xz;
    Vec2 hit;
    s32 tside;
    s32 tmon;
    s32 i;
    s32 id;
    f32 min_y;
    f32 w1;
    f32 w2;
    f32 maxz;
    f32 x0;
    f32 x1;
    f32 z0;
    f32 z1;
    f32 scale;
    f32 dist;
    f32 dmax;
    f32 y;

    if (eye == NULL || target == NULL) {
        return;
    }
    min_y = eye->y;
    while (fn_800AE47C(&mask_a, &tside, &tmon) != 0) {
        if (fn_800B799C(tside, tmon) != 0) {
            if (model_get_bounds(fn_800AE52C(tside, tmon), bounds1) != 0) {
                if (box[0].x > bounds1[0].x) {
                    box[0].x = bounds1[0].x;
                }
                if (box[0].y > bounds1[0].y) {
                    box[0].y = bounds1[0].y;
                }
                if (box[0].z > bounds1[0].z) {
                    box[0].z = bounds1[0].z;
                }
                if (box[1].x < bounds1[1].x) {
                    box[1].x = bounds1[1].x;
                }
                if (box[1].y < bounds1[1].y) {
                    box[1].y = bounds1[1].y;
                }
                if (box[1].z < bounds1[1].z) {
                    box[1].z = bounds1[1].z;
                }
            }
        }
    }
    x0 = box[0].x - 5.0f;
    x1 = box[1].x + 5.0f;
    z0 = box[0].z - 8.0f;
    z1 = box[1].z + 8.0f;
    box[0].x = x0;
    box[0].z = z0;
    box[1].x = x1;
    box[1].z = z1;
    corners[0].x = x0;
    corners[0].y = box[1].y;
    corners[0].z = z0;
    corners[1].x = x1;
    corners[1].y = box[1].y;
    corners[1].z = z0;
    corners[2].x = x1;
    corners[2].y = box[1].y;
    corners[2].z = z1;
    corners[3].x = x0;
    corners[3].y = box[1].y;
    corners[3].z = z1;
    MTXLookAt(mtx, eye, &up, target);
    PSMTXMultVecArray(mtx, box, box, 2);
    PSMTXMultVecArray(mtx, corners, corners, 4);
    PSMTXMultVec(mtx, target, &tpos);
    w1 = box[1].x - box[0].x;
    w1 = (w1 >= 0.0f ? w1 : -w1) / 640.0f;
    w2 = box[1].y - box[0].y;
    w2 = (w2 >= 0.0f ? w2 : -w2) / 480.0f;
    maxz = corners[0].z;
    if (maxz < corners[1].z) {
        maxz = corners[1].z;
    }
    if (maxz < corners[2].z) {
        maxz = corners[2].z;
    }
    if (maxz < corners[3].z) {
        maxz = corners[3].z;
    }
    margin = margin + (maxz - tpos.z);
    scale = w1 > w2 ? w1 : w2;
    margin = 633.0f * scale + margin;
    PSVECSubtract(target, eye, eye);
    PSVECNormalize(eye, eye);
    PSVECScale(eye, eye, margin);
    PSVECSubtract(target, eye, eye);
    dist = PSVECDistance(&b->cam_center, eye);
    dmax = arena->cam_max;
    if (dist > dmax) {
        PSVECSubtract(&b->cam_center, eye, eye);
        PSVECNormalize(eye, eye);
        PSVECScale(eye, eye, dmax);
        PSVECSubtract(&b->cam_center, eye, eye);
    }
    if (eye->y < min_y) {
        eye->y = min_y;
    }
    eye_xz.x = eye->x;
    eye_xz.y = eye->z;
    tgt_xz.x = target->x;
    tgt_xz.y = target->z;
    while (fn_800AE47C(&mask_b, &tside, &tmon) != 0) {
        if (fn_800B799C(tside, tmon) != 0) {
            i = fn_800AE52C(tside, tmon);
            id = model_get_index(i);
            if ((id < 0xA1 || id > 0xA3) && (id < 0xB4 || id > 0xB6) && model_get_bounds(i, bounds2) != 0) {
                rect[0].x = bounds2[0].x;
                rect[0].y = bounds2[0].z;
                rect[1].x = bounds2[1].x;
                rect[1].y = bounds2[0].z;
                rect[2].x = bounds2[1].x;
                rect[2].y = bounds2[1].z;
                rect[3].x = bounds2[0].x;
                rect[3].y = bounds2[1].z;
                for (i = 0; i < 4; i++) {
                    if (math_segment_intersect_2d(&eye_xz, &tgt_xz, &rect[i], &rect[(i + 1) % 4], &hit) != 0) {
                        y = 20.0f + bounds2[1].y;
                        if (eye->y < y) {
                            eye->y = y;
                        }
                        break;
                    }
                }
            }
        }
    }
}

/* @fn fn_800B9024 */
void fn_800B9024(s32 which, s32 d0, s32 d1)
{
    BattleState* b = &lbl_801BF7E0;
    const ArenaDef* arena = fn_800A592C(b->arena);
    s32 t0;
    s32 t1;

    switch (which) {
    case 0:
        for (;;) {
            t0 = b->unk416[0];
            t0 += d0;
            t1 = b->unk416[1] + d1;
            b->unk416[0] = (t0 + 10) % 10;
            b->unk416[1] = (t1 + 3) % 3;
            if (arena->cursor_mask[b->unk416[1]] & (1 << b->unk416[0])) {
                break;
            }
        }
        break;
    case 1:
        for (;;) {
            t0 = b->unk416[2];
            t0 += d0;
            b->unk416[2] = (t0 + 5) % 5;
            if (arena->cursor_mask_b & (1 << b->unk416[2])) {
                break;
            }
        }
        break;
    case 2:
        do {
            t0 = b->unk416[3];
            t0 += d0;
            b->unk416[3] = (t0 + 5) % 5;
        } while (!(arena->cursor_mask_c & (1 << b->unk416[3])));
        break;
    }
}

/* @fn fn_800B8FF4 */
void fn_800B8FF4(f32 depth)
{
    fn_800B8DD8(lbl_801BF7E0.unk416[0], lbl_801BF7E0.unk416[1], depth);
}

/* @fn fn_800B8DD8 */
void fn_800B8DD8(s32 a, s32 c, f32 depth)
{
    BattleState* b = &lbl_801BF7E0;
    const ArenaDef* arena = fn_800A592C(b->arena);
    f32 maxd = 0.0f;
    Vec pts[3] = { { -320.0f, 240.0f, 0.0f }, { 320.0f, 240.0f, 0.0f }, { 320.0f, -240.0f, 0.0f } };
    GamePlane plane;
    Vec center;
    s32 mask;
    s32 tside;
    s32 tmon;
    MtxPtr mtx;

    f32 r;
    s32 id;
    s32 i;
    s32 m;

    mtx = cam_get_inv_view_mtx_ptr();
    mask = 0xFFFF;
    for (i = 0; i < 3; i++) {
        pts[i].z = depth;
        PSMTXMultVec(mtx, &pts[i], &pts[i]);
    }
    math_plane_from_points(&pts[0], &pts[1], &pts[2], &plane);
    while (fn_800AE47C(&mask, &tside, &tmon) != 0) {
        if (fn_800B799C(tside, tmon) != 0) {
            m = fn_800AE52C(tside, tmon);
            id = model_get_index(m);
            if ((id < 0xA1 || id > 0xA3) && (id < 0xB4 || id > 0xB6) && model_get_center(m, &center) != 0) {
                r = model_get_radius_bounds(m);
                r = r - math_plane_distance(&plane, &center);
                if (maxd < r) {
                    maxd = r;
                }
            }
        }
    }
    maxd = maxd + (b->cam[a][c] + depth);
    b->cam[a][c] = EFFECT_MIN(EFFECT_MAX(maxd, b->cam_min), arena->cam_max);
}

/* @fn fn_800B8D20 */
s32 fn_800B8D20(void)
{
    BattleState* b = &lbl_801BF7E0;
    s32 ready = 0;
    s32 side;
    s32 mon;
    s32 alive;

    for (side = 0; side < 2; side++) {
        alive = 0;
        if (b->side[side].unk_b2) {
            return 0;
        }
        for (mon = 0; mon < 3; mon++) {
            if (fn_800B804C(side, mon) != 0) {
                ready++;
            }
            if (fn_800B799C(side, mon) != 0) {
                alive++;
            }
        }
        if (alive == 0) {
            return 0;
        }
    }
    return ready != 0;
}

/* @fn fn_800B8B0C */
s32 fn_800B8B0C(void)
{
    BattleState* b = &lbl_801BF7E0;
    s32 key[6];
    s32 count;
    s32 side;
    s32 mon;
    s32 i;
    s32 k;
    s32 min;
    s32 best;
    MonsterStats* sm;
    s32 r;

    count = 0;
    b->order_pos = 0;
    for (i = 0; i < 6; i++) {
        b->order[i] = 6;
    }
    for (i = 0; i < 6; i++) {
        key[i] = 0x7FFFFFFF;
    }
    for (side = 0; side < 2; side++) {
        for (mon = 0; mon < 3; mon++) {
            if (fn_800B799C(side, mon) != 0) {
                sm = &b->side[side].monster[mon].slot->stats;
                r = (s32) (51.0f * ((f32) HSD_Rand() / 65536.0f)) - 25;
                key[side * 3 + mon] = sm->unk4 + (sm->unk4 * r) / 100;
                count++;
            }
        }
    }
    if (count == 0) {
        return 0;
    }
    i = 0;
    for (;;) {
        min = 0x7FFFFFFF;
        best = -1;
        for (k = 0; k < 6; k++) {
            if (min > key[k]) {
                min = key[k];
                best = k;
            }
        }
        if (best < 0) {
            break;
        }
        key[best] = 0x7FFFFFFF;
        b->order[i] = best;
        i++;
    }
    return 1;
}

/* @fn fn_800B899C */
s32 fn_800B899C(void)
{
    BattleState* b = &lbl_801BF7E0;
    s32 v;
    s32 id;
    s32 fresh;
    s32 side;
    s32 mon;

    if (fn_800B8D20() == 0) {
        return 0;
    }
loop:
    if (b->order_pos >= 6) {
        b->order_head++;
        if (fn_800B8D20() == 0) {
            goto done;
        }
        if (fn_800B8B0C() == 0) {
            goto done;
        }
    }
    v = b->order[b->order_pos];
    id = v & 0x7F;
    fresh = ((v >> 7) & 1) ^ 1;
    if (id < 6) {
        side = id / 3;
        mon = id % 3;
        if (fn_800B799C(side, mon) != 0) {
            if (fresh != 0) {
                b->order[b->order_pos] |= 0x80;
                fn_800B8758(side, mon);
                fn_800B88A0(side, mon);
                if (fn_800B804C(side, mon) != 0 && !(fn_800B80CC(side, mon) & 0x20)) {
                    return (1 << mon) << (side * 8);
                }
            } else {
                return (1 << mon) << (side * 8);
            }
        }
    }
    b->order_pos++;
    goto loop;
done:
    return 0;
}

/* @fn fn_800B8938 */
s32 fn_800B8938(s32 side, s32 mon)
{
    BattleState* b = &lbl_801BF7E0;
    s32 id = mon + side * 3;
    s32 i;

    for (i = b->order_pos; i < 6; i++) {
        if (b->order[i] == id) {
            b->order[i] = 6;
            break;
        }
    }
    if (i >= 6) {
        return 0;
    }
    return 1;
}

/* @fn fn_800B8918 */
void fn_800B8918(void)
{
    if (lbl_801BF7E0.order_pos < 6) {
        lbl_801BF7E0.order_pos++;
    }
}

/* @fn fn_800B88D8 */
void fn_800B88D8(s32 side, s32 mon)
{
    BattleState* b = &lbl_801BF7E0;
    s32 i;
    s32 v = mon + side * 3;

    b->order_pos = 0;
    for (i = 0; i < 6; i++) {
        b->order[i] = 6;
    }
    b->order[b->order_pos] = v | 0x80;
}

/* @fn fn_800B88A0 */
void fn_800B88A0(s32 side, s32 mon)
{
    BattleMonster* am = &lbl_801BF7E0.side[side].monster[mon];

    if (am->slot != NULL) {
        am->f29.guard = 0;
    }
}

/* @fn fn_800B8758 */
void fn_800B8758(s32 side, s32 mon)
{
    BattleMonster* am = &lbl_801BF7E0.side[side].monster[mon];
    s32 slot;

    slot = fn_800AE52C(side, mon);
    if (lbl_801BF7E0.phase < 0x7F && am->slot != NULL) {
        if (am->sa.timer0 != 0) {
            fn_800B83E4(slot, am, 0);
        }
        if (am->sa.s1) {
            fn_800B83E4(slot, am, 1);
        }
        if (am->sa.s2) {
            fn_800B83E4(slot, am, 2);
        }
        if (am->sa.s3) {
            fn_800B83E4(slot, am, 3);
        }
        if (am->sb.timer4 != 0) {
            fn_800B83E4(slot, am, 4);
        }
        if (am->sb.s5) {
            fn_800B83E4(slot, am, 5);
        }
        if (am->sb.s6) {
            fn_800B83E4(slot, am, 6);
        }
        if (am->sb.s7) {
            fn_800B83E4(slot, am, 7);
        }
    }
}

/* @fn fn_800B83E4 */
s32 fn_800B83E4(s32 slot, BattleMonster* m, s32 which)
{
    /* Per status 0..7: base recovery chance term (statuses 0..3 add it directly, 4..7 scale it by MonsterStats.unk3). */
    static const u8 chance_tbl[8] = { 0, 0, 0, 0, 10, 20, 5, 20 };
    MonsterStats* as = &m->slot->stats;
    s32 recovered = 0;
    s32 chance;

    chance = m->status_word[which] * 0x28;
    if (which < 4) {
        chance += chance_tbl[which];
    } else {
        chance += chance_tbl[which] * as->unk3;
    }
    if (chance > (s32) (1000.0f * ((f32) HSD_Rand() / 65536.0f))) {
        recovered = 1;
        m->status_word[which] = 0;
    } else {
        m->status_word[which] = m->status_word[which] + 1;
    }
    switch (which) {
    case 0:
        if (recovered != 0) {
            m->sa.timer0 = 0;
        } else {
            s32 dmg;
            s32 base;
            base = m->sa.timer0 * 100;
            dmg = base / 10 + (base * ((s32) (201.0f * ((f32) HSD_Rand() / 65536.0f)) - 100)) / 10000;
            if (dmg < 0) {
                dmg = 0;
            }
            fn_800AE1F0(6, slot, dmg, 0x14, 0xA, 0xA, 0xA);
            as->hp = EFFECT_MIN(as->hp + dmg, (s32) as->hp_max);
        }
        break;
    case 1:
        if (recovered != 0) {
            m->sa.s1 = 0;
        }
        break;
    case 2:
        if (recovered != 0) {
            m->sa.s2 = 0;
        }
        break;
    case 3:
        if (recovered != 0) {
            m->sa.s3 = 0;
        }
        break;
    case 4:
        if (recovered != 0) {
            m->sb.timer4 = 0;
        } else {
            s32 dmg;
            s32 base;

            base = m->sb.timer4 * 100;
            dmg = base / 10 + (base * ((s32) (201.0f * ((f32) HSD_Rand() / 65536.0f)) - 100)) / 10000;
            if (dmg < 0) {
                dmg = 0;
            }
            fn_800AE1F0(4, slot, dmg, 0x14, 0xA, 0xA, 0xA);
            base = as->hp - dmg;
            as->hp = EFFECT_MAX0(base);
        }
        break;
    case 5:
        if (recovered != 0) {
            m->sb.s5 = 0;
        }
        break;
    case 6:
        if (recovered != 0) {
            m->sb.s6 = 0;
        }
        break;
    case 7:
        if (recovered != 0) {
            m->sb.s7 = 0;
        }
        break;
    }
    return recovered;
}

/* @fn fn_800B81C0 */
s32 fn_800B81C0(BattleMonster* m, s32 which, s32 value)
{
    s32 r = 0;
    s32 i;

    if (m == NULL || m->slot == NULL) {
        return 0;
    }
    if (which < 0 || which >= 8) {
        for (i = 0; i < 8; i++) {
            r += fn_800B81C0(m, i, value);
        }
        return r;
    }
    switch (which) {
    case 0:
        m->sa.timer0 = EFFECT_MAX0(value) < 0xF ? EFFECT_MAX0(value) : 0xF;
        r = 1;
        break;
    case 1:
        r = 1;
        m->sa.s1 = value != 0;
        break;
    case 2:
        r = 1;
        m->sa.s2 = value != 0;
        break;
    case 3:
        r = 1;
        m->sa.s3 = value != 0;
        break;
    case 4:
        if (!m->f2C.immune) {
            m->sb.timer4 = EFFECT_MAX0(value) < 0xF ? EFFECT_MAX0(value) : 0xF;
            r = 1;
        }
        break;
    case 5:
        if (!m->f2C.immune) {
            r = 1;
            m->sb.s5 = value != 0;
        }
        break;
    case 6:
        if (!m->f2C.immune) {
            r = 1;
            m->sb.s6 = value != 0;
        }
        break;
    case 7:
        if (!m->f2C.immune) {
            r = 1;
            m->sb.s7 = value != 0;
        }
        break;
    }
    m->status_word[which] = 0;
    return r;
}

/* @fn fn_800B80CC */
s32 fn_800B80CC(s32 side, s32 mon)
{
    BattleMonster* am;
    s32 r = 0;

    am = &lbl_801BF7E0.side[side].monster[mon];
    if (am->slot == NULL) {
        return 0;
    }
    if (fn_800B799C(side, mon) == 0) {
        return 0;
    }
    if (am->sa.timer0) {
        r |= 1;
    }
    if (am->sa.s1) {
        r |= 2;
    }
    if (am->sa.s2) {
        r |= 4;
    }
    if (am->sa.s3) {
        r |= 8;
    }
    if (am->sb.timer4) {
        r |= 0x10;
    }
    if (am->sb.s5) {
        r |= 0x20;
    }
    if (am->sb.s6) {
        r |= 0x40;
    }
    if (am->sb.s7) {
        r |= 0x80;
    }
    return r;
}

/* @fn fn_800B804C */
s32 fn_800B804C(s32 side, s32 mon)
{
    BattleMonster* am = &lbl_801BF7E0.side[side].monster[mon];

    if (am->slot == NULL) {
        return 0;
    }
    if (fn_800B799C(side, mon) == 0) {
        return 0;
    }
    return am->energy >= 1;
}

/* @fn fn_800B7ED4 */
s32 fn_800B7ED4(s32 side, s32 mon, s32* out)
{
    BattleSide* bs = &lbl_801BF7E0.side[side];
    BattleMonster* am = &bs->monster[mon];
    BattleMonster* ally;

    if (am->slot == NULL) {
        return 0;
    }
    if (fn_800B799C(side, mon) == 0) {
        return 0;
    }
    if (!(am->status_b & 1)) {
        return 0;
    }
    if (am->energy < 2) {
        return 0;
    }
    if ((am->status_b >> 2) & 1) {
        return 0;
    }
    if (am->f29.link_a < 3) {
        if (fn_800B799C(side, am->f29.link_a) == 0) {
            return 0;
        }
        ally = &bs->monster[am->f29.link_a];
        if (ally->energy < 2) {
            return 0;
        }
        if ((ally->status_b >> 2) & 1) {
            return 0;
        }
    }
    if (am->f29.link_b < 3) {
        if (fn_800B799C(side, am->f29.link_b) == 0) {
            return 0;
        }
        ally = &bs->monster[am->f29.link_b];
        if (ally->energy < 2) {
            return 0;
        }
        if ((ally->status_b >> 2) & 1) {
            return 0;
        }
    }
    return fn_800B7CFC(side, mon, out);
}

/* @fn fn_800B7CFC */
s32 fn_800B7CFC(s32 side, s32 mon, s32* out)
{
    BattleState* b = &lbl_801BF7E0;
    ArmySlotMonster* as;
    const MonsterDef* def;
    s32 result;
    s32 other;
    s32 all;
    s32 kind;
    s32 filt;
    s32 mode;

    other = 0;
    result = 0;
    as = b->side[side].monster[mon].slot;
    if (as != NULL) {
        def = as->def;
        kind = def->fx.target_kind;
        if (kind == 8) {
            kind = 0;
        }
        mode = def->fx.target_mode;
        switch (mode) {
        case 0:
        case 1:
            filt = 1;
            if (kind == 4) {
                filt = 2;
            }
            result = fn_800AE304(filt, 0xFF << (side * 8));
            break;
        case 2:
            result = b->acting_latch;
            break;
        case 3:
        case 4:
            filt = 1;
            if (kind == 4) {
                filt = 2;
            }
            result = fn_800AE304(filt, 0xFF << ((side ^ 1) * 8));
            break;
        case 5:
            filt = 1;
            if (kind == 4) {
                filt = 2;
            }
            result = fn_800AE304(filt, 0xFFFF);
            break;
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12: {
            s32 filt;

            filt = 1;
            if (kind == 4) {
                filt = 2;
            }
            all = fn_800AE304(filt, 0xFFFF);
            filt |= 1 << (mode - 3);
            result = fn_800AE304(filt, 0xFFFF);
            other = all & ~result;
            break;
        }
        case 13: {
            s32 filt;

            filt = 1;
            if (kind == 4) {
                filt = 2;
            }
            all = fn_800AE304(filt, 0xFFFF);
            result = fn_800AE304(filt | 0x400, 0xFFFF);
            other = all & ~result;
            break;
        }
        }
    }
    if (out != NULL) {
        *out = other;
    }
    return result;
}

/* @fn fn_800B7BFC */
s32 fn_800B7BFC(s32 side, s32 mon, s32* out)
{
    BattleState* b = &lbl_801BF7E0;
    BattleMonster* am = &b->side[side].monster[mon];
    MonsterStats* st;
    s32 other;
    s32 result;
    s32 other_i;
    s32 i;

    other = 0;
    result = 0;
    if (am->slot == NULL) {
        return 0;
    }
    if (fn_800B799C(side, mon) == 0) {
        return 0;
    }
    if ((am->status_b >> 2) & 1) {
        return 0;
    }
    st = &am->slot->stats;
    for (i = 0; i < 3; i++) {
        if (st->skill[i].uses != 0) {
            if (fn_800B7A00(side, mon, st->skill[i].id, &other_i) != 0) {
                result |= 1 << i;
            }
            if (other_i != 0) {
                other |= 1 << i;
            }
        }
    }
    if (out != NULL) {
        *out = other;
    }
    return result;
}

/* @fn fn_800B7A00 */
s32 fn_800B7A00(s32 side, s32 mon, s32 skill, s32* out)
{
    BattleState* b = &lbl_801BF7E0;
    const SkillDef* sk;
    s32 result;
    s32 other;
    s32 all;
    s32 sh;
    s32 mode;
    s32 eff;
    s32 filt;

    sk = fn_800A5660(skill);
    result = 0;
    other = 0;
    if (sk == NULL) {
        return 0;
    }
    if (sk->category == 2 || sk->category == 1 || ((u8) (sk->category - 5) <= 3) || sk->category == 9) {
        eff = sk->effect;
        mode = sk->target_mode;
        switch (mode) {
        case 0:
        case 1:
            filt = 1;
            if (eff == 1) {
                filt = 2;
            }
            sh = side * 8;
            result = fn_800AE304(filt, 0xFF << sh);
            if (eff == 6) {
                result &= ~((1 << mon) << sh);
            }
            break;
        case 2:
            result = b->acting_latch;
            break;
        case 3:
        case 4:
            filt = 1;
            if (eff == 1) {
                filt = 2;
            }
            result = fn_800AE304(filt, 0xFF << ((side ^ 1) * 8));
            break;
        case 5:
            filt = 1;
            if (eff == 1) {
                filt = 2;
            }
            result = fn_800AE304(filt, 0xFFFF);
            break;
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12: {
            s32 filt;

            filt = 1;
            if (eff == 1) {
                filt = 2;
            }
            all = fn_800AE304(filt, 0xFFFF);
            filt |= 1 << (mode - 3);
            result = fn_800AE304(filt, 0xFFFF);
            other = all & ~result;
            break;
        }
        case 13: {
            s32 filt;

            filt = 1;
            if (eff == 1) {
                filt = 2;
            }
            all = fn_800AE304(filt, 0xFFFF);
            result = fn_800AE304(filt | 0x400, 0xFFFF);
            other = all & ~result;
            break;
        }
        }
    }
    if (out != NULL) {
        *out = other;
    }
    return result;
}

/* @fn fn_800B79D8 */
s32 fn_800B79D8(s32 side, s32 row)
{
    return lbl_801BF7E0.side[side].monster[row].slot != NULL;
}

/* @fn fn_800B799C */
s32 fn_800B799C(s32 side, s32 mon)
{
    ArmySlotMonster* as = lbl_801BF7E0.side[side].monster[mon].slot;

    if (as != NULL && as->stats.hp != 0) {
        return 1;
    }
    return 0;
}

/* @fn fn_800B7960 */
s32 fn_800B7960(s32 side, s32 mon)
{
    ArmySlotMonster* as = lbl_801BF7E0.side[side].monster[mon].slot;

    if (as != NULL && as->stats.hp == 0) {
        return 1;
    }
    return 0;
}

/* @fn fn_800B791C */
s32 fn_800B791C(s32 side, s32 mon, s32 cls)
{
    ArmySlotMonster* as = lbl_801BF7E0.side[side].monster[mon].slot;

    if (as != NULL && as->def->unk0_hi == cls) {
        return 1;
    }
    return 0;
}

/* @fn fn_800B786C */
s32 fn_800B786C(s32 side, s32 mon)
{
    ArmySlotMonster* as = lbl_801BF7E0.side[side].monster[mon].slot;
    const MonsterDef* def;
    s32 i;
    u32 lv;

    if (as != NULL) {
        def = as->def;
        for (i = 0; i < 3; i++) {
            lv = def->trait[i].req_level;
            if (lv != 0 && lv <= as->stats.level && def->trait[i].kind == 0xE) {
                return 1;
            }
        }
    }
    return 0;
}

/* @fn fn_800B76F0 */
s32 fn_800B76F0(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleState* b;
    BattleMonster* tm;
    MonsterStats* ts;
    const MonsterDef* def;
    ArmySlotMonster* as;
    MonsterStats* st;
    BattleMonster* am;
    const SkillDef* sk;
    s32 chance;
    s32 sure;
    s32 i;

    b = &lbl_801BF7E0;
    am = &b->side[side].monster[mon];
    tm = &b->side[tside].monster[tmon];
    ts = &tm->slot->stats;
    as = am->slot;
    def = as->def;
    st = &as->stats;

    if (tm->f29.guard) {
        chance = ts->unk3 * 0x14;
    } else {
        chance = (ts->unk3 * 10) / 2;
    }
    sure = 0;
    if (def->pas.req_level != 0 && def->pas.req_level <= st->level) {
        switch (def->pas.kind) {
        case 10:
            sure = 1;
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        sk = fn_800A5660(st->skill[i].id);
        if (sk != NULL && sk->category == 0 && sk->sub_effect == 3) {
            sure = 1;
            break;
        }
    }
    if (am->sb.s7) {
        chance += 0x2EE;
    }
    if (sure != 0 || chance <= (s32) (1000.0f * ((f32) HSD_Rand() / 65536.0f))) {
        return 1;
    }
    return 0;
}

/* @fn fn_800B7578 */
s32 fn_800B7578(s32 side, s32 mon, s32 mask_a, s32 mask_b)
{
    BattleState* b = &lbl_801BF7E0;
    s32 tside;
    s32 tmon;
    s32 found;
    s32 slot;
    s32 busy;
    s32 r;

    found = 0;
    if (fn_800AE47C(&mask_a, &tside, &tmon) != 0) {
        fn_800B3958(side, mon, tside, tmon);
    }
    if (fn_800AE47C(&mask_b, &tside, &tmon) != 0) {
        found = 1;
    }
    if (effect_slot_status(b->unk3F0) != 0) {
        if (found != 0) {
            r = effect_slot_result(b->unk3F0);
            fn_800B3C00(tside, tmon, r);
        }
        fn_800B9A90(1, side, mon);
    } else {
        slot = fn_800AE52C(side, mon);
        busy = 0;
        if (model_is_loaded(slot) != 0) {
            busy = fn_80096C38(slot);
        }
        if (busy == 0) {
            if (found != 0) {
                fn_800B6E00(side, mon, tside, tmon);
            } else {
                fn_800AE1F0(0, fn_800AE52C(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
                fn_800BA474(tside, tmon, 2);
                fn_800BA328(tside, 0x1F4);
            }
            return 1;
        }
    }
    return 0;
}

/* @fn fn_800B6E00 */
void fn_800B6E00(s32 side, s32 mon, s32 tside, s32 tmon)
{
    s32 dmg;
    u16 rating;
    const MonsterDef* def;
    s32 share;
    ArmySlotMonster* ts;
    s32 alive;
    MonsterStats* st;
    s32 helper;
    const SkillDef* sk;
    s32 hi;
    BattleMonster* tm;
    s32 power;
    s32 cls;
    s32 v;
    s32 lo;
    s32 r;
    s32 hit_status;
    ArmySlotMonster* as;
    s32 drain;
    s32 boost_unk4;
    s32 class_match;
    s32 fx_mask;
    BattleState* b;
    s32 i;
    s32 kind;

    b = &lbl_801BF7E0;
    class_match = 0;
    as = b->side[side].monster[mon].slot;
    drain = 0;
    st = &as->stats;
    boost_unk4 = 0;
    hit_status = 0;
    tm = &b->side[tside].monster[tmon];
    kind = 4;
    ts = tm->slot;
    power = st->atk;
    def = as->def;
    fx_mask = 0;
    cls = ts->def->unk0_hi;
    if (def->pas.req_level != 0 && def->pas.req_level <= st->level) {
        switch (def->pas.kind) {
        case 0:
            hit_status = 1;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            if (def->pas.kind - 1 == cls) {
                power += def->pas.value;
            }
            break;
        case 8:
            boost_unk4 = 1;
            break;
        case 9:
            drain = 1;
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        sk = fn_800A5660(st->skill[i].id);
        if (sk != NULL && sk->category == 0) {
            power += sk->value;
            if (sk->sub_effect == 1) {
                helper = sk->value2;
                switch (helper) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                    if (helper == cls) {
                        class_match = 1;
                    }
                    break;
                default:
                    class_match = 1;
                    break;
                }
            }
        }
    }
    if (EFFECT_MAX0(power) < 0x2EE0) {
        dmg = EFFECT_MAX0(power);
    } else {
        dmg = 0x2EE0;
    }
    if (class_match != 0 || (st->unk3 * 10) / 2 > (s32) (1000.0f * ((f32) HSD_Rand() / 65536.0f))) {
        fn_800BA474(side, mon, 2);
        fn_800BA328(side, 0x1F4);
        kind = 5;
        dmg *= 2;
        fn_800C0F48(tside, tmon, 3);
    }
    if (tm->f29.guard) {
        helper = ts->stats.def;
    } else {
        helper = 0;
    }
    dmg = (dmg * ((s32) (201.0f * ((f32) HSD_Rand() / 65536.0f)) - 100)) / 10000 + (dmg - helper) / 10;
    if (dmg < 0) {
        dmg = 0;
    }
    if (hit_status != 0 && fn_800B76F0(side, mon, tside, tmon) != 0) {
        v = def->pas.value;
        hi = v >> 8;
        lo = v & 0xFF;
        r = fn_800B81C0(tm, hi, lo);
        if (lo != 0 && r > 0) {
            if (side != tside) {
                fn_800BA328(side, 0xFA);
            }
            if (hi >= 4) {
                fx_mask |= 1 << hi;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        sk = fn_800A5660(st->skill[i].id);
        if (sk != NULL && sk->category == 0 && sk->sub_effect == 0 && fn_800B76F0(side, mon, tside, tmon) != 0) {
            v = sk->value2;
            hi = v >> 8;
            lo = v & 0xFF;
            r = fn_800B81C0(tm, hi, lo);
            if (lo != 0 && r > 0) {
                if (side != tside) {
                    fn_800BA328(side, 0xFA);
                }
                if (hi >= 4) {
                    fx_mask |= 1 << hi;
                }
            }
        }
    }
    if (boost_unk4 != 0) {
        r = ts->stats.unk4 + def->pas.value;
        ts->stats.unk4 = EFFECT_MIN(r, 0xFF);
    }
    if (drain != 0 && st->unk3 > (s32) (100.0f * ((f32) HSD_Rand() / 65536.0f))) {
        r = tm->energy - 1;
        tm->energy = EFFECT_MAX0(r);
    }
    if (tm->f29.guard) {
        dmg = dmg / 2;
    }
    if (tm->sa.s1) {
        r = st->atk - 100;
        st->atk = EFFECT_MAX0(r);
    }
    if (tm->sa.s2) {
        fn_800B6B3C(tside, tmon, side, mon);
    }
    if (tm->sa.s3) {
        dmg = dmg / 2;
    }
    if (tm->f2C.reduced) {
        dmg = (dmg * 80) / 100;
    }
    if (tm->f29.guard) {
        fn_800BA474(tside, tmon, 2);
        if (dmg <= 0) {
            fn_800BA474(tside, tmon, 2);
        }
        fn_800BA328(tside, 0x32);
    }
    fn_800AE1F0(kind, fn_800AE52C(tside, tmon), dmg, 0x14, 0xA, 0xA, 0xA);
    r = ts->stats.hp - dmg;
    ts->stats.hp = EFFECT_MAX0(r);
    fn_800BA328(side, dmg);
    if (ts->stats.hp == 0) {
        rating = ts->stats.rating;
        alive = 0;
        for (i = 0; i < 3; i++) {
            if (fn_800B799C(side, i) != 0) {
                alive++;
            }
        }
        share = GAME_DIV((s32) rating, alive);
        if (st->level >= ts->stats.level) {
            fn_800BA474(side, mon, 4);
        } else {
            fn_800BA474(side, mon, 8);
        }
        for (i = 0; i < 3; i++) {
            if (fn_800B799C(side, i) != 0) {
                fn_800BA474(side, i, share);
            }
        }
        fn_800BA328(side, (ts->stats.rating * (tm->energy * 10 + 100)) / 100);
        if (ts->stats.rating > st->rating) {
            fn_800BA328(side, (ts->stats.rating - st->rating) * 10);
        }
        fn_800BA728(side, mon, 1, 1);
        fn_800BA728(tside, tmon, 0, -1);
        fn_800C0F48(tside, tmon, 4);
    } else {
        fn_800C0F48(tside, tmon, 2);
    }
    if (dmg > 0) {
        tm->f29.guard = 0;
    }
    for (i = 4; i < 8; i++) {
        if (fx_mask & (1 << i)) {
            fn_800AE1F0(i + 3, fn_800AE52C(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
        }
    }
}

/* @fn fn_800B6B3C */
void fn_800B6B3C(s32 side, s32 mon, s32 tside, s32 tmon)
{
    ArmySlotMonster* ts;
    BattleState* b;
    ArmySlotMonster* as;
    s32 dmg;
    s32 v;
    s32 alive;
    BattleMonster* tm;
    s32 base;
    s32 share;
    u16 rating;
    s32 k;

    b = &lbl_801BF7E0;
    as = b->side[side].monster[mon].slot;
    tm = &b->side[tside].monster[tmon];
    ts = tm->slot;

    base = (u32) as->stats.atk >> 1;
    dmg = base / 10 + (base * ((s32) (201.0f * ((f32) HSD_Rand() / 65536.0f)) - 100)) / 10000;
    if (dmg < 0) {
        dmg = 0;
    }
    if (tm->f2C.reduced) {
        dmg = (dmg * 80) / 100;
    }
    fn_800AE1F0(4, fn_800AE52C(tside, tmon), dmg, 0x14, 0xA, 0xA, 0xA);
    v = ts->stats.hp - dmg;
    ts->stats.hp = EFFECT_MAX0(v);
    fn_800BA328(side, dmg);
    if (ts->stats.hp == 0) {
        rating = ts->stats.rating;
        alive = 0;
        for (k = 0; k < 3; k++) {
            if (fn_800B799C(side, k) != 0) {
                alive++;
            }
        }
        share = GAME_DIV((s32) rating, alive);
        if (as->stats.level >= ts->stats.level) {
            fn_800BA474(side, mon, 4);
        } else {
            fn_800BA474(side, mon, 8);
        }
        for (k = 0; k < 3; k++) {
            if (fn_800B799C(side, k) != 0) {
                fn_800BA474(side, k, share);
            }
        }
        fn_800BA328(side, (ts->stats.rating * (tm->energy * 10 + 100)) / 100);
        if (ts->stats.rating > as->stats.rating) {
            fn_800BA328(side, (ts->stats.rating - as->stats.rating) * 10);
        }
        fn_800BA728(side, mon, 1, 1);
        fn_800BA728(tside, tmon, 0, -1);
        fn_800C0F48(tside, tmon, 4);
    } else {
        fn_800C0F48(tside, tmon, 2);
    }
}

/* @fn fn_800B6A4C */
s32 fn_800B6A4C(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleMonster* am = &lbl_801BF7E0.side[side].monster[mon];
    BattleMonster* tm = &lbl_801BF7E0.side[tside].monster[tmon];
    MonsterStats* ts = &tm->slot->stats;
    s32 chance;

    if ((tm->flags29 >> 3) & 1) {
        chance = ts->unk3 * 0x14;
    } else {
        chance = (ts->unk3 * 10) / 2;
    }
    if (am->sb.s7) {
        chance += 0x2EE;
    }
    if (chance <= (s32) (1000.0f * ((f32) HSD_Rand() / 65536.0f))) {
        return 1;
    }
    return 0;
}

/* @fn fn_800B68A0 */
s32 fn_800B68A0(s32 side, s32 mon, s32 mask_extra, s32 mask)
{
    BattleState* b = &lbl_801BF7E0;
    s32 tside;
    s32 tmon;
    s32 mask2;
    s32 mask_copy;
    s32 r;
    s32 slot;
    s32 busy;

    if (effect_slot_status(b->unk3F0) != 0) {
        r = effect_slot_result(b->unk3F0);
        while (fn_800AE47C(&mask, &tside, &tmon) != 0) {
            fn_800B3C00(tside, tmon, r);
        }
        fn_800B9A90(3, side, mon);
    } else {
        slot = fn_800AE52C(side, mon);
        busy = 0;
        if (model_is_loaded(slot) != 0) {
            busy = fn_80096C38(slot);
        }
        if (busy == 0) {
            mask_copy = mask;
            mask2 = b->unk3E8 | (mask_extra & ~mask);
            while (fn_800AE47C(&mask_copy, &tside, &tmon) != 0) {
                fn_800B6414(side, mon, tside, tmon);
            }
            while (fn_800AE47C(&mask2, &tside, &tmon) != 0) {
                fn_800AE1F0(0, fn_800AE52C(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
            }
            mask2 = mask_extra & ~mask;
            while (fn_800AE47C(&mask2, &tside, &tmon) != 0) {
                fn_800BA474(tside, tmon, 2);
                fn_800BA328(tside, 0x1F4);
            }
            return 1;
        }
    }
    return 0;
}

/* @fn fn_800B6414 */
void fn_800B6414(s32 side, s32 mon, s32 tside, s32 tmon)
{
    MonsterStats* ts;
    const MonsterDef* def;
    s32 helper;
    BattleState* b;
    ArmySlotMonster* as;
    BattleMonster* tm;
    s32 alive;
    s32 kind;
    s32 power;
    s32 share;
    u16 rating;
    s32 k;
    s32 dmg;

    b = &lbl_801BF7E0;
    as = b->side[side].monster[mon].slot;
    def = as->def;
    tm = &b->side[tside].monster[tmon];
    kind = 4;
    ts = &tm->slot->stats;
    power = as->stats.atk + def->fx.eff_val * (def->fx.eff_up == 2 ? -1 : 1);
    if (EFFECT_MAX0(power) < 0x2EE0) {
        dmg = EFFECT_MAX0(power);
    } else {
        dmg = 0x2EE0;
    }
    if ((as->stats.unk3 * 10) / 2 > (s32) (1000.0f * ((f32) HSD_Rand() / 65536.0f))) {
        fn_800BA474(side, mon, 2);
        fn_800BA328(side, 0x1F4);
        dmg *= 2;
        kind = 5;
        fn_800C0F48(tside, tmon, 3);
    }
    if (tm->f29.guard) {
        helper = ts->def;
    } else {
        helper = 0;
    }
    dmg = (dmg * ((s32) (201.0f * ((f32) HSD_Rand() / 65536.0f)) - 100)) / 10000 + (dmg - helper) / 10;
    if (dmg < 0) {
        dmg = 0;
    }
    if (def->fx.eff_up == 1) {
        helper = ts->atk - def->fx.eff_val2;
        ts->atk = EFFECT_MAX0(helper);
    }
    if (tm->f29.guard) {
        dmg = dmg / 2;
    }
    if (tm->sa.s1) {
        helper = as->stats.atk - 100;
        as->stats.atk = EFFECT_MAX0(helper);
    }
    if (tm->sa.s2) {
        fn_800B6B3C(tside, tmon, side, mon);
    }
    if (tm->sa.s3) {
        dmg = dmg / 2;
    }
    if (tm->f2C.reduced) {
        dmg = (dmg * 80) / 100;
    }
    if (tm->f29.guard) {
        fn_800BA474(tside, tmon, 2);
        if (dmg <= 0) {
            fn_800BA474(tside, tmon, 2);
        }
        fn_800BA328(tside, 0x32);
    }
    fn_800AE1F0(kind, fn_800AE52C(tside, tmon), dmg, 0x14, 0xA, 0xA, 0xA);
    helper = ts->hp - dmg;
    ts->hp = EFFECT_MAX0(helper);
    fn_800BA328(side, dmg);
    if (ts->hp == 0) {
        rating = ts->rating;
        alive = 0;
        for (k = 0; k < 3; k++) {
            if (fn_800B799C(side, k) != 0) {
                alive++;
            }
        }
        share = GAME_DIV((s32) rating, alive);
        if (as->stats.level >= ts->level) {
            fn_800BA474(side, mon, 4);
        } else {
            fn_800BA474(side, mon, 8);
        }
        for (k = 0; k < 3; k++) {
            if (fn_800B799C(side, k) != 0) {
                fn_800BA474(side, k, share);
            }
        }
        fn_800BA328(side, (ts->rating * (tm->energy * 10 + 100)) / 100);
        if (ts->rating > as->stats.rating) {
            fn_800BA328(side, (ts->rating - as->stats.rating) * 10);
        }
        fn_800BA728(side, mon, 1, 1);
        fn_800BA728(tside, tmon, 0, -1);
        fn_800C0F48(tside, tmon, 4);
    } else {
        fn_800C0F48(tside, tmon, 3);
    }
}

/* @fn fn_800B62F8 */
s32 fn_800B62F8(s32 side, s32 mon, s32 mask)
{
    BattleState* b = &lbl_801BF7E0;
    s32 tside;
    s32 tmon;
    s32 r;
    s32 slot;
    s32 busy;

    if (effect_slot_status(b->unk3F0) != 0) {
        r = effect_slot_result(b->unk3F0);
        while (fn_800AE47C(&mask, &tside, &tmon) != 0) {
            fn_800B3C00(tside, tmon, r);
        }
        fn_800B9A90(3, side, mon);
    } else {
        slot = fn_800AE52C(side, mon);
        busy = 0;
        if (model_is_loaded(slot) != 0) {
            busy = fn_80096C38(slot);
        }
        if (busy == 0) {
            while (fn_800AE47C(&mask, &tside, &tmon) != 0) {
                fn_800B5EF8(side, mon, tside, tmon);
            }
            return 1;
        }
    }
    return 0;
}

/* @fn fn_800B5EF8 */
void fn_800B5EF8(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleSide* bs;
    BattleMonster* am;
    MonsterStats* ts;
    s32 power;
    BattleState* b;
    u16 rating;
    ArmySlotMonster* as;
    s32 dmg;
    s32 k;
    s32 helper;
    s32 alive;
    BattleMonster* tm;
    s32 share;
    s32 kind;

    b = &lbl_801BF7E0;
    bs = &b->side[side];
    am = &bs->monster[mon];
    tm = &b->side[tside].monster[tmon];
    as = am->slot;
    ts = &tm->slot->stats;
    kind = 4;
    power = as->stats.atk + as->def->fx.eff_val;
    if (am->f29.link_a < 3) {
        power += bs->monster[am->f29.link_a].slot->stats.atk;
    }
    if (am->f29.link_b < 3) {
        power += bs->monster[am->f29.link_b].slot->stats.atk;
    }
    if (EFFECT_MAX0(power) < 0x2EE0) {
        dmg = EFFECT_MAX0(power);
    } else {
        dmg = 0x2EE0;
    }
    if ((as->stats.unk3 * 10) / 2 > (s32) (1000.0f * ((f32) HSD_Rand() / 65536.0f))) {
        fn_800BA474(side, mon, 2);
        fn_800BA328(side, 0x1F4);
        dmg *= 2;
        kind = 5;
        fn_800C0F48(tside, tmon, 3);
    }
    if (tm->f29.guard) {
        helper = ts->def;
    } else {
        helper = 0;
    }
    dmg = (dmg * ((s32) (201.0f * ((f32) HSD_Rand() / 65536.0f)) - 100)) / 10000 + (dmg - helper) / 10;
    if (dmg < 0) {
        dmg = 0;
    }
    if (tm->f29.guard) {
        dmg = dmg / 2;
    }
    if (tm->f29.guard) {
        fn_800BA474(tside, tmon, 2);
        if (dmg <= 0) {
            fn_800BA474(tside, tmon, 2);
        }
        fn_800BA328(tside, 0x32);
    }
    fn_800AE1F0(kind, fn_800AE52C(tside, tmon), dmg, 0x14, 0xA, 0xA, 0xA);
    helper = ts->hp - dmg;
    ts->hp = EFFECT_MAX0(helper);
    fn_800BA328(side, dmg);
    if (ts->hp == 0) {
        rating = ts->rating;
        alive = 0;
        for (k = 0; k < 3; k++) {
            if (fn_800B799C(side, k) != 0) {
                alive++;
            }
        }
        kind = GAME_DIV((s32) rating, alive);
        if (as->stats.level >= ts->level) {
            fn_800BA474(side, mon, 4);
        } else {
            fn_800BA474(side, mon, 8);
        }
        for (k = 0; k < 3; k++) {
            if (fn_800B799C(side, k) != 0) {
                fn_800BA474(side, k, kind);
            }
        }
        fn_800BA328(side, (ts->rating * (tm->energy * 10 + 100)) / 100);
        if (ts->rating > as->stats.rating) {
            fn_800BA328(side, (ts->rating - as->stats.rating) * 10);
        }
        fn_800BA728(side, mon, 1, 1);
        fn_800BA728(tside, tmon, 0, -1);
        fn_800C0F48(tside, tmon, 4);
    } else {
        fn_800C0F48(tside, tmon, 3);
    }
}

/* @fn fn_800B5E0C */
s32 fn_800B5E0C(s32 side, s32 mon, s32 mask)
{
    s32 mask2;
    s32 tside;
    s32 tmon;

    mask2 = lbl_801BF7E0.unk3E8;
    if (effect_slot_status(lbl_801BF7E0.unk3F0) != 0) {
        fn_800B9A90(3, side, mon);
        return 0;
    }
    while (fn_800AE47C(&mask, &tside, &tmon) != 0) {
        fn_800B5D38(side, mon, tside, tmon);
    }
    while (fn_800AE47C(&mask2, &tside, &tmon) != 0) {
        fn_800AE1F0(0, fn_800AE52C(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    return 1;
}

/* @fn fn_800B5D38 */
void fn_800B5D38(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleState* b = &lbl_801BF7E0;
    ArmySlotMonster* as;
    ArmySlotMonster* o;
    s32 pct;
    s32 heal;

    o = b->side[tside].monster[tmon].slot;
    as = b->side[side].monster[mon].slot;
    pct = as->def->fx.eff_val * 100 + as->stats.level * 50;
    heal = (o->stats.hp_max * pct) / 10000;
    fn_800AE1F0(6, fn_800AE52C(tside, tmon), heal, 0x14, 0xA, 0xA, 0xA);
    o->stats.hp = EFFECT_MIN(o->stats.hp + heal, o->stats.hp_max);
}

/* @fn fn_800B5C1C */
s32 fn_800B5C1C(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleState* b = &lbl_801BF7E0;
    BattleMonster* am = &b->side[side].monster[mon];
    BattleMonster* tm = &b->side[tside].monster[tmon];
    const MonsterDef* def = am->slot->def;
    MonsterStats* ts = &tm->slot->stats;
    s32 chance;

    if ((tm->flags29 >> 3) & 1) {
        chance = ts->unk3 * 0x14;
    } else {
        chance = (ts->unk3 * 10) / 2;
    }
    if (side == tside) {
        return 1;
    }
    if (def->fx.eff_up == 0) {
        return 1;
    }
    if ((am->status_b >> 1) & 1) {
        chance += 0x2EE;
    }
    if (chance <= (s32) (1000.0f * ((f32) HSD_Rand() / 65536.0f))) {
        return 1;
    }
    return 0;
}

/* @fn fn_800B5AE4 */
s32 fn_800B5AE4(s32 side, s32 mon, s32 mask, s32 mask_b)
{
    s32 mask2;
    s32 sub;
    s32 tside;
    s32 tmon;
    s32 rest;

    rest = mask & ~mask_b;
    sub = mask_b;
    mask2 = lbl_801BF7E0.unk3E8 | rest;
    if (effect_slot_status(lbl_801BF7E0.unk3F0) != 0) {
        fn_800B9A90(3, side, mon);
        return 0;
    }
    while (fn_800AE47C(&sub, &tside, &tmon) != 0) {
        fn_800B5A04(side, mon, tside, tmon);
    }
    while (fn_800AE47C(&mask2, &tside, &tmon) != 0) {
        fn_800AE1F0(0, fn_800AE52C(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    mask2 = rest;
    while (fn_800AE47C(&mask2, &tside, &tmon) != 0) {
        fn_800BA474(tside, tmon, 2);
        fn_800BA328(tside, 500);
    }
    return 1;
}

/* @fn fn_800B5A04 */
void fn_800B5A04(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleState* b = &lbl_801BF7E0;
    const MonsterDef* def;
    s32 value;
    s32 value2;
    s32 k;
    s32 r;

    def = b->side[side].monster[mon].slot->def;
    value = def->fx.eff_val;
    value2 = def->fx.eff_val2;
    r = fn_800B81C0(&b->side[tside].monster[tmon], value, value2);
    if (value2 != 0 && r > 0) {
        if (side != tside) {
            fn_800BA328(side, 0xFA);
        }
        for (k = 4; k < 8; k++) {
            if (value & (1 << k)) {
                fn_800AE1F0(k + 3, fn_800AE52C(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
            }
        }
    }
}

/* @fn fn_800B5918 */
s32 fn_800B5918(s32 side, s32 mon, s32 mask)
{
    s32 mask2;
    s32 tside;
    s32 tmon;

    mask2 = lbl_801BF7E0.unk3E8;
    if (effect_slot_status(lbl_801BF7E0.unk3F0) != 0) {
        fn_800B9A90(3, side, mon);
        return 0;
    }
    while (fn_800AE47C(&mask, &tside, &tmon) != 0) {
        fn_800B581C(side, mon, tside, tmon);
    }
    while (fn_800AE47C(&mask2, &tside, &tmon) != 0) {
        fn_800AE1F0(0, fn_800AE52C(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    return 1;
}

/* @fn fn_800B581C */
void fn_800B581C(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleSide* tsd;
    BattleMonster* tm;
    const MonsterDef* def;
    ArmySlot* as;
    ArmySlotMonster* o;
    MonsterStats* st;
    MonsterRoster* roster;
    u32 heal;


    tsd = &lbl_801BF7E0.side[tside];
    as = fn_800A67E8(tside, tsd->army_slot);
    tm = &tsd->monster[tmon];
    o = tm->slot;
    st = &o->stats;
    def = o->def;
    roster = o->roster;
    heal = (u32) st->hp_max >> 1;
    if (st->hp == 0) {
        fn_800B81C0(tm, 8, 0);
        fn_800AE1F0(6, fn_800AE52C(tside, tmon), heal, 0x14, 0xA, 0xA, 0xA);
        fn_800A5CFC(0, tside, as->marshal_def, as->marshal_rec, (u8*) &as->marshal, def, roster, st);
        st->hp = EFFECT_MIN((s32) heal, st->hp_max);
        fn_800BA328(side, 500);
    }
}

/* @fn fn_800B5730 */
s32 fn_800B5730(s32 side, s32 mon, s32 mask)
{
    s32 mask2;
    s32 tside;
    s32 tmon;

    mask2 = lbl_801BF7E0.unk3E8;
    if (effect_slot_status(lbl_801BF7E0.unk3F0) != 0) {
        fn_800B9A90(3, side, mon);
        return 0;
    }
    while (fn_800AE47C(&mask, &tside, &tmon) != 0) {
        fn_800B56B0(side, mon, tside, tmon);
    }
    while (fn_800AE47C(&mask2, &tside, &tmon) != 0) {
        fn_800AE1F0(0, fn_800AE52C(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    return 1;
}

/* @fn fn_800B55C4 */
s32 fn_800B55C4(s32 side, s32 mon, s32 mask)
{
    s32 mask2;
    s32 tside;
    s32 tmon;

    mask2 = lbl_801BF7E0.unk3E8;
    if (effect_slot_status(lbl_801BF7E0.unk3F0) != 0) {
        fn_800B9A90(3, side, mon);
        return 0;
    }
    while (fn_800AE47C(&mask, &tside, &tmon) != 0) {
        fn_800B5544(side, mon, tside, tmon);
    }
    while (fn_800AE47C(&mask2, &tside, &tmon) != 0) {
        fn_800AE1F0(0, fn_800AE52C(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    return 1;
}

/* @fn fn_800B5458 */
s32 fn_800B5458(s32 side, s32 mon, s32 mask)
{
    s32 mask2;
    s32 tside;
    s32 tmon;

    mask2 = lbl_801BF7E0.unk3E8;
    if (effect_slot_status(lbl_801BF7E0.unk3F0) != 0) {
        fn_800B9A90(3, side, mon);
        return 0;
    }
    while (fn_800AE47C(&mask, &tside, &tmon) != 0) {
        fn_800B53D8(side, mon, tside, tmon);
    }
    while (fn_800AE47C(&mask2, &tside, &tmon) != 0) {
        fn_800AE1F0(0, fn_800AE52C(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    return 1;
}

/* @fn fn_800B56B0 */
void fn_800B56B0(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleState* b = &lbl_801BF7E0;
    ArmySlotMonster* ts;
    const MonsterDef* def;
    s32 v;

    def = b->side[side].monster[mon].slot->def;
    ts = b->side[tside].monster[tmon].slot;

    if (def->fx.eff_up != 0) {
        ts->stats.atk = EFFECT_MIN(ts->stats.atk + def->fx.eff_val, 9999);
        return;
    }
    v = ts->stats.atk - def->fx.eff_val;
    ts->stats.atk = EFFECT_MAX0(v);
}

/* @fn fn_800B5544 */
void fn_800B5544(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleState* b = &lbl_801BF7E0;
    const MonsterDef* def;
    MonsterStats* ts;

    def = b->side[side].monster[mon].slot->def;
    ts = &b->side[tside].monster[tmon].slot->stats;

    if (def->fx.eff_up != 0) {
        ts->unk4 = EFFECT_MAX(ts->unk4 - def->fx.eff_val, 1);
        return;
    }
    ts->unk4 = EFFECT_MIN(ts->unk4 + def->fx.eff_val, 0xFF);
}

/* @fn fn_800B53D8 */
void fn_800B53D8(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleState* b = &lbl_801BF7E0;
    const MonsterDef* def = b->side[side].monster[mon].slot->def;
    BattleMonster* tm = &b->side[tside].monster[tmon];
    s32 v;

    if (def->fx.eff_up != 0) {
        tm->energy = EFFECT_MIN(tm->energy + def->fx.eff_val, 12);
        return;
    }
    v = tm->energy - def->fx.eff_val;
    tm->energy = EFFECT_MAX0(v);
}

/* @fn fn_800B52E4 */
s32 fn_800B52E4(s32 side, s32 mon, s32 mask)
{
    BattleState* b = &lbl_801BF7E0;
    s32 mask2;
    s32 tside;
    s32 tmon;

    mask2 = b->unk3E8;
    if (effect_slot_status(b->unk3F0) != 0) {
        fn_800B99B0(side, mon, b->skill_slot);
        return 0;
    }
    while (fn_800AE47C(&mask, &tside, &tmon) != 0) {
        fn_800B51C0(side, mon, tside, tmon);
    }
    while (fn_800AE47C(&mask2, &tside, &tmon) != 0) {
        fn_800AE1F0(0, fn_800AE52C(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    return 1;
}

/* @fn fn_800B51C0 */
void fn_800B51C0(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleState* b = &lbl_801BF7E0;
    BattleMonster* am = &b->side[side].monster[mon];
    BattleMonster* tm;
    MonsterStats* o;
    const SkillDef* sk;
    s32 heal;

    sk = fn_800A5660(am->slot->stats.skill[b->skill_slot].id);
    tm = &b->side[tside].monster[tmon];
    o = &tm->slot->stats;
    heal = (o->hp_max * sk->value) / 100;
    if (sk->category >= 5 && sk->category <= 9) {
        heal += am->power;
    }
    fn_800AE1F0(6, fn_800AE52C(tside, tmon), heal, 0x14, 0xA, 0xA, 0xA);
    o->hp = EFFECT_MIN(o->hp + heal, o->hp_max);
    if (sk->sub_effect != 0) {
        fn_800B81C0(tm, 8, 0);
    }
}

/* @fn fn_800B50CC */
s32 fn_800B50CC(s32 side, s32 mon, s32 mask)
{
    BattleState* b = &lbl_801BF7E0;
    s32 mask2;
    s32 tside;
    s32 tmon;

    mask2 = b->unk3E8;
    if (effect_slot_status(b->unk3F0) != 0) {
        fn_800B99B0(side, mon, b->skill_slot);
        return 0;
    }
    while (fn_800AE47C(&mask, &tside, &tmon) != 0) {
        fn_800B4F7C(side, mon, tside, tmon);
    }
    while (fn_800AE47C(&mask2, &tside, &tmon) != 0) {
        fn_800AE1F0(0, fn_800AE52C(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    return 1;
}

/* @fn fn_800B4F7C */
void fn_800B4F7C(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleState* b = &lbl_801BF7E0;
    BattleMonster* am = &b->side[side].monster[mon];
    BattleSide* tsd;
    const MonsterDef* def;
    MonsterStats* st;
    const SkillDef* sk;
    BattleMonster* tm;
    MonsterRoster* roster;
    ArmySlot* as;
    ArmySlotMonster* o;
    u32 heal;

    sk = fn_800A5660(am->slot->stats.skill[b->skill_slot].id);
    tsd = &b->side[tside];
    as = fn_800A67E8(tside, tsd->army_slot);
    tm = &tsd->monster[tmon];
    o = tm->slot;
    def = o->def;
    st = &o->stats;
    roster = o->roster;
    heal = (u32) st->hp_max >> 1;
    if (st->hp == 0) {
        if (sk->category >= 5 && sk->category <= 9) {
            heal += am->power;
        }
        fn_800B81C0(tm, 8, 0);
        fn_800AE1F0(6, fn_800AE52C(tside, tmon), heal, 0x14, 0xA, 0xA, 0xA);
        fn_800A5CFC(0, tside, as->marshal_def, as->marshal_rec, (u8*) &as->marshal, def, roster, st);
        st->hp = EFFECT_MIN((s32) heal, st->hp_max);
        fn_800BA328(side, 500);
    }
}

/* @fn fn_800B4E44 */
s32 fn_800B4E44(s32 side, s32 mon, s32 mask)
{
    BattleState* b = &lbl_801BF7E0;
    s32 mask_copy;
    s32 mask2;
    s32 tside;
    s32 tmon;
    s32 r;

    mask_copy = mask;
    mask2 = b->unk3E8;
    if (effect_slot_status(b->unk3F0) != 0) {
        r = effect_slot_result(b->unk3F0);
        while (fn_800AE47C(&mask_copy, &tside, &tmon) != 0) {
            fn_800B3C00(tside, tmon, r);
        }
        fn_800B99B0(side, mon, b->skill_slot);
        return 0;
    }
    while (fn_800AE47C(&mask, &tside, &tmon) != 0) {
        fn_800B4A40(side, mon, tside, tmon);
    }
    while (fn_800AE47C(&mask2, &tside, &tmon) != 0) {
        fn_800AE1F0(0, fn_800AE52C(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    return 1;
}

/* @fn fn_800B4A40 */
void fn_800B4A40(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleState* b = &lbl_801BF7E0;
    BattleMonster* am = &b->side[side].monster[mon];
    ArmySlotMonster* as = am->slot;
    MonsterStats* st = &as->stats;
    BattleMonster* tm;
    MonsterStats* ts;
    const SkillDef* sk;
    s32 power;
    s32 dmg;
    s32 mask;
    s32 hi;
    s32 lo;
    s32 v;
    u16 rating;
    s32 alive;
    s32 r;
    s32 share;
    s32 k;

    sk = fn_800A5660(st->skill[b->skill_slot].id);
    power = sk->value;
    mask = 0;
    tm = &b->side[tside].monster[tmon];
    ts = &tm->slot->stats;
    if (sk->category >= 5 && sk->category <= 9) {
        power += am->power;
    }
    if (EFFECT_MAX0(power) < 0x2EE0) {
        dmg = EFFECT_MAX0(power);
    } else {
        dmg = 0x2EE0;
    }
    dmg = dmg / 10 + (dmg * ((s32) (201.0f * ((f32) HSD_Rand() / 65536.0f)) - 100)) / 10000;
    if (dmg < 0) {
        dmg = 0;
    }
    switch (sk->sub_effect) {
    case 0:
        v = sk->value2;
        hi = v >> 8;
        lo = v & 0xFF;
        r = fn_800B81C0(tm, hi, lo);
        if (lo != 0 && r > 0) {
            if (side != tside) {
                fn_800BA328(side, 0xFA);
            }
            if (hi >= 4) {
                mask |= 1 << hi;
            }
        }
        break;
    case 6:
        v = tm->energy - sk->value2;
        tm->energy = EFFECT_MAX0(v);
        break;
    }
    if ((tm->flags29 >> 3) & 1) {
        dmg = dmg / 2;
    }
    fn_800AE1F0(4, fn_800AE52C(tside, tmon), dmg, 0x14, 0xA, 0xA, 0xA);
    v = ts->hp - dmg;
    ts->hp = EFFECT_MAX0(v);
    fn_800BA328(side, dmg);
    if (ts->hp == 0) {
        rating = ts->rating;
        alive = 0;
        for (k = 0; k < 3; k++) {
            if (fn_800B799C(side, k) != 0) {
                alive++;
            }
        }
        share = GAME_DIV((s32) rating, alive);
        if (st->level >= ts->level) {
            fn_800BA474(side, mon, 4);
        } else {
            fn_800BA474(side, mon, 8);
        }
        for (k = 0; k < 3; k++) {
            if (fn_800B799C(side, k) != 0) {
                fn_800BA474(side, k, share);
            }
        }
        fn_800BA328(side, (ts->rating * (tm->energy * 10 + 100)) / 100);
        if (ts->rating > st->rating) {
            fn_800BA328(side, (ts->rating - st->rating) * 10);
        }
        fn_800BA728(side, mon, 1, 1);
        fn_800BA728(tside, tmon, 0, -1);
        fn_800C0F48(tside, tmon, 4);
    } else {
        fn_800C0F48(tside, tmon, 2);
    }
    for (k = 4; k < 8; k++) {
        if (mask & (1 << k)) {
            fn_800AE1F0(k + 3, fn_800AE52C(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
        }
    }
}

/* @fn fn_800B494C */
s32 fn_800B494C(s32 side, s32 mon, s32 mask)
{
    BattleState* b = &lbl_801BF7E0;
    s32 mask2;
    s32 tside;
    s32 tmon;

    mask2 = b->unk3E8;
    if (effect_slot_status(b->unk3F0) != 0) {
        fn_800B99B0(side, mon, b->skill_slot);
        return 0;
    }
    while (fn_800AE47C(&mask, &tside, &tmon) != 0) {
        fn_800B4854(side, mon, tside, tmon);
    }
    while (fn_800AE47C(&mask2, &tside, &tmon) != 0) {
        fn_800AE1F0(0, fn_800AE52C(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    return 1;
}

/* @fn fn_800B4854 */
void fn_800B4854(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleState* b = &lbl_801BF7E0;
    const SkillDef* sk;
    s32 value;
    s32 value2;
    s32 k;
    s32 r;

    sk = fn_800A5660(b->side[side].monster[mon].slot->stats.skill[b->skill_slot].id);
    value = sk->value;
    value2 = sk->value2;
    r = fn_800B81C0(&b->side[tside].monster[tmon], value, value2);
    if (value2 != 0 && r > 0) {
        if (side != tside) {
            fn_800BA328(side, 0xFA);
        }
        for (k = 4; k < 8; k++) {
            if (value & (1 << k)) {
                fn_800AE1F0(k + 3, fn_800AE52C(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
            }
        }
    }
}

/* @fn fn_800B4760 */
s32 fn_800B4760(s32 side, s32 mon, s32 mask)
{
    BattleState* b = &lbl_801BF7E0;
    s32 mask2;
    s32 tside;
    s32 tmon;

    mask2 = b->unk3E8;
    if (effect_slot_status(b->unk3F0) != 0) {
        fn_800B99B0(side, mon, b->skill_slot);
        return 0;
    }
    while (fn_800AE47C(&mask, &tside, &tmon) != 0) {
        fn_800B44E4(side, mon, tside, tmon);
    }
    while (fn_800AE47C(&mask2, &tside, &tmon) != 0) {
        fn_800AE1F0(0, fn_800AE52C(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    return 1;
}

/* @fn fn_800B44E4 */
void fn_800B44E4(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleMonster* am;
    BattleMonster* tm;
    ArmySlotMonster* ts;
    s32 k;
    BattleSide* sd;
    s32 power;
    s32 mask;
    BattleState* b;
    const SkillDef* sk;


    b = &lbl_801BF7E0;
    sd = &b->side[side];
    am = &sd->monster[mon];

    sk = fn_800A5660(am->slot->stats.skill[b->skill_slot].id);
    power = sk->value;
    mask = 0;
    tm = &b->side[tside].monster[tmon];
    ts = tm->slot;
    if (sk->category >= 5 && sk->category <= 9) {
        power += am->power;
    }
    switch (sk->sub_effect) {
    case 0: {
        s32 v = sk->value2;
        s32 hi = v >> 8;
        s32 lo = v & 0xFF;

        s32 r = fn_800B81C0(tm, hi, lo);

        if (lo != 0 && r > 0) {
            if (side != tside) {
                fn_800BA328(side, 0xFA);
            }
            if (hi >= 4) {
                mask |= 1 << hi;
            }
        }
        break;
    }
    case 5:
        for (k = 1; k <= 2; k++) {
            s32 x = (mon + k) % 3;

            if (fn_800B799C(side, x) != 0) {
                ArmySlotMonster* o = sd->monster[x].slot;
                s32 amount = (o->stats.hp * sk->value2) / 100;
                s32 v;

                power += amount / 2;
                fn_800AE1F0(4, fn_800AE52C(side, x), amount, 0x14, 0xA, 0xA, 0xA);
                v = o->stats.hp - amount;
                o->stats.hp = v & ((-v & ~v) >> 31);
            }
        }
        break;
    case 6:
        tm->energy = EFFECT_MIN(tm->energy + sk->value2, 12);
        break;
    }
    ts->stats.atk = EFFECT_MIN(ts->stats.atk + power, 9999);
    for (k = 4; k < 8; k++) {
        if (mask & (1 << k)) {
            fn_800AE1F0(k + 3, fn_800AE52C(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
        }
    }
}

/* @fn fn_800B43F0 */
s32 fn_800B43F0(s32 side, s32 mon, s32 mask)
{
    BattleState* b = &lbl_801BF7E0;
    s32 mask2;
    s32 tside;
    s32 tmon;

    mask2 = b->unk3E8;
    if (effect_slot_status(b->unk3F0) != 0) {
        fn_800B99B0(side, mon, b->skill_slot);
        return 0;
    }
    while (fn_800AE47C(&mask, &tside, &tmon) != 0) {
        fn_800B4308(side, mon, tside, tmon);
    }
    while (fn_800AE47C(&mask2, &tside, &tmon) != 0) {
        fn_800AE1F0(0, fn_800AE52C(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    return 1;
}

/* @fn fn_800B4308 */
void fn_800B4308(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleState* b = &lbl_801BF7E0;
    BattleMonster* am = &b->side[side].monster[mon];
    ArmySlotMonster* ts;
    const SkillDef* sk;
    s32 v;
    BattleMonster* tm;
    s32 power;

    sk = fn_800A5660(am->slot->stats.skill[b->skill_slot].id);
    power = sk->value;
    tm = &b->side[tside].monster[tmon];
    ts = tm->slot;
    if (sk->category >= 5 && sk->category <= 9) {
        power += am->power;
    }
    v = ts->stats.atk - power;
    ts->stats.atk = v & ((-v & ~v) >> 31);
    v = tm->energy - sk->value2;
    tm->energy = v & ((-v & ~v) >> 31);
}

/* @fn fn_800B4264 */
s32 fn_800B4264(s32 side, s32 arg, s32 mon)
{
    BattleState* b = &lbl_801BF7E0;
    s32 r;

    if (effect_slot_status(b->unk3F0) != 0) {
        r = effect_slot_result(b->unk3F0);
        fn_800B99B0(side, arg, b->skill_slot);
        if (r == 1) {
            fn_800B40A8(side, mon);
            effect_slot_set_pause(b->unk3F0, 1);
            return 1;
        }
        return 0;
    }
    fn_800B40A8(side, mon);
    return 1;
}

/* @fn fn_800B3FF8 */
s32 fn_800B3FF8(s32 side, s32 arg, s32 mon)
{
    BattleState* b = &lbl_801BF7E0;
    s32 r;

    if (effect_slot_status(b->unk3F0) != 0) {
        r = effect_slot_result(b->unk3F0);
        fn_800B99B0(side, arg, b->skill_slot);
        if (r == 1) {
            fn_800B3DB8(side, mon);
            return 1;
        }
        return 0;
    }
    fn_800B3DB8(side, mon);
    return 1;
}

/* @fn fn_800B40A8 */
void fn_800B40A8(int side, s32 mon)
{
    BattleState* b = &lbl_801BF7E0;
    BattleSide* sd = &b->side[side];
    BattleMonster* bm = &sd->monster[mon];
    ArmySlot* as;
    ArmySlotMonster* sm;
    s32 side2;
    s32 mon2;
    s32 mask;
    s32 bit;
    s32 id;
    s32 n;
    u32 sum;
    s32 a;

    as = fn_800A67E8(side, sd->army_slot);
    id = b->unk3F8;
    mask = b->unk3F4;
    sm = &sd->summon;
    bit = (1 << mon) << (side * 8);
    n = 0;
    sum = 0;
    while (fn_800AE47C(&mask, &side2, &mon2) != 0) {
        if (b->side[side2].monster[mon2].slot != NULL) {
            n++;
            sum += b->side[side2].monster[mon2].slot->stats.exp;
        }
        fn_800C0B00(&b->side[side2].monster[mon2], NULL);
        a = (mon2 == mon) ? 0x80 : 0;
        model_set_alpha(fn_800AE52C(side2, mon2), (u8) a);
    }
    if (n != 0) {
        sum = sum / (u32) n;
        sm->def = fn_800A58D4(id);
        sm->roster = fn_800A6C94(side, id);
        fn_800A66F4(1, sm->def, sm->roster);
        fn_800A63AC((u16) sum, sm->def, sm->roster);
        fn_800A5CFC(1, side, as->marshal_def, as->marshal_rec, (u8*) &as->marshal, sm->def, sm->roster, &sm->stats);
        sm->id = id;
        fn_800C0B00(bm, sm);
        fn_800A74C4(side, id, 1);
        sd->unkD5 = b->unk3F4 >> (side * 8);
        sd->unkD6 = mon;
        fn_800C0CF4(0xA, bit);
        fn_800C1BC0(4);
        fn_800C13C4(4);
    }
}

/* @fn fn_800B3DB8 */
void fn_800B3DB8(int side, s32 mon)
{
    BattleState* b = &lbl_801BF7E0;
    BattleSide* sd = &b->side[side];
    BattleMonster* bm = &sd->monster[mon];
    ArmySlot* as;
    ArmySlotMonster* sm;
    s32 side2;
    s32 mon2;
    s32 mask;
    s32 bit;
    s32 id;
    s32 n;
    u32 sum;
    s32 a;

    as = fn_800A67E8(side, sd->army_slot);
    mask = 0xFF << (side * 8);
    sm = &sd->summon;
    bit = (1 << mon) << (side * 8);
    id = b->unk3F4;
    n = 0;
    sum = 0;
    while (fn_800AE47C(&mask, &side2, &mon2) != 0) {
        if (b->side[side2].monster[mon2].slot != NULL) {
            n++;
            sum += b->side[side2].monster[mon2].slot->stats.exp;
        }
        fn_800C0B00(&b->side[side2].monster[mon2], NULL);
        a = (mon2 == mon) ? 0x80 : 0;
        model_set_alpha(fn_800AE52C(side2, mon2), (u8) a);
    }
    if (n != 0) {
        b->arena = (side == 0) ? 0x11 : 0xE;
        if (b->side[side ^ 1].monster[mon].slot != NULL) {
            if (b->side[side ^ 1].monster[mon].slot->id >= 0xA1 && b->side[side ^ 1].monster[mon].slot->id <= 0xA3) {
                b->arena = 0x12;
                b->side[side ^ 1].monster[mon].slot->id = b->side[side ^ 1].monster[mon].slot->id + 0x13;
                b->side[side ^ 1].monster[mon].slot->def = fn_800A58D4(b->side[side ^ 1].monster[mon].slot->id);
                id += 0x13;
            }
        }
        dbg_var_set(3, b->arena);
        fn_800A7124(7);
        sum = sum / (u32) n;
        sm->def = fn_800A58D4(id);
        sm->roster = fn_800A6C94(side, id);
        fn_800A66F4(1, sm->def, sm->roster);
        fn_800A63AC((u16) sum, sm->def, sm->roster);
        fn_800A5CFC(1, side, as->marshal_def, as->marshal_rec, (u8*) &as->marshal, sm->def, sm->roster, &sm->stats);
        sm->id = id;
        fn_800C0B00(bm, sm);
        fn_800A74C4(side, id, 1);
        sd->unkD5 = 0xFF;
        sd->unkD6 = mon;
        fn_800C0CF4(0xA, bit);
        fn_800C1BC0(4);
        fn_800C13C4(4);
    }
}

/* @fn fn_800B3C00 */
void fn_800B3C00(s32 side, s32 mon, s32 mode)
{
    s32 model;
    s32 state;
    s32 set;
    s32 dir;
    f32 frame;
    s32 r;

    model = fn_800AE52C(side, mon);
    state = fn_80096C38(model);
    set = model_get_set(model, 1);
    dir = model_get_dir(model);
    frame = fn_800964C4(model);
    if ((u32) (mode - 1) <= 1 || mode == 3) {
        if (state == 2) {
            if (mode == 3) {
                if (dir == 1 && frame >= 11.0f) {
                    r = 0;
                    if (frame >= 16.0f) {
                        r = 1;
                    } else if ((s32) (5.0f * ((f32) HSD_Rand() / 65536.0f)) == 0) {
                        r = 1;
                    }
                    if (r != 0) {
                        fn_80096418(model, frame - 2.0f);
                    }
                }
            } else {
                fn_80096B14(model, 2);
            }
        } else {
            if (set >= 0) {
                fn_80096B14(model, 2);
            } else {
                model_play_anim(model, 2);
            }
        }
    } else if (mode == 4 && state == 2) {
        fn_8009660C(model, 0.0f);
        if (set >= 0) {
            fn_80096978(model);
        } else {
            model_cross_fade(model, 0, 0x10);
        }
        fn_8009660C(model, 0.5f);
    }
}

/* @fn fn_800B3AB0 */
void fn_800B3AB0(s32 side, s32 mon, f32 t)
{
    BattleState* b = &lbl_801BF7E0;
    s32 model;
    s32 id;

    model = fn_800AE52C(side, mon);
    id = model_get_index(model);
    {
        Vec dir;
        Vec rot;
        Vec v = { 0.0f, 0.0f, 0.0f };
        f32 s;

        v.z = (side == 0) ? -1.0f : 1.0f;
        dir = v;
        if ((id >= 0xA1 && id <= 0xA3) || (id >= 0xB4 && id <= 0xB6)) {
            return;
        }
        s = fn_800A99F4((s32) (16384.0f * t));
        dir.x = b->look_dir.x * s + dir.x * (1.0f - s);
        dir.y = b->look_dir.y * s + dir.y * (1.0f - s);
        dir.z = b->look_dir.z * s + dir.z * (1.0f - s);
        math_dir_to_euler(&dir, &rot);
        model_set_rot(model, &rot);
    }
}

/* @fn fn_800B3958 */
void fn_800B3958(s32 side_a, s32 mon_a, s32 side_b, s32 mon_b)
{
    BattleState* b = &lbl_801BF7E0;
    const MonsterDef* def = b->side[side_a].monster[mon_a].slot->def;
    s32 model;
    s32 frame;
    s32 i;

    model = fn_800AE52C(side_a, mon_a);
    if (model_is_loaded(model) != 0 && fn_80096C38(model) == 1 && def->anim_win[0][0] < def->anim_win[0][1]
        && def->anim_win[1][0] < def->anim_win[1][1]) {
        frame = (s32) fn_800964C4(model);
        for (i = 0; i < 2; i++) {
            if (def->anim_win[i][0] <= frame && def->anim_win[i][1] >= frame) {
                f32 t = (f32) (frame - def->anim_win[i][0]) / (f32) (def->anim_win[i][1] - def->anim_win[i][0]);

                if (i != 0) {
                    t = 1.0f - t;
                }
                fn_800B3808(side_a, mon_a, side_b, mon_b, t);
                return;
            }
        }
    }
}

/* @fn fn_800B3808 */
void fn_800B3808(s32 side_a, s32 mon_a, s32 side_b, s32 mon_b, f32 t)
{
    BattleState* b = &lbl_801BF7E0;
    Vec pos;
    Vec pos_a;
    Vec pos_b;
    Vec rot;
    Vec v;

    math_dir_to_euler(&b->look_dir, &rot);
    rot.y += 3.1415927f;
    if (fn_800AD378(side_a, mon_a, &pos) != 0 && fn_800AD20C(side_a, mon_a, NULL, &pos_a) != 0
        && fn_800AD20C(side_b, mon_b, &rot, &pos_b) != 0) {
        pos_b.y = 0.0f;
        pos_a.y = 0.0f;
        PSVECSubtract(&pos_b, &pos_a, &v);
        PSVECNormalize(&v, &v);
        PSVECScale(&v, &v, PSVECDistance(&pos_b, &pos_a) - 40.0f);
        pos.x += v.x * t;
        pos.y += v.y * t;
        pos.z += v.z * t;
        model_set_pos(fn_800AE52C(side_a, mon_a), &pos);
    }
}

/* @fn fn_800B3760 */
void fn_800B3760(void)
{
    BattleState* b = &lbl_801BF7E0;

    if (!b->fl.init_done) {
        fn_800C13C4(4);
        b->fl.init_done = 1;
        b->fl.go_pending = 0;
        b->fl.wait_load = 1;
    }
    if (!b->fl.go_done && b->fl.go_pending) {
        fn_800C10B4();
        fn_800B9698(0, 1, 0);
        b->fl.go_done = 1;
    }
    fn_800B36EC();
}

/* @fn fn_800B36EC */
void fn_800B36EC(void)
{
    s32 fade = 1;
    s32 side;
    s32 mon;

    for (side = 0; side < BATTLE_SIDES; side++) {
        for (mon = 0; mon < BATTLE_MONSTERS; mon++) {
            if (fn_800B3494(side, mon, fade) != 0) {
                fade = 0;
            }
        }
    }
}

/* @fn fn_800B3494 */
s32 fn_800B3494(s32 side, s32 mon, s32 fade)
{
    /* Tint of the model while a status effect is active, indexed by BattleMonster status (8 entries of 5 bytes): the blend
       mode of model_set_color_b and an RGB colour scaled by BattleState.hud_dim / 128. A function-local static (its place in .rodata is
       the parse position of this function). */
    static const BattleStatusTint battle_status_tint[8] = {
        { 0x01, { 0x80, 0x80, 0x80 }, 0x00 },
        { 0x01, { 0x00, 0x00, 0x80 }, 0x00 },
        { 0x01, { 0x00, 0x00, 0x80 }, 0x00 },
        { 0x01, { 0x00, 0x00, 0x80 }, 0x00 },
        { 0x01, { 0x00, 0x80, 0x00 }, 0x00 },
        { 0x01, { 0x80, 0x80, 0x00 }, 0x00 },
        { 0x03, { 0xFF, 0xFF, 0xFF }, 0x00 },
        { 0x02, { 0x80, 0x80, 0x80 }, 0x00 },
    };
    BattleState* b = &lbl_801BF7E0;
    BattleMonster* m = &b->side[side].monster[mon];
    GXColor c;
    const BattleStatusTint* t;
    const u8* rgb;
    s32 model;
    s32 alpha;
    s32 ret;
    s32 tint;
    s32 a;
    s32 v;
    u8 sa;
    u8 sb;

    model = fn_800AE52C(side, mon);
    alpha = model_get_alpha(model);
    v = 0;
    if (alpha > 0 && alpha < 0x80) {
        v = 1;
    }
    tint = -1;
    ret = v != 0;
    if (fade_is_active(0) != 0) {
        fade = 0;
    }
    if (fn_800B799C(side, mon) != 0) {
        if (fade != 0 && model_is_visible(model) != 0) {
            if (alpha < 0x80) {
                model_set_alpha(model, (u8) EFFECT_MIN(alpha + 8, 0x80));
                ret = 1;
            }
            model_set_dir(model, 1);
        }
    } else {
        if (fade != 0 && model_is_visible(model) != 0) {
            if (alpha > 0) {
                a = alpha - 8;
                model_set_alpha(model, (u8) (a & ((-a & ~a) >> 31)));
                ret = 1;
            } else {
                model_set_dir(model, 0);
            }
        }
        return ret;
    }
    sa = m->status_a;
    if ((sa >> 4) & 0xF) {
        tint = 0;
    } else if ((sa >> 3) & 1) {
        tint = 1;
    } else if ((sa >> 2) & 1) {
        tint = 2;
    } else if ((sa >> 1) & 1) {
        tint = 3;
    }
    sb = m->status_b;
    if ((sb >> 4) & 0xF) {
        tint = 4;
    } else if ((sb >> 3) & 1) {
        tint = 5;
    } else if ((sb >> 2) & 1) {
        tint = 6;
    } else if ((sb >> 1) & 1) {
        tint = 7;
    }
    if (tint >= 0) {
        t = &battle_status_tint[tint];
        rgb = t->rgb;
        c.r = (rgb[0] * b->hud_dim) / 128;
        c.g = (rgb[1] * b->hud_dim) / 128;
        c.b = (rgb[2] * b->hud_dim) / 128;
        model_set_color_b(model, t->blend, &c);
    } else {
        model_set_color_b(model, 4, NULL);
    }
    return ret;
}

/* @fn fn_800B3080 */
void fn_800B3080(void)
{
    BattleState* b = &lbl_801BF7E0;
    s32 y1;
    s32 scene;
    MtxPtr view;
    TextBlock* block;
    Vec pos;
    s32 mask;
    s32 side;
    s32 mon;
    s32 mask2;
    s32 side2;
    s32 mon2;

    scene = sys_scene_get(-1);

    y1 = 0x18 - ((s32) (lbl_801BF7E0.hud_408 << 7) / 128);
    if (scene == 8) {
        if (fn_800C2330() == 0) {
            fn_800B03E8(0, 6, 0, 0x80, 16.0f, 16.0f, 192.0f, 117.0f);
            fn_800B03E8(0, 6, 0, 0x80, 432.0f, 347.0f, 192.0f, 117.0f);
        }
    } else {
        if (b->phase >= 0x13 && b->phase <= 0x16) {
            view = HSD_CObjGetViewingMtxPtrDirect(cam_get_cobj(0));
            mask = b->unk3F4;
            while (fn_800AE47C(&mask, &side, &mon) != 0) {
                if (model_get_center(fn_800AE52C(side, mon), &pos) != 0 && math_world_to_view(&pos, view, &pos, NULL) != 0) {
                    fn_800B2ACC(mon, (s32) (633.0f * pos.x / -pos.z), (s32) (633.0f * pos.y / pos.z), (u8) ((b->hud_dim * 3) / 4));
#ifdef TARGET_PC
                    /* the mouse clicks a target marker (port/src/port_mouse_ui.c) */
                    port_battle_marker_note(side, mon, (s32) (633.0f * pos.x / -pos.z), (s32) (633.0f * pos.y / pos.z));
#endif
                }
            }
        }
        mask2 = b->unk3DC;
        if (fn_800AE47C(&mask2, &side2, &mon2) != 0 && b->side[side2].monster[mon2].slot != NULL) {
            block = (TextBlock*) game_arena_base;
            fn_800AAED8(block);
            if (b->hud_40C != 0) {
                fn_800B2CEC(block, side2, mon2, 0, 0, b->hud_40C);
            }
            if (b->hud_40D != 0) {
                fn_800B2CEC(block, side2, mon2, 1, 1, b->hud_40D);
            }
            if (b->hud_40F != 0) {
                fn_800B2CEC(block, side2, mon2, 3, 0, b->hud_40F);
                fn_800B2CEC(block, side2, mon2, 2, 1, (u8) (0x80 - b->hud_40F));
            } else if (b->hud_40E != 0) {
                fn_800B2CEC(block, side2, mon2, 2, 1, b->hud_40E);
            }
            fn_800AA4FC(block, 0x1D0, 0x80, 0, 1);
        }
        if (b->hud_40E != 0 || b->hud_40F != 0) {
            fn_800AF4E0(b->hud_40E, b->hud_40F);
        }
        if (b->unk412 != 0) {
            fn_800AEEF0(b->unk412);
        }
        if (b->hud_407 != 0) {
            fn_800B2520(0xE0, 0x178, 0, 0, b->hud_407);
            fn_800B2520(0x10, 0x178, 0, 1, b->hud_407);
            fn_800B2520(0x1B0, 0x178, 0, 2, b->hud_407);
            fn_800B2520(0xE0, y1, 1, 0, b->hud_407);
            fn_800B2520(0x10, y1, 1, 1, b->hud_407);
            fn_800B2520(0x1B0, y1, 1, 2, b->hud_407);
        }
        if (b->hud_40A != 0) {
            fn_800B1C28(0xE0, 0x54, 0, b->hud_40A);
            fn_800B1200(0xE0, 0x100, 0, 0, b->hud_40A);
            fn_800B1200(0x10, 0x100, 0, 1, b->hud_40A);
            fn_800B1200(0x1B0, 0x100, 0, 2, b->hud_40A);
        }
        if (b->hud_40B != 0) {
            fn_800B0F58(0xA0, 0x9C, b->hud_40B);
        }
        fn_800AA010(-1);
    }
}

/* @fn fn_800B2CEC */
void fn_800B2CEC(TextBlock* block, s32 side, s32 mon, s32 group, s32 page, u8 color)
{
    BattleState* b = &lbl_801BF7E0;
    s32 mask = 0;
    BattleMenuEntry* e = battle_menu[group].e;
    s32 i;


    switch (group) {
    case 0:
        if (fn_800B804C(side, mon) != 0) {
            s32 fl = fn_800B80CC(side, mon);

            mask |= 1;
            if (!(fl & 0x40)) {
                s32 a = fn_800B7ED4(side, mon, NULL);
                s32 c = fn_800B7BFC(side, mon, NULL);

                if (a != 0) {
                    mask |= 2;
                }
                if (c != 0) {
                    mask |= 4;
                }
                mask |= 0x70;
            }
            mask |= 8;
        }
        break;
    case 1: {
        ArmySlotMonster* slot = b->side[side].monster[mon].slot;
        MonsterStats* st = &slot->stats;
        s32 avail;
        s32 extra;

        avail = fn_800B7BFC(side, mon, &extra);
        for (i = 0; i < 3; i++) {
            s32 id = st->skill[i].id;
            const SkillDef* sk = fn_800A5660(id);
            s32 n;

            if (sk != NULL && ((1 << i) & (avail | extra)) != 0) {
                if (avail & (1 << i)) {
                    mask |= 1 << i;
                }
                if (sk->max_uses != 0) {
                    n = fn_80090D1C(0x28, lbl_801BF6F0[i], 0, "%d ", st->skill[i].uses);
                } else {
                    n = fn_80090D1C(0x28, lbl_801BF6F0[i], 0, "- ");
                }
                battle_menu[1].e[i].text = (n + fn_800911B8(0x28 - n, &lbl_801BF6F0[i][n], id + 0x552)) | 0x4000;
            } else {
                lbl_801BF6F0[i][0] = 0x8000;
                battle_menu[1].e[i].text = 0x8000;
            }
        }
        mask |= 1 << i;
        break;
    }
    case 2:
        for (i = 0; i < 7; i++, e++) {
            if (e->name != NULL) {
                if (e->kind == 0 && fn_800B79D8(b->unk3F4, battle_hud_slot[b->unk3F8]) != 0) {
                    mask |= 1 << i;
                }
                if (e->kind == 3 || e->kind == 1) {
                    mask |= 1 << i;
                }
            }
        }
        break;
    case 3:
        for (i = 0; i < 7; i++, e++) {
            if (e->name != NULL && e->kind == 1) {
                mask |= 1 << i;
            }
        }
        break;
    }
    for (i = 0; i < 7; i++) {
        battle_menu[group].e[i].enabled = (mask & (1 << i)) != 0;
        if (battle_menu[group].e[i].text & 0x4000) {
            fn_800AAE38(block, page, (battle_menu[group].e[i].text << 8) | i, battle_menu[group].e[i].name, battle_menu[group].e[i].kind, battle_menu[group].e[i].enabled, color);
        } else if (battle_menu[group].e[i].text & 0x1FFF) {
            fn_800AADB0(block, page, i, battle_menu[group].e[i].text, battle_menu[group].e[i].kind, battle_menu[group].e[i].enabled, color);
        } else {
            fn_800AAE38(block, page, i, NULL, battle_menu[group].e[i].kind, battle_menu[group].e[i].enabled, color);
        }
    }
}

/* @fn fn_800B2ACC */
s32 fn_800B2ACC(s32 frame, s32 x, s32 y, s32 alpha)
{
    TplDescriptor* desc;
    TplImage* img;
    HudQuad2Prim prim;

    desc = asset_get_image(0, 0, 8);
    if (frame < 0 || frame >= 3) {
        return 0;
    }
    if (desc == NULL) {
        return 0;
    }
    img = desc->image;
    prim.hdr.flags = 0x807;
    prim.hdr.tag = 0x48;
    prim.hdr.count_m1 = 1;
    prim.hdr.tex_layers = 0;
    prim.hdr.vtx_prog = 0x9D9DB;
#ifdef TARGET_PC
    prim.hdr.next = GFX_LINK_NULL; /* PC: 32-bit handle, see port/docs/prim-handles.md */
#else
    prim.hdr.next = NULL;
#endif
    prim_set_blend_mode(&prim.hdr, 0);
    prim_set_tex(&prim.hdr, (GameTexBuf*) desc, 0, 0, 0, 0, 0);
    prim_set_mtx(&prim.hdr, 2);
    {
        GXColor c = { 0x80, 0x80, 0x80, 0 };

        c.a = alpha;
        prim.color = c;
    }
    prim.uv0.u = (f32) (frame << 6) / (f32) img->width;
    prim.uv0.v = 0.0f;
    prim.uv1.u = (f32) ((frame + 1) << 6) / (f32) img->width;
    prim.uv1.v = 1.0f;
    prim.p0.x = (f32) (x - 0x20);
    prim.p0.y = (f32) (y - 0x20);
    prim.p0.z = 633.0f;
    prim.p1.x = (f32) (x + 0x20);
    prim.p1.y = (f32) (y + 0x20);
    prim.p1.z = 633.0f;
    gfx_draw_prim(&prim.hdr);
    return 1;
}

/* @fn fn_800B2520 */
void fn_800B2520(s32 x, s32 y, s32 side, s32 mon, u8 alpha)
{
    BattleState* b;
    ArmySlotMonster* slot;
    BattleMonster* m;

    b = &lbl_801BF7E0;
    m = &b->side[side].monster[mon];
    slot = m->slot;

    if (slot != NULL) {
        GXColor c2;
        GXColor c = { 0, 0x80, 0, 0 };
        f32 ratio;
        f32 bar;
        s32 mask;
        s32 count;
        s32 y2;
        u8 a2;
        s32 cx;
        s32 i;

        c.a = alpha;
        ratio = (f32) m->hp_shown / (f32) slot->stats.hp_max;
        c2 = c;
        mask = fn_800B80CC(side, mon);
        count = 0;
        y2 = y + (side == 0 ? -0x1C : 0x50);
        a2 = alpha;
        for (i = 0; i < 8; i++) {
            if (mask & (1 << i)) {
                count++;
            }
        }
        if (b->acting_latch & ((1 << mon) << (side * 8))) {
            fn_800B05FC(1, x + 4, y + 4, 0xB8, 0x48, alpha | 0x80800000, 1);
            if (count != 0) {
                a2 = (u8) ((alpha * (0x80 - b->unk412)) / 128);
                fn_800B05FC(1, x + 4, y2 + 4, count * 0x14 + 4, 0x14, a2 | 0x80800000, 1);
            }
        }
        fn_800ACB0C(1, (f32) x, (f32) y, 192.0f, 80.0f, alpha);
        if (count != 0) {
            cx = x;
            fn_800ACB0C(1, (f32) x, (f32) y2, (f32) (count * 0x14 + 0xC), 28.0f, a2);
            for (i = 0; i < 8; i++) {
                if (mask & (1 << i)) {
                    fn_800ABB84((b->icon_style < 0 ? 0x2C : 0x24) + i, (f32) (cx + 0x10), (f32) (y2 + 0xE), 20.0f, 20.0f, a2);
                    cx += 0x14;
                }
            }
        }
        BATTLE_NUM_C(0, (f32) (x + 0x4C), (f32) (y + 6), 18.0f, 22.0f, 8.0f, &c2, "%4d", m->hp_shown);
        BATTLE_NUM_A(0, (f32) (x + 0x78), (f32) (y + 8), 16.0f, 18.0f, 6.0f, alpha, "/%4d", slot->stats.hp_max);
        fn_800B0C74(side, mon, x + 8, y + 8, 0x40, 0x40, alpha);
        bar = EFFECT_MIN(EFFECT_MAX(ratio, 0.0f), 1.0f);
        fn_800B07F0(x + 0x54, y + 0x20, 0x48, 8, alpha | 0x800000, bar >= 1.0f ? 1 : 0, bar);
        fn_800ACB0C(2, (f32) (x + 0x50), (f32) (y + 0x1C), 80.0f, 16.0f, alpha);
        fn_800ABB84(0x20, (f32) (x + 0xA8), (f32) (y + 0x24), -1.0f, -1.0f, alpha);
        for (i = 0; i < m->energy; i++) {
            fn_800ABB84(0x38, (f32) (x + ((i % 6) + 5) * 0x10 + 8), (f32) (y + ((i / 6) + 3) * 0x10 + 4), 16.0f, 16.0f, alpha);
        }
    }
}

/* @fn fn_800B1C28 */
void fn_800B1C28(s32 x, s32 y, int side, u8 alpha)
{
    BattleState* b = &lbl_801BF7E0;
    BattleSide* sd = &b->side[side];
    ArmySlot* slot;
    Formation* f;

    slot = fn_800A67E8(side, sd->army_slot);
    f = fn_800A6A88(side, slot->id & 0xF);
    if (f != NULL) {
        MarshalRec* now;
        MarshalRec* before;
        GXColor ca2;
        GXColor cb2;
        GXColor cc2;
        GXColor cd2;
        u16 codes[0x100];
        f32 w;
        f32 h;
        f32 sx;
        f32 spacing;
        f32 gap;
        int n;
        s32 i;
        GXColor ca = { 0, 0, 0x30, 0 };
        GXColor cb = { 0x80, 0x80, 0x80, 0 };
        GXColor cc = { 0x40, 0x80, 0x80, 0 };
        GXColor cd = { 0x80, 0x40, 0x40, 0 };

        now = &sd->marshal;
        ca.a = alpha;
        cb.a = alpha;
        cc.a = alpha;
        cd.a = alpha;
        ca2 = ca;
        cb2 = cb;
        cc2 = cc;
        cd2 = cd;
        before = slot->marshal_rec;
        n = fn_800911B8(0x100, codes, f->marshal + 0x172);
        sx = h = 24.0f;
        spacing = 0.0f;
        w = (f32) (n * 0x14 + 4);
        fn_80091250(n, codes, &w, &h, sx, -1.0f, spacing);
        if (w > 172.0f) {
            f32 k = 172.0f / w;

            w = 172.0f;
            sx *= k;
            spacing *= k;
        }
        fn_800ACB0C(1, (f32) x, (f32) y, 192.0f, 140.0f, alpha);
        for (i = 0; i < 4; i++) {
            fn_800B0420(0xC, x + 0xA, y + 0x24 + i * 0x18, x + 0xB6, y + 0x24 + i * 0x18, alpha | 0x80808000);
        }
        fn_80091810(&ca2, n, codes, 2.0f + ((f32) (x + 0x60) - w / 2.0f), (f32) (y + 0xA), sx, -1.0f, spacing);
        fn_80091810(&cb2, n, codes, (f32) (x + 0x60) - w / 2.0f, (f32) (y + 8), sx, -1.0f, spacing);
        gap = 4.0f;
        fn_800ABB84(0x3F, (f32) (x + 0x14), (f32) (y + 0x30), 24.0f, 24.0f, alpha);
        BATTLE_NUM_C(0, (f32) (x + 0x20), (f32) (y + 0x28), 20.0f, 20.0f, gap, &cc2, "%2d", fn_800A54A8(now->exp));
        fn_800ABB84(0x40, (f32) (x + 0x58), (f32) (y + 0x30), 24.0f, 24.0f, alpha);
        BATTLE_NUM_C(0, (f32) (x + 0x64), (f32) (y + 0x28), 20.0f, 20.0f, gap, &cc2, "%5d", now->exp);
        if (now->stat_a != before->stat_a) {
            fn_800ABB84(0x39, (f32) (x + 0x14), (f32) (y + 0x48), 24.0f, 24.0f, alpha);
            BATTLE_NUM_A(0, (f32) (x + 0x20), (f32) (y + 0x40), 20.0f, 20.0f, gap, alpha, "%4d", now->stat_a);
            fn_800AB654(0x3A, 0, &cb2, (f32) (x + 0x6C), (f32) (y + 0x48), 16.0f, 16.0f, 1.5707964f);
            BATTLE_NUM_C(0, (f32) (x + 0x74), (f32) (y + 0x40), 20.0f, 20.0f, gap, &cd2, "%4d", before->stat_a);
        }
        if (now->stat_b != before->stat_b) {
            fn_800ABB84(0x34, (f32) (x + 0x14), (f32) (y + 0x60), 24.0f, 24.0f, alpha);
            BATTLE_NUM_A(0, (f32) (x + 0x20), (f32) (y + 0x58), 20.0f, 20.0f, gap, alpha, "%4d", now->stat_b);
            fn_800AB654(0x3A, 0, &cb2, (f32) (x + 0x6C), (f32) (y + 0x60), 16.0f, 16.0f, 1.5707964f);
            BATTLE_NUM_C(0, (f32) (x + 0x74), (f32) (y + 0x58), 20.0f, 20.0f, gap, &cd2, "%4d", before->stat_b);
        }
        if (now->stat_c != before->stat_c) {
            fn_800ABB84(0x38, (f32) (x + 0x14), (f32) (y + 0x78), 24.0f, 24.0f, alpha);
            BATTLE_NUM_A(0, (f32) (x + 0x20), (f32) (y + 0x70), 20.0f, 20.0f, gap, alpha, "%4d", now->stat_c);
            fn_800AB654(0x3A, 0, &cb2, (f32) (x + 0x6C), (f32) (y + 0x78), 16.0f, 16.0f, 1.5707964f);
            BATTLE_NUM_C(0, (f32) (x + 0x74), (f32) (y + 0x70), 20.0f, 20.0f, gap, &cd2, "%4d", before->stat_c);
        }
        if (fn_800A54A8(before->exp) > slot->marshal.level) {
            fn_800ABB84(0x48, (f32) (x + 0x60), (f32) (y - 0xE), -1.0f, -1.0f, (alpha * (b->hud_dim / 2)) / 64);
        }
    }
}

/* @fn fn_800B1200 */
void fn_800B1200(s32 x, s32 y, s32 side, s32 mon, u8 alpha)
{
    BattleState* b = &lbl_801BF7E0;
    BattleSide* sd = &b->side[side];
    ArmySlotMonster* m = sd->monster[mon].slot;
    MonsterRoster* before;
    MonsterRoster* now;

    if (m != NULL) {
        GXColor ca2;
        GXColor cb2;
        GXColor cc2;
        GXColor cd2;
        u16 codes[0x100];
        f32 w;
        f32 h;
        f32 sx;
        f32 spacing;
        f32 gap;
        int n;
        s32 i;
        GXColor ca = { 0, 0, 0x30, 0 };
        GXColor cb = { 0x80, 0x80, 0x80, 0 };
        GXColor cc = { 0x40, 0x80, 0x80, 0 };
        GXColor cd = { 0x80, 0x40, 0x40, 0 };

        ca.a = alpha;
        cb.a = alpha;
        cc.a = alpha;
        cd.a = alpha;
        ca2 = ca;
        cb2 = cb;
        cc2 = cc;
        cd2 = cd;
        before = &sd->roster_before[mon];
        now = m->roster;
        n = fn_800911B8(0x100, codes, MON_MSG(m->id, m->id + 0xB7));
        sx = h = 24.0f;
        spacing = 0.0f;
        w = (f32) (n * 0x14 + 4);
        fn_80091250(n, codes, &w, &h, sx, -1.0f, spacing);
        if (w > 172.0f) {
            f32 k = 172.0f / w;

            w = 172.0f;
            sx *= k;
            spacing *= k;
        }
        fn_800ACB0C(1, (f32) x, (f32) y, 192.0f, 160.0f, alpha);
        for (i = 0; i < 5; i++) {
            fn_800B0420(0xC, x + 0xA, y + 0x24 + i * 0x18, x + 0xB6, y + 0x24 + i * 0x18, alpha | 0x80808000);
        }
        fn_80091810(&ca2, n, codes, 2.0f + ((f32) (x + 0x60) - w / 2.0f), (f32) (y + 0xA), sx, -1.0f, spacing);
        fn_80091810(&cb2, n, codes, (f32) (x + 0x60) - w / 2.0f, (f32) (y + 8), sx, -1.0f, spacing);
        fn_800ABB84(0x3F, (f32) (x + 0x14), (f32) (y + 0x30), 24.0f, 24.0f, alpha);
        gap = 4.0f;
        BATTLE_NUM_C(0, (f32) (x + 0x20), (f32) (y + 0x28), 20.0f, 20.0f, gap, &cc2, "%2d", fn_800A54A8(before->exp));
        fn_800ABB84(0x40, (f32) (x + 0x58), (f32) (y + 0x30), 24.0f, 24.0f, alpha);
        BATTLE_NUM_C(0, (f32) (x + 0x64), (f32) (y + 0x28), 20.0f, 20.0f, gap, &cc2, "%5d", before->exp);
        if (before->hp != now->hp) {
            fn_800ABB84(0x34, (f32) (x + 0x14), (f32) (y + 0x48), 24.0f, 24.0f, alpha);
            BATTLE_NUM_A(0, (f32) (x + 0x20), (f32) (y + 0x40), 20.0f, 20.0f, gap, alpha, "%4d", before->hp);
            fn_800AB654(0x3A, 0, &cb2, (f32) (x + 0x6C), (f32) (y + 0x48), 16.0f, 16.0f, 1.5707964f);
            BATTLE_NUM_C(0, (f32) (x + 0x74), (f32) (y + 0x40), 20.0f, 20.0f, gap, &cd2, "%4d", now->hp);
        }
        if (before->atk != now->atk) {
            fn_800ABB84(0x36, (f32) (x + 0x14), (f32) (y + 0x60), 24.0f, 24.0f, alpha);
            BATTLE_NUM_A(0, (f32) (x + 0x20), (f32) (y + 0x58), 20.0f, 20.0f, gap, alpha, "%4d", before->atk);
            fn_800AB654(0x3A, 0, &cb2, (f32) (x + 0x6C), (f32) (y + 0x60), 16.0f, 16.0f, 1.5707964f);
            BATTLE_NUM_C(0, (f32) (x + 0x74), (f32) (y + 0x58), 20.0f, 20.0f, gap, &cd2, "%4d", now->atk);
        }
        if (before->def != now->def) {
            fn_800ABB84(0x37, (f32) (x + 0x14), (f32) (y + 0x78), 24.0f, 24.0f, alpha);
            BATTLE_NUM_A(0, (f32) (x + 0x20), (f32) (y + 0x70), 20.0f, 20.0f, gap, alpha, "%4d", before->def);
            fn_800AB654(0x3A, 0, &cb2, (f32) (x + 0x6C), (f32) (y + 0x78), 16.0f, 16.0f, 1.5707964f);
            BATTLE_NUM_C(0, (f32) (x + 0x74), (f32) (y + 0x70), 20.0f, 20.0f, gap, &cd2, "%4d", now->def);
        }
        if (before->energy != now->energy) {
            fn_800ABB84(0x38, (f32) (x + 0x14), (f32) (y + 0x90), 24.0f, 24.0f, alpha);
            BATTLE_NUM_A(0, (f32) (x + 0x20), (f32) (y + 0x88), 20.0f, 20.0f, gap, alpha, "%4d", before->energy);
            fn_800AB654(0x3A, 0, &cb2, (f32) (x + 0x6C), (f32) (y + 0x90), 16.0f, 16.0f, 1.5707964f);
            BATTLE_NUM_C(0, (f32) (x + 0x74), (f32) (y + 0x88), 20.0f, 20.0f, gap, &cd2, "%4d", now->energy);
        }
        if (fn_800A54A8(now->exp) > m->stats.level) {
            fn_800ABB84(0x48, (f32) (x + 0x60), (f32) (y - 0xE), -1.0f, -1.0f, (alpha * (b->hud_dim / 2)) / 64);
        }
    }
}

/* @fn fn_800B0F58 */
void fn_800B0F58(s32 x, s32 y, u8 alpha)
{
    BattleState* b = &lbl_801BF7E0;
    u16 codes[0x100];
    f32 w;
    GXColor c2;
    f32 sx;
    f32 spacing;
    int n;
    s32 i;
    s32 j;

    fn_800ACB0C(1, (f32) x, (f32) y, 320.0f, 168.0f, alpha);
    for (i = 0; i < BATTLE_SIDES; i++) {
        BattleSide* side = &b->side[i];

        sx = 24.0f;
        spacing = 0.0f;
        if (fn_800B0DC4(i, x + 0x10 + i * 0xA0, y + 0x10, 0x80, 0x60, alpha) == 0) {
            GXColor c = { 0x80, 0x80, 0, 0 };

            c.a = alpha;
            c2 = c;
            fn_800ACAE4(2, &c2, (f32) (x + 0x10 + i * 0xA0), (f32) (y + 0x10), 128.0f, 96.0f);
            for (j = 0; j < BATTLE_MONSTERS; j++) {
                if (fn_800B0B18(i, j, x + 0x20 + i * 0xA0, y + 0x10, 0x60, 0x60, &c2) != 0) {
                    break;
                }
            }
        }
        n = fn_80090D1C(0x100, codes, 1, "%6d", side->unk108);
        fn_80091250(n, codes, &w, NULL, sx, -1.0f, spacing);
        if (w > 124.0f) {
            f32 k = 124.0f / w;

            w = 124.0f;
            sx *= k;
            spacing *= k;
        }
        fn_80091848(alpha, n, codes, (f32) (x + 0x12 + i * 0xA0), (f32) (y + 0x80), sx, -1.0f, spacing);
    }
    fn_800ABB84(0x47, (f32) (x + 0xA0), (f32) (y + 0x40), -1.0f, -1.0f, alpha);
}

/* @fn fn_800B0DC4 */
s32 fn_800B0DC4(int side, s32 x, s32 y, s32 w, s32 h, u8 alpha)
{
    BattleState* b = &lbl_801BF7E0;
    ArmySlot* as;
    Formation* f;
    GXColor c2;
    s32 r;

    as = fn_800A67E8(side, b->side[side].army_slot);
    f = fn_800A6A88(side, as->id & 0xF);
    {
        GXColor c = { 0x80, 0x80, 0x80, 0 };
        c.a = alpha;
        c2 = c;
    }
    if (f == NULL || f->marshal >= MARSHAL_COUNT) {
        return 0;
    }
    r = fn_800B03E8(5, f->marshal, 0, alpha, (f32) (x + 4), (f32) (y + 4), (f32) (w - 8), (f32) (h - 8));
    c2.b = 0;
    fn_800ACAE4(2, &c2, (f32) x, (f32) y, (f32) w, (f32) h);
    return r;
}

/* @fn fn_800B0C74 */
s32 fn_800B0C74(s32 side, s32 mon, s32 x, s32 y, s32 w, s32 h, u8 alpha)
{
    BattleState* b = &lbl_801BF7E0;
    ArmySlotMonster* m;
    s32 r;

    m = b->side[side].monster[mon].slot;
    if (m == NULL) {
        return 0;
    }
    r = fn_800B03E8(1, m->id, 0, alpha, (f32) (x + 4), (f32) (y + 4), (f32) (w - 8), (f32) (h - 8));
    fn_800ACB0C(2, (f32) x, (f32) y, (f32) w, (f32) h, alpha);
    return r;
}

/* @fn fn_800B0B18 */
s32 fn_800B0B18(s32 side, s32 mon, s32 x, s32 y, s32 w, s32 h, GXColor* color)
{
    BattleMonster* bm = &lbl_801BF7E0.side[side].monster[mon];
    ArmySlotMonster* m;
    s32 r;

    if (color == NULL) {
        return 0;
    }
    m = bm->slot;
    if (m == NULL) {
        return 0;
    }
    r = fn_800B03E8(1, m->id, 0, color->a, (f32) (x + 4), (f32) (y + 4), (f32) (w - 8), (f32) (h - 8));
    fn_800ACAE4(2, color, (f32) x, (f32) y, (f32) w, (f32) h);
    return r;
}

/* @fn fn_800B07F0 */
void fn_800B07F0(s32 x, s32 y, s32 w, s32 h, u32 color, s32 dim, f32 scale)
{
    BattleState* b = &lbl_801BF7E0;
    BarPrim prim;
    GXColor col;
    GXColor c = { 0, 0, 0, 0 };
    GXColor bright;
    GXColor dark;
    f32 x1;

    x1 = (f32) w * scale;
    c.r = color >> 24;
    c.g = color >> 16;
    c.b = color >> 8;
    c.a = color;
    prim.hdr.flags = 0x86;
    prim.hdr.count_m1 = 3;
    prim.hdr.tag = 0x58;
    col = c;
    prim.hdr.tex_layers = 0;
    prim.hdr.vtx_prog = 0x9B9B9B9B;
#ifdef TARGET_PC
    prim.hdr.next = GFX_LINK_NULL; /* PC: 32-bit handle, see port/docs/prim-handles.md */
#else
    prim.hdr.next = NULL;
#endif
    prim_set_blend_mode(&prim.hdr, 0);
    prim_set_mtx(&prim.hdr, 2);
    if (dim != 0) {
        col.r = (col.r * b->hud_dim) / 128;
        col.g = (col.g * b->hud_dim) / 128;
        col.b = (col.b * b->hud_dim) / 128;
    }

    bright = col;
    col.r /= 4;
    col.g /= 4;
    col.b /= 4;
    x = (s32) ((f32) x - 320.0f);
    y = (s32) ((f32) y - 240.0f);
    dark = col;
    prim.v[2].color = bright;
    prim.v[3].color = bright;
    prim.v[0].color = dark;
    prim.v[1].color = dark;
    prim.v[0].pos.x = (f32) x;
    prim.v[0].pos.y = (f32) y;
    prim.v[0].pos.z = 633.0f;
    prim.v[1].pos.x = (f32) x + x1;
    prim.v[1].pos.y = (f32) y;
    prim.v[1].pos.z = 633.0f;
    prim.v[2].pos.x = (f32) x + x1;
    prim.v[2].pos.y = (f32) (y + h / 2);
    prim.v[2].pos.z = 633.0f;
    prim.v[3].pos.x = (f32) x;
    prim.v[3].pos.y = (f32) (y + h / 2);
    prim.v[3].pos.z = 633.0f;
    gfx_draw_prim(&prim.hdr);
    prim.v[0].pos.x = (f32) x;
    prim.v[0].pos.y = (f32) (y + h);
    prim.v[0].pos.z = 633.0f;
    prim.v[1].pos.x = (f32) x + x1;
    prim.v[1].pos.y = (f32) (y + h);
    prim.v[1].pos.z = 633.0f;
    gfx_draw_prim(&prim.hdr);
}

/* @fn fn_800B05FC */
void fn_800B05FC(s32 mode, s32 x, s32 y, s32 w, s32 h, u32 color, s32 dim)
{
    BattleState* b = &lbl_801BF7E0;
    GfxRectPrim prim;

    prim.hdr.flags = 7;
    prim.hdr.tag = 0x30;
    prim.hdr.count_m1 = 1;
    prim.hdr.tex_layers = 0;
    prim.hdr.vtx_prog = 0x99B;
#ifdef TARGET_PC
    prim.hdr.next = GFX_LINK_NULL; /* PC: 32-bit handle, see port/docs/prim-handles.md */
#else
    prim.hdr.next = NULL;
#endif
    prim_set_blend_mode(&prim.hdr, mode);
    prim_set_mtx(&prim.hdr, 2);
    {
        GXColor c = { 0, 0, 0, 0 };
        c.r = color >> 24;
        c.g = color >> 16;
        c.b = color >> 8;
        c.a = color;
        prim.color = c;
    }
    if (dim != 0) {
        prim.color.r = (prim.color.r * b->hud_dim) / 128;
        prim.color.g = (prim.color.g * b->hud_dim) / 128;
        prim.color.b = (prim.color.b * b->hud_dim) / 128;
    }
    x = (s32) ((f32) x - 320.0f);
    y = (s32) ((f32) y - 240.0f);
    prim.p0.x = (f32) x;
    prim.p0.y = (f32) y;
    prim.p0.z = 633.0f;
    prim.p1.x = (f32) (x + w);
    prim.p1.y = (f32) (y + h);
    prim.p1.z = 633.0f;
    gfx_draw_prim(&prim.hdr);
}

/* @fn fn_800B0420 */
void fn_800B0420(s32 width, s32 x0, s32 y0, s32 x1, s32 y1, u32 color)
{
    GfxRectPrim prim;

    x0 = (s32) ((f32) x0 - 320.0f);
    y0 = (s32) ((f32) y0 - 240.0f);
    x1 = (s32) ((f32) x1 - 320.0f);
    y1 = (s32) ((f32) y1 - 240.0f);
    fn_800A00FC(width, 5);
    prim.hdr.flags = 2;
    prim.hdr.tag = 0x30;
    prim.hdr.count_m1 = 1;
    prim.hdr.tex_layers = 0;
    prim.hdr.vtx_prog = 0x99B;
#ifdef TARGET_PC
    prim.hdr.next = GFX_LINK_NULL; /* PC: 32-bit handle, see port/docs/prim-handles.md */
#else
    prim.hdr.next = NULL;
#endif
    prim_set_blend_mode(&prim.hdr, 0);
    prim_set_mtx(&prim.hdr, 2);
    prim.color.r = color >> 24;
    prim.color.g = color >> 16;
    prim.color.b = color >> 8;
    prim.color.a = color;
    prim.p0.x = (f32) x0;
    prim.p0.y = (f32) y0;
    prim.p0.z = 633.0f;
    prim.p1.x = (f32) x1;
    prim.p1.y = (f32) y1;
    prim.p1.z = 633.0f;
    gfx_draw_prim(&prim.hdr);
    fn_800A00FC(-1, -1);
}

/* @fn fn_800B0110 */
s32 fn_800B0110(u8 kind, u8 sub, s32 index, u8 alpha, f32 x, f32 y, f32 w, f32 h, f32 ox, f32 oy, f32 ex, f32 ey)
{
    TplDescriptor* desc;
    TplImage* img;
    HudQuad2Prim prim;

    desc = asset_get_image(kind, sub, index);
    if (desc == NULL) {
        return 0;
    }
    img = desc->image;
    if (ox < 0.0f) {
        ox = 0.0f;
    }
    if (oy < 0.0f) {
        oy = 0.0f;
    }
    if (ex < 0.0f) {
        ex = (f32) img->width;
    }
    if (ey < 0.0f) {
        ey = (f32) img->height;
    }
    if (w < 0.0f) {
        w = ex - ox;
    }
    if (h < 0.0f) {
        h = ey - oy;
    }
    prim.hdr.flags = 0x807;
    prim.hdr.count_m1 = 1;
    prim.hdr.tag = 0x48;
    prim.hdr.tex_layers = 0;
    x -= 320.0f;
    y -= 240.0f;
    prim.hdr.vtx_prog = 0x9D9DB;
#ifdef TARGET_PC
    prim.hdr.next = GFX_LINK_NULL; /* PC: 32-bit handle, see port/docs/prim-handles.md */
#else
    prim.hdr.next = NULL;
#endif
    prim_set_blend_mode(&prim.hdr, 0);
    prim_set_tex(&prim.hdr, (GameTexBuf*) desc, 0, 0, 0, 0, 0);
    prim_set_mtx(&prim.hdr, 2);
    {
        GXColor c = { 0x80, 0x80, 0x80, 0 };

        c.a = alpha;
        prim.color = c;
    }
    prim.uv0.u = ox / img->width;
    prim.uv0.v = oy / img->height;
    prim.uv1.u = ex / img->width;
    prim.uv1.v = ey / img->height;
    prim.p0.x = x;
    prim.p0.y = y;
    prim.p0.z = 633.0f;
    prim.p1.x = x + w;
    prim.p1.y = y + h;
    prim.p1.z = 633.0f;
    gfx_draw_prim(&prim.hdr);
    return 1;
}

/* @fn fn_800B03E8 */
s32 fn_800B03E8(u8 kind, u8 sub, s32 index, u8 alpha, f32 x, f32 y, f32 w, f32 h)
{
    return fn_800B0110(kind, sub, index, alpha, x, y, w, h, 0.0f, 0.0f, -1.0f, -1.0f);
}

/* @fn fn_800B00D8 */
s32 fn_800B00D8(u8 kind, u8 sub, s32 index, s32 alpha, f32 x, f32 y, f32 w, f32 h)
{
    return fn_800AF7EC(kind, sub, index, alpha, x, y, w, h, 0.0f, 0.0f, -1.0f, -1.0f);
}

/* @fn fn_800AF7EC */
s32 fn_800AF7EC(u8 kind, u8 sub, s32 index, s32 alpha, f32 x, f32 y, f32 w, f32 h, f32 ox, f32 oy, f32 ex, f32 ey)
{
    TplDescriptor* desc = asset_get_image(kind, sub, index);
    TplImage* img;
    FeatherPrim prim;
    GXColor c = { 0x80, 0x80, 0x80, 0 };
    f32 k = 0.15f;
    f32 iy0;
    f32 ix1;
    f32 ix0;
    f32 iy1;
    f32 x1;
    f32 y1;

    c.a = alpha;
    if (desc == NULL) {
        return 0;
    }
    img = desc->image;
    if (ox < 0.0f) {
        ox = 0.0f;
    }
    if (oy < 0.0f) {
        oy = 0.0f;
    }
    if (ex < 0.0f) {
        ex = (f32) img->width;
    }
    if (ey < 0.0f) {
        ey = (f32) img->height;
    }
    if (w < 0.0f) {
        w = ex - ox;
    }
    if (h < 0.0f) {
        h = ey - oy;
    }
    prim.hdr.flags = 0x886;
    prim.hdr.tag = 0x78;
    prim.hdr.count_m1 = 3;
    prim.hdr.tex_layers = 0;
    prim.hdr.vtx_prog = 0x00009DB9DB9DB9DBULL;
#ifdef TARGET_PC
    prim.hdr.next = GFX_LINK_NULL; /* PC: 32-bit handle, see port/docs/prim-handles.md */
#else
    prim.hdr.next = NULL;
#endif
    prim.hdr.flags |= 0x40000;
    x -= 320.0f;
    y -= 240.0f;
    prim_set_blend_mode(&prim.hdr, 0);
    prim_set_tex(&prim.hdr, (GameTexBuf*) desc, 0, 0, 0, 0, 0);
    prim_set_mtx(&prim.hdr, 2);
    x1 = x + w;
    y1 = y + h;
    ix0 = x + w * k;
    iy0 = y + h * k;
    ix1 = x1 - w * k;
    iy1 = y1 - h * k;

    /* centre: the inner rectangle, opaque */
    prim.v[0].color = prim.v[1].color = prim.v[2].color = prim.v[3].color = c;
    prim.v[0].uv.u = k + ox / img->width;
    prim.v[0].uv.v = k + oy / img->height;
    prim.v[1].uv.u = ex / img->width - k;
    prim.v[1].uv.v = k + oy / img->height;
    prim.v[2].uv.u = ex / img->width - k;
    prim.v[2].uv.v = ey / img->height - k;
    prim.v[3].uv.u = k + ox / img->width;
    prim.v[3].uv.v = ey / img->height - k;
    prim.v[0].pos.x = ix0;
    prim.v[0].pos.y = iy0;
    prim.v[0].pos.z = 633.0f;
    prim.v[1].pos.x = ix1;
    prim.v[1].pos.y = iy0;
    prim.v[1].pos.z = 633.0f;
    prim.v[2].pos.x = ix1;
    prim.v[2].pos.y = iy1;
    prim.v[2].pos.z = 633.0f;
    prim.v[3].pos.x = ix0;
    prim.v[3].pos.y = iy1;
    prim.v[3].pos.z = 633.0f;
    gfx_draw_prim(&prim.hdr);

    /* right edge fades out */
    prim.v[1].color = prim.v[2].color = c;
    prim.v[0].color = prim.v[3].color = c;
    prim.v[1].color.a = prim.v[2].color.a = 0;
    prim.v[0].uv.u = ex / img->width - k;
    prim.v[0].uv.v = k + oy / img->height;
    prim.v[1].uv.u = ex / img->width;
    prim.v[1].uv.v = oy / img->height;
    prim.v[2].uv.u = ex / img->width;
    prim.v[2].uv.v = ey / img->height;
    prim.v[3].uv.u = ex / img->width - k;
    prim.v[3].uv.v = ey / img->height - k;
    prim.v[0].pos.x = ix1;
    prim.v[0].pos.y = iy0;
    prim.v[0].pos.z = 633.0f;
    prim.v[1].pos.x = x1;
    prim.v[1].pos.y = y;
    prim.v[1].pos.z = 633.0f;
    prim.v[2].pos.x = x1;
    prim.v[2].pos.y = y1;
    prim.v[2].pos.z = 633.0f;
    prim.v[3].pos.x = ix1;
    prim.v[3].pos.y = iy1;
    prim.v[3].pos.z = 633.0f;
    gfx_draw_prim(&prim.hdr);

    /* bottom edge fades out */
    prim.v[2].color = prim.v[3].color = c;
    prim.v[0].color = prim.v[1].color = c;
    prim.v[2].color.a = prim.v[3].color.a = 0;
    prim.v[0].uv.u = k + ox / img->width;
    prim.v[0].uv.v = ey / img->height - k;
    prim.v[1].uv.u = ex / img->width - k;
    prim.v[1].uv.v = ey / img->height - k;
    prim.v[2].uv.u = ex / img->width;
    prim.v[2].uv.v = ey / img->height;
    prim.v[3].uv.u = ox / img->width;
    prim.v[3].uv.v = ey / img->height;
    prim.v[0].pos.x = ix0;
    prim.v[0].pos.y = iy1;
    prim.v[0].pos.z = 633.0f;
    prim.v[1].pos.x = ix1;
    prim.v[1].pos.y = iy1;
    prim.v[1].pos.z = 633.0f;
    prim.v[2].pos.x = x1;
    prim.v[2].pos.y = y1;
    prim.v[2].pos.z = 633.0f;
    prim.v[3].pos.x = x;
    prim.v[3].pos.y = y1;
    prim.v[3].pos.z = 633.0f;
    gfx_draw_prim(&prim.hdr);

    /* left edge fades out */
    prim.v[0].color = prim.v[3].color = c;
    prim.v[1].color = prim.v[2].color = c;
    prim.v[0].color.a = prim.v[3].color.a = 0;
    prim.v[0].uv.u = ox / img->width;
    prim.v[0].uv.v = oy / img->height;
    prim.v[1].uv.u = k + ox / img->width;
    prim.v[1].uv.v = k + oy / img->height;
    prim.v[2].uv.u = k + ox / img->width;
    prim.v[2].uv.v = ey / img->height - k;
    prim.v[3].uv.u = ox / img->width;
    prim.v[3].uv.v = ey / img->height;
    prim.v[0].pos.x = x;
    prim.v[0].pos.y = y;
    prim.v[0].pos.z = 633.0f;
    prim.v[1].pos.x = ix0;
    prim.v[1].pos.y = iy0;
    prim.v[1].pos.z = 633.0f;
    prim.v[2].pos.x = ix0;
    prim.v[2].pos.y = iy1;
    prim.v[2].pos.z = 633.0f;
    prim.v[3].pos.x = x;
    prim.v[3].pos.y = y1;
    prim.v[3].pos.z = 633.0f;
    gfx_draw_prim(&prim.hdr);

    /* top edge fades out */
    prim.v[0].color = prim.v[1].color = c;
    prim.v[2].color = prim.v[3].color = c;
    prim.v[0].color.a = prim.v[1].color.a = 0;
    prim.v[0].uv.u = ox / img->width;
    prim.v[0].uv.v = oy / img->height;
    prim.v[1].uv.u = ex / img->width;
    prim.v[1].uv.v = oy / img->height;
    prim.v[2].uv.u = ex / img->width - k;
    prim.v[2].uv.v = k + oy / img->height;
    prim.v[3].uv.u = k + ox / img->width;
    prim.v[3].uv.v = k + oy / img->height;
    prim.v[0].pos.x = x;
    prim.v[0].pos.y = y;
    prim.v[0].pos.z = 633.0f;
    prim.v[1].pos.x = x1;
    prim.v[1].pos.y = y;
    prim.v[1].pos.z = 633.0f;
    prim.v[2].pos.x = ix1;
    prim.v[2].pos.y = iy0;
    prim.v[2].pos.z = 633.0f;
    prim.v[3].pos.x = ix0;
    prim.v[3].pos.y = iy0;
    prim.v[3].pos.z = 633.0f;
    gfx_draw_prim(&prim.hdr);

    return 1;
}

/* @fn fn_800AF4E0 */
void fn_800AF4E0(u8 alpha, u8 fade_alpha)
{
    BattleState* b = &lbl_801BF7E0;
    s32 row;
    ArmySlot* slot;
    BattleMonster* mon;
    ArmySlot tmp;
    s32 px;
    s32 py;
    s32 i;

    row = battle_hud_slot[b->unk3F8];
    mon = b->side[b->unk3F4].monster;
    slot = fn_800A67E8(b->unk3F4, b->side[b->unk3F4].army_slot);
    px = -1;
    py = -1;
    tmp.marshal_def = slot->marshal_def;
    tmp.marshal_rec = slot->marshal_rec;
    tmp.marshal = slot->marshal;
    tmp.id = slot->id;
    for (i = 0; i < BATTLE_MONSTERS; i++, mon++) {
        if (mon->slot != NULL) {
            tmp.monster[i] = *mon->slot;
        } else {
            tmp.monster[i].def = NULL;
            tmp.monster[i].roster = NULL;
            game_memset(&tmp.monster[i].stats, 0, sizeof(MonsterStats));
            tmp.monster[i].id = MONSTER_NONE;
        }
    }
    fn_800293D0(&tmp, 0x10, 0x10, row, b->unk3FC, alpha);
    fn_800C21E0(&tmp.monster[row], b->unk3FC, b->unk3FD, &px, &py);
    if (px >= 0 && py >= 0 && b->phase == BATTLE_PHASE_MENU) {
        s32 v = b->unk410 + 0x10;

        b->unk410 = v < 0x80 ? v : 0x80;
    } else {
        s32 v = b->unk410 - 0x10;

        b->unk410 = v > 0 ? v : 0;
    }
    fade_alpha = (b->unk410 * fade_alpha) / 128;
    if (b->unk410 != 0) {
        fn_800C204C(b->unk3FC, b->unk3FD, px, py, fade_alpha);
    }
    if (b->phase == BATTLE_PHASE_MENU) {
        fn_80026D88(0, 0x18, 0x102, 0x18, 0x50, alpha);
    } else {
        fn_80026D88(1, 0x1D, 0x15A, 0xFE, 0x50, alpha);
    }
    if (fn_800A9F10(0) == 0) {
        u32 color;
        s32 x;
        s32 y;
        s32 w;
        s32 h;

        color = alpha | (b->unk3F4 == 0 ? 0x808000 : 0x80008000);
        y = 0x15A;
        w = 0x50;
        h = 0x50;
        x = b->unk3F8 * 0x57 + 0x1D;
        if (b->phase == BATTLE_PHASE_MENU) {
            x = 0x16;
            w = 0x10C;
            h = 0x20;
            y = b->unk3FD * 0x1C + 0xFE;
        }
        fn_800AA404(0, b->hud_rect[0] + 2, b->hud_rect[1] + 2, b->hud_rect[2] - 4, b->hud_rect[3] - 4, x + 2, y + 2,
                    w - 4, h - 4, color);
        b->hud_rect[0] = x;
        b->hud_rect[1] = y;
        b->hud_rect[2] = w;
        b->hud_rect[3] = h;
    }
}

/* @fn fn_800AEEF0 */
void fn_800AEEF0(u8 alpha)
{
    BattleState* b = &lbl_801BF7E0;
    ArmySlotMonster* m;
    MonsterStats* st;
    s32 mask;
    s32 side;
    s32 mon;
    s32 w;
    s32 x;
    s32 y;
    u8 flags;

    mask = b->unk3E0;
    x = 0x70;
    if (fn_800AE47C(&mask, &side, &mon) == 0) {
        return;
    }
    m = b->side[side].monster[mon].slot;
    if (m == NULL) {
        return;
    }
    st = &m->stats;
    flags = b->banner;
    w = 0;
    if (!(flags & 0x80)) {
        w = 0x80;
        if (side != 0) {
            w = 0x80 - b->hud_408;
        }
        w = (w * b->hud_407) / 128;
    }
    switch (mon) {
    case 1:
        break;
    case 0:
        x = 0x140;
        break;
    case 2:
        x = 0x210;
        break;
    }
    y = (w * 0x50) / 128 + 0x18;
    if (side == 0) {
        y = 0x1C0 - y;
    }
    switch (flags & 0x7F) {
    case 0: {
        u16 buf[0x100];
        f32 tw;
        f32 th;
        f32 sx;
        f32 sp;
        int n;

        n = fn_800911B8(0x100, buf, MON_MSG(m->id, m->id + 0x1AB));
        sx = 24.0f;
        sp = 0.0f;
        fn_80091250(n, buf, &tw, &th, sx, -1.0f, sp);
        if (tw > 176.0f) {
            f32 k = 176.0f / tw;

            tw = 176.0f;
            sx *= k;
            sp *= k;
        }
        tw += 16.0f;
        th += 8.0f;
        x -= (s32) (tw / 2.0f);
        fn_800ACB0C(1, (f32) x, (f32) y, tw, th, alpha);
        fn_80091848(alpha, n, buf, (f32) (x + 8), (f32) (y + 4), sx, -1.0f, sp);
        break;
    }
    case 1: {
        u16 buf[0x100];
        f32 tw;
        f32 th;
        f32 sx;
        f32 sp;
        int n;

        n = fn_800911B8(0x100, buf, MON_MSG(m->id, m->id + 0x266));
        sx = 24.0f;
        sp = 0.0f;
        fn_80091250(n, buf, &tw, &th, sx, -1.0f, sp);
        if (tw > 176.0f) {
            f32 k = 176.0f / tw;

            tw = 176.0f;
            sx *= k;
            sp *= k;
        }
        tw += 16.0f;
        th += 8.0f;
        x -= (s32) (tw / 2.0f);
        fn_800ACB0C(1, (f32) x, (f32) y, tw, th, alpha);
        fn_80091848(alpha, n, buf, (f32) (x + 8), (f32) (y + 4), sx, -1.0f, sp);
        break;
    }
    case 2: {
        u16 buf[0x100];
        f32 tw;
        f32 th;
        f32 sx;
        f32 sp;
        int n;

        n = fn_800911B8(0x100, buf, st->skill[b->skill_slot].id + 0x552);
        sx = 24.0f;
        sp = 0.0f;
        fn_80091250(n, buf, &tw, &th, sx, -1.0f, sp);
        if (tw > 176.0f) {
            f32 k = 176.0f / tw;

            tw = 176.0f;
            sx *= k;
            sp *= k;
        }
        tw += 16.0f;
        th += 8.0f;
        x -= (s32) (tw / 2.0f);
        fn_800ACB0C(1, (f32) x, (f32) y, tw, th, alpha);
        fn_80091848(alpha, n, buf, (f32) (x + 8), (f32) (y + 4), sx, -1.0f, sp);
        break;
    }
    case 3: {
        u16 buf[0x100];
        f32 tw;
        f32 th;
        f32 sx;
        f32 sp;
        int n;

        n = fn_800911B8(0x100, buf, 0x43);
        sx = 24.0f;
        sp = 0.0f;
        fn_80091250(n, buf, &tw, &th, sx, -1.0f, sp);
        if (tw > 176.0f) {
            f32 k = 176.0f / tw;

            tw = 176.0f;
            sx *= k;
            sp *= k;
        }
        tw += 16.0f;
        th += 8.0f;
        x -= (s32) (tw / 2.0f);
        fn_800ACB0C(1, (f32) x, (f32) y, tw, th, alpha);
        fn_80091848(alpha, n, buf, (f32) (x + 8), (f32) (y + 4), sx, -1.0f, sp);
        break;
    }
    }
}

/* @fn fn_800AEE20 */
s32 fn_800AEE20(s32 load)
{
    BattleState* b = &lbl_801BF7E0;
    Formation* f;
    ArmySlot* as;
    s32 i;
    s32 j;
    int slot;

    if (load != 0) {
        for (i = 0; i < BATTLE_SIDES; i++) {
            slot = fn_800AE6DC(i);
            as = fn_800A67E8(i, slot);
            f = fn_800A6A88(i, as->id & 0xF);
            if (f != NULL && f->marshal < MARSHAL_COUNT) {
                asset_load(5, f->marshal, f->marshal);
            }
            for (j = 0; j < BATTLE_MONSTERS; j++) {
                if (f->monster[j] < MONSTER_NONE) {
                    asset_load(1, f->monster[j], fn_800A5580(f->monster[j]));
                }
            }
        }
    }
    b->intro_frame = 0;
    return 1;
}

/* @fn fn_800AEDA0 */
s32 fn_800AEDA0(void)
{
    BattleState* b = &lbl_801BF7E0;

    if (dvd_request_find(3, 1) != NULL) {
        return 1;
    }
    if (b->intro_frame < 0x32) {
        if (b->intro_frame == 0) {
            snd_play(0x9009);
        }
        b->intro_frame++;
        return 1;
    }
    return 0;
}

/* @fn fn_800AED60 */
s32 fn_800AED60(void)
{
    BattleState* b = &lbl_801BF7E0;

    if (b->intro_frame == 0) {
        return 0;
    }
    fn_800AEA74(b->intro_frame);
    return 1;
}

/* @fn fn_800AEA74 */
void fn_800AEA74(u8 t)
{
    GXColor c2;
    u8 fade;
    u8 alpha;
    int off;
    f32 grow;
    f32 size;
    s32 spin;

    fade = t < 10 ? 0 : (t < 30 ? ((t - 10) << 7) / 20 : 0x80);
    alpha = t < 10 ? ((t << 7) & 0x7F80) / 10 : (t < 30 ? 0x80 : (t < 50 ? 0x80 - (((t - 30) << 7) / 20) : 0));
    off = t < 10 ? ((10 - t) * 0x140) / 10 : 0;
    grow = t < 30 ? 0.0f : (t < 50 ? (0.3f * (f32) (t - 30)) / 20.0f : 0.0f);
    size = (f32) (t < 10 ? ((10 - t) * 0x258) / 10 : 0);
    spin = t < 10 ? ((10 - t) << 17) / 10 : 0;
    {
        GXColor c1 = { 0x80, 0x80, 0x80, 0 };

        c1.a = alpha;
        c2 = c1;
    }
    fn_800B05FC(0, 0, 0, 0x280, 0x1E0, fade, 0);
    grow = 1.0f + grow;
    fn_800AE768(0, 0xA0 - off, 0x78 - off, alpha, grow);
    fn_800AE768(1, off + 0x1E0, off + 0x168, alpha, grow);
    fn_800AB654(0x47, 0, &c2, 320.0f, 240.0f, 48.0f + size, 40.0f + size, (3.1415927f * (f32) -spin) / 32768.0f);
}

/* @fn fn_800AE768 */
void fn_800AE768(s32 side, s32 x, s32 y, s32 alpha, f32 scale)
{
    ArmySlot* as = fn_800A67E8(side, fn_800AE6DC(side));
    Formation* f = fn_800A6A88(side, as->id & 0xF);
    f32 half_h = 40.0f * scale;
    f32 frame_w = 128.0f * scale;
    f32 icon = 96.0f * scale;
    f32 max_w = 226.0f * scale;
    f32 sx = half_h;
    f32 spacing = 0.0f;
    f32 w;
    f32 h;
    int n;
    GXColor col[2] = { { 0, 0x80, 0, 0x80 }, { 0x80, 0, 0, 0x80 } };
    u16 codes[0x100];

    if (f != NULL) {
        fn_800B00D8(5, f->marshal, 0, alpha, (f32) x - frame_w / 2.0f, (f32) y - icon, frame_w, icon);
        if (f->marshal < MARSHAL_COUNT) {
            n = fn_800911B8(0x100, codes, f->marshal + 0x172);
            fn_80091250(n, codes, &w, &h, sx, half_h, spacing);
            if (w > max_w) {
                f32 k = max_w / w;

                w = max_w;
                sx *= k;
                spacing *= k;
            }
            col[side].a = alpha;
            fn_80091810(&col[side], n, codes, (f32) (0x140 - (x - 0x140)) - w / 2.0f, (f32) y - h / 2.0f, sx, half_h,
                        spacing);
        }
        {
            f32 q = icon / 2.0f;

            fn_800B00D8(1, f->monster[1], 0, alpha, ((f32) x - icon) - q, (f32) y - q, icon, icon);
            fn_800B00D8(1, f->monster[0], 0, alpha, (f32) x - q, (f32) y, icon, icon);
            fn_800B00D8(1, f->monster[2], 0, alpha, (f32) x + q, (f32) y - q, icon, icon);
        }
    }
}

/* @fn fn_800AE710 */
s32 fn_800AE710(s32 side, s32 slot)
{
    BattleState* b = &lbl_801BF7E0;

    if (side < 0 || side >= BATTLE_SIDES) {
        return 0;
    }
    if (slot < 0 || slot >= 8) {
        return 0;
    }
    b->side[side].army_slot = slot;
    return 1;
}

/* @fn fn_800AE6DC */
s32 fn_800AE6DC(s32 side)
{
    BattleState* b = &lbl_801BF7E0;

    if (side < 0 || side >= BATTLE_SIDES) {
        return -1;
    }
    return b->side[side].army_slot;
}

/* @fn fn_800AE6AC */
s32 fn_800AE6AC(s32 side)
{
    BattleState* b = &lbl_801BF7E0;

    if (side < 0 || side >= BATTLE_SIDES) {
        return 0;
    }
    return b->side[side].unk104;
}

/* @fn fn_800AE69C */
s32 fn_800AE69C(void)
{
    return lbl_801BF7E0.unk415;
}

/* @fn fn_800AE63C */
s32 fn_800AE63C(s32 side, s32 value)
{
    BattleState* b = &lbl_801BF7E0;

    if (side < 0 || side >= BATTLE_SIDES) {
        return 0;
    }
    if (value < 0 || value >= 2) {
        return 0;
    }
    b->side[side].flag_b0 = value == 1;
    return 1;
}

/* @fn fn_800AE5FC */
s32 fn_800AE5FC(s32 side)
{
    BattleState* b = &lbl_801BF7E0;

    if (side < 0 || side >= BATTLE_SIDES) {
        return -1;
    }
    return b->side[side].flag_b0 != 0;
}

/* @fn fn_800AE578 */
void fn_800AE578(s32 flags)
{
    BattleState* b = &lbl_801BF7E0;
    s32 a0, a1;

    if (flags & 0x10) {
        b->side[0].model_slot[0] = 0;
        b->side[0].model_slot[1] = 1;
        b->side[0].model_slot[2] = 2;
        b->side[1].model_slot[0] = 3;
        b->side[1].model_slot[1] = 4;
        b->side[1].model_slot[2] = 5;
        return;
    }
    a1 = b->side[1].army_slot + 8;
    a0 = b->side[0].army_slot;
    b->side[0].model_slot[0] = a0;
    b->side[0].model_slot[1] = 0x10;
    b->side[0].model_slot[2] = 0x11;
    b->side[1].model_slot[0] = a1;
    b->side[1].model_slot[1] = 0x12;
    b->side[1].model_slot[2] = 0x13;
}

/* @fn fn_800AE52C */
s32 fn_800AE52C(s32 side, s32 mon)
{
    BattleState* b = &lbl_801BF7E0;

    if (side < 0 || side >= BATTLE_SIDES) {
        return -1;
    }
    if (mon < 0 || mon >= BATTLE_MONSTERS) {
        return -1;
    }
    return b->side[side].model_slot[mon];
}

/* @fn fn_800AE47C */
s32 fn_800AE47C(s32* mask, s32* side, s32* mon)
{
    s32 shift;
    s32 bits;
    s32 bit;
    s32 i;
    s32 j;

    if (mask == NULL || side == NULL || mon == NULL) {
        return 0;
    }
    bits = *mask;
    if (bits == 0) {
        return 0;
    }
    for (i = 0, shift = 0; i < BATTLE_SIDES; i++, shift += 8) {
        for (j = 0; j < BATTLE_MONSTERS; j++) {
            bit = 1 << j;

            if (bits & (bit << shift)) {
                if (side != NULL) {
                    *side = i;
                }
                if (mon != NULL) {
                    *mon = j;
                }
                *mask &= ~(bit << (i * 8));
                return 1;
            }
        }
    }
    return 0;
}

/* @fn fn_800AE398 */
s32 fn_800AE398(s32 flags, s32 side, s32 mon)
{
    s32 i;

    if ((flags & 1) && fn_800B799C(side, mon) == 0) {
        return 0;
    }
    if ((flags & 2) && fn_800B7960(side, mon) == 0) {
        return 0;
    }
    for (i = 0; i < 7; i++) {
        if ((flags & (1 << (i + 3))) && fn_800B791C(side, mon, i) == 0) {
            return 0;
        }
    }
    if ((flags & 0x400) && fn_800B786C(side, mon) == 0) {
        return 0;
    }
    return 1;
}

/* @fn fn_800AE304 */
s32 fn_800AE304(s32 flags, s32 mask)
{
    s32 side;
    s32 mon;
    s32 result = 0;

    while (fn_800AE47C(&mask, &side, &mon) != 0) {
        if (fn_800AE398(flags, side, mon) != 0) {
            result |= (1 << mon) << (side * 8);
        }
    }
    return result;
}

/* @fn fn_800AE1F0 */
s32 fn_800AE1F0(s32 kind, s32 slot, s32 target, s32 duration, s32 delay, s32 age_max, s32 hold)
{
    BattlePopup* p = lbl_801BF7E0.popup;
    s32 i;

    if (slot < 0 || slot >= 0x14) {
        return 0;
    }
    if (kind < 0 || kind >= BATTLE_POPUP_FREE) {
        return 0;
    }
    for (i = 0; i < BATTLE_POPUPS; i++, p++) {
        if (p->kind == BATTLE_POPUP_FREE) {
            s32 d;

            p->shown = 0;
            p->target = target;
            d = 1;
            if (duration > 1) {
                d = duration;
            }
            p->step = (d - 1 + target) / d;
            p->age = 0;
            p->age_max = age_max > 1 ? age_max : 1;
            p->hold = p->hold_initial = hold > 1 ? hold : 1;
            p->delay = delay;
            p->row = fn_800AE140(slot);
            p->model_slot = slot;
            p->kind = kind;
            return 1;
        }
    }
    return 0;
}

/* @fn fn_800AE140 */
s32 fn_800AE140(s32 slot)
{
    BattlePopup* p = lbl_801BF7E0.popup;
    s32 count = 0;
    s32 i;

    for (i = 0; i < BATTLE_POPUPS; i++, p++) {
        if (p->kind != BATTLE_POPUP_FREE && p->model_slot == slot) {
            if (p->kind == 5) {
                count++;
            }
            count++;
        }
    }
    return count;
}

/* @fn fn_800AE080 */
s32 fn_800AE080(void)
{
    s32 active = 0;
    s32 i;
    s32 cur;
    s32 limit;
    BattlePopup* p = lbl_801BF7E0.popup;
    s32 next;

    for (i = 0; i < BATTLE_POPUPS; i++, p++) {
        if (p->kind != BATTLE_POPUP_FREE) {
            limit = p->target;
            cur = p->shown;
            if (cur < limit) {
                next = cur + p->step;
                if (next < limit) {
                    limit = next;
                }
                p->shown = limit;
            } else if (p->age >= p->age_max) {
                if (p->delay != 0) {
                    p->delay--;
                } else if (p->hold != 0) {
                    p->hold--;
                } else {
                    p->kind = BATTLE_POPUP_FREE;
                }
            }
            if (p->age < p->age_max) {
                p->age++;
            }
            active = 1;
        }
    }
    return active;
}

/* @fn fn_800ADE38 */
void fn_800ADE38(void)
{
    BattleState* b = &lbl_801BF7E0;
    BattlePopup* p = b->popup;
    MtxPtr view;
    s32 n;
    s32 j;
    s32 i;

    PopupSort e[BATTLE_POPUPS];
    s32 rank[BATTLE_POPUPS];
    Vec pos;

    view = HSD_CObjGetViewingMtxPtrDirect(cam_get_cobj(0));
    n = 0;
    for (i = 0; i < BATTLE_POPUPS; i++, p++) {
        if (p->kind != BATTLE_POPUP_FREE && model_get_center(p->model_slot, &pos) != 0
            && math_world_to_view(&pos, view, &e[n].view, NULL) != 0) {
            e[(u32) n].index = i;
            n++;
        }
    }
    for (i = 0; i < n; i++) {
        rank[i] = 0;
    }
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (e[i].view.z > e[j].view.z) {
                rank[i]++;
            } else {
                rank[j]++;
            }
        }
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (i == rank[j]) {
                fn_800AD6E4(&b->popup[e[j].index], &e[j].view);
            }
        }
    }
}

/* @fn fn_800AD6E4 */
void fn_800AD6E4(BattlePopup* p, Vec* pos)
{
    BattleState* b = &lbl_801BF7E0;
    s32 n;
    s32 count;
    s32 sx;
    s32 sy;
    s32 y;
    s32 left;
    u8 a;

    GXColor col = { 0x80, 0x80, 0x80, 0x80 };
    u16 buf[0x100];
    u16 buf2[0x100];

    if (p == NULL || pos == NULL) {
        return;
    }
    switch (p->kind) {
    case 0:
        count = n = fn_800911B8(0x100, buf, 0x41);
        break;
    case 1:
        count = n = fn_800911B8(0x100, buf, 0x42);
        break;
    case 2:
        count = n = fn_800911B8(0x100, buf, 0x43);
        break;
    case 3:
        count = n = fn_800911B8(0x100, buf, 0x44);
        break;
    case 7:
    case 8:
    case 9:
    case 10: {
        u16 code = fn_80091B60() | 0x2000;
        s32 msg = p->kind + 0x3E;

        count = 0;
        buf[count++] = code;
        buf[count++] = code;
        count += fn_800911B8(0x100 - count, buf + count, msg);
        n = count;
        break;
    }
    case 11:
    case 12:
    case 13: {
        u16 code = fn_80091B60() | 0x2000;
        s32 msg = p->kind + 0x3F;

        count = 0;
        buf[count++] = code;
        buf[count++] = code;
        count += fn_800911B8(0x100 - count, buf + count, msg);
        n = count;
        break;
    }
    default:
        n = fn_80090D1C(0x100, buf, 0, "%d", p->target);
        if (n == 0) {
            return;
        }
        count = fn_80090D1C(0x100, buf, 0, "%*d", n, p->shown);
        if (count == 0) {
            return;
        }
        break;
    }
    sx = (s32) ((633.0f * pos->x) / -pos->z);
    sy = (s32) ((633.0f * pos->y) / pos->z);
    sx = (s32) ((f32) sx + 320.0f);
    sy = (s32) ((f32) sy + 240.0f);
    left = sx - (n * 12) / 2;
    y = sy - 12 - p->row * 24;
    n = EFFECT_MIN(EFFECT_MAX(left, 16), (s32) (624.0f - (f32) (n * 12)));
    y = EFFECT_MIN(EFFECT_MAX(y, 16), 0x1B8);
    a = GAME_DIV((p->age << 7), p->age_max);
    if (a >= 0x80) {
        a = GAME_DIV((p->hold << 7), p->hold_initial);
    }
    col.a = a;
    switch (p->kind) {
    case 1:
        fn_800ABB84(0x37, (f32) (n + 12), (f32) (y + 12), 20.0f, 20.0f, a);
        col.r = col.g = 0x60;
        break;
    case 2:
        fn_800ABB84(0x3C, (f32) (n + 12), (f32) (y + 12), 20.0f, 20.0f, a);
        break;
    case 5: {
        s32 x2;
        s32 y2;
        s32 w;

        w = fn_800911B8(0x100, buf2, 0x49) * 12;
        y2 = y - 0x14;
        left = sx - w / 2;
        x2 = EFFECT_MIN(EFFECT_MAX(left, 16), (s32) (624.0f - (f32) w));
        y2 = EFFECT_MIN(EFFECT_MAX(y2, 16), 0x1B8);
        if (p->target != 0) {
            col.g = 0x80 - (p->shown << 7) / p->target;
        }
        col.b = 0;
        fn_800919C4(&col, 0x49, (f32) x2, (f32) y2, -1.0f, -1.0f, 0.0f);
        break;
    }
    case 6:
        col.r = col.b = 0;
        break;
    case 7: {
        s32 icon = 0x28;

        if (b->icon_style < 0) {
            icon = 0x30;
        }
        fn_800ABB84(icon, (f32) (n + 12), (f32) (y + 12), -1.0f, -1.0f, a);
        col.g = 0;
        break;
    }
    case 8: {
        s32 icon = 0x29;

        if (b->icon_style < 0) {
            icon = 0x31;
        }
        fn_800ABB84(icon, (f32) (n + 12), (f32) (y + 12), -1.0f, -1.0f, a);
        col.b = 0;
        break;
    }
    case 9: {
        s32 icon = 0x2A;

        if (b->icon_style < 0) {
            icon = 0x32;
        }
        fn_800ABB84(icon, (f32) (n + 12), (f32) (y + 12), -1.0f, -1.0f, a);
        col.r = col.b = 0x60;
        break;
    }
    case 10: {
        s32 icon = 0x2B;

        if (b->icon_style < 0) {
            icon = 0x33;
        }
        fn_800ABB84(icon, (f32) (n + 12), (f32) (y + 12), -1.0f, -1.0f, a);
        col.r = col.g = col.b = 0x20;
        break;
    }
    case 11:
        col.r = col.g = 0x40;
        break;
    case 12:
        col.g = col.b = 0x40;
        break;
    case 13:
        col.r = col.g = col.b = 0x20;
        break;
    }
    fn_80091810(&col, count, buf, (f32) n, (f32) y, -1.0f, -1.0f, 0.0f);
}

/* @fn fn_800AD684 */
s32 fn_800AD684(s32 side, s32 mon)
{
    Vec pos;

    if (fn_800AD378(side, mon, &pos) != 0) {
        return model_set_pos(fn_800AE52C(side, mon), &pos);
    }
    return 0;
}

/* @fn fn_800AD378 */
s32 fn_800AD378(s32 side, s32 mon, Vec* out)
{
    const MonsterDef* d0;
    const MonsterDef* d1;
    const MonsterDef* d2;
    s32 id0;
    s32 id1;
    s32 id2;

    if (side < 0 || side >= BATTLE_SIDES) {
        return 0;
    }
    if (mon < 0 || mon >= BATTLE_MONSTERS) {
        return 0;
    }
    id0 = model_get_index(fn_800AE52C(side, 0));
    id1 = model_get_index(fn_800AE52C(side, 1));
    id2 = model_get_index(fn_800AE52C(side, 2));
    d0 = fn_800A58D4(id0);
    d1 = fn_800A58D4(id1);
    d2 = fn_800A58D4(id2);
    out->y = out->x = 0.0f;
    out->z = 40.0f;
    switch (mon) {
    case 1:
        if (d0 != NULL) {
            out->x += (f32) d0->size_x / 20.0f;
        } else {
            out->x += 10.0f;
        }
        if (d1 != NULL) {
            out->x += (f32) d1->size_x / 20.0f;
            out->z += (f32) d1->size_z / 20.0f;
        } else {
            out->x += 10.0f;
            out->z += 10.0f;
        }
        break;
    case 0:
        if (d0 != NULL) {
            out->z += (f32) d0->size_z / 20.0f;
        } else {
            out->z += 10.0f;
        }
        break;
    case 2:
        if (d0 != NULL) {
            out->x -= (f32) d0->size_x / 20.0f;
        } else {
            out->x -= 10.0f;
        }
        if (d2 != NULL) {
            out->x -= (f32) d2->size_x / 20.0f;
            out->z += (f32) d2->size_z / 20.0f;
        } else {
            out->x -= 10.0f;
            out->z += 10.0f;
        }
        break;
    }
    if (side == 1) {
        out->x *= -1.0f;
        out->z *= -1.0f;
    }
    return 1;
}

/* @fn fn_800AD20C */
s32 fn_800AD20C(s32 side, s32 mon, Vec* rot, Vec* out)
{
    Mtx m;
    Vec off;
    Vec rot_local;
    s32 slot;

    if (side < 0 || side >= BATTLE_SIDES) {
        return 0;
    }
    if (mon < 0 || mon >= BATTLE_MONSTERS) {
        return 0;
    }
    slot = fn_800AE52C(side, mon);
    if (fn_800AD378(side, mon, out) == 0) {
        return 0;
    }
    if (rot == NULL) {
        if (model_get_rot(slot, &rot_local) == 0) {
            return 0;
        }
        rot = &rot_local;
    }
    if (fn_800A5828(model_get_index(slot), (f32*) &off) == 0) {
        return 0;
    }
    off.x = 0.0f;
    off.y *= 0.5f;
    off.z *= 0.5f;
    math_mtx_euler(m, rot);
    PSMTXMultVec(m, &off, &off);
    out->x += off.x;
    out->y += off.y;
    out->z += off.z;
    return 1;
}

/* @fn effect_dead_neg_one */
/* Stand-in (fakematch class): the pool of the original has -1.0f between pi (fn_800AD180) and 0.5f (fn_800AD20C), from
 * code the linker dropped or that the compiler removed. Unreferenced here; the linker drops it as well. */
f32 effect_dead_neg_one(f32 x);
f32 effect_dead_neg_one(f32 x)
{
    return x * -1.0f;
}

/* @fn fn_800AD180 */
s32 fn_800AD180(s32 mask, Vec* out)
{
    Vec v;
    s32 side;
    s32 mon;

    math_dir_to_euler(&lbl_801BF7E0.look_dir, &v);
    v.y += 3.1415927f;
    if (fn_800AE47C(&mask, &side, &mon) != 0) {
        return fn_800AD20C(side, mon, &v, out);
    }
    return 1;
}

/* @fn fn_800AD120 */
s32 fn_800AD120(s32 mask, Vec* out)
{
    s32 side;
    s32 mon;

    if (fn_800AE47C(&mask, &side, &mon) != 0) {
        return model_get_center(fn_800AE52C(side, mon), out);
    }
    return 0;
}

/* @fn fn_800ACFE0 */
s32 fn_800ACFE0(s32 mask, Vec* out)
{
    Vec v;
    s32 side;
    s32 mon;
    s32 n = 0;

    if (out == NULL) {
        return 0;
    }
    out->x = out->y = out->z = 0.0f;
    while (fn_800AE47C(&mask, &side, &mon) != 0) {
        if (model_get_center(fn_800AE52C(side, mon), &v) != 0) {
            n++;
            out->x += v.x;
            out->y += v.y;
            out->z += v.z;
        }
    }
    if (n == 0) {
        return 0;
    }
    out->x /= (f32) n;
    out->y /= (f32) n;
    out->z /= (f32) n;
    return 1;
}

/* @fn fn_800ACF80 */
s32 fn_800ACF80(s32 mask, Vec* out)
{
    s32 side;
    s32 mon;

    if (fn_800AE47C(&mask, &side, &mon) != 0) {
        return model_get_rot(fn_800AE52C(side, mon), out);
    }
    return 0;
}

/* @fn fn_800ACF20 */
s32 fn_800ACF20(s32 mask, Vec* rot)
{
    s32 side;
    s32 mon;

    if (fn_800AE47C(&mask, &side, &mon) != 0) {
        return model_set_rot(fn_800AE52C(side, mon), rot);
    }
    return 0;
}

/* @fn fn_800ACEB0 */
s32 fn_800ACEB0(s32 mask, s32 index, s32 value)
{
    s32 side;
    s32 mon;

    if (fn_800AE47C(&mask, &side, &mon) != 0) {
        return fn_80095844(fn_800AE52C(side, mon), index, value);
    }
    return 0;
}

/* @fn fn_800ACE40 */
s32 fn_800ACE40(s32 mask, s32 index, Vec* out)
{
    s32 side;
    s32 mon;

    if (fn_800AE47C(&mask, &side, &mon) != 0) {
        return fn_8009575C(fn_800AE52C(side, mon), index, out);
    }
    return 0;
}

/* @fn fn_800ACDB8 */
s32 fn_800ACDB8(s32 mask, u16 life, s32 blend, GXColor* color_from, GXColor* color_to, u8* part_mask, s32 flag)
{
    s32 side;
    s32 mon;

    if (fn_800AE47C(&mask, &side, &mon) != 0) {
        return model_spawn_afterimage(fn_800AE52C(side, mon), life, blend, color_from, color_to, part_mask, flag);
    }
    return 0;
}

