/*
 * The number helpers ui_num_printf (colour) and ui_num_printf_alpha (alpha) take the colour or alpha and the format
 * before the floats in their definitions (ui.h). The original's calls evaluate the float arguments first: their
 * literals enter the .rodata pool before the format strings (4.0 before "%2d", 6.0 before "/%4d"). So the console build
 * declares them with the floats first. The argument registers are the same either way, as floats and integers are
 * passed separately. The calls are written BATTLE_NUM_C/_A(flags, x, y, w, h, spacing, colour, fmt, ...), like HUD_TEXT
 * in hud.c. On PC the real prototypes are used and the macros put the arguments back in the definition's order.
 */
#ifndef TARGET_PC
#define UI_TEXT_FLOAT_FIRST
/* battle_cam_place passes its frame count to cam_fx_start as a full int (camera.h says u16): the console build sees an
   s32 view, see below. */
#define cam_fx_start cam_fx_start_hdr
/* game_pad_get_stick returns s8 (pad.h); the console build sees an int view, see below. */
#define game_pad_get_stick game_pad_get_stick_hdr
#endif
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <game/battle_types.h>
#include <game/gdiv.h>
#include <game/asset_path.h>
#include <game/camera.h>
#include <game/card_data.h>
#include <game/dvd_file.h>
#include <game/gxstate.h>
#include <game/light.h>
#include <game/battle.h>
#include <game/effect_module.h>
#include <game/fog.h>
#include <game/card_menu.h>
#include <game/event.h>
#include <game/math.h>
#include <game/model.h>
#include <game/sound_if.h>
#include <game/sys_init.h>
#include <game/text.h>
#include <game/hud.h>
#include <game/ui.h>
#include <game/sin.h>
#include <game/scene.h>
#include <game/fade.h>
#include <game/game.h>
#include <sysdolphin/baselib/cobj.h>
#include <sysdolphin/baselib/random.h>
#include <game/pad.h>
#ifdef TARGET_PC
#define BATTLE_NUM_C(flags, x, y, w, h, sp, color, fmt, ...) ui_num_printf(flags, color, fmt, x, y, w, h, sp, ##__VA_ARGS__)
#define BATTLE_NUM_A(flags, x, y, w, h, sp, alpha, fmt, ...) ui_num_printf_alpha(flags, alpha, fmt, x, y, w, h, sp, ##__VA_ARGS__)
#else
int ui_num_printf(int flags, f32 x, f32 y, f32 w, f32 h, f32 spacing, GXColor* color, const char* fmt, ...);
int ui_num_printf_alpha(int flags, f32 x, f32 y, f32 w, f32 h, f32 spacing, u8 alpha, const char* fmt, ...);
#define BATTLE_NUM_C ui_num_printf
#define BATTLE_NUM_A ui_num_printf_alpha
/* Console view of cam_fx_start with the frame count as s32. The original passes battle_cam_place's count without the
   u16 truncation the camera.h prototype would add. camera.c truncates it itself where it stores it, so both views
   behave the same. */
#undef cam_fx_start
int cam_fx_start(s32 slot, s8 tag, s32 mode, s32 frames, Vec* target);
/* Console view of game_pad_get_stick (pad.c) returning int. The battle code reads the stick as a plain int and
   sign-extends it at the use. There is no sign extension right after the call, which pad.h's s8 prototype implies. The
   value is the same: pad.c returns the s8 already sign-extended. The PC build uses pad.h's prototype. */
#undef game_pad_get_stick
int game_pad_get_stick(s32 port, s32 kind);
#endif

#ifdef TARGET_PC
/* PC build: where the target marker of monster `mon` of `side` was drawn (prim units), for the mouse. */
void port_battle_marker_note(s32 side, s32 mon, s32 x, s32 y);

/* Optional hooks (battle.h); NULL keeps the original behaviour. */
s32 (*battle_pad_port_hook)(s32 side);
u32 (*battle_pad_mask_hook)(void);
s32 (*battle_force_end_hook)(void);
s32 (*battle_hide_menu_hook)(s32 side);
s32 (*battle_turn_timeout_hook)(s32 side);
s32 (*battle_cpu_menu_back_hook)(s32 side, s32 phase);
s32 (*battle_skip_results_hook)(void);
s32 (*battle_view_side_hook)(void);
MtxPtr (*battle_screen_view_hook)(MtxPtr view);

/* 1 when the hook skips the result phases' side-0 view (jingle, experience windows, the hand's result animation). */
static s32 battle_skip_results(void)
{
    return battle_skip_results_hook != NULL && battle_skip_results_hook() != 0;
}

/* The side drawn as the player's (bottom plates): 0 without a hook. */
static s32 battle_view_side(void)
{
    return battle_view_side_hook != NULL ? (battle_view_side_hook() & 1) : 0;
}

/* 1 unless the hide hook hides the command menu of the side of the first monster in actor (a side*8 + monster bit
   mask). */
static s32 battle_menu_shown(s32 actor)
{
    s32 side;
    s32 mon;

    if (battle_hide_menu_hook == NULL || battle_mask_pop(&actor, &side, &mon) == 0) {
        return 1;
    }
    return battle_hide_menu_hook(side) == 0;
}

/* The pad port side's commands are read from (port 0 without a hook). */
#define BATTLE_PAD(side) (battle_pad_port_hook != NULL ? battle_pad_port_hook(side) : 0)
/* battle_update's shared reads: the OR over the hook's ports (port 0 only without a hook). */
#define BATTLE_PAD_SHARED(kind) game_pad_query_ports(battle_pad_mask_hook != NULL ? battle_pad_mask_hook() : 1u, kind, -1)
/* The screen position of side's HUD pieces: side 0's place (bottom plates, left summary column) holds the view side. */
#define BATTLE_VIEW_SIDE(side) ((side) ^ battle_view_side())
#else
#define BATTLE_PAD(side) 0
#define BATTLE_PAD_SHARED(kind) game_pad_query(0, kind, -1)
#define BATTLE_VIEW_SIDE(side) (side)
#endif

/* One popup that passed the visibility test in battle_popups_draw: its index and its position in camera space. */
/* A 4-vertex textured prim with a colour per vertex (tag 0x78, vtx_prog 0x9DB9DB9DB9DB), the layout
   battle_draw_image_ex and battle_draw_image_ex_u8 build. */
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

/* A 4-vertex untextured prim with a colour per vertex (tag 0x58, vtx_prog 0x9B9B9B9B), the layout of
   battle_draw_highlight_bar. */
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
 * Layout placeholders for the unit's data in front of the code's own objects. They are to be split into the real
 * objects by the workers who match their users, then replaced by typed definitions.
 *  - .rodata 0x8017A6C0..0x8017A8C4: the file-scope tables and strings (three u8 tables, ten Shift-JIS menu strings,
 *    the command table's constants). Then the aggregate templates of the functions after battle_popup_draw in reverse
 *    function order. Everything the code reaches through the unit's pool anchor (0x8017A6C0) has its offset from here.
 *  - .data 0x8018C3E8: a 0x150 byte table of 12 byte records {u16, u16, const char*, u16, u16} (command menu entries:
 *    bit mask, flags, name, message index). The first jump tables follow it. It is defined below (`battle_menu`) with
 *    the original's contents.
 * Their bytes are the original's .rodata contents.
 */
/* The first object of the unit's .rodata (the pool anchor 0x8017A6C0): the display row of each monster index. */
static const u8 battle_hud_slot[4] = { 1, 0, 2, 0 };

/* Monster pairs that make a combination (two monster ids, the combination that results), battle_pair_combo. */
static const u8 battle_combo_pair[9][3] = {
    { 0x0C, 0x13, 0x0F }, /* Baby Dragon + Time Wizard: Thousand Dragon */
    { 0x52, 0x06, 0x07 }, /* Summoned Skull + Red-Eyes B. Dragon: B. Skull Dragon */
    { 0x06, 0x0B, 0x09 }, /* Red-Eyes B. Dragon + Meteor Dragon: Meteor B. Dragon */
    { 0x35, 0x05, 0x0E }, /* Gaia The Fierce Knight + Curse of Dragon: Gaia the Dragon Champion */
    { 0x41, 0x4A, 0x45 }, /* Battle Ox + Mystic Horseman: Rabid Horseman */
    { 0x86, 0x6E, 0x87 }, /* Thunder Dragon + Two-Headed King Rex: Twin-Headed Thunder Dragon */
    { 0x50, 0x4F, 0x4E }, /* Wing Eagle + Mavelus: Crimson Sunbird */
    { 0x12, 0x1E, 0x1C }, /* Mystical Elf + Dark Elf: Cosmo Queen */
    { 0x4C, 0xB0, 0x4D }, /* Gazelle the King of Mythical Beasts + Berfomet: Chimera the Flying Mythical Beast */
};

/* Monster trios that make a combination (three monster ids, the combination that results), battle_side_combo. */
static const u8 battle_combo_trio[3][4] = {
    { 0x00, 0xAC, 0xAD, 0x02 }, /* the three Blue-Eyes White Dragons: Blue-Eyes Ultimate Dragon */
    { 0x85, 0x24, 0x8C, 0x30 }, /* Sanga of the Thunder, Kazejin, Suijin: Gate Guardian */
    { 0x9A, 0x9B, 0x9C, 0xA0 }, /* Alpha, Beta, Gamma The Magnet Warrior: Valkyrion the Magna Warrior */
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
 * The command menu: the original's .data table at 0x8018C3E8 (0x150 bytes on the console). It has 4 rows of 7 entries
 * { button mask, enabled, kind, pad, name, message index, pad }. `name` is the Shift-JIS label of the entry: a string
 * of effect_rodata_head (only its being non-NULL matters while a message index is set). In row 1 it is the glyph buffer
 * of the skill (battle_menu_skill_codes[i], filled by battle_menu_row_build). An unused entry has no name and the
 * message index 0x8000. The braces name the fields, so the bit-field byte (enabled, kind) is right under either bit
 * order; the console's table has 0x80 | kind in that byte. (A zero table never lets the player choose a command:
 * battle_turn_step takes a button only for entries with a name, so the battle would wait in phase 5 for ever.)
 */
extern u16 battle_menu_skill_codes[3][0x28];
#define effect_menu_str(off) ((void*) &effect_rodata_head[off])
static BattleMenuRow battle_menu[4] = {
    { {
        { PAD_BUTTON_A, 1, 0, 0x00, effect_menu_str(0x00), 0x0035, 0x0000 },
        { PAD_TRIGGER_Z, 1, 4, 0x00, effect_menu_str(0x0C), 0x0036, 0x0000 },
        { PAD_BUTTON_X, 1, 2, 0x00, effect_menu_str(0x18), 0x0037, 0x0000 },
        { PAD_BUTTON_Y, 1, 3, 0x00, effect_menu_str(0x24), 0x0038, 0x0000 },
        { PAD_TRIGGER_L, 1, 5, 0x00, effect_menu_str(0x30), 0x0039, 0x0000 },
        { PAD_TRIGGER_R, 1, 6, 0x00, effect_menu_str(0x38), 0x003A, 0x0000 },
        { PAD_BUTTON_B, 1, 1, 0x00, effect_menu_str(0x44), 0x003B, 0x0000 },
    } },
    { {
        { PAD_BUTTON_A, 1, 0, 0x00, (u16*)battle_menu_skill_codes[0], 0x4000, 0x0000 },
        { PAD_BUTTON_Y, 1, 3, 0x00, (u16*)battle_menu_skill_codes[1], 0x4000, 0x0000 },
        { PAD_BUTTON_X, 1, 2, 0x00, (u16*)battle_menu_skill_codes[2], 0x4000, 0x0000 },
        { PAD_BUTTON_B, 1, 1, 0x00, effect_menu_str(0x50), 0x003C, 0x0000 },
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
    } },
    { {
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { PAD_BUTTON_A, 1, 0, 0x00, effect_menu_str(0x58), 0x003D, 0x0000 },
        { PAD_BUTTON_Y, 1, 3, 0x00, effect_menu_str(0x60), 0x003E, 0x0000 },
        { PAD_BUTTON_B, 1, 1, 0x00, effect_menu_str(0x50), 0x003F, 0x0000 },
    } },
    { {
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { 0x0000, 1, 0, 0x00, NULL, 0x8000, 0x0000 },
        { PAD_BUTTON_B, 1, 1, 0x00, effect_menu_str(0x50), 0x0040, 0x0000 },
    } },
};
#undef effect_menu_str

BattleState g_battle;
u16 battle_menu_skill_codes[3][0x28];

/* Starts a battle in `arena` with lighting set `story` (0-2). Resets the battle state and both sides, sets the arena's
   terrain and attaches the army-slot monsters. Then loads the assets, builds the arena, sets up the camera and starts
   the music. `flags` choose the set-up steps: 4 load the monsters' assets, 8 hide unloaded models for their fade-in,
   0x10 set up the monster models. */
void battle_enter(s32 flags, s32 arena, s32 story)
{
    BattleState* b = &g_battle;
    BattleSide* bs;
    int i;
    s32 terrain;

    for (i = 0, bs = b->side; i < 2; i++, bs++) {
        bs->merged_mask = 0;
        bs->merged_into = 0;
        bs->score = 0;
        bs->score_shown = 0;
        bs->unk10C = 0;
        bs->fled = 0;
        battle_marshal_ability(i);
    }
    for (i = 0; i < BATTLE_POPUPS; i++) {
        b->popup[i].kind = BATTLE_POPUP_FREE;
    }
    b->acting = 0;
    b->acting_latch = 0;
    b->targets = 0;
    b->menu_actor = 0;
    b->banner_actor = 0;
    b->skill_slot = 0;
    b->excluded = 0;
    b->roll_mask = 0;
    b->fx_slot = -1;
    b->phase_scratch = 0;
    b->phase_arg = 0;
    b->phase_mode = 0;
    b->info_row = 0;
    b->arena = arena;
    b->story = story;
    b->order_head = 0;
    b->order_pos = 6;
    b->timer = 0;
    b->phase = BATTLE_PHASE_INIT;
    b->next_phase = BATTLE_PHASE_MENU_ENTER;
    b->after_phase = BATTLE_PHASE_MENU_CAMERA;
    b->hud_hold = 0;
    b->plate_fade = 0x80;
    b->top_plate_slide = 0;
    b->top_plate_slide_step = -0x10;
    b->result_fade = 0;
    b->summary_fade = 0;
    b->command_fade = 0;
    b->card_list_fade = 0;
    b->info_fade = 0;
    b->info_detail_fade = 0;
    b->marker_fade = 0;
    b->banner = 4;
    b->banner_fade = 0;
    b->hud_dim = 0x80;
    b->icon_style = 4;
    b->winner = 2;
    b->dbg_overlay_saved = dbg_overlay_get();
    dbg_overlay_set(0);
    b->fl.slow = 0;
    b->fl.step_saved = sys_step_get();
    sys_step_set(0);
    b->fl.go_done = 0;
    b->fl.show_plates = 1;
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
    game_set_terrain(terrain);
    battle_assign_model_slots(flags);
    battle_attach_all(flags);
    battle_load_assets(flags);
    if (flags & 0x10) {
        battle_setup_models(flags);
    }
    battle_build_arena(arena, story);
    battle_cam_setup();
    ui_frame_set_palette(0, -1, -1, -1, -1);
    ui_frame_set_palette(1, -1, -1, -1, -1);
    ui_frame_set_palette(2, -1, -1, -1, -1);
    ui_font_set_palette(0, -1, -1, -1);
    ui_boxes_reset();
    cam_fx_clear_all();
    battle_start_music();
}

/* Loads the battle's common assets (and the ranking pictures in the title demo); with flags bit 4 also each side's
   marshal and every monster's card assets. */
void battle_load_assets(s32 flags)
{
    BattleState* b = &g_battle;
    Formation* f;
    s32 scene;
    s32 side;
    s32 mon;
    BattleMonster* bm;

    scene = sys_scene_get(-1);
    asset_load(4, 0, 0);
    if (scene == SCENE_TITLE) {
        asset_load(0, 6, 0);
        cmenu_load_ranking_pictures();
    }
    if (flags & 4) {
        for (side = 0; side < 2; side++) {
            int slot = battle_side_army_slot(side);
            ArmySlot* as = army_slot_get(side, slot);

            f = formation_get(side, as->id & 0xF);
            if (f != NULL && f->marshal < 0x39) {
                asset_load(5, f->marshal, f->marshal);
            }
        }
        for (side = 0; side < 2; side++) {
            bm = b->side[side].monster;
            for (mon = 0; mon < 3; mon++, bm++) {
                if (bm->slot != NULL && bm->slot->id < MONSTER_NONE) {
                    asset_load(1, bm->slot->id, monster_card_number(bm->slot->id));
                }
            }
        }
    }
}

/* Sets up the arena for lighting set `story`: its eight lights and fog, and its 20 scenery placements in model slots
   0x14-0x27 (visibility, fog, shadow pass, joint masks, position, rotation). The God arenas get their tints; the
   pointing hand (slot 0x27) is tinted, moved far away and hidden. */
void battle_build_arena(s32 arena_id, s32 story)
{
    ArenaDef* arena = (ArenaDef*) arena_def_get(arena_id);
    GXColor color;
    GXColor dimmed = { 0, 0, 0, 0x80 };
    Vec far;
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
    s32 arena_flags;
    s32 id;
    s32 lf;
    u8 low;
    const BattleStatusTint* tp;

    dimmed.r = g_battle.hud_dim;
    dimmed.g = g_battle.hud_dim;
    color = dimmed;
    far = (Vec){ 0.0f, 100000.0f, 0.0f };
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
            light_remove(i);
            break;
        case 1:
            light_set_ambient(i, lf, &l->color);
            break;
        case 2:
            light_set_infinite(i, lf, &l->color, &l->pos);
            break;
        case 3:
            light_set_point(i, lf, &l->color, &l->pos, (HSD_LightPointDesc*) l->desc);
            break;
        case 4:
            light_set_point_attn(i, lf, &l->color, &l->pos, (HSD_LightAttn*) l->desc);
            break;
        case 5:
            light_set_spot(i, lf, &l->color, &l->pos, &l->interest, (HSD_LightSpotDesc*) l->desc);
            break;
        case 6:
            light_set_spot_attn(i, lf, &l->color, &l->pos, &l->interest, (HSD_LightAttn*) l->desc);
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
        arena_flags = (p->flags_e >> 1) & 0x7F;
        if (arena_flags & (1 << (story * 2))) {
            vis = 1;
        }
        if ((arena_flags & (2 << (story * 2))) && (s32) (10.0f * ((f32) HSD_Rand() / 65536.0f)) == 0) {
            vis = 1;
        }
        model_set_visible(slot, vis);
        if (PLACE_FOG_BITS(p) & (1 << story)) {
            model_set_fog(slot, 1);
            has_a = 1;
        } else {
            model_set_fog(slot, 0);
        }
        if ((p->flags_f >> 3) & 7 & (1 << story)) {
            model_set_shadow_pass(slot, 1);
            has_b = 1;
        } else {
            model_set_shadow_pass(slot, 0);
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
        model_set_fog(i, has_a);
        model_set_user_flag(i, has_b);
    }
    if (arena_id == ARENA_GOD_ENEMY || arena_id == ARENA_GOD_PLAYER || arena_id == ARENA_GOD_BOTH) {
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
        for (i = 0; i < 2; i++) {
            tp = &tint[arena_id == ARENA_GOD_BOTH][story][i];
            model_set_color_b(i + MODEL_SLOT_SCENERY, tp->blend, (GXColor*) tp->rgb);
        }
    }
    model_set_color_b(MODEL_SLOT_POINTER, 1, &color);
    model_set_pos(MODEL_SLOT_POINTER, &far);
    model_set_visible(MODEL_SLOT_POINTER, 0);
}

/* Loads and shows every battle monster's model (side 0 turned to face side 1) at a random start frame, empties unused
   slots and puts each monster in place. With flags bit 4 also loads their sounds and effect modules. */
void battle_setup_models(s32 flags)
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
        bs = &g_battle.side[side];
        bm = bs->monster;
        for (mon = 0; mon < 3; mon++, bm++) {
            ms = battle_mon_model_slot(side, mon);
            if (bm->slot != NULL && bm->slot->id < MONSTER_NONE) {
                id = monster_card_number(bm->slot->id);
                frames = model_get_anim_length(ms, -1);
                model_set_visible(ms, 1);
                model_set_track_bounds(ms, 1);
                if (id != model_get_id(ms)) {
                    model_load(ms, id);
                }
                model_set_rot(ms, side == 0 ? &rot : 0);
                model_set_frame0(ms, (f32) (s32) ((f32) frames * ((f32) HSD_Rand() / 65536.0f)));
            } else {
                model_empty(ms, MODEL_ID_NONE);
            }
        }
    }
    for (side = 0; side < 2; side++) {
        for (mon = 0; mon < 3; mon++) {
            battle_mon_put_in_place(side, mon);
        }
    }
    if (flags & 4) {
        battle_load_mon_assets(0xFFFF);
    }
}

/* Sets up the battle camera: the centre and minimum distance (larger in the God arenas), and each grid cell's distance
   from the arena's positions. Then picks a random start cell and places the camera there. */
void battle_cam_setup(void)
{
    BattleState* b = &g_battle;
    ArenaDef* arena = (ArenaDef*) arena_def_get(b->arena);
    s32 n1;
    s32 n2;
    s32 i;
    s32 j;

    b->cam_pos_idx[0] = 3;
    b->cam_pos_idx[1] = 1;
    b->cam_pos_idx[2] = 0;
    b->cam_pos_idx[3] = 0;
    b->cam_min = 140.0f;
    {
        Vec center = { 0.0f, 15.0f, 0.0f };
        b->cam_center = center;
    }
    if (b->arena == ARENA_GOD_ENEMY || b->arena == ARENA_GOD_PLAYER || b->arena == ARENA_GOD_BOTH) {
        switch (b->arena) {
        case ARENA_GOD_ENEMY:
            b->cam_min = 220.0f;
            {
                Vec center = { 0.0f, 60.0f, -60.0f };
                b->cam_center = center;
            }
            break;
        case ARENA_GOD_PLAYER:
            b->cam_min = 220.0f;
            {
                Vec center = { 0.0f, 60.0f, 60.0f };
                b->cam_center = center;
            }
            break;
        case ARENA_GOD_BOTH:
            b->cam_min = 500.0f;
            {
                Vec center = { 0.0f, 95.0f, 0.0f };
                b->cam_center = center;
            }
            break;
        }
        b->cam_pos_idx[0] = 2;
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 3; j++) {
            b->cam[i][j] = PSVECDistance(&arena->cam_pos_a[i][j], &b->cam_center);
        }
    }
    n1 = (s32) (10.0f * ((f32) HSD_Rand() / 65536.0f));
    n2 = (s32) (3.0f * ((f32) HSD_Rand() / 65536.0f));
    while (n1-- != 0) {
        battle_cam_cursor_step(0, 1, 0);
    }
    while (n2-- != 0) {
        battle_cam_cursor_step(0, 0, 1);
    }
    battle_cam_place(0, 0, 0);
}

/* Pushes every camera grid cell out until the monsters fit the view (passes at depths -1000 and 20); the camera's eye
   is restored afterwards. */
void battle_cam_fit_positions(void)
{
    const ArenaDef* arena = arena_def_get(g_battle.arena);
    Vec eye;
    Vec interest;
    s32 i;
    s32 j;

    cam_get_eye(0, &eye);
    cam_get_interest(0, &interest);
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 3; j++) {
            cam_set_eye(0, (Vec*) &arena->cam_pos_a[i][j]);
            battle_cam_push_out(i, j, -1000.0f);
            battle_cam_push_out(i, j, 20.0f);
        }
    }
    cam_set_eye(0, &eye);
}

/* Starts the battle music: the theme follows the story and whether side 1 is its army's first slot, with special themes
   for some enemy marshals and in challenge mode. The title demo plays none. */
void battle_start_music(void)
{
    static const u16 battle_bgm[3][2] = { { BGM_BATTLE_YUGI_A, BGM_BATTLE_YUGI_B }, { BGM_BATTLE_SETO_A, BGM_BATTLE_SETO_B }, { BGM_BATTLE_JOEY_A, BGM_BATTLE_JOEY_B } };
    BattleState* b = &g_battle;
    ArmySlot* as = army_slot_get(1, b->side[1].army_slot);
    Formation* f = formation_get(1, as->id & 0xF);
    s32 scene = sys_scene_get(-1);
    const u16* row = battle_bgm[game_get_story()];
    s32 cue = row[b->side[1].army_slot == 0];

    if (scene != SCENE_TITLE) {
        if (f != NULL) {
            if (scene == SCENE_CARD_MENU_B) {
                if (dbg_var_get(DBG_VAR_CHALLENGE_LEVEL) >= 5) {
                    cue = row[0];
                    switch (f->marshal) {
                    case 0x30:
                    case 0x1C:
                        cue = BGM_BATTLE_BOSS_2;
                        break;
                    case 0x1D:
                        cue = BGM_BATTLE_BOSS_3;
                        break;
                    }
                } else {
                    cue = BGM_BATTLE_CHALLENGE;
                }
            } else {
                switch (f->marshal) {
                case 0x11:
                case 0x14:
                case 0x1B:
                case 0x2F:
                    cue = BGM_BATTLE_BOSS_1;
                    break;
                case 0x1C:
                    cue = BGM_BATTLE_BOSS_2;
                    break;
                case 0x1D:
                case 0x30:
                    cue = BGM_BATTLE_BOSS_3;
                    break;
                default:
                    if (f->marshal >= 0x38) {
                        cue = BGM_BATTLE_NO_MARSHAL;
                    }
                    break;
                }
            }
        }
        snd_play(BGM_MAP_PAUSE);
        snd_play(cue);
    }
}

/* Empty in the retail game: the battle calls it with an event number at many points (attacks, specials, results). */
void battle_note_event(s32 side, s32 mon, s32 v)
{
}

/* Links both sides' monsters to their army-slot monsters (stats recomputed). With flags bit 8 hides models that are not
   loaded or belong to a dead monster, then applies every monster's traits. */
void battle_attach_all(s32 flags)
{
    BattleSide* bs;
    BattleState* b = &g_battle;
    s32 ms;
    BattleMonster* bm;
    s32 side;
    s32 mon;
    ArmySlotMonster* from;
    s32 id;

    for (side = 0; side < 2; side++) {
        bs = &b->side[side];
        bm = bs->monster;
        from = &army_slot_refresh(side, bs->army_slot, -1, 0)->monster[0];
        for (mon = 0; mon < 3; mon++) {
            battle_mon_init(bm++, from++);
        }
    }
    if (flags & 8) {
        for (side = 0; side < 2; side++) {
            BattleMonster* m;
            bs = &b->side[side];
            m = bs->monster;
            /* Counts with `mon` again; the model slot goes into `ms`, the card number into `id`. */
            for (mon = 0; mon < 3; mon++, m++) {
                if (m->slot != NULL) {
                    ms = battle_mon_model_slot(side, mon);
                    id = monster_card_number(m->slot->id);
                    if (model_get_id(ms) != id || model_is_loaded(ms) == 0 || battle_mon_is_alive(side, mon) == 0) {
                        model_set_alpha(ms, 0);
                    }
                }
            }
        }
    }
    for (side = 0; side < 2; side++) {
        for (mon = 0; mon < 3; mon++) {
            battle_apply_traits(3, side, mon);
        }
    }
}

/* Re-links the monsters in `mask` (bit side * 8 + monster) to their army slots; flags bit 2 resets them in place.
   Reapplies their traits with bit 8 and loads their assets with bit 4. */
void battle_attach_mask(s32 flags, s32 mask)
{
    BattleState* b = &g_battle;
    s32 mk;
    s32 s;
    s32 m;
    BattleSide* bs;
    BattleMonster* bm;
    ArmySlot* as;
    ArmySlotMonster* from;

    mk = mask;
    while (battle_mask_pop(&mk, &s, &m) != 0) {
        bs = &b->side[s];
        bm = &bs->monster[m];
        as = army_slot_refresh(s, bs->army_slot, -1, 0);
        if ((flags & 2) != 0) {
            from = NULL;
        } else {
            from = &as->monster[m];
        }
        battle_mon_reset(bm, from);
    }
    if (flags & 8) {
        mk = mask;
        while (battle_mask_pop(&mk, &s, &m) != 0) {
            battle_apply_traits(3, s, m);
        }
    }
    if (flags & 4) {
        battle_load_mon_assets(mask);
    }
}

/* Loads the sound groups of the monsters in `mask`, then revives and loads their attack and special-attack effect
   modules. */
void battle_load_mon_assets(s32 mask)
{
    BattleState* b = &g_battle;
    s32 mk;
    s32 s;
    s32 m;
    BattleMonster* bm;

    mk = mask;
    while (battle_mask_pop(&mk, &s, &m) != 0) {
        battle_mon_load_sounds(s, m, 0);
    }
    mk = mask;
    while (battle_mask_pop(&mk, &s, &m) != 0) {
        bm = &b->side[s].monster[m];
        if (bm->slot != NULL && bm->slot->id < MONSTER_NONE) {
            effect_module_revive(0, MON_FX_B(bm->slot->id));
            if (bm->slot->def->fxm.w.fx_module < 0xFFF) {
                effect_module_revive(1, bm->slot->def->fxm.w.fx_module);
            }
        }
    }
    mk = mask;
    while (battle_mask_pop(&mk, &s, &m) != 0) {
        bm = &b->side[s].monster[m];
        if (bm->slot != NULL && bm->slot->id < MONSTER_NONE) {
            effect_module_load(0, MON_FX_B(bm->slot->id), 2, 0);
            if (bm->slot->def->fxm.w.fx_module < 0xFFF) {
                effect_module_load(1, bm->slot->def->fxm.w.fx_module, 1, 0);
            }
        }
    }
}

/* Clears a battle monster and links it to army-slot monster `from`, with full energy and its current HP shown. */
void battle_mon_init(BattleMonster* m, ArmySlotMonster* from)
{
    if (m != NULL) {
        game_memset(m, 0, sizeof(BattleMonster));
        if (from != NULL && from->id < MONSTER_NONE) {
            m->slot = from;
            m->hp_shown = from->stats.hp;
            m->energy = from->stats.energy_max;
        }
        m->stance_bits.link_a = 3;
        m->stance_bits.link_b = 3;
    }
}

/* Re-links a battle monster to `from` (when given) and clears its battle-only state: power, links, guard, statuses and
   trait bits. */
void battle_mon_reset(BattleMonster* m, ArmySlotMonster* from)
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
        m->stance_bits.link_a = 3;
        m->stance_bits.link_b = 3;
        m->stance_bits.guard = 0;
        m->sa.timer0 = 0;
        m->sa.s1 = 0;
        m->sa.s2 = 0;
        m->sa.s3 = 0;
        m->sb.timer4 = 0;
        m->sb.s5 = 0;
        m->sb.s6 = 0;
        m->sb.s7 = 0;
        m->sb.active = 0;
        m->protect_bits.immune = 0;
        m->protect_bits.reduced = 0;
    }
}

/* Sets the side's marshal_active flag when its marshal has reached the level of ability 4 (the one God cards need). */
void battle_marshal_ability(s32 side)
{
    BattleSide* bs = &g_battle.side[side];
    ArmySlot* as = army_slot_get(side, bs->army_slot);
    s32 i;

    bs->marshal_active = 0;
    if (as == NULL || as->marshal_def == NULL) {
        return;
    }
    /* One marshal ability, walked as a list of one as in the HUD's marshal panel (hud.c). */
    for (i = 0; i < 1; i++) {
        if (as->marshal_def->ability_level != 0 && as->marshal_def->ability_level <= as->marshal.level) {
            switch (as->marshal_def->ability) {
            case 4:
                bs->marshal_active = 1;
                break;
            }
        }
    }
}

/* Applies a monster's traits (flags bit 1: regeneration, immunity, Magic Craft power, reduced damage). Checks its
   special attack (bit 2): sets the special-ready bit and, for a combined special, links the partner allies. */
void battle_apply_traits(s32 flags, s32 side, s32 mon)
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
    s32 packed;
    u8 hi;

    bs = &g_battle.side[side];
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
                        battle_apply_status(bm, BATTLE_STATUS_REGEN, def->trait[i].value);
                        break;
                    case 2:
                        bm->protect_bits.immune = 1;
                        break;
                    case 3:
                        bm->power += def->trait[i].value;
                        break;
                    case 0x15:
                        bm->protect_bits.reduced = 1;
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
                    packed = def->fx.eff_val2;
                    hi = packed >> 8;
                    lo = packed & 0xFF;
                    if (m1 != NULL && m2 != NULL) {
                        if (m1->id == hi && m2->id == lo) {
                            bm->stance_bits.link_a = n1;
                            bm->stance_bits.link_b = n2;
                            bm->sb.active = 1;
                            return;
                        }
                        if (m1->id == lo && m2->id == hi) {
                            bm->stance_bits.link_b = n1;
                            bm->stance_bits.link_a = n2;
                            bm->sb.active = 1;
                            return;
                        }
                    }
                } else {
                    lo = def->fx.eff_val2;
                    if (m1 != NULL && m1->id == lo) {
                        bm->stance_bits.link_a = n1;
                        bm->sb.active = 1;
                        return;
                    }
                    if (m2 != NULL && m2->id == lo) {
                        bm->stance_bits.link_a = n2;
                        bm->sb.active = 1;
                        return;
                    }
                }
                break;
            case 8:
                if (battle_has_special_card(st) != 0) {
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

/* Returns 1 if one of the monster's three equipped cards is a category 0 card with sub_effect 2. */
s32 battle_has_special_card(MonsterStats* st)
{
    const SkillDef* sk;
    s32 i;

    if (st == NULL) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        sk = skill_def_get(st->skill[i].id);
        if (sk != NULL && sk->category == 0 && sk->sub_effect == 2) {
            return 1;
        }
    }
    return 0;
}

/* Leaves the battle: releases its assets and restores the debug overlay and step setting saved by battle_enter. */
void battle_exit(void)
{
    BattleState* b = &g_battle;
    s32 scene = sys_scene_get(-1);

    asset_release(4, 0);
    if (scene == SCENE_TITLE) {
        asset_release(0, 6);
    }
    dbg_overlay_set(b->dbg_overlay_saved);
    sys_step_set(b->fl.step_saved);
}

/* The battle scene's update, once per tick: the pad, the pointing hand, the HUD fades, the intro's load wait and the
   phase machine. The result phases (0x7F-0x83) run here; every other phase goes to battle_turn_step. */
void battle_update(void)
{
    s32 count;
    s32 anyfx;
    s32 energy;
    s32 full;
    s32 d1;
    BattleState* b = &g_battle;
    s32 scene = sys_scene_get(-1);
    s32 dbg = dbg_overlay_get();
    s32 popups = battle_popups_update();
    Vec bb[2];
    Vec pos;
    s32 side = 0;
    s32 mon = 0;
    s32 sel;
    s32 out;
    s32 held_start = 0;
    s32 show_command = 0;
    s32 show_card_list = 0;
    s32 show_info = 0;
    s32 show_info_detail = 0;
    s32 show_banner = 0;
    s32 ai = 2;
    u32 pressed;
    u32 held;
    s32 val;
    s32 i;
    s32 j;
    s32 ms;
    s32 delay;
    s32 kind;
    s32 bonus;
    s32 d2;
    u8 res;
    BattleSide* bs;
    BattleMonster* bm;
    ArmySlot* as;
    ArmySlot* as1;
    u8 u;

    /* In the title demo START, or the start of a third queue round, ends the battle; in phase 5 the camera keeps
       stepping. */
    pressed = BATTLE_PAD_SHARED(1);
    BATTLE_PAD_SHARED(2);
    held = BATTLE_PAD_SHARED(0);
    if (scene == SCENE_TITLE) {
        if ((pressed & PAD_BUTTON_START) || b->order_head > 2) {
            scene_request_pop();
            return;
        }
        if (b->phase == BATTLE_PHASE_COMMAND) {
            battle_cam_cursor_step(0, 1, 1);
        }
    } else {
        val = !cam_is_model_cam_playing();
        if (b->fl.wait_load) {
            val = 0;
        }
#ifdef TARGET_PC
        /* the hand's win or lose animation (sets 1, 2 from phase 0x7F) is side 0's view */
        if (b->phase >= BATTLE_PHASE_RESULT && battle_skip_results()) {
            val = 0;
        }
#endif
        model_set_visible(MODEL_SLOT_POINTER, val);
    }
    /* While a camera effect runs with fl.slow set, the debug overlay level rises step by step; afterwards it falls
       back. */
    ui_dash_step();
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
    /* The C-stick slides the top row of HP plates off the screen and back. */
    if (b->plate_fade != 0 && (pressed & (PAD_SUBSTICK_UP | PAD_SUBSTICK_DOWN))) {
        if (pressed & PAD_SUBSTICK_UP) {
            b->top_plate_slide_step = 0x10;
        } else {
            b->top_plate_slide_step = -0x10;
        }
        snd_play(SE_SCROLL);
    }
    if (held & PAD_BUTTON_START) {
        held_start = 1;
    }
    if (b->hud_dim <= 0x40 || b->hud_dim >= 0x80) {
        b->icon_style *= -1;
    }
    b->hud_dim = EFFECT_MIN(EFFECT_MAX(b->hud_dim + b->icon_style, 0x40), 0x80);
    /* Who acts; in phases 2-5 the battle ends (phase 0x7F) as soon as nobody can. */
    b->acting = battle_queue_next();
    if (b->phase >= BATTLE_PHASE_TURN_FIRST && b->phase <= BATTLE_PHASE_TURN_LAST) {
        if (b->acting <= 0) {
            b->phase = BATTLE_PHASE_RESULT;
        }
        b->acting_latch = b->acting;
    }
    /* Put the pointing hand over the acting monster and note whether its side is the computer. */
    val = b->acting_latch;
    if (val > 0 || b->acting > 0) {
        if (val > 0) {
            sel = val;
        } else {
            sel = b->acting;
        }
        if (battle_mask_pop(&sel, &side, &mon) != 0) {
            ms = battle_mon_model_slot(side, mon);
            if (model_get_center(ms, &pos) != 0 && model_get_bounds_recorded(ms, bb) != 0) {
                pos.y = 5.0f + bb[1].y;
                model_set_pos(MODEL_SLOT_POINTER, &pos);
            } else {
                model_set_visible(MODEL_SLOT_POINTER, 0);
            }
#ifdef TARGET_PC
            /* the pointing hand over the acting monster is hidden with its side's menu (only its draw reads the
               flag) */
            if (battle_hide_menu_hook != NULL && battle_hide_menu_hook(side) != 0) {
                model_set_visible(MODEL_SLOT_POINTER, 0);
            }
#endif
            ai = battle_side_is_cpu(side);
        }
    }
    /* Choose which HUD parts are shown this tick, then step their fades. */
    if (0 < b->acting) {
        if (ai == 0) {
            if (b->phase >= BATTLE_PHASE_TURN_FIRST && b->phase <= BATTLE_PHASE_TURN_LAST) {
                if (popups == 0) {
                    b->menu_actor = b->acting;
                }
                show_command = 1;
            }
            if (b->phase == BATTLE_PHASE_ITEM_LIST || b->phase == BATTLE_PHASE_ITEM_CAMERA) {
                show_card_list = 1;
            }
            if (b->phase == BATTLE_PHASE_INFO) {
                show_info = 1;
            }
            if (b->phase == BATTLE_PHASE_INFO_DETAIL) {
                show_info = 1;
                show_info_detail = 1;
            }
        }
        if (b->phase >= BATTLE_PHASE_CPU_BANNER && b->phase < BATTLE_PHASE_INFO && b->phase != BATTLE_PHASE_SK_COMBO_RUN && b->phase != BATTLE_PHASE_SK_COMBO_SWAP && b->phase != BATTLE_PHASE_SK_COMBO_END && b->phase != BATTLE_PHASE_SK_SUMMON_RUN && b->phase != BATTLE_PHASE_SK_SUMMON_ARENA
            && b->phase != BATTLE_PHASE_SK_SUMMON_SCENE && b->phase != BATTLE_PHASE_SK_SUMMON_END) {
            show_banner = 1;
            b->banner_actor = b->acting_latch;
        }
    }
    val = b->top_plate_slide + b->top_plate_slide_step;
    b->top_plate_slide = EFFECT_MIN(EFFECT_MAX0(val), 0x80);
    if (b->hud_hold != 0) {
        b->hud_hold = b->hud_hold - 1;
    } else if (b->fl.show_plates) {
        if (b->plate_fade < 0x80) {
            u = b->plate_fade += 0x10;
            if (u == 0x80 && ai != 0) {
                b->hud_hold = 0xA;
            }
        }
    } else if (b->plate_fade != 0) {
        u = b->plate_fade -= 0x10;
        if (u == 0 && ai != 0) {
            b->hud_hold = 0xA;
        }
    }
    if (held_start != 0) {
        if (b->summary_fade < 0x80) {
            b->summary_fade = b->summary_fade + 0x10;
        }
    } else if (b->summary_fade != 0) {
        b->summary_fade = b->summary_fade - 0x10;
    }
    if (show_command != 0 && popups == 0) {
        if (b->command_fade < 0x80) {
            b->command_fade = b->command_fade + 0x10;
        }
    } else if (b->command_fade != 0) {
        b->command_fade = b->command_fade - 0x10;
    }
    if (show_card_list != 0) {
        if (b->card_list_fade < 0x80) {
            b->card_list_fade = b->card_list_fade + 0x10;
        }
    } else if (b->card_list_fade != 0) {
        b->card_list_fade = b->card_list_fade - 0x10;
    }
    if (show_info != 0) {
        if (b->info_fade < 0x80) {
            b->info_fade = b->info_fade + 0x10;
        }
    } else if (b->info_fade != 0) {
        b->info_fade = b->info_fade - 0x10;
    }
    if (show_info_detail != 0) {
        if (b->info_detail_fade < 0x80) {
            b->info_detail_fade = b->info_detail_fade + 0x10;
        }
    } else if (b->info_detail_fade != 0) {
        b->info_detail_fade = b->info_detail_fade - 0x10;
    }
    if (show_banner != 0) {
        if (b->banner_fade < 0x80) {
            b->banner_fade = b->banner_fade + 0x10;
        }
    } else if (b->banner_fade != 0) {
        b->banner_fade = b->banner_fade - 0x10;
    }
    battle_score_display_update();
    if (b->plate_fade >= 0x80) {
        battle_hp_display_update();
    }
    /* The intro waits for the loads, every living monster's sound group and the models' fade-in. */
    if (b->fl.wait_load) {
        if (!b->fl.go_pending) {
            if (dvd_request_find(DVD_CAT_MODEL, 1) != NULL) {
                return;
            }
            b->fl.go_pending = 1;
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                if (battle_mon_is_alive(i, j) != 0) {
                    ms = battle_mon_model_slot(i, j);
                    dbg = model_get_alpha(ms);
                    if (snd_group_loaded(i * 3 + j + 1) == 0) {
                        return;
                    }
                    if (dbg < 0x80) {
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
    /* Entry: wait for the HUD to fade in, then the first turn. */
    case BATTLE_PHASE_INIT:
        b->phase = BATTLE_PHASE_ENTER;
        b->timer = 0;
        /* fallthrough */
    case BATTLE_PHASE_ENTER:
        if (b->plate_fade >= 0x80) {
            if (b->timer != 0) {
                b->timer = b->timer - 1;
                return;
            }
            b->phase = BATTLE_PHASE_MENU_ENTER;
        }
        return;
    /* 0x7F: decide the winner and give side 0 its marshal experience, affinity drift, bonus experience and
       challenge-mode score; the hand plays its win or lose animation. */
    case BATTLE_PHASE_RESULT:
        delay = 0;
        bonus = -1;
        if (scene == SCENE_TITLE) {
            scene_request_pop();
            return;
        }
        res = battle_result(&out);
        b->winner = res;
        if (res == 0) {
            s32 score[2] = { 0, 0 };

            energy = 0;
            count = 0;
            full = 0;
            d1 = 0;
            for (i = 0; i < 2; i++) {
                for (j = 0, bm = b->side[i].monster; j < 3; j++, bm++) {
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
            battle_add_marshal_exp(0, 0x14);
            if (out == 0) {
                battle_add_marshal_exp(0, 0xA);
                battle_note_event(0, 0, 6);
                delay = 0x1E;
            }
            if (full >= count) {
                battle_add_marshal_exp(0, 0x14);
            }
            if (out != 0 && b->side[0].score >= (b->side[1].score >> 1)) {
                battle_add_marshal_exp(0, 0x14);
            }
            if (energy != 0) {
                battle_add_marshal_exp(0, energy * 5);
            }
            as = army_slot_get(0, b->side[0].army_slot);
            as1 = army_slot_get(1, b->side[1].army_slot);
            if (as != NULL && as1 != NULL) {
                d1 = as1->marshal.level - as->marshal.level;
                if (d1 > 0) {
                    battle_add_marshal_exp(0, d1);
                }
            }
            d2 = score[1] - score[0];
            if (d2 > 0) {
                battle_add_marshal_exp(0, d2 / 50);
            }
            for (i = 0; i < 3; i++) {
                if (battle_mon_is_alive(0, i) != 0) {
                    battle_affinity_drift(0, i, 1, 1);
                }
            }
            bonus = out != 0 ? 4 : 6;
            if (scene == SCENE_CARD_MENU_B) {
                if (out != 0) {
                    battle_add_score(0, BATTLE_SCORE_CHALLENGE_SCORE_WIN);
                } else {
                    battle_add_score(0, BATTLE_SCORE_CHALLENGE_WIPEOUT);
                }
                if (d1 > 0) {
                    battle_add_score(0, d1 * BATTLE_SCORE_CHALLENGE_LEVEL);
                }
                if (d2 > 0) {
                    battle_add_score(0, d2);
                }
                if (full >= count) {
                    battle_add_score(0, BATTLE_SCORE_CHALLENGE_FULL_HP);
                }
            }
            model_set_default_set(MODEL_SLOT_POINTER, 1);
            model_play_set(MODEL_SLOT_POINTER, 1);
        } else if (res == 2) {
            battle_add_marshal_exp(0, 5);
            bonus = 2;
        } else {
            if (out == 0) {
                for (i = 0; i < 3; i++) {
                    battle_affinity_drift(0, i, 0, -1);
                }
                battle_note_event(0, 0, 5);
                delay = 0x1E;
            }
            model_set_default_set(MODEL_SLOT_POINTER, 2);
            model_play_set(MODEL_SLOT_POINTER, 2);
        }
        if (bonus > 0) {
            for (i = 0; i < 3; i++) {
                if (battle_mon_is_alive(0, i) != 0) {
                    battle_add_exp(0, i, bonus);
                }
            }
        }
        b->acting_latch = 0;
        b->phase = BATTLE_PHASE_RESULT_WAIT;
        b->timer = delay + 0x1E;
        b->fl.show_plates = 0;
        b->phase_scratch = out;
        return;
    /* 0x80: after the wait, the result popups, the combinations' experience catch-up and the start values of the
       experience counters. */
    case BATTLE_PHASE_RESULT_WAIT:
        delay = 0xD;
        if (b->timer != 0) {
            b->timer = b->timer - 1;
            return;
        }
        for (i = 0; i < 2; i++) {
            if (b->winner != 2) {
                kind = 0xC;
                if (b->winner == i) {
                    kind = 0xB;
                }
                delay = kind;
            }
            for (j = 0; j < 3; j++) {
                if (battle_mon_is_alive(i, j) != 0) {
                    battle_popup_spawn(delay, battle_mon_model_slot(i, j), 0, 0, 0x1E, 10, 10);
                }
            }
        }
        for (i = 0; i < 2; i++) {
            battle_exp_catch_up(i);
        }
        for (i = 0; i < 2; i++) {
            BattleMonster* m;

            bs = &b->side[i];
            m = bs->monster;
            as = army_slot_get(i, bs->army_slot);
            if (as != NULL) {
                if (as->marshal_rec != NULL) {
                    bs->exp_step_marshal = (as->marshal.exp - as->marshal_rec->exp) / 90;
                    if (bs->exp_step_marshal == 0) {
                        bs->exp_step_marshal = 1;
                    }
                    bs->marshal = *as->marshal_rec;
                }
            }
            for (j = 0; j < 3; j++, m++) {
                ArmySlotMonster* sl = m->slot;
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
        snd_play(BGM_FADE_TRACK_4S);
        b->phase = BATTLE_PHASE_RESULT_POPUPS;
        return;
    /* 0x81: when the popups are done, the jingle for a win, a loss or a result by score. */
    case BATTLE_PHASE_RESULT_POPUPS:
        if (popups == 0) {
#ifdef TARGET_PC
            /* no side-0 view: straight to 0x83's hold and scene pop, as when 0x82's windows have counted out */
            if (battle_skip_results()) {
                b->phase = BATTLE_PHASE_RESULT_EXIT;
                b->timer = 0x3C;
                return;
            }
#endif
            if (b->phase_scratch != 0) {
                snd_play(BGM_RESULT_A);
                snd_play(BGM_RESULT_B);
                snd_play(BGM_MAP_RESUME_10S);
            } else if (b->winner == 0) {
                snd_play(BGM_WIN_A);
                snd_play(BGM_WIN_B);
                snd_play(BGM_MAP_RESUME_14S);
            } else {
                snd_play(BGM_LOSS_A);
                snd_play(BGM_LOSS_B);
                snd_play(BGM_MAP_RESUME_10S);
            }
            b->phase = BATTLE_PHASE_RESULT_EXP;
    /* 0x82: fade in side 0's experience windows, then count the experience up and apply the level-ups. */
    case BATTLE_PHASE_RESULT_EXP:
            delay = 0;
            if (b->result_fade < 0x80) {
                b->result_fade = b->result_fade + 0x10;
                return;
            }
            if (battle_marshal_exp_display_step(0) != 0) {
                if (battle_marshal_regrow(0) != 0) {
                    snd_play(SE_REWARD);
                }
                delay = 1;
            }
            for (i = 0; i < 3; i++) {
                if (battle_exp_display_step(0, i) != 0) {
                    if (battle_mon_regrow(0, i) != 0) {
                        snd_play(SE_REWARD);
                    }
                    delay = 1;
                }
            }
            if (delay == 0) {
                b->phase = BATTLE_PHASE_RESULT_EXIT;
                b->timer = 0x3C;
                return;
            }
        }
        break;
    /* 0x83: wait 60 ticks and leave the battle. */
    case BATTLE_PHASE_RESULT_EXIT:
        if (b->timer != 0) {
            b->timer = b->timer - 1;
            return;
        }
        scene_request_pop();
        return;
    /* Every other phase: run the turn once the popups, camera moves and HUD fades it waits for have settled. */
    default:
        if ((b->phase != BATTLE_PHASE_COMMAND || popups == 0) && (b->phase < BATTLE_PHASE_ATTACK || (popups == 0 && anyfx == 0)) && (b->info_fade == 0 || b->info_fade >= 0x80)
            && (ai != 1
                || (b->hud_hold == 0 && (b->plate_fade == 0 || b->plate_fade >= 0x80) && (b->command_fade == 0 || b->command_fade >= 0x80)
                    && (b->banner_fade == 0 || b->banner_fade >= 0x80)))) {
            battle_turn_step(side, mon);
        }
        break;
    }
}

/* The shared tails of the attack phases (the original had them written out in every phase). */
#define BC_WAIT()                \
    do {                         \
        if (b->timer != 0) {     \
            b->timer--;          \
            return;              \
        }                        \
    } while (0)

/* Runs one tick of the acting monster's turn (`side`, `mon`) in the current phase. That covers the command menu and its
   sub-menus, the computer's choice, and the start, load, effect, run and end steps of every action. */
void battle_turn_step(s32 side, s32 mon)
{
    BattleState* b = &g_battle;
    BattleSide* bs = &b->side[side];
    BattleMonster* bm = &bs->monster[mon];
    s32 ai = battle_side_is_cpu(side);
    u32 pressed = game_pad_query(BATTLE_PAD(side), PAD_Q_TRIGGER, -1);
    u32 rep = game_pad_query(BATTLE_PAD(side), PAD_Q_REPEAT, -1);
    const MonsterDef* def;
    MonsterStats* st;
    BattleMenuEntry* e;
    const SkillDef* sk;
    s32 i;
    s32 handled;
    s32 dx;
    s32 dy;
    s32 stick;
    u32 ally;
    s32 user_slot;
    SkillSlot* ent;
    s32 flag;
    s32 cur;
    s32 val;
    s32 all;
    s32 mask;
    s32 tside;
    s32 target_bit;

#ifdef TARGET_PC
    /* PC: a computer side left in a sub-menu reads B, so it backs out to phase 5 and the computer takes over. */
    if (ai != 0 && battle_cpu_menu_back_hook != NULL && battle_cpu_menu_back_hook(side, b->phase) != 0) {
        pressed = PAD_BUTTON_B;
        rep = 0;
    }
#endif

    if (bm->slot != NULL) {
        def = bm->slot->def;
        st = &bm->slot->stats;
        battle_note_event(side, mon, 0xA);
        switch (b->phase) {
        /* Turn start: frame the acting monster, then open the command menu. */
        case BATTLE_PHASE_TURN:
        case BATTLE_PHASE_MENU_CAMERA:
            battle_cam_place(0, b->acting, b->phase == BATTLE_PHASE_MENU_CAMERA);
            b->phase = BATTLE_PHASE_COMMAND;
            return;
        case BATTLE_PHASE_MENU_ENTER:
            b->phase = BATTLE_PHASE_COMMAND;
            return;
        /* Phase 5, the command menu. A human side picks an entry by its button, or steps and zooms the camera; a
           computer side goes to CPU_DELAY. */
        case BATTLE_PHASE_COMMAND:
            if (battle_side_is_cpu(side) == 0) {
                e = battle_menu[0].e;
                handled = 0;
                battle_menu_row_build(NULL, side, mon, 0, 0, 0);
#ifdef TARGET_PC
                /* turn time limit: take Wait (entry 6, button 0x200) as the menu does; when Wait is disabled (status
                   6), the computer's choice */
                if (battle_turn_timeout_hook != NULL && battle_turn_timeout_hook(side) != 0) {
                    if (battle_menu[0].e[6].enabled) {
                        b->phase = BATTLE_PHASE_CMD_WAIT;
                        snd_play(SE_DECIDE);
                    } else {
                        b->phase = BATTLE_PHASE_CPU_DELAY;
                        b->timer = 0;
                    }
                    return;
                }
#endif
                for (i = 0; i < 7; i++, e++) {
                    if (e->name != NULL && (pressed & e->button) != 0) {
                        if (e->enabled) {
                            switch (e->button) {
                            case PAD_BUTTON_A:
                                b->phase = BATTLE_PHASE_CMD_ATTACK;
                                break;
                            case PAD_TRIGGER_Z:
                                b->phase = BATTLE_PHASE_CMD_SPECIAL;
                                break;
                            case PAD_BUTTON_X:
                                b->phase = BATTLE_PHASE_ITEM_LIST;
                                break;
                            case PAD_TRIGGER_L:
                                b->phase = BATTLE_PHASE_CMD_FLEE;
                                break;
                            case PAD_TRIGGER_R:
                                b->phase = BATTLE_PHASE_CMD_GUARD;
                                break;
                            case PAD_BUTTON_B:
                                b->phase = BATTLE_PHASE_CMD_WAIT;
                                break;
                            case PAD_BUTTON_Y:
                                b->phase = BATTLE_PHASE_CMD_INFO;
                                break;
                            }
                            snd_play(SE_DECIDE);
                        } else {
                            snd_play(SE_ERROR);
                        }
                        handled = 1;
                        break;
                    }
                }
                if (handled == 0 && dbg_overlay_get() == 0) {
                    stick = game_pad_get_stick(BATTLE_PAD(side), 1);
                    dx = 0;
                    dy = 0;
                    if (rep & PAD_BUTTON_RIGHT) {
                        dx = -1;
                    } else if (rep & PAD_BUTTON_LEFT) {
                        dx = 1;
                    }
                    if (rep & PAD_BUTTON_UP) {
                        dy = 1;
                    } else if (rep & PAD_BUTTON_DOWN) {
                        dy = -1;
                    }
                    if (dx != 0 || dy != 0) {
                        battle_cam_cursor_step(0, dx, dy);
                        b->phase = BATTLE_PHASE_MENU_CAMERA;
                        snd_play(SE_CURSOR);
                        return;
                    }
                    if ((s8) stick != 0) {
                        battle_cam_push_out_cur(-((4.0f * (f32) (s8) stick) / 72.0f));
                        battle_cam_place(0, 0, 0);
                        return;
                    }
                }
            } else {
                b->phase = BATTLE_PHASE_CPU_DELAY;
                b->timer = 0;
                return;
            }
            break;
        /* The computer's turn: wait, choose (battle_ai_choose sets the next phase), then show the banner until
           next_phase. */
        case BATTLE_PHASE_CPU_DELAY:
            BC_WAIT();
            b->phase = BATTLE_PHASE_CPU_CHOOSE;
            /* fallthrough */
        case BATTLE_PHASE_CPU_CHOOSE:
            battle_ai_choose(side, mon);
            return;
        case BATTLE_PHASE_CPU_BANNER:
            if (b->banner_fade >= 0x80) {
                BC_WAIT();
                b->phase = b->next_phase;
                return;
            }
            break;
        /* Target choice on the own (0x13, 0x15) or the enemy side (0x14, 0x16): frame the pickable monsters. A, Y and
           X pick monster 0, 1 or 2, left and right move the camera, B goes back to after_phase. */
        case BATTLE_PHASE_TARGET_OWN_CAMERA:
        case BATTLE_PHASE_TARGET_FOE_CAMERA:
            flag = b->phase != BATTLE_PHASE_TARGET_OWN_CAMERA;
            b->phase_scratch = battle_mask_filter(b->phase_mode, 0xFF << ((side ^ flag) * 8));
            if (b->phase_mode & BATTLE_FILTER_NOT_USER) {
                b->phase_scratch = b->phase_scratch & ~((1 << mon) << (side * 8));
            }
            battle_cam_place(flag + 1, b->phase_scratch, 1);
            b->phase = flag + BATTLE_PHASE_TARGET_OWN;
            /* fallthrough */
        case BATTLE_PHASE_TARGET_OWN:
        case BATTLE_PHASE_TARGET_FOE:
            flag = b->phase != BATTLE_PHASE_TARGET_OWN;
            tside = side ^ flag;
            if (pressed & PAD_BUTTON_B) {
                b->phase = b->after_phase;
                snd_play(SE_CANCEL);
                return;
            }
            if (dbg_overlay_get() == 0 && (rep & (PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT))) {
                battle_cam_cursor_step(flag + 1, (rep & PAD_BUTTON_LEFT) ? 1 : -1, 0);
                b->phase = flag + BATTLE_PHASE_TARGET_OWN_CAMERA;
                snd_play(SE_CURSOR);
                return;
            }
            if (pressed & PAD_BUTTON_A) {
                val = 0;
                goto select_target;
            }
            if (pressed & PAD_BUTTON_Y) {
                val = 1;
                goto select_target;
            }
            if (pressed & PAD_BUTTON_X) {
                val = 2;
            select_target:
                if (!(b->phase_scratch & (target_bit = (1 << val) << (tside * 8)))) {
                    snd_play(SE_ERROR);
                    return;
                }
                b->targets = target_bit;
                b->phase = b->next_phase;
                snd_play(SE_DECIDE);
                return;
            }
            break;
        /* Basic attack (A): choose a living enemy, then phase 0x17. */
        case BATTLE_PHASE_CMD_ATTACK:
            b->phase_scratch = 0;
            b->phase_arg = 0;
            b->banner = 0;
            b->phase_mode = BATTLE_FILTER_ALIVE;
            b->phase = BATTLE_PHASE_TARGET_FOE_CAMERA;
            b->next_phase = BATTLE_PHASE_ATTACK;
            b->after_phase = BATTLE_PHASE_MENU_CAMERA;
            return;
        /* 0x17: face the target, pay 1 energy, gain 4 experience and 100 score, load the attack's effect module. */
        case BATTLE_PHASE_ATTACK: {
            Vec va;
            Vec vb;
            all = b->acting_latch | b->targets;
            battle_mask_center(b->acting_latch, &va);
            battle_mask_center(b->targets, &vb);
            if (ai == 0) {
                battle_cam_place(0, all, 1);
            }
            vb.y = 0.0f;
            va.y = 0.0f;
            PSVECSubtract(&vb, &va, &b->look_dir);
            PSVECNormalize(&b->look_dir, &b->look_dir);
            val = bm->energy;
            val--;
            bm->energy = EFFECT_MAX0(val);
            battle_note_event(side, mon, 0);
            battle_add_exp(side, mon, 4);
            battle_add_score(side, BATTLE_SCORE_ATTACK);
            effect_module_load(0, MON_FX_B(bm->slot->id), 2, 0);
            b->phase = BATTLE_PHASE_ATTACK_LOAD;
            b->timer = 6;
            b->fl.show_plates = 0;
            return;
        }
        /* Turn towards the target while the module loads, then start the effect and roll each target's dodge. */
        case BATTLE_PHASE_ATTACK_LOAD:
            battle_mon_turn(side, mon, EFFECT_MIN((f32) (6 - b->timer) / 4.0f, 1.0f));
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = BATTLE_PHASE_ATTACK_FX;
        case BATTLE_PHASE_ATTACK_FX: {
                s32 sel;
                s32 s;
                s32 m;
                user_slot = battle_mon_model_slot(side, mon);
                sel = b->targets;
                model_play_set(user_slot, 1);
                b->fx_slot = effect_start_simple(0, MON_FX_B(bm->slot->id), 0, b->targets, b->acting_latch);
                effect_set_delay(b->fx_slot, 1);
                b->roll_mask = 0;
                while (battle_mask_pop(&sel, &s, &m) != 0) {
                    if (battle_target_dodges(side, mon, s, m) != 0) {
                        b->roll_mask = b->roll_mask | ((1 << m) << (s * 8));
                    }
                }
                b->phase = BATTLE_PHASE_ATTACK_RUN;
                return;
            }
            }
            break;
        /* Run the attack until it is done, then turn back and end the turn. */
        case BATTLE_PHASE_ATTACK_RUN:
            if (battle_run_attack_basic(side, mon, b->targets, b->roll_mask) != 0) {
                b->phase = BATTLE_PHASE_ATTACK_END;
                b->timer = 6;
                b->fl.show_plates = 1;
                return;
            }
            break;
        case BATTLE_PHASE_ATTACK_END:
            battle_mon_turn(side, mon, 1.0f - EFFECT_MIN((f32) (6 - b->timer) / 4.0f, 1.0f));
            BC_WAIT();
            battle_queue_advance();
            b->phase = BATTLE_PHASE_TURN;
            return;

        /* Special attack (Z): set the targets by the special's target mode (a choice on one side, or a fixed group),
           then phase 0x1C + kind. */
        case BATTLE_PHASE_CMD_SPECIAL: {
            s32 kind;
            s32 tm;

            kind = def->fx.target_kind;
            if (kind == 8) {
                kind = 0;
            }
            b->phase_scratch = 0;
            b->phase_arg = 0;
            b->banner = 1;
            b->excluded = 0;
            tm = def->fx.target_mode;
            switch (tm) {
            case 0:
                b->phase_mode = BATTLE_FILTER_ALIVE;
                if (kind == 4) {
                    b->phase_mode = BATTLE_FILTER_DOWN;
                }
                b->phase = BATTLE_PHASE_TARGET_OWN_CAMERA;
                b->next_phase = kind + BATTLE_PHASE_SPECIAL;
                b->after_phase = BATTLE_PHASE_MENU_CAMERA;
                return;
            case 1: {
                s32 filt;

                filt = BATTLE_FILTER_ALIVE;
                if (kind == 4) {
                    filt = BATTLE_FILTER_DOWN;
                }
                b->targets = battle_mask_filter(filt, 0xFF << (side * 8));
                b->phase = kind + BATTLE_PHASE_SPECIAL;
                return;
            }
            case 2:
                val = b->acting_latch;
                b->phase = kind + BATTLE_PHASE_SPECIAL;
                b->targets = val;
                return;
            case 3:
                b->phase_mode = BATTLE_FILTER_ALIVE;
                if (kind == 4) {
                    b->phase_mode = BATTLE_FILTER_DOWN;
                }
                b->phase = BATTLE_PHASE_TARGET_FOE_CAMERA;
                b->next_phase = kind + BATTLE_PHASE_SPECIAL;
                b->after_phase = BATTLE_PHASE_MENU_CAMERA;
                return;
            case 4: {
                s32 filt;

                filt = BATTLE_FILTER_ALIVE;
                if (kind == 4) {
                    filt = BATTLE_FILTER_DOWN;
                }
                b->targets = battle_mask_filter(filt, 0xFF << ((side ^ 1) * 8));
                b->phase = kind + BATTLE_PHASE_SPECIAL;
                return;
            }
            case 5: {
                s32 filt;

                filt = BATTLE_FILTER_ALIVE;
                if (kind == 4) {
                    filt = BATTLE_FILTER_DOWN;
                }
                b->targets = battle_mask_filter(filt, 0xFFFF);
                b->phase = kind + BATTLE_PHASE_SPECIAL;
                return;
            }
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12: {
                s32 filt;

                filt = BATTLE_FILTER_ALIVE;
                if (kind == 4) {
                    filt = BATTLE_FILTER_DOWN;
                }
                b->excluded = battle_mask_filter(filt, 0xFFFF);
                filt |= 1 << (tm - 3);
                val = battle_mask_filter(filt, 0xFFFF);
                b->targets = val;
                b->excluded = b->excluded & ~val;
                b->phase = kind + BATTLE_PHASE_SPECIAL;
                return;
            }
            case 13: {
                s32 filt;

                filt = BATTLE_FILTER_ALIVE;
                if (kind == 4) {
                    filt = BATTLE_FILTER_DOWN;
                }
                b->excluded = battle_mask_filter(filt, 0xFFFF);
                val = battle_mask_filter(filt | BATTLE_FILTER_NIGHT_ADEPT, 0xFFFF);
                b->targets = val;
                b->excluded = b->excluded & ~val;
                b->phase = kind + BATTLE_PHASE_SPECIAL;
                return;
            }
            default:
                b->phase = BATTLE_PHASE_MENU_CAMERA;
                return;
            }
            break;
        }
        /* Special kind 0, damage. Every special starts the same way: 2 energy, 6 experience and 500 score (100 more for
           target mode 4), then its module loads. The steps after it are LOAD, FX (start the effect, roll the targets
           where the kind rolls), RUN and END. */
        case BATTLE_PHASE_SP_DAMAGE:
            all = b->excluded | (b->acting_latch | b->targets);
            if (ai == 0) {
                battle_cam_place(0, all, 1);
            }
            val = bm->energy - 2;
            bm->energy = EFFECT_MAX0(val);
            battle_note_event(side, mon, 1);
            battle_add_exp(side, mon, 6);
            battle_add_score(side, BATTLE_SCORE_SPECIAL);
            if (def->fx.target_mode == 4) {
                battle_add_score(side, BATTLE_SCORE_ALL_TARGETS);
            }
            effect_module_load(1, def->fxm.w.fx_module, 1, 0);
            b->phase = BATTLE_PHASE_SP_DAMAGE_LOAD;
            b->timer = 0;
            b->fl.show_plates = 0;
            return;
        case BATTLE_PHASE_SP_DAMAGE_LOAD:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = BATTLE_PHASE_SP_DAMAGE_FX;
        case BATTLE_PHASE_SP_DAMAGE_FX:
                {
                    s32 all;
                    s32 s;
                    s32 m;
                    user_slot = battle_mon_model_slot(side, mon);
                    all = b->targets;
                    model_play_set(user_slot, 3);
                    b->fx_slot = effect_start_simple(1, def->fxm.w.fx_module, def->fxm.b.fx_arg, b->targets, b->acting_latch);
                    effect_set_delay(b->fx_slot, 1);
                    b->roll_mask = 0;
                    while (battle_mask_pop(&all, &s, &m) != 0) {
                        if (battle_special_attack_lands(side, mon, s, m) != 0) {
                            b->roll_mask = b->roll_mask | ((1 << m) << (s * 8));
                        }
                    }
                    b->phase = BATTLE_PHASE_SP_DAMAGE_RUN;
                    return;
                }
            }
            break;
        case BATTLE_PHASE_SP_DAMAGE_RUN:
            if (battle_run_special_attack_weaken(side, mon, b->targets, b->roll_mask) != 0) {
                b->phase = BATTLE_PHASE_SP_DAMAGE_END;
                b->timer = 0;
                b->fl.show_plates = 1;
                return;
            }
            break;
        case BATTLE_PHASE_SP_DAMAGE_END:
            BC_WAIT();
            battle_queue_advance();
            b->phase = BATTLE_PHASE_TURN;
            return;
        /* Special kind 1, the combined attack: the linked allies pay 2 energy too, gain the same, and lose their turn
           this round. */
        case BATTLE_PHASE_SP_COMBO:
            all = b->excluded | (b->acting_latch | b->targets);
            if (ai == 0) {
                battle_cam_place(0, all, 1);
            }
            val = bm->energy - 2;
            bm->energy = EFFECT_MAX0(val);
            battle_note_event(side, mon, 1);
            battle_add_exp(side, mon, 6);
            battle_add_score(side, BATTLE_SCORE_SPECIAL);
            if (def->fx.target_mode == 4) {
                battle_add_score(side, BATTLE_SCORE_ALL_TARGETS);
            }
            ally = bm->stance_bits.link_a;
            if (ally < 3) {
                val = bs->monster[ally].energy - 2;
                bs->monster[ally].energy = EFFECT_MAX0(val);
                battle_add_exp(side, bm->stance_bits.link_a, 6);
                battle_add_score(side, BATTLE_SCORE_SPECIAL);
                if (def->fx.target_mode == 4) {
                    battle_add_score(side, BATTLE_SCORE_ALL_TARGETS);
                }
                battle_queue_remove(side, bm->stance_bits.link_a);
            }
            ally = bm->stance_bits.link_b;
            if (ally < 3) {
                val = bs->monster[ally].energy - 2;
                bs->monster[ally].energy = EFFECT_MAX0(val);
                battle_add_exp(side, bm->stance_bits.link_b, 6);
                battle_add_score(side, BATTLE_SCORE_SPECIAL);
                if (def->fx.target_mode == 4) {
                    battle_add_score(side, BATTLE_SCORE_ALL_TARGETS);
                }
                battle_queue_remove(side, bm->stance_bits.link_b);
            }
            effect_module_load(1, def->fxm.w.fx_module, 1, 0);
            b->phase = BATTLE_PHASE_SP_COMBO_LOAD;
            b->timer = 0;
            b->fl.show_plates = 0;
            return;
        case BATTLE_PHASE_SP_COMBO_LOAD:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = BATTLE_PHASE_SP_COMBO_FX;
        case BATTLE_PHASE_SP_COMBO_FX:
                battle_mon_model_slot(side, mon);
                ally = bm->stance_bits.link_a;
                mask = b->acting_latch | (b->acting_latch << 16);
                if (ally < 3) {
                    mask |= (1 << ally) << (side * 8);
                }
                ally = bm->stance_bits.link_b;
                if (ally < 3) {
                    mask |= (1 << ally) << (side * 8);
                }
                b->fx_slot = effect_start_simple(1, def->fxm.w.fx_module, def->fxm.b.fx_arg, b->targets, mask);
                effect_set_delay(b->fx_slot, 1);
                b->phase = BATTLE_PHASE_SP_COMBO_RUN;
        case BATTLE_PHASE_SP_COMBO_RUN:
                if (battle_run_special_attack(side, mon, b->targets) != 0) {
                    b->phase = BATTLE_PHASE_SP_COMBO_END;
                    b->timer = 0;
                    b->fl.show_plates = 1;
                    return;
                }
            }
            break;
        case BATTLE_PHASE_SP_COMBO_END:
            BC_WAIT();
            battle_queue_advance();
            b->phase = BATTLE_PHASE_TURN;
            return;
        /* Special kind 2, healing by percent. */
        case BATTLE_PHASE_SP_HEAL:
            all = b->excluded | (b->acting_latch | b->targets);
            if (ai == 0) {
                battle_cam_place(0, all, 1);
            }
            val = bm->energy - 2;
            bm->energy = EFFECT_MAX0(val);
            battle_note_event(side, mon, 1);
            battle_add_exp(side, mon, 6);
            battle_add_score(side, BATTLE_SCORE_SPECIAL);
            if (def->fx.target_mode == 4) {
                battle_add_score(side, BATTLE_SCORE_ALL_TARGETS);
            }
            effect_module_load(1, def->fxm.w.fx_module, 1, 0);
            b->phase = BATTLE_PHASE_SP_HEAL_LOAD;
            b->timer = 0;
            b->fl.show_plates = 0;
            return;
        case BATTLE_PHASE_SP_HEAL_LOAD:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = BATTLE_PHASE_SP_HEAL_FX;
        case BATTLE_PHASE_SP_HEAL_FX:
                user_slot = battle_mon_model_slot(side, mon);
                model_play_set(user_slot, 3);
                b->fx_slot = effect_start_simple(1, def->fxm.w.fx_module, def->fxm.b.fx_arg, b->targets, b->acting_latch);
                effect_set_delay(b->fx_slot, 1);
                b->phase = BATTLE_PHASE_SP_HEAL_RUN;
        case BATTLE_PHASE_SP_HEAL_RUN:
                if (battle_run_heal_percent(side, mon, b->targets) != 0) {
                    b->phase = BATTLE_PHASE_SP_HEAL_END;
                    b->timer = 0;
                    b->fl.show_plates = 1;
                    return;
                }
            }
            break;
        case BATTLE_PHASE_SP_HEAL_END:
            BC_WAIT();
            battle_queue_advance();
            b->phase = BATTLE_PHASE_TURN;
            return;
        /* Special kind 3, statuses (rolled per target). */
        case BATTLE_PHASE_SP_STATUS:
            all = b->excluded | (b->acting_latch | b->targets);
            if (ai == 0) {
                battle_cam_place(0, all, 1);
            }
            val = bm->energy - 2;
            bm->energy = EFFECT_MAX0(val);
            battle_note_event(side, mon, 1);
            battle_add_exp(side, mon, 6);
            battle_add_score(side, BATTLE_SCORE_SPECIAL);
            if (def->fx.target_mode == 4) {
                battle_add_score(side, BATTLE_SCORE_ALL_TARGETS);
            }
            effect_module_load(1, def->fxm.w.fx_module, 1, 0);
            b->phase = BATTLE_PHASE_SP_STATUS_LOAD;
            b->timer = 0;
            b->fl.show_plates = 0;
            return;
        case BATTLE_PHASE_SP_STATUS_LOAD:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) != NULL) {
                break;
            }
            b->phase = BATTLE_PHASE_SP_STATUS_FX;
            /* fallthrough */
        case BATTLE_PHASE_SP_STATUS_FX: {
            s32 all;
            s32 s;
            s32 m;
            user_slot = battle_mon_model_slot(side, mon);
            all = b->targets;
            model_play_set(user_slot, 3);
            b->fx_slot = effect_start_simple(1, def->fxm.w.fx_module, def->fxm.b.fx_arg, b->targets, b->acting_latch);
            effect_set_delay(b->fx_slot, 1);
            b->roll_mask = 0;
            while (battle_mask_pop(&all, &s, &m) != 0) {
                if (battle_special_lands(side, mon, s, m) != 0) {
                    b->roll_mask = b->roll_mask | ((1 << m) << (s * 8));
                }
            }
            b->phase = BATTLE_PHASE_SP_STATUS_RUN;
        }
            /* fallthrough */
        case BATTLE_PHASE_SP_STATUS_RUN:
            if (battle_run_special_status(side, mon, b->targets, b->roll_mask) != 0) {
                b->phase = BATTLE_PHASE_SP_STATUS_END;
                b->timer = 0;
                b->fl.show_plates = 1;
                return;
            }
            break;
        case BATTLE_PHASE_SP_STATUS_END:
            BC_WAIT();
            battle_queue_advance();
            b->phase = BATTLE_PHASE_TURN;
            return;
        /* Special kind 4, revival. */
        case BATTLE_PHASE_SP_REVIVE:
            all = b->excluded | (b->acting_latch | b->targets);
            if (ai == 0) {
                battle_cam_place(0, all, 1);
            }
            val = bm->energy - 2;
            bm->energy = EFFECT_MAX0(val);
            battle_note_event(side, mon, 1);
            battle_add_exp(side, mon, 6);
            battle_add_score(side, BATTLE_SCORE_SPECIAL);
            if (def->fx.target_mode == 4) {
                battle_add_score(side, BATTLE_SCORE_ALL_TARGETS);
            }
            effect_module_load(1, def->fxm.w.fx_module, 1, 0);
            b->phase = BATTLE_PHASE_SP_REVIVE_LOAD;
            b->timer = 0;
            b->fl.show_plates = 0;
            return;
        case BATTLE_PHASE_SP_REVIVE_LOAD:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = BATTLE_PHASE_SP_REVIVE_FX;
        case BATTLE_PHASE_SP_REVIVE_FX:
                user_slot = battle_mon_model_slot(side, mon);
                model_play_set(user_slot, 3);
                b->fx_slot = effect_start_simple(1, def->fxm.w.fx_module, def->fxm.b.fx_arg, b->targets, b->acting_latch);
                effect_set_delay(b->fx_slot, 1);
                b->phase = BATTLE_PHASE_SP_REVIVE_RUN;
        case BATTLE_PHASE_SP_REVIVE_RUN:
                if (battle_run_revive_plain(side, mon, b->targets) != 0) {
                    b->phase = BATTLE_PHASE_SP_REVIVE_END;
                    b->timer = 0;
                    b->fl.show_plates = 1;
                    return;
                }
            }
            break;
        case BATTLE_PHASE_SP_REVIVE_END:
            BC_WAIT();
            battle_queue_advance();
            b->phase = BATTLE_PHASE_TURN;
            return;
        /* Special kind 5, ATK. */
        case BATTLE_PHASE_SP_ATK:
            all = b->excluded | (b->acting_latch | b->targets);
            if (ai == 0) {
                battle_cam_place(0, all, 1);
            }
            val = bm->energy - 2;
            bm->energy = EFFECT_MAX0(val);
            battle_note_event(side, mon, 1);
            battle_add_exp(side, mon, 6);
            battle_add_score(side, BATTLE_SCORE_SPECIAL);
            if (def->fx.target_mode == 4) {
                battle_add_score(side, BATTLE_SCORE_ALL_TARGETS);
            }
            effect_module_load(1, def->fxm.w.fx_module, 1, 0);
            b->phase = BATTLE_PHASE_SP_ATK_LOAD;
            b->timer = 0;
            b->fl.show_plates = 0;
            return;
        case BATTLE_PHASE_SP_ATK_LOAD:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = BATTLE_PHASE_SP_ATK_FX;
        case BATTLE_PHASE_SP_ATK_FX:
                user_slot = battle_mon_model_slot(side, mon);
                model_play_set(user_slot, 3);
                b->fx_slot = effect_start_simple(1, def->fxm.w.fx_module, def->fxm.b.fx_arg, b->targets, b->acting_latch);
                effect_set_delay(b->fx_slot, 1);
                b->phase = BATTLE_PHASE_SP_ATK_RUN;
        case BATTLE_PHASE_SP_ATK_RUN:
                if (battle_run_attack(side, mon, b->targets) != 0) {
                    b->phase = BATTLE_PHASE_SP_ATK_END;
                    b->timer = 0;
                    b->fl.show_plates = 1;
                    return;
                }
            }
            break;
        case BATTLE_PHASE_SP_ATK_END:
            BC_WAIT();
            battle_queue_advance();
            b->phase = BATTLE_PHASE_TURN;
            return;
        /* Special kind 6, initiative. */
        case BATTLE_PHASE_SP_INITIATIVE:
            all = b->excluded | (b->acting_latch | b->targets);
            if (ai == 0) {
                battle_cam_place(0, all, 1);
            }
            val = bm->energy - 2;
            bm->energy = EFFECT_MAX0(val);
            battle_note_event(side, mon, 1);
            battle_add_exp(side, mon, 6);
            battle_add_score(side, BATTLE_SCORE_SPECIAL);
            if (def->fx.target_mode == 4) {
                battle_add_score(side, BATTLE_SCORE_ALL_TARGETS);
            }
            effect_module_load(1, def->fxm.w.fx_module, 1, 0);
            b->phase = BATTLE_PHASE_SP_INITIATIVE_LOAD;
            b->timer = 0;
            b->fl.show_plates = 0;
            return;
        case BATTLE_PHASE_SP_INITIATIVE_LOAD:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = BATTLE_PHASE_SP_INITIATIVE_FX;
        case BATTLE_PHASE_SP_INITIATIVE_FX:
                user_slot = battle_mon_model_slot(side, mon);
                model_play_set(user_slot, 3);
                b->fx_slot = effect_start_simple(1, def->fxm.w.fx_module, def->fxm.b.fx_arg, b->targets, b->acting_latch);
                effect_set_delay(b->fx_slot, 1);
                b->phase = BATTLE_PHASE_SP_INITIATIVE_RUN;
        case BATTLE_PHASE_SP_INITIATIVE_RUN:
                if (battle_run_initiative(side, mon, b->targets) != 0) {
                    b->phase = BATTLE_PHASE_SP_INITIATIVE_END;
                    b->timer = 0;
                    b->fl.show_plates = 1;
                    return;
                }
            }
            break;
        case BATTLE_PHASE_SP_INITIATIVE_END:
            BC_WAIT();
            battle_queue_advance();
            b->phase = BATTLE_PHASE_TURN;
            return;
        /* Special kind 7, energy. */
        case BATTLE_PHASE_SP_ENERGY:
            all = b->excluded | (b->acting_latch | b->targets);
            if (ai == 0) {
                battle_cam_place(0, all, 1);
            }
            val = bm->energy - 2;
            bm->energy = EFFECT_MAX0(val);
            battle_note_event(side, mon, 1);
            battle_add_exp(side, mon, 6);
            battle_add_score(side, BATTLE_SCORE_SPECIAL);
            if (def->fx.target_mode == 4) {
                battle_add_score(side, BATTLE_SCORE_ALL_TARGETS);
            }
            effect_module_load(1, def->fxm.w.fx_module, 1, 0);
            b->phase = BATTLE_PHASE_SP_ENERGY_LOAD;
            b->timer = 0;
            b->fl.show_plates = 0;
            return;
        case BATTLE_PHASE_SP_ENERGY_LOAD:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = BATTLE_PHASE_SP_ENERGY_FX;
        case BATTLE_PHASE_SP_ENERGY_FX:
                user_slot = battle_mon_model_slot(side, mon);
                model_play_set(user_slot, 3);
                b->fx_slot = effect_start_simple(1, def->fxm.w.fx_module, def->fxm.b.fx_arg, b->targets, b->acting_latch);
                effect_set_delay(b->fx_slot, 1);
                b->phase = BATTLE_PHASE_SP_ENERGY_RUN;
        case BATTLE_PHASE_SP_ENERGY_RUN:
                if (battle_run_energy(side, mon, b->targets) != 0) {
                    b->phase = BATTLE_PHASE_SP_ENERGY_END;
                    b->timer = 0;
                    b->fl.show_plates = 1;
                    return;
                }
            }
            break;
        case BATTLE_PHASE_SP_ENERGY_END:
            BC_WAIT();
            battle_queue_advance();
            b->phase = BATTLE_PHASE_TURN;
            return;
        /* The card list (X): A, Y and X pick card slot 0, 1 or 2, B goes back to the menu. The D-pad and the stick move
           the camera as in phase 5. */
        case BATTLE_PHASE_ITEM_CAMERA:
            battle_cam_place(0, b->acting_latch, 1);
            b->phase = BATTLE_PHASE_ITEM_LIST;
            /* fallthrough */
        case BATTLE_PHASE_ITEM_LIST: {
            s32 handled;
            s32 dx;
            s32 dy;

            e = battle_menu[1].e;
            b->phase_scratch = 0;
            b->phase_arg = 0;
            handled = 0;
            b->banner = 2;
            battle_menu_row_build(NULL, side, mon, 1, 0, 0);
            for (i = 0; i < 7; i++, e++) {
                if (e->name != NULL && (pressed & e->button) != 0) {
                    if (e->enabled) {
                        switch (e->button) {
                        case PAD_BUTTON_X:
                        case PAD_BUTTON_Y:
                        case PAD_BUTTON_A:
                            b->skill_slot = i;
                            b->phase = BATTLE_PHASE_ITEM_CHOSEN;
                            snd_play(SE_DECIDE);
                            break;
                        case PAD_BUTTON_B:
                            b->phase = BATTLE_PHASE_COMMAND;
                            snd_play(SE_CANCEL);
                            break;
                        }
                    } else {
                        snd_play(SE_ERROR);
                    }
                    handled = 1;
                    break;
                }
            }
            if (handled == 0 && dbg_overlay_get() == 0) {
                stick = game_pad_get_stick(BATTLE_PAD(side), 1);
                dx = 0;
                dy = 0;
                if (rep & PAD_BUTTON_RIGHT) {
                    dx = -1;
                } else if (rep & PAD_BUTTON_LEFT) {
                    dx = 1;
                }
                if (rep & PAD_BUTTON_UP) {
                    dy = 1;
                } else if (rep & PAD_BUTTON_DOWN) {
                    dy = -1;
                }
                if (dx != 0 || dy != 0) {
                    battle_cam_cursor_step(0, dx, dy);
                    b->phase = BATTLE_PHASE_ITEM_CAMERA;
                    snd_play(SE_CURSOR);
                    return;
                }
                if ((s8) stick != 0) {
                    battle_cam_push_out_cur(-((4.0f * (f32) (s8) stick) / 72.0f));
                    battle_cam_place(0, 0, 0);
                    return;
                }
            }
            break;
        }
        /* A card was picked. A combination card with a trio on the side goes straight to SK_COMBO_SET. Otherwise the
           targets come from the card's target mode as for a special, then phase 0x45 + effect. */
        case BATTLE_PHASE_ITEM_CHOSEN: {
            s32 kind;
            s32 tm;
            s32 combo;

            sk = skill_def_get(st->skill[b->skill_slot].id);
            kind = sk->effect;
            if (kind == 6) {
                combo = battle_side_combo(side);
                if (combo >= 0) {
                    b->excluded = 0;
                    b->phase_scratch = b->targets = 0xFF << (side * 8);
                    b->phase_arg = combo;
                    b->phase_mode = 0;
                    b->phase = BATTLE_PHASE_SK_COMBO_SET;
                    return;
                }
            }
            b->excluded = 0;
            tm = sk->target_mode;
            switch (tm) {
            case 0:
                b->phase_mode = BATTLE_FILTER_ALIVE;
                if (kind == 1) {
                    b->phase_mode = BATTLE_FILTER_DOWN;
                }
                if (kind == 6) {
                    b->phase_mode = b->phase_mode | BATTLE_FILTER_NOT_USER;
                }
                b->phase = BATTLE_PHASE_TARGET_OWN_CAMERA;
                b->next_phase = kind + BATTLE_PHASE_SKILL;
                b->after_phase = BATTLE_PHASE_ITEM_CAMERA;
                return;
            case 1: {
                s32 filt;

                filt = BATTLE_FILTER_ALIVE;
                if (kind == 1) {
                    filt = BATTLE_FILTER_DOWN;
                }
                b->targets = battle_mask_filter(filt, 0xFF << (side * 8));
                b->phase = kind + BATTLE_PHASE_SKILL;
                return;
            }
            case 2:
                val = b->acting_latch;
                b->phase = kind + BATTLE_PHASE_SKILL;
                b->targets = val;
                return;
            case 3:
                b->phase_mode = BATTLE_FILTER_ALIVE;
                if (kind == 1) {
                    b->phase_mode = BATTLE_FILTER_DOWN;
                }
                b->phase = BATTLE_PHASE_TARGET_FOE_CAMERA;
                b->next_phase = kind + BATTLE_PHASE_SKILL;
                b->after_phase = BATTLE_PHASE_ITEM_CAMERA;
                return;
            case 4: {
                s32 filt;

                filt = BATTLE_FILTER_ALIVE;
                if (kind == 1) {
                    filt = BATTLE_FILTER_DOWN;
                }
                b->targets = battle_mask_filter(filt, 0xFF << ((side ^ 1) * 8));
                b->phase = kind + BATTLE_PHASE_SKILL;
                return;
            }
            case 5: {
                s32 filt;

                filt = BATTLE_FILTER_ALIVE;
                if (kind == 1) {
                    filt = BATTLE_FILTER_DOWN;
                }
                b->targets = battle_mask_filter(filt, 0xFFFF);
                b->phase = kind + BATTLE_PHASE_SKILL;
                return;
            }
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12: {
                s32 filt;

                filt = BATTLE_FILTER_ALIVE;
                if (kind == 1) {
                    filt = BATTLE_FILTER_DOWN;
                }
                b->excluded = battle_mask_filter(filt, 0xFFFF);
                filt |= 1 << (tm - 3);
                val = battle_mask_filter(filt, 0xFFFF);
                b->targets = val;
                b->excluded = b->excluded & ~val;
                b->phase = kind + BATTLE_PHASE_SKILL;
                return;
            }
            case 13: {
                s32 filt;

                filt = BATTLE_FILTER_ALIVE;
                if (kind == 1) {
                    filt = BATTLE_FILTER_DOWN;
                }
                b->excluded = battle_mask_filter(filt, 0xFFFF);
                val = battle_mask_filter(filt | BATTLE_FILTER_NIGHT_ADEPT, 0xFFFF);
                b->targets = val;
                b->excluded = b->excluded & ~val;
                b->phase = kind + BATTLE_PHASE_SKILL;
                return;
            }
            default:
                b->phase = BATTLE_PHASE_MENU_CAMERA;
                return;
            }
            break;
        }
        /* Card effect 0, healing. Every card starts the same way: 1 energy, one use of the card and 150 score (100 more
           for target mode 4), then its module loads. LOAD, FX, RUN and END follow. */
        case BATTLE_PHASE_SK_HEAL:
            all = b->excluded | (b->acting_latch | b->targets);
            sk = skill_def_get(st->skill[b->skill_slot].id);
            if (ai == 0) {
                battle_cam_place(0, all, 1);
            }
            val = bm->energy;
            val--;
            bm->energy = EFFECT_MAX0(val);
            val = st->skill[b->skill_slot].uses - 1;
            st->skill[b->skill_slot].uses = EFFECT_MAX0(val);
            battle_add_score(side, BATTLE_SCORE_CARD);
            if (sk->target_mode == 4) {
                battle_add_score(side, BATTLE_SCORE_ALL_TARGETS);
            }
            effect_module_load(1, sk->fxm.w.fx_module, 0, 0);
            b->phase = BATTLE_PHASE_SK_HEAL_LOAD;
            b->timer = 0;
            b->fl.show_plates = 0;
            return;
        case BATTLE_PHASE_SK_HEAL_LOAD:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = BATTLE_PHASE_SK_HEAL_FX;
        case BATTLE_PHASE_SK_HEAL_FX:
                sk = skill_def_get(st->skill[b->skill_slot].id);
                b->fx_slot = effect_start_simple(1, sk->fxm.w.fx_module, sk->fxm.b.fx_arg, b->targets, b->acting_latch);
                effect_set_delay(b->fx_slot, 1);
                b->phase = BATTLE_PHASE_SK_HEAL_RUN;
        case BATTLE_PHASE_SK_HEAL_RUN:
                if (battle_run_heal(side, mon, b->targets) != 0) {
                    b->phase = BATTLE_PHASE_SK_HEAL_END;
                    b->timer = 0;
                    b->fl.show_plates = 1;
                    return;
                }
            }
            break;
        case BATTLE_PHASE_SK_HEAL_END:
            BC_WAIT();
            battle_queue_advance();
            b->phase = BATTLE_PHASE_TURN;
            return;
        /* Card effect 1, revival. */
        case BATTLE_PHASE_SK_REVIVE:
            all = b->excluded | (b->acting_latch | b->targets);
            sk = skill_def_get(st->skill[b->skill_slot].id);
            if (ai == 0) {
                battle_cam_place(0, all, 1);
            }
            val = bm->energy;
            val--;
            bm->energy = EFFECT_MAX0(val);
            val = st->skill[b->skill_slot].uses - 1;
            st->skill[b->skill_slot].uses = EFFECT_MAX0(val);
            battle_add_score(side, BATTLE_SCORE_CARD);
            if (sk->target_mode == 4) {
                battle_add_score(side, BATTLE_SCORE_ALL_TARGETS);
            }
            effect_module_load(1, sk->fxm.w.fx_module, 0, 0);
            b->phase = BATTLE_PHASE_SK_REVIVE_LOAD;
            b->timer = 0;
            b->fl.show_plates = 0;
            return;
        case BATTLE_PHASE_SK_REVIVE_LOAD:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = BATTLE_PHASE_SK_REVIVE_FX;
        case BATTLE_PHASE_SK_REVIVE_FX:
                sk = skill_def_get(st->skill[b->skill_slot].id);
                b->fx_slot = effect_start_simple(1, sk->fxm.w.fx_module, sk->fxm.b.fx_arg, b->targets, b->acting_latch);
                effect_set_delay(b->fx_slot, 1);
                b->phase = BATTLE_PHASE_SK_REVIVE_RUN;
        case BATTLE_PHASE_SK_REVIVE_RUN:
                if (battle_run_revive(side, mon, b->targets) != 0) {
                    b->phase = BATTLE_PHASE_SK_REVIVE_END;
                    b->timer = 0;
                    b->fl.show_plates = 1;
                    return;
                }
            }
            break;
        case BATTLE_PHASE_SK_REVIVE_END:
            BC_WAIT();
            battle_queue_advance();
            b->phase = BATTLE_PHASE_TURN;
            return;
        /* Card effect 2, damage. */
        case BATTLE_PHASE_SK_DAMAGE:
            all = b->excluded | (b->acting_latch | b->targets);
            sk = skill_def_get(st->skill[b->skill_slot].id);
            if (ai == 0) {
                battle_cam_place(0, all, 1);
            }
            val = bm->energy;
            val--;
            bm->energy = EFFECT_MAX0(val);
            val = st->skill[b->skill_slot].uses - 1;
            st->skill[b->skill_slot].uses = EFFECT_MAX0(val);
            battle_add_score(side, BATTLE_SCORE_CARD);
            if (sk->target_mode == 4) {
                battle_add_score(side, BATTLE_SCORE_ALL_TARGETS);
            }
            effect_module_load(1, sk->fxm.w.fx_module, 0, 0);
            b->phase = BATTLE_PHASE_SK_DAMAGE_LOAD;
            b->timer = 0;
            b->fl.show_plates = 0;
            return;
        case BATTLE_PHASE_SK_DAMAGE_LOAD:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = BATTLE_PHASE_SK_DAMAGE_FX;
        case BATTLE_PHASE_SK_DAMAGE_FX:
                sk = skill_def_get(st->skill[b->skill_slot].id);
                b->fx_slot = effect_start_simple(1, sk->fxm.w.fx_module, sk->fxm.b.fx_arg, b->targets, b->acting_latch);
                effect_set_delay(b->fx_slot, 1);
                b->phase = BATTLE_PHASE_SK_DAMAGE_RUN;
        case BATTLE_PHASE_SK_DAMAGE_RUN:
                if (battle_run_damage(side, mon, b->targets) != 0) {
                    b->phase = BATTLE_PHASE_SK_DAMAGE_END;
                    b->timer = 0;
                    b->fl.show_plates = 1;
                    return;
                }
            }
            break;
        case BATTLE_PHASE_SK_DAMAGE_END:
            BC_WAIT();
            battle_queue_advance();
            b->phase = BATTLE_PHASE_TURN;
            return;
        /* Card effect 3, statuses. */
        case BATTLE_PHASE_SK_STATUS:
            all = b->excluded | (b->acting_latch | b->targets);
            sk = skill_def_get(st->skill[b->skill_slot].id);
            if (ai == 0) {
                battle_cam_place(0, all, 1);
            }
            val = bm->energy;
            val--;
            bm->energy = EFFECT_MAX0(val);
            val = st->skill[b->skill_slot].uses - 1;
            st->skill[b->skill_slot].uses = EFFECT_MAX0(val);
            battle_add_score(side, BATTLE_SCORE_CARD);
            if (sk->target_mode == 4) {
                battle_add_score(side, BATTLE_SCORE_ALL_TARGETS);
            }
            effect_module_load(1, sk->fxm.w.fx_module, 0, 0);
            b->phase = BATTLE_PHASE_SK_STATUS_LOAD;
            b->timer = 0;
            b->fl.show_plates = 0;
            return;
        case BATTLE_PHASE_SK_STATUS_LOAD:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = BATTLE_PHASE_SK_STATUS_FX;
        case BATTLE_PHASE_SK_STATUS_FX:
                sk = skill_def_get(st->skill[b->skill_slot].id);
                b->fx_slot = effect_start_simple(1, sk->fxm.w.fx_module, sk->fxm.b.fx_arg, b->targets, b->acting_latch);
                effect_set_delay(b->fx_slot, 1);
                b->phase = BATTLE_PHASE_SK_STATUS_RUN;
        case BATTLE_PHASE_SK_STATUS_RUN:
                if (battle_run_skill_status(side, mon, b->targets) != 0) {
                    b->phase = BATTLE_PHASE_SK_STATUS_END;
                    b->timer = 0;
                    b->fl.show_plates = 1;
                    return;
                }
            }
            break;
        case BATTLE_PHASE_SK_STATUS_END:
            BC_WAIT();
            battle_queue_advance();
            b->phase = BATTLE_PHASE_TURN;
            return;
        /* Card effect 4, ATK; with sub_effect 5 the effect also plays on the living allies. */
        case BATTLE_PHASE_SK_BUFF:
            all = b->excluded | (b->acting_latch | b->targets);
            sk = skill_def_get(st->skill[b->skill_slot].id);
            if (ai == 0) {
                battle_cam_place(0, all, 1);
            }
            val = bm->energy;
            val--;
            bm->energy = EFFECT_MAX0(val);
            val = st->skill[b->skill_slot].uses - 1;
            st->skill[b->skill_slot].uses = EFFECT_MAX0(val);
            battle_add_score(side, BATTLE_SCORE_CARD);
            if (sk->target_mode == 4) {
                battle_add_score(side, BATTLE_SCORE_ALL_TARGETS);
            }
            effect_module_load(1, sk->fxm.w.fx_module, 0, 0);
            b->phase = BATTLE_PHASE_SK_BUFF_LOAD;
            b->timer = 0;
            b->fl.show_plates = 0;
            return;
        case BATTLE_PHASE_SK_BUFF_LOAD:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = BATTLE_PHASE_SK_BUFF_FX;
        case BATTLE_PHASE_SK_BUFF_FX: {
                    s32 mask;

                    mask = b->targets;
                    sk = skill_def_get(st->skill[b->skill_slot].id);
                    if (sk->sub_effect == 5) {
                        flag = (mon + 1) % 3;
                        val = (mon + 2) % 3;
                        if (battle_mon_is_alive(side, flag) != 0) {
                            mask |= (1 << flag) << (side * 8);
                        }
                        if (battle_mon_is_alive(side, val) != 0) {
                            mask |= (1 << val) << (side * 8);
                        }
                    }
                    b->fx_slot = effect_start_simple(1, sk->fxm.w.fx_module, sk->fxm.b.fx_arg, mask, b->acting_latch);
                }
                effect_set_delay(b->fx_slot, 1);
                b->phase = BATTLE_PHASE_SK_BUFF_RUN;
        case BATTLE_PHASE_SK_BUFF_RUN:
                if (battle_run_buff(side, mon, b->targets) != 0) {
                    b->phase = BATTLE_PHASE_SK_BUFF_END;
                    b->timer = 0;
                    b->fl.show_plates = 1;
                    return;
                }
            }
            break;
        case BATTLE_PHASE_SK_BUFF_END:
            BC_WAIT();
            battle_queue_advance();
            b->phase = BATTLE_PHASE_TURN;
            return;
        /* Card effect 5. */
        case BATTLE_PHASE_SK_DEBUFF:
            all = b->excluded | (b->acting_latch | b->targets);
            sk = skill_def_get(st->skill[b->skill_slot].id);
            if (ai == 0) {
                battle_cam_place(0, all, 1);
            }
            val = bm->energy;
            val--;
            bm->energy = EFFECT_MAX0(val);
            val = st->skill[b->skill_slot].uses - 1;
            st->skill[b->skill_slot].uses = EFFECT_MAX0(val);
            battle_add_score(side, BATTLE_SCORE_CARD);
            if (sk->target_mode == 4) {
                battle_add_score(side, BATTLE_SCORE_ALL_TARGETS);
            }
            effect_module_load(1, sk->fxm.w.fx_module, 0, 0);
            b->phase = BATTLE_PHASE_SK_DEBUFF_LOAD;
            b->timer = 0;
            b->fl.show_plates = 0;
            return;
        case BATTLE_PHASE_SK_DEBUFF_LOAD:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = BATTLE_PHASE_SK_DEBUFF_FX;
        case BATTLE_PHASE_SK_DEBUFF_FX:
                sk = skill_def_get(st->skill[b->skill_slot].id);
                b->fx_slot = effect_start_simple(1, sk->fxm.w.fx_module, sk->fxm.b.fx_arg, b->targets, b->acting_latch);
                effect_set_delay(b->fx_slot, 1);
                b->phase = BATTLE_PHASE_SK_DEBUFF_RUN;
        case BATTLE_PHASE_SK_DEBUFF_RUN:
                if (battle_run_debuff(side, mon, b->targets) != 0) {
                    b->phase = BATTLE_PHASE_SK_DEBUFF_END;
                    b->timer = 0;
                    b->fl.show_plates = 1;
                    return;
                }
            }
            break;
        case BATTLE_PHASE_SK_DEBUFF_END:
            BC_WAIT();
            battle_queue_advance();
            b->phase = BATTLE_PHASE_TURN;
            return;
        /* Card effect 6, Polymerization on a picked ally: without a matching pair it only shows popups and ends the
           turn. */
        case BATTLE_PHASE_SK_COMBO:
            {
            s32 all;
            s32 s;
            s32 m;
            s32 mask;
            s32 combo;
            all = b->excluded | (b->acting_latch | b->targets);
            sk = skill_def_get(st->skill[b->skill_slot].id);
            combo = -1;
            battle_cam_place(side + 1, all, 1);
            val = bm->energy;
            val--;
            bm->energy = EFFECT_MAX0(val);
            val = st->skill[b->skill_slot].uses - 1;
            st->skill[b->skill_slot].uses = EFFECT_MAX0(val);
            battle_add_score(side, BATTLE_SCORE_CARD);
            all = b->targets;
            while (battle_mask_pop(&all, &s, &m) != 0) {
                combo = battle_pair_combo(side, mon, s, m);
                if (combo >= 0) {
                    break;
                }
            }
            if (combo < 0) {
                mask = b->excluded | (b->acting_latch | b->targets);
                while (battle_mask_pop(&mask, &s, &m) != 0) {
                    battle_popup_spawn(0, battle_mon_model_slot(s, m), 0, 0, 10, 10, 10);
                }
                b->phase = BATTLE_PHASE_SK_COMBO_END;
                b->timer = 0;
                return;
            }
            effect_module_load(1, sk->fxm.w.fx_module, 0, 0);
            b->phase_arg = combo;
            b->phase_scratch = b->acting_latch | ((1 << m) << (s * 8));
            b->phase_mode = mon;
            b->phase = BATTLE_PHASE_SK_COMBO_LOAD;
            b->timer = 0;
            b->fl.show_plates = 0;
            return;
            }
        /* Polymerization whose combination is already known (a trio, or the computer's choice). */
        case BATTLE_PHASE_SK_COMBO_SET:
            all = b->excluded | (b->acting_latch | b->targets);
            sk = skill_def_get(st->skill[b->skill_slot].id);
            battle_cam_place(side + 1, all, 1);
            val = bm->energy;
            val--;
            bm->energy = EFFECT_MAX0(val);
            val = st->skill[b->skill_slot].uses - 1;
            st->skill[b->skill_slot].uses = EFFECT_MAX0(val);
            battle_add_score(side, BATTLE_SCORE_CARD);
            effect_module_load(1, sk->fxm.w.fx_module, 0, 0);
            b->phase = BATTLE_PHASE_SK_COMBO_LOAD;
            b->timer = 0;
            b->fl.show_plates = 0;
            return;
        case BATTLE_PHASE_SK_COMBO_LOAD:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = BATTLE_PHASE_SK_COMBO_FX;
        case BATTLE_PHASE_SK_COMBO_FX:
                sk = skill_def_get(st->skill[b->skill_slot].id);
                b->fx_slot = effect_start_simple(1, sk->fxm.w.fx_module, sk->fxm.b.fx_arg, b->targets, b->acting_latch);
                effect_set_delay(b->fx_slot, 1);
                b->phase = BATTLE_PHASE_SK_COMBO_RUN;
        case BATTLE_PHASE_SK_COMBO_RUN:
                if (battle_run_summon_targets(side, mon, b->phase_mode) != 0) {
                    flag = 1 << b->phase_mode;
                    b->acting_latch = flag << (side * 8);
                    battle_queue_reset(side, b->phase_mode);
                    b->phase = BATTLE_PHASE_SK_COMBO_SWAP;
                    return;
                }
            }
            break;
        /* Wait for the combined monster's sound group, then resume the effect and re-fit the camera. */
        case BATTLE_PHASE_SK_COMBO_SWAP:
            if (snd_group_loaded(b->phase_mode + side * 3 + 1) != 0 && dvd_any_pending() == 0) {
                effect_slot_set_pause(b->fx_slot, 0);
                battle_cam_fit_positions();
                battle_cam_place(0, 0, 0);
                b->phase = BATTLE_PHASE_SK_COMBO_END;
                b->timer = 0;
                return;
            }
            break;
        case BATTLE_PHASE_SK_COMBO_END:
            if (effect_slot_status(b->fx_slot) == 0) {
                b->fl.show_plates = 1;
                BC_WAIT();
                battle_queue_advance();
                b->phase = BATTLE_PHASE_TURN;
                return;
            }
            break;
        /* Card effect 7, a God card: it works only while the side's marshal ability is active, otherwise popups and the
           end of the turn. */
        case BATTLE_PHASE_SK_SUMMON:
            {
            s32 s;
            s32 m;
            s32 mask;
            all = b->excluded | (b->acting_latch | b->targets);
            sk = skill_def_get(st->skill[b->skill_slot].id);
            if (ai == 0) {
                battle_cam_place(0, all, 1);
            }
            val = bm->energy;
            val--;
            bm->energy = EFFECT_MAX0(val);
            val = st->skill[b->skill_slot].uses - 1;
            st->skill[b->skill_slot].uses = EFFECT_MAX0(val);
            battle_add_score(side, BATTLE_SCORE_CARD);
            if (!bs->marshal_active) {
                mask = b->excluded | (b->acting_latch | b->targets);
                while (battle_mask_pop(&mask, &s, &m) != 0) {
                    battle_popup_spawn(0, battle_mon_model_slot(s, m), 0, 0, 10, 10, 10);
                }
                b->phase = BATTLE_PHASE_SK_SUMMON_END;
                b->timer = 0;
                return;
            }
            battle_note_event(side, mon, sk->value + 7);
            effect_module_load(1, sk->fxm.w.fx_module, 0, 0);
            val = sk->value;
            b->phase_scratch = val;
            b->phase_arg = val - 0xA1 + side * 3;
            b->phase = BATTLE_PHASE_SK_SUMMON_LOAD;
            b->timer = 0;
            b->fl.show_plates = 0;
            return;
            }
        case BATTLE_PHASE_SK_SUMMON_LOAD:
            BC_WAIT();
            if (effect_module_search(-1, -1, 1) == NULL) {
                b->phase = BATTLE_PHASE_SK_SUMMON_FX;
        case BATTLE_PHASE_SK_SUMMON_FX:
                sk = skill_def_get(st->skill[b->skill_slot].id);
                b->fx_slot = effect_start_simple(1, sk->fxm.w.fx_module, sk->fxm.b.fx_arg, b->targets, b->acting_latch);
                effect_set_delay(b->fx_slot, 1);
                b->phase = BATTLE_PHASE_SK_SUMMON_RUN;
        case BATTLE_PHASE_SK_SUMMON_RUN:
                if (battle_run_summon(side, mon, 0) != 0) {
                    b->acting_latch = 1 << (side * 8);
                    battle_queue_reset(side, 0);
                    b->phase = BATTLE_PHASE_SK_SUMMON_ARENA;
                    return;
                }
            }
            break;
        /* After the summon: rebuild the arena with lighting set phase_arg, reset the camera and start the summon's
           cut-scene. */
        case BATTLE_PHASE_SK_SUMMON_ARENA:
            if (snd_group_loaded(side * 3 + 1) != 0 && dvd_any_pending() == 0) {
                battle_build_arena(b->arena, b->phase_arg);
                b->phase = BATTLE_PHASE_SK_SUMMON_SCENE;
                return;
            }
            break;
        case BATTLE_PHASE_SK_SUMMON_SCENE:
            if (dvd_any_pending() == 0) {
                battle_cam_setup();
                evt_start_id(b->phase_arg + 0x055D4A80);
                b->phase = BATTLE_PHASE_SK_SUMMON_END;
                b->timer = 0;
                return;
            }
            break;
        case BATTLE_PHASE_SK_SUMMON_END:
            if (effect_slot_status(b->fx_slot) == 0) {
                b->fl.show_plates = 1;
                BC_WAIT();
                battle_queue_advance();
                b->phase = BATTLE_PHASE_TURN;
                return;
            }
            break;
        /* Information (Y). 0x7D shows the monster tiles: left and right pick one, Y switches sides, L and R change the
           page, A opens 0x7E. 0x7E steps through the page's rows with up and down. B goes back. */
        case BATTLE_PHASE_CMD_INFO:
            val = battle_hud_slot[mon];
            b->phase_scratch = side;
            b->phase_arg = val;
            b->phase_mode = 2;
            b->hud_rect[0] = val * 0x57 + 0x1D;
            b->hud_rect[1] = 0x15A;
            b->hud_rect[2] = 0x50;
            b->hud_rect[3] = 0x50;
            b->phase = BATTLE_PHASE_INFO;
            b->fl.show_plates = 0;
            return;
        case BATTLE_PHASE_INFO:
            handled = 0;
            e = battle_menu[2].e;
            if (ui_box_moving(-1) == 0) {
                battle_menu_row_build(NULL, side, mon, 2, 0, 0);
                for (i = 0; i < 7; i++, e++) {
                    if (e->name != NULL && (pressed & e->button) != 0) {
                        if (e->enabled) {
                            switch (e->button) {
                            case PAD_BUTTON_A:
                                b->phase = BATTLE_PHASE_INFO_DETAIL;
                                b->marker_fade = 0;
                                snd_play(SE_DECIDE);
                                break;
                            case PAD_BUTTON_Y:
                                b->phase_scratch = (b->phase_scratch + 1) % 2;
                                snd_play(SE_DECIDE);
                                break;
                            case PAD_BUTTON_B:
                                b->phase = BATTLE_PHASE_COMMAND;
                                b->fl.show_plates = 1;
                                snd_play(SE_CANCEL);
                                break;
                            }
                        } else {
                            snd_play(SE_ERROR);
                        }
                        handled = 1;
                        break;
                    }
                }
                if (handled == 0) {
                    if (rep & PAD_DIR_LEFT_RIGHT) {
                        cur = b->phase_arg;
                        val = 1;
                        if (rep & PAD_DIR_LEFT) {
                            val = -1;
                        }
                        flag = cur + val;
                        flag = (flag + 3) % 3;
                        b->phase_arg = flag;
                        snd_play(SE_CURSOR);
                        return;
                    }
                    if (rep & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
                        cur = b->phase_mode;
                        val = 1;
                        if (rep & PAD_TRIGGER_L) {
                            val = -1;
                        }
                        flag = cur + val;
                        flag = (flag + 3) % 3;
                        b->phase_mode = flag;
                        snd_play(SE_SCROLL);
                        return;
                    }
                }
            }
            break;
        case BATTLE_PHASE_INFO_DETAIL:
            handled = 0;
            e = battle_menu[3].e;
            if (ui_box_moving(-1) == 0) {
                battle_menu_row_build(NULL, side, mon, 3, 0, 0);
                for (i = 0; i < 7; i++, e++) {
                    if (e->name != NULL && (pressed & e->button) != 0) {
                        if (e->enabled) {
                            switch (e->button) {
                            case PAD_BUTTON_B:
                                b->phase = BATTLE_PHASE_INFO;
                                snd_play(SE_CANCEL);
                                break;
                            }
                        } else {
                            snd_play(SE_ERROR);
                        }
                        handled = 1;
                        break;
                    }
                }
                if (handled == 0) {
                    if (rep & PAD_DIR_UP_DOWN) {
                        cur = b->info_row;
                        val = 1;
                        if (rep & PAD_DIR_UP) {
                            val = -1;
                        }
                        flag = cur + val;
                        flag = (flag + 3) % 3;
                        b->info_row = flag;
                        snd_play(SE_CURSOR);
                        return;
                    }
                    if (rep & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
                        cur = b->phase_mode;
                        val = 1;
                        if (rep & PAD_TRIGGER_L) {
                            val = -1;
                        }
                        flag = cur + val;
                        flag = (flag + 3) % 3;
                        b->phase_mode = flag;
                        snd_play(SE_SCROLL);
                        return;
                    }
                }
            }
            break;
        /* Flee (L): the chance is 50 + 20 per energy, and all energy is spent. After 30 ticks roll it, mark the side as
           fled on success, drift the affinities and end the turn. */
        case BATTLE_PHASE_CMD_FLEE:
            b->phase_scratch = bm->energy * 0x14 + 0x32;
            b->phase_arg = 0;
            b->banner = 3;
            bm->energy = 0;
            b->phase = BATTLE_PHASE_FLEE_WAIT;
            b->timer = 0x1E;
            /* fallthrough */
        case BATTLE_PHASE_FLEE_WAIT:
            BC_WAIT();
            b->phase = BATTLE_PHASE_FLEE_ROLL;
        case BATTLE_PHASE_FLEE_ROLL:
            b->phase_mode = 0;
            if (battle_flee_roll(side) != 0) {
                b->phase_mode = 1;
            }
            b->phase = BATTLE_PHASE_FLEE_3;
        case BATTLE_PHASE_FLEE_3:
            b->phase = BATTLE_PHASE_FLEE_END;
        case BATTLE_PHASE_FLEE_END:
            if (b->phase_mode != 0) {
                bs->fled = 1;
                battle_popup_spawn(2, battle_mon_model_slot(side, mon), 0, 0, 10, 10, 10);
            } else {
                battle_popup_spawn(0, battle_mon_model_slot(side, mon), 0, 0, 10, 10, 10);
            }
            for (i = 0; i < 3; i++) {
                battle_affinity_drift(side, i, 0, -1);
            }
            battle_queue_advance();
            b->phase = BATTLE_PHASE_TURN;
            return;
        /* Guard (R): 1 energy and 300 score, then the guard bit and its popup. */
        case BATTLE_PHASE_CMD_GUARD:
            val = bm->energy;
            val--;
            bm->energy = EFFECT_MAX0(val);
            battle_add_score(side, BATTLE_SCORE_GUARD);
            b->phase = BATTLE_PHASE_GUARD_WAIT;
            b->timer = 0;
            /* fallthrough */
        case BATTLE_PHASE_GUARD_WAIT:
            BC_WAIT();
            b->phase = BATTLE_PHASE_GUARD_2;
        case BATTLE_PHASE_GUARD_2:
            b->phase = BATTLE_PHASE_GUARD_3;
        case BATTLE_PHASE_GUARD_3:
            b->phase = BATTLE_PHASE_GUARD_END;
        case BATTLE_PHASE_GUARD_END:
            bm->stance_bits.guard = 1;
            battle_popup_spawn(1, battle_mon_model_slot(side, mon), 0, 0, 10, 10, 10);
            battle_queue_advance();
            b->phase = BATTLE_PHASE_TURN;
            return;
        /* Wait (B): 50 score off, then a popup. */
        case BATTLE_PHASE_CMD_WAIT:
            battle_add_score(side, -BATTLE_SCORE_WAIT_COST);
            b->phase = BATTLE_PHASE_WAIT_WAIT;
            /* fallthrough */
        case BATTLE_PHASE_WAIT_WAIT:
            BC_WAIT();
            b->phase = BATTLE_PHASE_WAIT_2;
        case BATTLE_PHASE_WAIT_2:
            b->phase = BATTLE_PHASE_WAIT_3;
        case BATTLE_PHASE_WAIT_3:
            b->phase = BATTLE_PHASE_WAIT_END;
        case BATTLE_PHASE_WAIT_END:
            battle_popup_spawn(3, battle_mon_model_slot(side, mon), 0, 0, 10, 10, 10);
            battle_queue_advance();
            b->phase = BATTLE_PHASE_TURN;
            break;
        }
    }
}

/* The computer player's turn: the first rule that returns 1 wins. Revive, heal, combination, cure: no roll. Special
   1 in 3; each skill card 1 in 3; guard 1 in 6; wait 1 in 10; attack. Under status 6 it only attacks. No rule flees. */
void battle_ai_choose(s32 side, s32 mon)
{
    BattleState* b = &g_battle;

    if (battle_mon_status_mask(side, mon) & (1 << BATTLE_STATUS_CONFUSION)) {
        if (battle_ai_attack(side, mon) == 0) {
            goto set_phase;
        }
        return;
    }
    if (battle_ai_revive(side, mon) == 0 && battle_ai_heal(side, mon) == 0 && battle_ai_combo(side, mon) == 0 && battle_ai_cure(side, mon) == 0
        && battle_ai_special(side, mon) == 0 && battle_ai_skill_card(side, mon) == 0 && battle_ai_maybe_guard(side, mon) == 0 && battle_ai_maybe_wait(side, mon) == 0) {
        if (battle_ai_attack(side, mon) == 0) {
            goto set_phase;
        }
    }
    return;
set_phase:
    b->phase = BATTLE_PHASE_CMD_WAIT;
}

/* Computer rule 1: when an own monster is down, uses a ready revive special or the first revive card that reaches it.
   Returns 1 when it chose. */
s32 battle_ai_revive(s32 side, s32 mon)
{
    BattleState* b = &g_battle;
    BattleSide* bs = &b->side[side];
    MonsterStats* st = &bs->monster[mon].slot->stats;
    const MonsterDef* def;
    const SkillDef* sk;
    s32 targets;
    s32 excluded;
    s32 pick;
    s32 i;

    targets = battle_mask_filter(BATTLE_FILTER_DOWN, 0xFF << (side * 8));
    if (targets == 0) {
        return 0;
    }
    if ((targets & battle_special_ready(side, mon, &excluded)) != 0) {
        def = bs->monster[mon].slot->def;
        if (def->fx.target_kind == 4) {
            pick = battle_pick_target(side, mon, def->fx.target_mode, targets);
            b->targets = pick;
            b->excluded = excluded & ~pick;
            b->banner = 1;
            b->timer = 0xA;
            b->phase = BATTLE_PHASE_CPU_BANNER;
            b->next_phase = BATTLE_PHASE_SP_REVIVE;
            return 1;
        }
    }
    for (i = 0; i < 3; i++) {
        sk = skill_def_get(st->skill[i].id);
        if (sk != NULL && st->skill[i].uses != 0 && sk->effect == 1 && (targets & battle_skill_targets(side, mon, st->skill[i].id, &excluded)) != 0) {
            pick = battle_pick_target(side, mon, sk->target_mode, targets);
            b->targets = pick;
            b->excluded = excluded & ~pick;
            b->skill_slot = i;
            b->banner = 2;
            b->timer = 0xA;
            b->phase = BATTLE_PHASE_CPU_BANNER;
            b->next_phase = BATTLE_PHASE_SK_REVIVE;
            return 1;
        }
    }
    return 0;
}

/* Computer rule 2: when a living own monster is below 50 percent HP, uses a ready heal special or the first heal card.
   Returns 1 when it chose. */
s32 battle_ai_heal(s32 side, s32 mon)
{
    BattleState* b = &g_battle;
    BattleMonster* bm = &b->side[side].monster[mon];
    s32 sm = 0xFF << (side * 8);
    MonsterStats* st = &bm->slot->stats;
    const MonsterDef* def;
    const SkillDef* sk;
    s32 alive;
    s32 excluded;
    s32 i;

    alive = battle_mask_filter(BATTLE_FILTER_ALIVE, sm);
    if ((alive & battle_mask_filter_stat(sm, 0, 0, 0x32)) == 0) {
        return 0;
    }
    if ((alive & battle_special_ready(side, mon, &excluded)) != 0) {
        def = bm->slot->def;
        if (def->fx.target_kind == 2) {
            if (def->fx.target_mode == 0) {
                b->targets = battle_mask_filter_stat(sm, 0x80, 0, 0x32);
            } else {
                b->targets = battle_pick_target(side, mon, def->fx.target_mode, alive);
            }
            b->excluded = excluded & ~b->targets;
            b->banner = 1;
            b->timer = 0xA;
            b->phase = BATTLE_PHASE_CPU_BANNER;
            b->next_phase = BATTLE_PHASE_SP_HEAL;
            return 1;
        }
    }
    for (i = 0; i < 3; i++) {
        sk = skill_def_get(st->skill[i].id);
        if (sk != NULL && st->skill[i].uses != 0 && sk->effect == 0 && (alive & battle_skill_targets(side, mon, st->skill[i].id, &excluded)) != 0) {
            if (sk->target_mode == 0) {
                b->targets = battle_mask_filter_stat(sm, 0x80, 0, 0x32);
            } else {
                b->targets = battle_pick_target(side, mon, sk->target_mode, alive);
            }
            b->skill_slot = i;
            b->excluded = excluded & ~b->targets;
            b->banner = 2;
            b->timer = 0xA;
            b->phase = BATTLE_PHASE_CPU_BANNER;
            b->next_phase = BATTLE_PHASE_SK_HEAL;
            return 1;
        }
    }
    return 0;
}

/* Computer rule 3: when the acting monster is below 30 percent HP or has at most 1 energy, it uses a combination card.
   The card is for the side's trio or a pair with an ally. Returns 1 when it chose. */
s32 battle_ai_combo(s32 side, s32 mon)
{
    s32 sh;
    s32 n1;
    s32 self;
    s32 n2;
    const SkillDef* sk;
    BattleState* b;
    s32 sm;
    s32 i;
    s32 combo;
    MonsterStats* st;

    b = &g_battle;
    st = &b->side[side].monster[mon].slot->stats;
    sh = side * 8;
    self = (1 << mon) << sh;

    sm = 0xFF << sh;
    combo = battle_mask_filter_stat(sm, 0, 0, 0x1E);
    if ((combo & self) == 0) {
        combo = battle_mask_filter_stat(sm, 5, 1, 1);
        if ((combo & self) == 0) {
            return 0;
        }
    }
    n1 = (mon + 1) % 3;
    n2 = (mon + 2) % 3;
    for (i = 0; i < 3; i++) {
        sk = skill_def_get(st->skill[i].id);
        if (sk != NULL && st->skill[i].uses != 0 && sk->effect == 6) {
            combo = battle_side_combo(side);
            if (combo >= 0) {
                b->phase_arg = combo;
                b->excluded = 0;
                b->targets = sm;
                b->phase_scratch = sm;
                b->phase_mode = 0;
                b->skill_slot = i;
                b->banner = 2;
                b->timer = 0xA;
                b->phase = BATTLE_PHASE_CPU_BANNER;
                b->next_phase = BATTLE_PHASE_SK_COMBO_SET;
                return 1;
            }
            if (battle_mon_is_alive(side, n1) != 0) {
                combo = battle_pair_combo(side, mon, side, n1);
                if (combo >= 0) {
                    b->phase_arg = combo;
                    b->excluded = 0;
                    b->targets = (1 << n1) << sh;
                    b->phase_scratch = b->acting_latch | b->targets;
                    b->phase_mode = mon;
                    b->skill_slot = i;
                    b->banner = 2;
                    b->timer = 0xA;
                    b->phase = BATTLE_PHASE_CPU_BANNER;
                    b->next_phase = BATTLE_PHASE_SK_COMBO_SET;
                    return 1;
                }
            }
            if (battle_mon_is_alive(side, n2) != 0) {
                combo = battle_pair_combo(side, mon, side, n2);
                if (combo >= 0) {
                    b->phase_arg = combo;
                    b->excluded = 0;
                    b->targets = (1 << n2) << sh;
                    b->phase_scratch = b->acting_latch | b->targets;
                    b->phase_mode = mon;
                    b->skill_slot = i;
                    b->banner = 2;
                    b->timer = 0xA;
                    b->phase = BATTLE_PHASE_CPU_BANNER;
                    b->next_phase = BATTLE_PHASE_SK_COMBO_SET;
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* Computer rule 4: when an own monster has one of statuses 4-7, uses a ready cure special or the first cure card.
   Returns 1 when it chose. */
s32 battle_ai_cure(s32 side, s32 mon)
{
    BattleState* b = &g_battle;
    BattleSide* bs = &b->side[side];
    MonsterStats* st = &bs->monster[mon].slot->stats;
    const MonsterDef* def;
    const SkillDef* sk;
    s32 targets;
    s32 excluded;
    s32 pick;
    s32 i;

    targets = battle_mask_filter_stat(0xFF << (side * 8), 4, 4, 4);
    if (targets == 0) {
        return 0;
    }
    if ((targets & battle_special_ready(side, mon, &excluded)) != 0) {
        def = bs->monster[mon].slot->def;
        if (def->fx.target_kind == 3 && def->fx.eff_val2 == 0) {
            pick = battle_pick_target(side, mon, def->fx.target_mode, targets);
            b->targets = pick;
            b->excluded = excluded & ~pick;
            b->banner = 1;
            b->timer = 0xA;
            b->phase = BATTLE_PHASE_CPU_BANNER;
            b->next_phase = BATTLE_PHASE_SP_STATUS;
            return 1;
        }
    }
    for (i = 0; i < 3; i++) {
        sk = skill_def_get(st->skill[i].id);
        if (sk != NULL && st->skill[i].uses != 0 && sk->effect == 3 && sk->value2 == 0
            && (targets & battle_skill_targets(side, mon, st->skill[i].id, &excluded)) != 0) {
            pick = battle_pick_target(side, mon, sk->target_mode, targets);
            b->targets = pick;
            b->excluded = excluded & ~pick;
            b->skill_slot = i;
            b->banner = 2;
            b->timer = 0xA;
            b->phase = BATTLE_PHASE_CPU_BANNER;
            b->next_phase = BATTLE_PHASE_SK_STATUS;
            return 1;
        }
    }
    return 0;
}

/* The computer's basic attack: the weakest enemy below 30 percent HP, else 1 in 3 the enemy with the highest ATK, else
   a random living enemy. Returns 0 when no enemy is alive. */
s32 battle_ai_attack(s32 side, s32 mon)
{
    BattleState* b = &g_battle;
    s32 pick;
    s32 enemies = 0xFF << ((side ^ 1) * 8);

    pick = battle_mask_filter_stat(enemies, 0x80, 0, 0x1E);
    if (pick == 0) {
        if ((s32) (3.0f * ((f32) HSD_Rand() / 65536.0f)) == 0) {
            pick = battle_mask_filter_stat(enemies, 0x81, 5, 0);
        }
        if (pick == 0) {
            pick = battle_mask_filter(BATTLE_FILTER_ALIVE, enemies);
            pick = battle_pick_target(side, mon, 3, pick);
            if (pick == 0) {
                return 0;
            }
        }
    }
    b->targets = pick;
    b->banner = 0;
    b->timer = 0xA;
    b->phase = BATTLE_PHASE_CPU_BANNER;
    b->next_phase = BATTLE_PHASE_ATTACK;
    return 1;
}

/* Computer rule 5: uses the special attack 1 in 3 when it is ready, but never a heal or revive special and no cure that
   reaches an own monster. Returns 1 when it chose. */
s32 battle_ai_special(s32 side, s32 mon)
{
    BattleState* b = &g_battle;
    BattleMonster* bm = &b->side[side].monster[mon];
    const MonsterDef* def;
    s32 kind;
    s32 targets;
    s32 excluded;
    s32 pick;

    targets = battle_special_ready(side, mon, &excluded);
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
        pick = battle_pick_target(side, mon, def->fx.target_mode, targets);
        b->targets = pick;
        b->excluded = excluded & ~pick;
        b->banner = 1;
        b->timer = 0xA;
        b->phase = BATTLE_PHASE_CPU_BANNER;
        b->next_phase = kind + BATTLE_PHASE_SPECIAL;
        return 1;
    }
    return 0;
}

/* Slots 0..2 in order; heal (0), revive (1), combination (6) and own-side cure (3 with value2 0) cards are left to the
   other rules. Every other usable card gets its own 1 in 3 roll. */
s32 battle_ai_skill_card(s32 side, s32 mon)
{
    const SkillDef* def;

    BattleState* b = &g_battle;
    MonsterStats* st = &b->side[side].monster[mon].slot->stats;
    s32 i;
    s32 targets;
    s32 excluded;
    s32 pick;

    for (i = 0; i < 3; i++) {
        targets = battle_skill_targets(side, mon, st->skill[i].id, &excluded);
        if (targets == 0 || st->skill[i].uses == 0) {
            continue;
        }
        def = skill_def_get(st->skill[i].id);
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
            pick = battle_pick_target(side, mon, def->target_mode, targets);
            b->targets = pick;
            b->excluded = excluded & ~pick;
            b->skill_slot = i;
            b->banner = 2;
            b->timer = 0xA;
            b->phase = BATTLE_PHASE_CPU_BANNER;
            b->next_phase = def->effect + BATTLE_PHASE_SKILL;
            return 1;
        }
    }
    return 0;
}

/* Computer rule 7: guards 1 in 6. Returns 1 when it chose. */
s32 battle_ai_maybe_guard(s32 side, s32 mon)
{
    BattleState* b = &g_battle;

    if ((s32) (6.0f * ((f32) HSD_Rand() / 65536.0f)) == 0) {
        b->phase = BATTLE_PHASE_CMD_GUARD;
        return 1;
    }
    return 0;
}

/* Computer rule 8: waits 1 in 10. Returns 1 when it chose. */
s32 battle_ai_maybe_wait(s32 side, s32 mon)
{
    BattleState* b = &g_battle;

    if ((s32) (10.0f * ((f32) HSD_Rand() / 65536.0f)) == 0) {
        b->phase = BATTLE_PHASE_CMD_WAIT;
        return 1;
    }
    return 0;
}

/* Returns the living monsters of `mask` whose value passes battle_compare(op, value, ref). The value by mode: 0 HP
   percent, 1 ATK, 2 DEF, 3 rating, 4 each status number set, 5 energy. With mode bit 0x80 only the best match is
   returned (each match becomes the new ref). */
s32 battle_mask_filter_stat(s32 mask, s32 mode, s32 op, s32 ref)
{
    BattleState* b = &g_battle;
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
        while (battle_mask_pop(&m, &side, &mon) != 0) {
            if (battle_mon_is_alive(side, mon) != 0) {
                slot = b->side[side].monster[mon].slot;
                val = GAME_DIV(slot->stats.hp * 100, slot->stats.hp_max);
                if (battle_compare(op, val, ref) != 0) {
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
        while (battle_mask_pop(&m, &side, &mon) != 0) {
            if (battle_mon_is_alive(side, mon) != 0) {
                slot = b->side[side].monster[mon].slot;
                if (battle_compare(op, slot->stats.atk, ref) != 0) {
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
        while (battle_mask_pop(&m, &side, &mon) != 0) {
            if (battle_mon_is_alive(side, mon) != 0) {
                slot = b->side[side].monster[mon].slot;
                if (battle_compare(op, slot->stats.def, ref) != 0) {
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
        while (battle_mask_pop(&m, &side, &mon) != 0) {
            if (battle_mon_is_alive(side, mon) != 0) {
                slot = b->side[side].monster[mon].slot;
                if (battle_compare(op, slot->stats.rating, ref) != 0) {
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
        while (battle_mask_pop(&m, &side, &mon) != 0) {
            if (battle_mon_is_alive(side, mon) != 0) {
                st = battle_mon_status_mask(side, mon);
                for (i = 0; i < BATTLE_STATUS_COUNT; i++) {
                    if ((st & (1 << i)) && battle_compare(op, i, ref) != 0) {
                        result |= (1 << mon) << (side * 8);
                    }
                }
            }
        }
        break;
    case 5:
        while (battle_mask_pop(&m, &side, &mon) != 0) {
            if (battle_mon_is_alive(side, mon) != 0) {
                bm = &b->side[side].monster[mon];
                if (battle_compare(op, bm->energy, ref) != 0) {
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

/* Compares a with b by op: 0 <, 1 <=, 2 ==, 3 !=, 4 >=, 5 >, 6 always true; any other op is false. */
s32 battle_compare(s32 op, s32 a, s32 b)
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

/* Picks the computer's target from `mask` by target mode. 0: the user itself 1 in 2 when allowed, else a random own
   monster in the mask. 3: a random enemy in the mask. Any other mode: the whole mask. */
s32 battle_pick_target(s32 side, s32 mon, s32 mode, s32 mask)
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

/* At the result, undoes a side's combination: re-links its monsters, drops the merged monsters to 0 HP if the result
   monster died, and gives them experience towards the result's. */
void battle_exp_catch_up(s32 side)
{
    BattleState* b = &g_battle;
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

    if (bs->merged_mask != 0) {
        lead = bs->monster[bs->merged_into].slot;
        if (lead != NULL) {
            if (lead->stats.hp == 0) {
                flag = 1;
            }
            sh = side * 8;
            lead_exp = lead->stats.exp;
            battle_attach_mask(0, 0xFF << sh);
            mask = bs->merged_mask << sh;
            while (battle_mask_pop(&mask, &s, &m) != 0) {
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
                    mask = bs->merged_mask << sh;
                    while (battle_mask_pop(&mask, &s, &m) != 0) {
                        battle_add_exp(s, m, diff);
                    }
                }
            }
        }
    }
}

/* The affinity value aff[i] of dst moves towards the one of src by step, but not past it (expanded six times, on the
   caller's function-scope locals t_/c_/r_/m_/u_). */
#define BOND_MOVE(dst, src, i, step)                          \
    do {                                                      \
        t_ = (src)->aff[i];                                       \
        c_ = (dst)->aff[i];                                   \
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
            u_ = c_ + (step);                                 \
            if (EFFECT_MAX0(u_) < t_) {                       \
                t_ = EFFECT_MAX0(u_);                         \
            }                                                 \
            (dst)->aff[i] = t_;                               \
        }                                                     \
    } while (0)

/* Moves the affinities of side 0's monster `mon` (its roster record) and its marshal towards each other, by
   monster_step and marshal_step per value. Other sides are left alone. */
void battle_affinity_drift(s32 side, s32 mon, s32 marshal_step, s32 monster_step)
{
    BattleSide* bs = &g_battle.side[side];
    ArmySlot* as = army_slot_get(side, bs->army_slot);
    BattleMonster* bm = &bs->monster[mon];
    ArmySlotMonster* sl;
    MonsterRoster* ro;
    s32 t_;
    u32 c_;
    s32 r_;
    s32 m_;
    s32 u_;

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

/* Applies the levels the marshal's displayed experience has passed to its record; returns nonzero on a level-up. */
s32 battle_marshal_regrow(s32 side)
{
    BattleSide* bs = &g_battle.side[side];
    ArmySlot* as = army_slot_get(side, bs->army_slot);
    MarshalRec* mr = &bs->marshal;

    if (as != NULL) {
        return marshal_grow(mr->exp, as->marshal_def, as->marshal_rec);
    }
    return 0;
}

/* Adds experience to the side's marshal (army-slot copy), capped at 0xFFFF. */
void battle_add_marshal_exp(s32 side, s32 add)
{
    ArmySlot* as = army_slot_get(side, g_battle.side[side].army_slot);
    s32 sum;
    s32 m;

    if (as != NULL) {
        m = 0xFFFF;
        sum = as->marshal.exp + add;
        if (sum < 0xFFFF) {
            m = sum;
        }
        as->marshal.exp = m;
    }
}

/* Moves the marshal's displayed experience one counter step towards the new value; returns 1 while it moves. */
s32 battle_marshal_exp_display_step(s32 side)
{
    BattleSide* bs = &g_battle.side[side];
    ArmySlot* as = army_slot_get(side, bs->army_slot);
    MarshalRec* mr = &bs->marshal;

    if (as != NULL) {
        return battle_count_toward(bs->exp_step_marshal, &as->marshal.exp, &mr->exp);
    }
    return 0;
}

/* Applies the levels a monster's displayed experience has passed to its roster record; returns nonzero on a
   level-up. */
s32 battle_mon_regrow(s32 side, s32 mon)
{
    ArmySlotMonster* sl;
    BattleSide* bs;
    MonsterRoster* rb;

    bs = &g_battle.side[side];
    sl = bs->monster[mon].slot;
    rb = &bs->roster_before[mon];

    if (sl != NULL) {
        return roster_grow(rb->exp, sl->def, sl->roster);
    }
    return 0;
}

/* Adds experience to a monster (army-slot copy), plus 6, 4 or 2 when its affinities are within 5, 11 or 21 of its
   marshal's on average; capped at 0xFFFF. */
void battle_add_exp(s32 side, s32 mon, s32 bonus)
{
    BattleSide* bs = &g_battle.side[side];
    ArmySlot* as = army_slot_get(side, bs->army_slot);
    BattleMonster* bm = &bs->monster[mon];
    ArmySlotMonster* sl;
    s32 diff;
    s32 d0;
    s32 sum;
    s32 m;

    if (as != NULL) {
        sl = bm->slot;
        if (sl != NULL) {
            d0 = EFFECT_ABS(sl->stats.aff[0] - as->marshal.aff[0]);
            d0 += EFFECT_ABS(sl->stats.aff[1] - as->marshal.aff[1]);
            d0 += EFFECT_ABS(sl->stats.aff[2] - as->marshal.aff[2]);
            diff = d0 / 3;
            if (diff < 5) {
                bonus += 6;
            } else if (diff < 0xB) {
                bonus += 4;
            } else if (diff < 0x15) {
                bonus += 2;
            }
            m = 0xFFFF;
            sum = sl->stats.exp + bonus;
            if (sum < 0xFFFF) {
                m = sum;
            }
            sl->stats.exp = m;
        }
    }
}

/* Moves a monster's displayed experience one counter step towards the new value; returns 1 while it moves. */
s32 battle_exp_display_step(s32 side, s32 mon)
{
    ArmySlotMonster* sl;
    BattleSide* bs;
    MonsterRoster* rb;

    bs = &g_battle.side[side];
    sl = bs->monster[mon].slot;
    rb = &bs->roster_before[mon];

    if (sl != NULL) {
        return battle_count_toward(bs->exp_step[mon], &sl->stats.exp, &rb->exp);
    }
    return 0;
}

/* Adds `v` (negative to subtract) to a side's battle score, kept within 0 and 0xFFFFFFFF. In challenge mode the score
   of a side whose first monster's model is a God or a God form does not change. */
void battle_add_score(s32 side, s32 v)
{
    BattleSide* bs = &g_battle.side[side];
    s32 idx;
    u32 amount;
    u32 room;

    if (sys_scene_get(-1) == SCENE_CARD_MENU_B) {
        idx = model_get_index(battle_mon_model_slot(side, 0));
        if ((idx >= 0xA1 && idx <= 0xA3) || (idx >= 0xB4 && idx <= 0xB6)) {
            return;
        }
    }
    if (v > 0) {
        amount = v;
        room = 0xFFFFFFFF - bs->score;
        if (room < amount) {
            amount = room;
        }
        bs->score += amount;
    } else if (v < 0) {
        amount = -v;
        if (bs->score < amount) {
            amount = bs->score;
        }
        bs->score -= amount;
    }
}

/* Moves each side's shown score towards its score, up to 10 a tick. */
void battle_score_display_update(void)
{
    BattleSide* s = g_battle.side;
    u32 gap;
    s32 i;

    for (i = 0; i < 2; i++, s++) {
        if (s->score != s->score_shown) {
            if (s->score > s->score_shown) {
                gap = s->score - s->score_shown;
                s->score_shown += gap < 10 ? gap : 10;
            } else {
                gap = s->score_shown - s->score;
                s->score_shown -= gap < 10 ? gap : 10;
            }
        }
    }
}

/* Moves every monster's shown HP towards its HP, by 1/32 of its maximum a tick. */
void battle_hp_display_update(void)
{
    BattleState* b = &g_battle;
    s32 i;
    s32 j;
    BattleMonster* m;

    for (i = 0; i < 2; i++) {
        m = b->side[i].monster;
        for (j = 0; j < 3; j++, m++) {
            if (m->slot != NULL) {
                battle_count_toward((u32) m->slot->stats.hp_max >> 5, &m->slot->stats.hp, &m->hp_shown);
            }
        }
    }
}

/* Moves *cur towards *target by `step` without passing it; returns 1 if it moved. */
s32 battle_count_toward(s32 step, u16* target, u16* cur)
{
    u32 cur_val = *cur;
    u32 target_val = *target;

    if (cur_val != target_val) {
        if (cur_val < target_val) {
            s32 next = cur_val + step;
            if (next < (s32) target_val) {
                target_val = next;
            }
            *cur = target_val;
        } else {
            *cur = (s32) EFFECT_MAX((f32) (s32) (cur_val - step), (f32) target_val);
        }
        return 1;
    }
    return 0;
}

/* Returns the winner (0 or 1, 2 for a draw). A side that fled loses; otherwise the side with living monsters wins. With
   both or neither alive the higher score wins and *out is set to 1 or -1 (else 0). */
s32 battle_result(s32* out)
{
    BattleSide* bs;
    BattleState* b = &g_battle;
    s32 alive = 0;
    s32 side;
    s32 mon;

    if (out != NULL) {
        *out = 0;
    }
    bs = b->side;
    for (side = 0; side < 2; side++, bs++) {
        if (bs->fled) {
            return side ^ 1;
        }
        for (mon = 0; mon < 3; mon++) {
            if (battle_mon_is_alive(side, mon) != 0) {
                alive |= 1 << side;
            }
        }
    }
    if (alive == 0 || alive == 3) {
        if (out != NULL) {
            *out = alive == 3 ? 1 : -1;
        }
        if (b->side[0].score > b->side[1].score) {
            return 0;
        }
        return b->side[0].score < b->side[1].score ? 1 : 2;
    }
    return !(alive & 1);
}

/* Flee chance in percent: phase_scratch = energy * 20 + 50 (battle_turn_step phase 0xA). Add 255 - initiative of each
   living own monster, minus the same for each living enemy. Clamped to 0..100, against a roll of 0..99. */
s32 battle_flee_roll(s32 side)
{
    BattleState* b = &g_battle;
    s32 i;
    s32 other = side ^ 1;
    s32 chance;
    BattleMonster* m;
    BattleMonster* mb = b->side[other].monster;

    m = b->side[side].monster;
    for (i = 0; i < 3; i++, m++) {
        if (battle_mon_is_alive(side, i) != 0) {
            b->phase_scratch = b->phase_scratch + (0xFF - m->slot->stats.initiative);
        }
    }
    for (i = 0, m = mb; i < 3; i++, m++) {
        if (battle_mon_is_alive(other, i) != 0) {
            b->phase_scratch = b->phase_scratch - (0xFF - m->slot->stats.initiative);
        }
    }
    chance = b->phase_scratch;
    b->phase_scratch = EFFECT_MAX0(chance) < 100 ? EFFECT_MAX0(chance) : 100;
    return b->phase_scratch > (s32) (100.0f * ((f32) HSD_Rand() / 65536.0f));
}

/* Returns the result monster of the combination of two living monsters (battle_combo_pair), or -1. */
s32 battle_pair_combo(s32 side_a, s32 mon_a, s32 side_b, s32 mon_b)
{
    BattleMonster* ma = &g_battle.side[side_a].monster[mon_a];
    BattleMonster* mb = &g_battle.side[side_b].monster[mon_b];
    s32 k;
    s32 j;
    s32 mask;

    if (battle_mon_is_alive(side_a, mon_a) == 0 || battle_mon_is_alive(side_b, mon_b) == 0) {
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

/* Returns the result monster of the side's trio combination (battle_combo_trio) when all three monsters live, or -1. */
s32 battle_side_combo(s32 side)
{
    BattleSide* bs = &g_battle.side[side];
    s32 i = 0;
    s32 k;
    s32 j;
    s32 mask;
    BattleMonster* m;

    for (;;) {
        if (battle_mon_is_alive(side, i) == 0) {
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
            for (i = 0, m = bs->monster; i < 3; i++, m++) {
                if (m->slot->id == battle_combo_trio[k][j]) {
                    mask |= 1 << j;
                }
            }
        }
        if (mask == 7) {
            return battle_combo_trio[k][3];
        }
    }
    return -1;
}

/* Selects the monster's sound bank for its sound group (side * 3 + mon + 1) and loads its sound cues; returns 0 for an
   empty slot. */
s32 battle_mon_load_sounds(s32 side, s32 mon, int force)
{
    ArmySlotMonster* as = g_battle.side[side].monster[mon].slot;
    MonId id;

    side = mon + side * 3 + 1;

    if (as == NULL) {
        return 0;
    }
    id = as->id;
    if (snd_set_group_bank(side, MON_ART(id) + 1, force) != 0 && (force != 0 || asset_load_mode.mode == 0)) {
        snd_load_cues(SND_KIND_MONSTER, MON_ART(id), force);
    }
    return 1;
}

/* Plays the sound cues of type `trigger` for the monster's attack animation that fire on the current effect frame;
   returns 0 if its sound group isn't loaded. */
s32 battle_mon_cues(s32 trigger, s32 side, s32 mon)
{
    BattleState* b = &g_battle;
    int i;
    BattleMonster* am;
    SndCue* cue;
    u32 anim;

    am = &b->side[side].monster[mon];
    anim = (u16) effect_slot_age(b->fx_slot);
    side = side * 3 + 1;
    side = mon + side;
    if (am->slot == NULL) {
        return 0;
    }
    if (snd_group_loaded(side) == 0) {
        return 0;
    }
    cue = snd_get_cues(SND_KIND_MONSTER, MON_ART(am->slot->id));
    if (cue == NULL) {
        return 0;
    }
    for (i = 0; i < 0x40; i++, cue++) {
        if (cue->type == SND_CUE_END) {
            break;
        }
        if (cue->type == trigger && cue->anim == anim) {
            switch (cue->mode) {
            case SND_CUE_MODE_NOT_SHORE:
                if (b->arena == ARENA_SEA_SHORE) {
                    continue;
                }
                break;
            case SND_CUE_MODE_SHORE:
                if (b->arena != ARENA_SEA_SHORE) {
                    continue;
                }
                break;
            }
            snd_play_in_group(side, cue->sound);
        }
    }
    return 1;
}

/* Plays the sound cues of the monster's card `skill` that fire on the current effect frame; returns 0 if sound group 0
   isn't loaded. */
s32 battle_skill_cues(s32 side, s32 mon, s32 skill)
{
    BattleState* b = &g_battle;
    MonsterStats* st = &b->side[side].monster[mon].slot->stats;
    SndCue* cue;
    u16 anim;
    s32 i;

    anim = effect_slot_age(b->fx_slot);
    if (snd_group_loaded(SND_GROUP_COMMON) == 0) {
        return 0;
    }
    cue = snd_get_cues(SND_KIND_ITEM, st->skill[skill].id);
    if (cue == NULL) {
        return 0;
    }
    for (i = 0; i < 0x40; i++, cue++) {
        if (cue->type == SND_CUE_END) {
            break;
        }
        if (cue->anim == anim) {
            snd_play_in_group(SND_GROUP_COMMON, cue->sound);
        }
    }
    return 1;
}

/* Moves the camera: mode 0 to the grid cell under the cursor, 1 and 2 to the target-choice positions framing
   `target_mask`. With a mask the move is eased over 20 or more frames, otherwise it is instant; `slow` is stored in
   fl.slow. */
void battle_cam_place(s32 mode, s32 target_mask, s32 slow)
{
    BattleState* b = &g_battle;
    const ArenaDef* arena = arena_def_get(b->arena);
    Vec eye;
    Vec center = b->cam_center;
    Vec dir;
    Vec fwd;
    Vec dirn;
    s32 mask_a;
    s32 mask_b;
    s32 frames;
    f32 dot;

    switch (mode) {
    case 0:
        battle_mask_filter(BATTLE_FILTER_ALIVE, 0xFFFF);
        eye = arena->cam_pos_a[b->cam_pos_idx[0]][b->cam_pos_idx[1]];
        PSVECSubtract(&center, &eye, &eye);
        PSVECNormalize(&eye, &eye);
        PSVECScale(&eye, &eye, b->cam[b->cam_pos_idx[0]][b->cam_pos_idx[1]]);
        PSVECSubtract(&center, &eye, &eye);
        break;
    case 1:
        mask_a = battle_mask_filter(BATTLE_FILTER_ALIVE, 0xFF);
        mask_b = battle_mask_filter(BATTLE_FILTER_ALIVE, 0xFF00);
        eye = arena->cam_pos_b[b->cam_pos_idx[2]];
        if (target_mask != 0) {
            battle_mask_center(target_mask, &center);
            battle_cam_frame(mask_a, mask_b, &eye, &center, 0.0f);
        }
        break;
    case 2: {
        s32 mb = battle_mask_filter(BATTLE_FILTER_ALIVE, 0xFF00);
        s32 ma = battle_mask_filter(BATTLE_FILTER_ALIVE, 0xFF);
        eye = arena->cam_pos_c[b->cam_pos_idx[3]];
        if (target_mask != 0) {
            battle_mask_center(target_mask, &center);
            battle_cam_frame(mb, ma, &eye, &center, 0.0f);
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
        dot = PSVECDotProduct(&fwd, &dirn);
        if (dot < 0.0f) {
            dot = dot >= 0.0f ? dot : -dot;
            frames = (s32) (20.0f * dot) + 0x14;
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

/* Moves `eye` along its line to `target` until the living monsters of mask_a fit the screen (plus `margin`). Keeps it
   within the arena's cam_max of the centre and not below its start height. Raises it over any monster of mask_b in
   the way. */
void battle_cam_frame(s32 mask_a, s32 mask_b, Vec* eye, Vec* target, f32 margin)
{
    BattleState* b = &g_battle;
    const ArenaDef* arena = arena_def_get(b->arena);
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
    f32 dx;
    f32 dy;
    f32 maxz;
    f32 scale;
    f32 dist;
    f32 dmax;
    f32 y;

    if (eye == NULL || target == NULL) {
        return;
    }
    min_y = eye->y;
    while (battle_mask_pop(&mask_a, &tside, &tmon) != 0) {
        if (battle_mon_is_alive(tside, tmon) != 0) {
            if (model_get_bounds(battle_mon_model_slot(tside, tmon), bounds1) != 0) {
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
    box[0].x -= 5.0f;
    box[0].z -= 8.0f;
    box[1].x += 5.0f;
    box[1].z += 8.0f;
    corners[0].x = box[0].x;
    corners[0].y = box[1].y;
    corners[0].z = box[0].z;
    corners[1].x = box[1].x;
    corners[1].y = box[1].y;
    corners[1].z = box[0].z;
    corners[2].x = box[1].x;
    corners[2].y = box[1].y;
    corners[2].z = box[1].z;
    corners[3].x = box[0].x;
    corners[3].y = box[1].y;
    corners[3].z = box[1].z;
    MTXLookAt(mtx, eye, &up, target);
    PSMTXMultVecArray(mtx, box, box, 2);
    PSMTXMultVecArray(mtx, corners, corners, 4);
    PSMTXMultVec(mtx, target, &tpos);
    dx = box[1].x - box[0].x;
    w1 = (dx >= 0.0f ? dx : -dx) / 640.0f;
    dy = box[1].y - box[0].y;
    w2 = (dy >= 0.0f ? dy : -dy) / 480.0f;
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
    while (battle_mask_pop(&mask_b, &tside, &tmon) != 0) {
        if (battle_mon_is_alive(tside, tmon) != 0) {
            i = battle_mon_model_slot(tside, tmon);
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

/* Each cursor wraps as (n + pos + d) % n. */
void battle_cam_cursor_step(s32 which, s32 d0, s32 d1)
{
    BattleState* b = &g_battle;
    const ArenaDef* arena = arena_def_get(b->arena);

    switch (which) {
    case 0:
        for (;;) {
            b->cam_pos_idx[0] = (10 + b->cam_pos_idx[0] + d0) % 10;
            b->cam_pos_idx[1] = (3 + b->cam_pos_idx[1] + d1) % 3;
            if (arena->cursor_mask[b->cam_pos_idx[1]] & (1 << b->cam_pos_idx[0])) {
                break;
            }
        }
        break;
    case 1:
        for (;;) {
            b->cam_pos_idx[2] = (5 + b->cam_pos_idx[2] + d0) % 5;
            if (arena->cursor_mask_b & (1 << b->cam_pos_idx[2])) {
                break;
            }
        }
        break;
    case 2:
        do {
            b->cam_pos_idx[3] = (5 + b->cam_pos_idx[3] + d0) % 5;
        } while (!(arena->cursor_mask_c & (1 << b->cam_pos_idx[3])));
        break;
    }
}

/* Changes the depth of the camera grid cell under the cursor by `depth` (the stick zoom). */
void battle_cam_push_out_cur(f32 depth)
{
    battle_cam_push_out(g_battle.cam_pos_idx[0], g_battle.cam_pos_idx[1], depth);
}

/* Sets the depth of camera grid cell (a, c) to its depth plus `depth`. It is pushed out so no living monster crosses
   the plane `depth` units along the view, clamped to cam_min..cam_max. Gods and their forms are left out. */
void battle_cam_push_out(s32 a, s32 c, f32 depth)
{
    BattleState* b = &g_battle;
    const ArenaDef* arena = arena_def_get(b->arena);
    f32 maxd = 0.0f;
    Vec pts[3] = { { -320.0f, 240.0f, 0.0f }, { 320.0f, 240.0f, 0.0f }, { 320.0f, -240.0f, 0.0f } };
    GamePlane plane;
    Vec center;
    s32 mask;
    s32 tside;
    s32 tmon;
    MtxPtr mtx;

    f32 reach;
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
    while (battle_mask_pop(&mask, &tside, &tmon) != 0) {
        if (battle_mon_is_alive(tside, tmon) != 0) {
            m = battle_mon_model_slot(tside, tmon);
            id = model_get_index(m);
            if ((id < 0xA1 || id > 0xA3) && (id < 0xB4 || id > 0xB6) && model_get_center(m, &center) != 0) {
                reach = model_get_radius_bounds(m);
                reach = reach - math_plane_distance(&plane, &center);
                if (maxd < reach) {
                    maxd = reach;
                }
            }
        }
    }
    maxd = maxd + (b->cam[a][c] + depth);
    b->cam[a][c] = EFFECT_MIN(EFFECT_MAX(maxd, b->cam_min), arena->cam_max);
}

/* Returns 1 while the battle goes on: no side fled, both sides have a living monster, and at least one monster has
   energy to act. */
s32 battle_can_continue(void)
{
    BattleState* b = &g_battle;
    s32 ready = 0;
    s32 side;
    s32 mon;
    s32 alive;

#ifdef TARGET_PC
    if (battle_force_end_hook != NULL && battle_force_end_hook() != 0) {
        return 0;
    }
#endif
    for (side = 0; side < 2; side++) {
        alive = 0;
        if (b->side[side].fled) {
            return 0;
        }
        for (mon = 0; mon < 3; mon++) {
            if (battle_mon_can_act(side, mon) != 0) {
                ready++;
            }
            if (battle_mon_is_alive(side, mon) != 0) {
                alive++;
            }
        }
        if (alive == 0) {
            return 0;
        }
    }
    return ready != 0;
}

/* Builds a new turn queue: the living monsters sorted by initiative, each jittered by up to 25 percent, lowest first.
   Returns 0 when nobody lives. */
s32 battle_queue_build(void)
{
    BattleState* b = &g_battle;
    s32 key[6];
    s32 count;
    s32 side;
    s32 mon;
    s32 i;
    s32 k;
    s32 min;
    s32 best;
    MonsterStats* sm;
    s32 jitter;
    f32 f;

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
            if (battle_mon_is_alive(side, mon) != 0) {
                sm = &b->side[side].monster[mon].slot->stats;
                f = 51.0f * ((f32) HSD_Rand() / 65536.0f);
                jitter = (s32) f - 25;
                key[side * 3 + mon] = sm->initiative + (sm->initiative * jitter) / 100;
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

/* Returns the mask bit of the monster whose turn it is, or 0 when the battle can't continue. A monster's first call in
   a round ticks its statuses and clears its guard. It is skipped without energy or while paralysed (status 5), and new
   rounds are built as needed. */
s32 battle_queue_next(void)
{
    BattleState* b = &g_battle;
    s32 entry;
    s32 id;
    s32 fresh;
    s32 side;
    s32 mon;

    if (battle_can_continue() == 0) {
        return 0;
    }
loop:
    if (b->order_pos >= 6) {
        b->order_head++;
        if (battle_can_continue() == 0) {
            goto done;
        }
        if (battle_queue_build() == 0) {
            goto done;
        }
    }
    entry = b->order[b->order_pos];
    id = entry & 0x7F;
    fresh = ((entry >> 7) & 1) ^ 1;
    if (id < 6) {
        side = id / 3;
        mon = id % 3;
        if (battle_mon_is_alive(side, mon) != 0) {
            if (fresh != 0) {
                b->order[b->order_pos] |= 0x80;
                battle_statuses_tick(side, mon);
                battle_mon_clear_guard(side, mon);
                if (battle_mon_can_act(side, mon) != 0 && !(battle_mon_status_mask(side, mon) & (1 << BATTLE_STATUS_PARALYZE))) {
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

/* Takes monster `mon` of `side` out of the rest of this round's queue (the partners of a combined attack); returns 1 if
   it was there. */
s32 battle_queue_remove(s32 side, s32 mon)
{
    BattleState* b = &g_battle;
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

/* Ends the current turn: the queue moves on to the next entry. */
void battle_queue_advance(void)
{
    if (g_battle.order_pos < 6) {
        g_battle.order_pos++;
    }
}

/* Empties the queue except for monster `mon` of `side`, already started, so the turn goes on with it and a new round
   follows (after a combination or a summon). */
void battle_queue_reset(s32 side, s32 mon)
{
    BattleState* b = &g_battle;
    s32 i;
    s32 entry = mon + side * 3;

    b->order_pos = 0;
    for (i = 0; i < 6; i++) {
        b->order[i] = 6;
    }
    b->order[b->order_pos] = entry | 0x80;
}

/* Clears a monster's guard at the start of its turn. */
void battle_mon_clear_guard(s32 side, s32 mon)
{
    BattleMonster* am = &g_battle.side[side].monster[mon];

    if (am->slot != NULL) {
        am->stance_bits.guard = 0;
    }
}

/* Ticks each status the monster carries (battle_status_tick) at the start of its turn; nothing after the battle has
   ended. */
void battle_statuses_tick(s32 side, s32 mon)
{
    BattleMonster* am = &g_battle.side[side].monster[mon];
    s32 slot;

    slot = battle_mon_model_slot(side, mon);
    if (g_battle.phase < BATTLE_PHASE_RESULT && am->slot != NULL) {
        if (am->sa.timer0 != 0) {
            battle_status_tick(slot, am, BATTLE_STATUS_REGEN);
        }
        if (am->sa.s1) {
            battle_status_tick(slot, am, BATTLE_STATUS_WEAKEN);
        }
        if (am->sa.s2) {
            battle_status_tick(slot, am, BATTLE_STATUS_COUNTER);
        }
        if (am->sa.s3) {
            battle_status_tick(slot, am, BATTLE_STATUS_HALF_DAMAGE);
        }
        if (am->sb.timer4 != 0) {
            battle_status_tick(slot, am, BATTLE_STATUS_POISON);
        }
        if (am->sb.s5) {
            battle_status_tick(slot, am, BATTLE_STATUS_PARALYZE);
        }
        if (am->sb.s6) {
            battle_status_tick(slot, am, BATTLE_STATUS_CONFUSION);
        }
        if (am->sb.s7) {
            battle_status_tick(slot, am, BATTLE_STATUS_BLIND);
        }
    }
}

/* Ticks status `which` of a monster (model slot `slot` for the popup). It ends with a chance in 1,000 of 40 per turn
   it has lasted plus chance_tbl (times luck for 4-7). Otherwise regeneration (0) heals and poison (4) hurts
   10 * strength +- strength. Returns 1 if it ended. */
s32 battle_status_tick(s32 slot, BattleMonster* m, s32 which)
{
    /* Per status 0..7: base recovery chance term (statuses 0..3 add it directly, 4..7 scale it by
       MonsterStats.luck). */
    static const u8 chance_tbl[BATTLE_STATUS_COUNT] = { 0, 0, 0, 0, 10, 20, 5, 20 };
    MonsterStats* as = &m->slot->stats;
    s32 recovered = 0;
    s32 chance;

    chance = m->status_word[which] * 0x28;
    if (which < BATTLE_STATUS_POISON) {
        chance += chance_tbl[which];
    } else {
        chance += chance_tbl[which] * as->luck;
    }
    if (chance > (s32) (1000.0f * ((f32) HSD_Rand() / 65536.0f))) {
        recovered = 1;
        m->status_word[which] = 0;
    } else {
        m->status_word[which] = m->status_word[which] + 1;
    }
    switch (which) {
    case BATTLE_STATUS_REGEN:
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
            battle_popup_spawn(6, slot, dmg, 0x14, 0xA, 0xA, 0xA);
            as->hp = EFFECT_MIN(as->hp + dmg, (s32) as->hp_max);
        }
        break;
    case BATTLE_STATUS_WEAKEN:
        if (recovered != 0) {
            m->sa.s1 = 0;
        }
        break;
    case BATTLE_STATUS_COUNTER:
        if (recovered != 0) {
            m->sa.s2 = 0;
        }
        break;
    case BATTLE_STATUS_HALF_DAMAGE:
        if (recovered != 0) {
            m->sa.s3 = 0;
        }
        break;
    case BATTLE_STATUS_POISON:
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
            battle_popup_spawn(4, slot, dmg, 0x14, 0xA, 0xA, 0xA);
            base = as->hp - dmg;
            as->hp = EFFECT_MAX0(base);
        }
        break;
    case BATTLE_STATUS_PARALYZE:
        if (recovered != 0) {
            m->sb.s5 = 0;
        }
        break;
    case BATTLE_STATUS_CONFUSION:
        if (recovered != 0) {
            m->sb.s6 = 0;
        }
        break;
    case BATTLE_STATUS_BLIND:
        if (recovered != 0) {
            m->sb.s7 = 0;
        }
        break;
    }
    return recovered;
}

/* Sets status `which` to `value` (a strength 0-15 for 0 and 4, on or off for the others) and restarts its duration;
   statuses 4-7 are refused on an immune monster. A number outside 0-7 applies `value` to all eight. Returns how many
   were set. */
s32 battle_apply_status(BattleMonster* m, s32 which, s32 value)
{
    s32 applied = 0;
    s32 i;

    if (m == NULL || m->slot == NULL) {
        return 0;
    }
    if (which < 0 || which >= BATTLE_STATUS_COUNT) {
        for (i = 0; i < BATTLE_STATUS_COUNT; i++) {
            applied += battle_apply_status(m, i, value);
        }
        return applied;
    }
    switch (which) {
    case BATTLE_STATUS_REGEN:
        m->sa.timer0 = EFFECT_MAX0(value) < 0xF ? EFFECT_MAX0(value) : 0xF;
        applied = 1;
        break;
    case BATTLE_STATUS_WEAKEN:
        applied = 1;
        m->sa.s1 = value != 0;
        break;
    case BATTLE_STATUS_COUNTER:
        applied = 1;
        m->sa.s2 = value != 0;
        break;
    case BATTLE_STATUS_HALF_DAMAGE:
        applied = 1;
        m->sa.s3 = value != 0;
        break;
    case BATTLE_STATUS_POISON:
        if (!m->protect_bits.immune) {
            m->sb.timer4 = EFFECT_MAX0(value) < 0xF ? EFFECT_MAX0(value) : 0xF;
            applied = 1;
        }
        break;
    case BATTLE_STATUS_PARALYZE:
        if (!m->protect_bits.immune) {
            applied = 1;
            m->sb.s5 = value != 0;
        }
        break;
    case BATTLE_STATUS_CONFUSION:
        if (!m->protect_bits.immune) {
            applied = 1;
            m->sb.s6 = value != 0;
        }
        break;
    case BATTLE_STATUS_BLIND:
        if (!m->protect_bits.immune) {
            applied = 1;
            m->sb.s7 = value != 0;
        }
        break;
    }
    m->status_word[which] = 0;
    return applied;
}

/* Returns the monster's statuses as a mask (bit n for status n); 0 for an empty slot or a dead monster. */
s32 battle_mon_status_mask(s32 side, s32 mon)
{
    BattleMonster* am;
    s32 bits = 0;

    am = &g_battle.side[side].monster[mon];
    if (am->slot == NULL) {
        return 0;
    }
    if (battle_mon_is_alive(side, mon) == 0) {
        return 0;
    }
    if (am->sa.timer0) {
        bits |= 1 << BATTLE_STATUS_REGEN;
    }
    if (am->sa.s1) {
        bits |= 1 << BATTLE_STATUS_WEAKEN;
    }
    if (am->sa.s2) {
        bits |= 1 << BATTLE_STATUS_COUNTER;
    }
    if (am->sa.s3) {
        bits |= 1 << BATTLE_STATUS_HALF_DAMAGE;
    }
    if (am->sb.timer4) {
        bits |= 1 << BATTLE_STATUS_POISON;
    }
    if (am->sb.s5) {
        bits |= 1 << BATTLE_STATUS_PARALYZE;
    }
    if (am->sb.s6) {
        bits |= 1 << BATTLE_STATUS_CONFUSION;
    }
    if (am->sb.s7) {
        bits |= 1 << BATTLE_STATUS_BLIND;
    }
    return bits;
}

/* Returns 1 if the monster lives and has at least 1 energy. */
s32 battle_mon_can_act(s32 side, s32 mon)
{
    BattleMonster* am = &g_battle.side[side].monster[mon];

    if (am->slot == NULL) {
        return 0;
    }
    if (battle_mon_is_alive(side, mon) == 0) {
        return 0;
    }
    return am->energy >= 1;
}

/* Returns the targets of the monster's special attack if it can use it now, else 0. It needs: ready, 2 energy, not
   confused, and the linked allies alive with 2 energy and not confused. *out gets the monsters its group target mode
   leaves out. */
s32 battle_special_ready(s32 side, s32 mon, s32* out)
{
    BattleSide* bs = &g_battle.side[side];
    BattleMonster* am = &bs->monster[mon];
    BattleMonster* ally;

    if (am->slot == NULL) {
        return 0;
    }
    if (battle_mon_is_alive(side, mon) == 0) {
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
    if (am->stance_bits.link_a < 3) {
        if (battle_mon_is_alive(side, am->stance_bits.link_a) == 0) {
            return 0;
        }
        ally = &bs->monster[am->stance_bits.link_a];
        if (ally->energy < 2) {
            return 0;
        }
        if ((ally->status_b >> 2) & 1) {
            return 0;
        }
    }
    if (am->stance_bits.link_b < 3) {
        if (battle_mon_is_alive(side, am->stance_bits.link_b) == 0) {
            return 0;
        }
        ally = &bs->monster[am->stance_bits.link_b];
        if (ally->energy < 2) {
            return 0;
        }
        if ((ally->status_b >> 2) & 1) {
            return 0;
        }
    }
    return battle_special_targets(side, mon, out);
}

/* Returns the monsters the special attack's target mode can reach (down monsters for a revive special); *out gets the
   living monsters a group mode leaves out. */
s32 battle_special_targets(s32 side, s32 mon, s32* out)
{
    BattleState* b = &g_battle;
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
            filt = BATTLE_FILTER_ALIVE;
            if (kind == 4) {
                filt = BATTLE_FILTER_DOWN;
            }
            result = battle_mask_filter(filt, 0xFF << (side * 8));
            break;
        case 2:
            result = b->acting_latch;
            break;
        case 3:
        case 4:
            filt = BATTLE_FILTER_ALIVE;
            if (kind == 4) {
                filt = BATTLE_FILTER_DOWN;
            }
            result = battle_mask_filter(filt, 0xFF << ((side ^ 1) * 8));
            break;
        case 5:
            filt = BATTLE_FILTER_ALIVE;
            if (kind == 4) {
                filt = BATTLE_FILTER_DOWN;
            }
            result = battle_mask_filter(filt, 0xFFFF);
            break;
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12: {
            s32 filt;

            filt = BATTLE_FILTER_ALIVE;
            if (kind == 4) {
                filt = BATTLE_FILTER_DOWN;
            }
            all = battle_mask_filter(filt, 0xFFFF);
            filt |= 1 << (mode - 3);
            result = battle_mask_filter(filt, 0xFFFF);
            other = all & ~result;
            break;
        }
        case 13: {
            s32 filt;

            filt = BATTLE_FILTER_ALIVE;
            if (kind == 4) {
                filt = BATTLE_FILTER_DOWN;
            }
            all = battle_mask_filter(filt, 0xFFFF);
            result = battle_mask_filter(filt | BATTLE_FILTER_NIGHT_ADEPT, 0xFFFF);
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

/* Returns a mask of the monster's card slots (bit 0-2) with uses left and a target. *out marks the slots whose target
   mode leaves monsters out. 0 for a confused monster. */
s32 battle_usable_skills(s32 side, s32 mon, s32* out)
{
    BattleState* b = &g_battle;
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
    if (battle_mon_is_alive(side, mon) == 0) {
        return 0;
    }
    if ((am->status_b >> 2) & 1) {
        return 0;
    }
    st = &am->slot->stats;
    for (i = 0; i < 3; i++) {
        if (st->skill[i].uses != 0) {
            if (battle_skill_targets(side, mon, st->skill[i].id, &other_i) != 0) {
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

/* Returns the monsters card `skill` can reach by its target mode (down monsters for a revive card; a combination card
   leaves out its user). Only categories 1, 2, 5-9 have targets. *out as for battle_special_targets. */
s32 battle_skill_targets(s32 side, s32 mon, s32 skill, s32* out)
{
    BattleState* b = &g_battle;
    const SkillDef* sk;
    s32 result;
    s32 other;
    s32 all;
    s32 sh;
    s32 mode;
    s32 eff;
    s32 filt;

    sk = skill_def_get(skill);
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
            filt = BATTLE_FILTER_ALIVE;
            if (eff == 1) {
                filt = BATTLE_FILTER_DOWN;
            }
            sh = side * 8;
            result = battle_mask_filter(filt, 0xFF << sh);
            if (eff == 6) {
                result &= ~((1 << mon) << sh);
            }
            break;
        case 2:
            result = b->acting_latch;
            break;
        case 3:
        case 4:
            filt = BATTLE_FILTER_ALIVE;
            if (eff == 1) {
                filt = BATTLE_FILTER_DOWN;
            }
            result = battle_mask_filter(filt, 0xFF << ((side ^ 1) * 8));
            break;
        case 5:
            filt = BATTLE_FILTER_ALIVE;
            if (eff == 1) {
                filt = BATTLE_FILTER_DOWN;
            }
            result = battle_mask_filter(filt, 0xFFFF);
            break;
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12: {
            s32 filt;

            filt = BATTLE_FILTER_ALIVE;
            if (eff == 1) {
                filt = BATTLE_FILTER_DOWN;
            }
            all = battle_mask_filter(filt, 0xFFFF);
            filt |= 1 << (mode - 3);
            result = battle_mask_filter(filt, 0xFFFF);
            other = all & ~result;
            break;
        }
        case 13: {
            s32 filt;

            filt = BATTLE_FILTER_ALIVE;
            if (eff == 1) {
                filt = BATTLE_FILTER_DOWN;
            }
            all = battle_mask_filter(filt, 0xFFFF);
            result = battle_mask_filter(filt | BATTLE_FILTER_NIGHT_ADEPT, 0xFFFF);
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

/* Returns 1 if the side has a monster in slot `row`. */
s32 battle_mon_present(s32 side, s32 row)
{
    return g_battle.side[side].monster[row].slot != NULL;
}

/* Returns 1 if the slot holds a monster with HP left. */
s32 battle_mon_is_alive(s32 side, s32 mon)
{
    ArmySlotMonster* as = g_battle.side[side].monster[mon].slot;

    if (as != NULL && as->stats.hp != 0) {
        return 1;
    }
    return 0;
}

/* Returns 1 if the slot holds a monster at 0 HP. */
s32 battle_mon_is_down(s32 side, s32 mon)
{
    ArmySlotMonster* as = g_battle.side[side].monster[mon].slot;

    if (as != NULL && as->stats.hp == 0) {
        return 1;
    }
    return 0;
}

/* Returns 1 if the monster's class is `cls`. */
s32 battle_mon_is_class(s32 side, s32 mon, s32 cls)
{
    ArmySlotMonster* as = g_battle.side[side].monster[mon].slot;

    if (as != NULL && as->def->class_id == cls) {
        return 1;
    }
    return 0;
}

/* Returns 1 if the monster has reached the level of a trait of kind 0xE. */
s32 battle_mon_has_night_adept(s32 side, s32 mon)
{
    ArmySlotMonster* as = g_battle.side[side].monster[mon].slot;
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

/* Rolls whether a hit from (side, mon) lands on (tside, tmon); returns 1 if it lands. The target evades with a chance
   in 1,000 of luck * 5 (luck * 20 while guarding), 750 more when the attacker is blind. The attacker's passive kind 10
   or a category 0 card with sub_effect 3 makes the hit certain. */
s32 battle_target_dodges(s32 side, s32 mon, s32 tside, s32 tmon)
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

    b = &g_battle;
    am = &b->side[side].monster[mon];
    tm = &b->side[tside].monster[tmon];
    ts = &tm->slot->stats;
    as = am->slot;
    def = as->def;
    st = &as->stats;

    if (tm->stance_bits.guard) {
        chance = ts->luck * 0x14;
    } else {
        chance = (ts->luck * 10) / 2;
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
        sk = skill_def_get(st->skill[i].id);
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

/* RUN step of a basic attack, once a tick: the lunge, the target's reaction and the sound cues while the effect runs.
   When it and the attacker's animation are over, applies the hit, or on a miss a popup and 2 experience and 500 score
   for the target. Returns 1 when done. */
s32 battle_run_attack_basic(s32 side, s32 mon, s32 mask_a, s32 mask_b)
{
    BattleState* b = &g_battle;
    s32 tside;
    s32 tmon;
    s32 found;
    s32 slot;
    s32 busy;
    s32 result;

    found = 0;
    if (battle_mask_pop(&mask_a, &tside, &tmon) != 0) {
        battle_mon_lunge(side, mon, tside, tmon);
    }
    if (battle_mask_pop(&mask_b, &tside, &tmon) != 0) {
        found = 1;
    }
    if (effect_slot_status(b->fx_slot) != 0) {
        if (found != 0) {
            result = effect_slot_result(b->fx_slot);
            battle_mon_anim(tside, tmon, result);
        }
        battle_mon_cues(1, side, mon);
    } else {
        slot = battle_mon_model_slot(side, mon);
        busy = 0;
        if (model_is_loaded(slot) != 0) {
            busy = model_get_set0(slot);
        }
        if (busy == 0) {
            if (found != 0) {
                battle_fx_attack_basic(side, mon, tside, tmon);
            } else {
                battle_popup_spawn(0, battle_mon_model_slot(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
                battle_add_exp(tside, tmon, 2);
                battle_add_score(tside, BATTLE_SCORE_DODGE);
            }
            return 1;
        }
    }
    return 0;
}

/* Applies a basic attack that landed. Power comes from ATK, the passive and the equipped cards, and a critical hit.
   Then the DEF and guard rules, statuses from the passive and the cards, the target's statuses 1-3 and traits. Then the
   damage, score and, on a kill, experience and affinity drift. */
void battle_fx_attack_basic(s32 side, s32 mon, s32 tside, s32 tmon)
{
    s32 dmg;
    u16 rating;
    const struct MonsterDefPas* pas;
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
    s32 packed;
    s32 lo;
    s32 val;
    s32 hit_status;
    ArmySlotMonster* as;
    s32 drain;
    s32 boost_unk4;
    s32 class_match;
    s32 fx_mask;
    BattleState* b;
    s32 i;
    s32 kind;

    b = &g_battle;
    hit_status = 0;
    as = b->side[side].monster[mon].slot;
    drain = 0;
    st = &as->stats;
    boost_unk4 = 0;
    class_match = 0;
    tm = &b->side[tside].monster[tmon];
    kind = 4;
    ts = tm->slot;
    power = st->atk;
    pas = &as->def->pas;
    fx_mask = 0;
    cls = ts->def->class_id;
    /* Power: ATK plus the passive's class bonus and every category 0 card's value; note the passive's status,
       initiative and drain kinds. */
    if (pas->req_level != 0 && pas->req_level <= st->level) {
        switch (pas->kind) {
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
            if (pas->kind - 1 == cls) {
                power += pas->value;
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
        sk = skill_def_get(st->skill[i].id);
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
    /* Cap at 12,000; a critical hit (certain with an equipped card for the target's class) doubles it. */
    if (EFFECT_MAX0(power) < 0x2EE0) {
        dmg = EFFECT_MAX0(power);
    } else {
        dmg = 0x2EE0;
    }
    if (class_match != 0 || (st->luck * 10) / 2 > (s32) (1000.0f * ((f32) HSD_Rand() / 65536.0f))) {
        battle_add_exp(side, mon, 2);
        battle_add_score(side, BATTLE_SCORE_CRITICAL);
        kind = 5;
        dmg *= 2;
        battle_note_event(tside, tmon, 3);
    }
    /* Damage: (power - DEF) / 10 +- 1 percent of the power; DEF counts only while the target guards. */
    if (tm->stance_bits.guard) {
        helper = ts->stats.def;
    } else {
        helper = 0;
    }
    power = (dmg * ((s32) (201.0f * ((f32) HSD_Rand() / 65536.0f)) - 100)) / 10000;
    dmg = power + (dmg - helper) / 10;
    if (dmg < 0) {
        dmg = 0;
    }
    /* Statuses from the passive and the cards, each rolled like a hit. */
    if (hit_status != 0 && battle_target_dodges(side, mon, tside, tmon) != 0) {
        packed = pas->value;
        hi = packed >> 8;
        lo = packed & 0xFF;
        val = battle_apply_status(tm, hi, lo);
        if (lo != 0 && val > 0) {
            if (side != tside) {
                battle_add_score(side, BATTLE_SCORE_STATUS);
            }
            if (hi >= 4) {
                fx_mask |= 1 << hi;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        sk = skill_def_get(st->skill[i].id);
        if (sk != NULL && sk->category == 0 && sk->sub_effect == 0 && battle_target_dodges(side, mon, tside, tmon) != 0) {
            packed = sk->value2;
            hi = packed >> 8;
            lo = packed & 0xFF;
            val = battle_apply_status(tm, hi, lo);
            if (lo != 0 && val > 0) {
                if (side != tside) {
                    battle_add_score(side, BATTLE_SCORE_STATUS);
                }
                if (hi >= 4) {
                    fx_mask |= 1 << hi;
                }
            }
        }
    }
    /* Passive kinds 8 and 9: raise the target's initiative, or drain 1 energy with a chance of luck percent. */
    if (boost_unk4 != 0) {
        val = ts->stats.initiative + pas->value;
        ts->stats.initiative = EFFECT_MIN(val, 0xFF);
    }
    if (drain != 0 && st->luck > (s32) (100.0f * ((f32) HSD_Rand() / 65536.0f))) {
        val = tm->energy - 1;
        tm->energy = EFFECT_MAX0(val);
    }
    /* The target's guard, statuses 1-3 and reduced-damage trait. */
    if (tm->stance_bits.guard) {
        dmg = dmg / 2;
    }
    if (tm->sa.s1) {
        val = st->atk - 100;
        st->atk = EFFECT_MAX0(val);
    }
    if (tm->sa.s2) {
        battle_fx_counter(tside, tmon, side, mon);
    }
    if (tm->sa.s3) {
        dmg = dmg / 2;
    }
    if (tm->protect_bits.reduced) {
        dmg = (dmg * 80) / 100;
    }
    if (tm->stance_bits.guard) {
        battle_add_exp(tside, tmon, 2);
        if (dmg <= 0) {
            battle_add_exp(tside, tmon, 2);
        }
        battle_add_score(tside, BATTLE_SCORE_GUARDED_HIT);
    }
    /* Apply the damage; a kill rewards the attacking side with experience and score. */
    battle_popup_spawn(kind, battle_mon_model_slot(tside, tmon), dmg, 0x14, 0xA, 0xA, 0xA);
    val = ts->stats.hp - dmg;
    ts->stats.hp = EFFECT_MAX0(val);
    battle_add_score(side, dmg);
    if (ts->stats.hp == 0) {
        rating = ts->stats.rating;
        alive = 0;
        for (i = 0; i < 3; i++) {
            if (battle_mon_is_alive(side, i) != 0) {
                alive++;
            }
        }
        share = GAME_DIV((s32) rating, alive);
        if (st->level >= ts->stats.level) {
            battle_add_exp(side, mon, 4);
        } else {
            battle_add_exp(side, mon, 8);
        }
        for (i = 0; i < 3; i++) {
            if (battle_mon_is_alive(side, i) != 0) {
                battle_add_exp(side, i, share);
            }
        }
        battle_add_score(side, (ts->stats.rating * (tm->energy * 10 + 100)) / 100);
        if (ts->stats.rating > st->rating) {
            battle_add_score(side, (ts->stats.rating - st->rating) * 10);
        }
        battle_affinity_drift(side, mon, 1, 1);
        battle_affinity_drift(tside, tmon, 0, -1);
        battle_note_event(tside, tmon, 4);
    } else {
        battle_note_event(tside, tmon, 2);
    }
    if (dmg > 0) {
        tm->stance_bits.guard = 0;
    }
    /* Show the names of the bad statuses the hit set. */
    for (i = 4; i < 8; i++) {
        if (fx_mask & (1 << i)) {
            battle_popup_spawn(i + 3, battle_mon_model_slot(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
        }
    }
}

/* The counter-attack of a target under status 2: (side, mon) strikes (tside, tmon) for half its ATK. With only the
   reduced-damage trait it is / 10 +- 1 percent. It gets the score and kill rewards of a normal hit. */
void battle_fx_counter(s32 side, s32 mon, s32 tside, s32 tmon)
{
    ArmySlotMonster* ts;
    BattleState* b;
    ArmySlotMonster* as;
    s32 dmg;
    s32 hp_left;
    s32 alive;
    BattleMonster* tm;
    s32 base;
    s32 share;
    u16 rating;
    s32 k;

    b = &g_battle;
    as = b->side[side].monster[mon].slot;
    tm = &b->side[tside].monster[tmon];
    ts = tm->slot;

    base = (u32) as->stats.atk >> 1;
    dmg = base / 10 + (base * ((s32) (201.0f * ((f32) HSD_Rand() / 65536.0f)) - 100)) / 10000;
    if (dmg < 0) {
        dmg = 0;
    }
    if (tm->protect_bits.reduced) {
        dmg = (dmg * 80) / 100;
    }
    battle_popup_spawn(4, battle_mon_model_slot(tside, tmon), dmg, 0x14, 0xA, 0xA, 0xA);
    hp_left = ts->stats.hp - dmg;
    ts->stats.hp = EFFECT_MAX0(hp_left);
    battle_add_score(side, dmg);
    if (ts->stats.hp == 0) {
        rating = ts->stats.rating;
        alive = 0;
        for (k = 0; k < 3; k++) {
            if (battle_mon_is_alive(side, k) != 0) {
                alive++;
            }
        }
        share = GAME_DIV((s32) rating, alive);
        if (as->stats.level >= ts->stats.level) {
            battle_add_exp(side, mon, 4);
        } else {
            battle_add_exp(side, mon, 8);
        }
        for (k = 0; k < 3; k++) {
            if (battle_mon_is_alive(side, k) != 0) {
                battle_add_exp(side, k, share);
            }
        }
        battle_add_score(side, (ts->stats.rating * (tm->energy * 10 + 100)) / 100);
        if (ts->stats.rating > as->stats.rating) {
            battle_add_score(side, (ts->stats.rating - as->stats.rating) * 10);
        }
        battle_affinity_drift(side, mon, 1, 1);
        battle_affinity_drift(tside, tmon, 0, -1);
        battle_note_event(tside, tmon, 4);
    } else {
        battle_note_event(tside, tmon, 2);
    }
}

/* Rolls whether a damage special lands on (tside, tmon); returns 1 if it does. Same evasion chance as a basic attack,
   but nothing makes it certain. */
s32 battle_special_attack_lands(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleMonster* am = &g_battle.side[side].monster[mon];
    BattleMonster* tm = &g_battle.side[tside].monster[tmon];
    MonsterStats* ts = &tm->slot->stats;
    s32 chance;

    if ((tm->stance >> 3) & 1) {
        chance = ts->luck * 0x14;
    } else {
        chance = (ts->luck * 10) / 2;
    }
    if (am->sb.s7) {
        chance += 0x2EE;
    }
    if (chance <= (s32) (1000.0f * ((f32) HSD_Rand() / 65536.0f))) {
        return 1;
    }
    return 0;
}

/* RUN step of special kind 0: the targets' reactions and cues while the effect runs, then the damage on the targets it
   landed on (`mask`). The others and the excluded monsters show a miss, and missed targets gain 2 experience and 500
   score. Returns 1 when done. */
s32 battle_run_special_attack_weaken(s32 side, s32 mon, s32 mask_extra, s32 mask)
{
    BattleState* b = &g_battle;
    s32 tside;
    s32 tmon;
    s32 mask2;
    s32 mask_copy;
    s32 result;
    s32 slot;
    s32 busy;

    if (effect_slot_status(b->fx_slot) != 0) {
        result = effect_slot_result(b->fx_slot);
        while (battle_mask_pop(&mask, &tside, &tmon) != 0) {
            battle_mon_anim(tside, tmon, result);
        }
        battle_mon_cues(3, side, mon);
    } else {
        slot = battle_mon_model_slot(side, mon);
        busy = 0;
        if (model_is_loaded(slot) != 0) {
            busy = model_get_set0(slot);
        }
        if (busy == 0) {
            mask_copy = mask;
            mask2 = b->excluded | (mask_extra & ~mask);
            while (battle_mask_pop(&mask_copy, &tside, &tmon) != 0) {
                battle_fx_special_attack_weaken(side, mon, tside, tmon);
            }
            while (battle_mask_pop(&mask2, &tside, &tmon) != 0) {
                battle_popup_spawn(0, battle_mon_model_slot(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
            }
            mask2 = mask_extra & ~mask;
            while (battle_mask_pop(&mask2, &tside, &tmon) != 0) {
                battle_add_exp(tside, tmon, 2);
                battle_add_score(tside, BATTLE_SCORE_DODGE);
            }
            return 1;
        }
    }
    return 0;
}

/* Applies special kind 0 to one target. Damage from ATK +- fx.eff_val (minus with eff_up 2) with the critical, DEF and
   guard rules of a basic attack. eff_up 1 also lowers the target's ATK by eff_val2. Then the target's statuses 1-3,
   its traits and the rewards. */
void battle_fx_special_attack_weaken(s32 side, s32 mon, s32 tside, s32 tmon)
{
    MonsterStats* ts;
    const struct MonsterDefFx* fx;
    s32 helper;
    BattleState* b;
    ArmySlotMonster* as;
    BattleMonster* tm;
    s32 alive;
    s32 kind;
    s32 power;
    u16 rating;
    s32 k;
    s32 dmg;
    s32 i;
    s32 share;
    s32 hit;

    b = &g_battle;
    as = b->side[side].monster[mon].slot;
    fx = &as->def->fx;
    tm = &b->side[tside].monster[tmon];
    kind = 4;
    ts = &tm->slot->stats;
    power = as->stats.atk + fx->eff_val * (fx->eff_up == 2 ? -1 : 1);
    if (EFFECT_MAX0(power) < 0x2EE0) {
        dmg = EFFECT_MAX0(power);
    } else {
        dmg = 0x2EE0;
    }
    if ((as->stats.luck * 10) / 2 > (s32) (1000.0f * ((f32) HSD_Rand() / 65536.0f))) {
        battle_add_exp(side, mon, 2);
        battle_add_score(side, BATTLE_SCORE_CRITICAL);
        dmg *= 2;
        kind = 5;
        battle_note_event(tside, tmon, 3);
    }
    if (tm->stance_bits.guard) {
        helper = ts->def;
    } else {
        helper = 0;
    }
    power = (dmg * ((s32) (201.0f * ((f32) HSD_Rand() / 65536.0f)) - 100)) / 10000;
    hit = power + (dmg - helper) / 10;
    if (hit < 0) {
        hit = 0;
    }
    if (fx->eff_up == 1) {
        helper = ts->atk - fx->eff_val2;
        ts->atk = EFFECT_MAX0(helper);
    }
    if (tm->stance_bits.guard) {
        hit = hit / 2;
    }
    if (tm->sa.s1) {
        helper = as->stats.atk - 100;
        as->stats.atk = EFFECT_MAX0(helper);
    }
    if (tm->sa.s2) {
        battle_fx_counter(tside, tmon, side, mon);
    }
    if (tm->sa.s3) {
        hit = hit / 2;
    }
    if (tm->protect_bits.reduced) {
        hit = (hit * 80) / 100;
    }
    if (tm->stance_bits.guard) {
        battle_add_exp(tside, tmon, 2);
        if (hit <= 0) {
            battle_add_exp(tside, tmon, 2);
        }
        battle_add_score(tside, BATTLE_SCORE_GUARDED_HIT);
    }
    battle_popup_spawn(kind, battle_mon_model_slot(tside, tmon), hit, 0x14, 0xA, 0xA, 0xA);
    helper = ts->hp - hit;
    ts->hp = EFFECT_MAX0(helper);
    battle_add_score(side, hit);
    if (ts->hp == 0) {
        rating = ts->rating;
        alive = 0;
        for (k = 0; k < 3; k++) {
            if (battle_mon_is_alive(side, k) != 0) {
                alive++;
            }
        }
        share = GAME_DIV((s32) rating, alive);
        if (as->stats.level >= ts->level) {
            battle_add_exp(side, mon, 4);
        } else {
            battle_add_exp(side, mon, 8);
        }
        for (i = 0; i < 3; i++) {
            if (battle_mon_is_alive(side, i) != 0) {
                battle_add_exp(side, i, share);
            }
        }
        battle_add_score(side, (ts->rating * (tm->energy * 10 + 100)) / 100);
        if (ts->rating > as->stats.rating) {
            battle_add_score(side, (ts->rating - as->stats.rating) * 10);
        }
        battle_affinity_drift(side, mon, 1, 1);
        battle_affinity_drift(tside, tmon, 0, -1);
        battle_note_event(tside, tmon, 4);
    } else {
        battle_note_event(tside, tmon, 3);
    }
}

/* RUN step of the combined attack (special kind 1): reactions and cues while the effect runs, then the damage on every
   target. Returns 1 when done. */
s32 battle_run_special_attack(s32 side, s32 mon, s32 mask)
{
    BattleState* b = &g_battle;
    s32 tside;
    s32 tmon;
    s32 result;
    s32 slot;
    s32 busy;

    if (effect_slot_status(b->fx_slot) != 0) {
        result = effect_slot_result(b->fx_slot);
        while (battle_mask_pop(&mask, &tside, &tmon) != 0) {
            battle_mon_anim(tside, tmon, result);
        }
        battle_mon_cues(3, side, mon);
    } else {
        slot = battle_mon_model_slot(side, mon);
        busy = 0;
        if (model_is_loaded(slot) != 0) {
            busy = model_get_set0(slot);
        }
        if (busy == 0) {
            while (battle_mask_pop(&mask, &tside, &tmon) != 0) {
                battle_fx_special_attack(side, mon, tside, tmon);
            }
            return 1;
        }
    }
    return 0;
}

/* Applies the combined attack to one target: power is the user's ATK + fx.eff_val plus the linked allies' ATK, with the
   critical, DEF and guard rules. The target's statuses 1-3 and traits do not count. */
void battle_fx_special_attack(s32 side, s32 mon, s32 tside, s32 tmon)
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
    s32 i;

    b = &g_battle;
    bs = &b->side[side];
    am = &bs->monster[mon];
    tm = &b->side[tside].monster[tmon];
    as = am->slot;
    ts = &tm->slot->stats;
    kind = 4;
    power = as->stats.atk + as->def->fx.eff_val;
    if (am->stance_bits.link_a < 3) {
        power += bs->monster[am->stance_bits.link_a].slot->stats.atk;
    }
    if (am->stance_bits.link_b < 3) {
        power += bs->monster[am->stance_bits.link_b].slot->stats.atk;
    }
    if (EFFECT_MAX0(power) < 0x2EE0) {
        dmg = EFFECT_MAX0(power);
    } else {
        dmg = 0x2EE0;
    }
    if ((as->stats.luck * 10) / 2 > (s32) (1000.0f * ((f32) HSD_Rand() / 65536.0f))) {
        battle_add_exp(side, mon, 2);
        battle_add_score(side, BATTLE_SCORE_CRITICAL);
        dmg *= 2;
        kind = 5;
        battle_note_event(tside, tmon, 3);
    }
    if (tm->stance_bits.guard) {
        helper = ts->def;
    } else {
        helper = 0;
    }
    power = (dmg * ((s32) (201.0f * ((f32) HSD_Rand() / 65536.0f)) - 100)) / 10000;
    share = power + (dmg - helper) / 10;
    if (share < 0) {
        share = 0;
    }
    if (tm->stance_bits.guard) {
        share = share / 2;
    }
    if (tm->stance_bits.guard) {
        battle_add_exp(tside, tmon, 2);
        if (share <= 0) {
            battle_add_exp(tside, tmon, 2);
        }
        battle_add_score(tside, BATTLE_SCORE_GUARDED_HIT);
    }
    battle_popup_spawn(kind, battle_mon_model_slot(tside, tmon), share, 0x14, 0xA, 0xA, 0xA);
    helper = ts->hp - share;
    ts->hp = EFFECT_MAX0(helper);
    battle_add_score(side, share);
    if (ts->hp == 0) {
        rating = ts->rating;
        alive = 0;
        for (k = 0; k < 3; k++) {
            if (battle_mon_is_alive(side, k) != 0) {
                alive++;
            }
        }
        kind = GAME_DIV((s32) rating, alive);
        if (as->stats.level >= ts->level) {
            battle_add_exp(side, mon, 4);
        } else {
            battle_add_exp(side, mon, 8);
        }
        for (i = 0; i < 3; i++) {
            if (battle_mon_is_alive(side, i) != 0) {
                battle_add_exp(side, i, kind);
            }
        }
        battle_add_score(side, (ts->rating * (tm->energy * 10 + 100)) / 100);
        if (ts->rating > as->stats.rating) {
            battle_add_score(side, (ts->rating - as->stats.rating) * 10);
        }
        battle_affinity_drift(side, mon, 1, 1);
        battle_affinity_drift(tside, tmon, 0, -1);
        battle_note_event(tside, tmon, 4);
    } else {
        battle_note_event(tside, tmon, 3);
    }
}

/* RUN step of special kind 2: when the effect is over, heals every target; the excluded monsters show a miss. Returns 1
   when done. */
s32 battle_run_heal_percent(s32 side, s32 mon, s32 mask)
{
    s32 mask2;
    s32 tside;
    s32 tmon;

    mask2 = g_battle.excluded;
    if (effect_slot_status(g_battle.fx_slot) != 0) {
        battle_mon_cues(3, side, mon);
        return 0;
    }
    while (battle_mask_pop(&mask, &tside, &tmon) != 0) {
        battle_fx_heal_percent(side, mon, tside, tmon);
    }
    while (battle_mask_pop(&mask2, &tside, &tmon) != 0) {
        battle_popup_spawn(0, battle_mon_model_slot(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    return 1;
}

/* Heals one target by fx.eff_val + level / 2 percent of its maximum HP, with a popup. */
void battle_fx_heal_percent(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleState* b = &g_battle;
    ArmySlotMonster* as;
    ArmySlotMonster* o;
    s32 pct;
    s32 heal;

    o = b->side[tside].monster[tmon].slot;
    as = b->side[side].monster[mon].slot;
    pct = as->def->fx.eff_val * 100 + as->stats.level * 50;
    heal = (o->stats.hp_max * pct) / 10000;
    battle_popup_spawn(6, battle_mon_model_slot(tside, tmon), heal, 0x14, 0xA, 0xA, 0xA);
    o->stats.hp = EFFECT_MIN(o->stats.hp + heal, o->stats.hp_max);
}

/* Rolls whether a status special lands on (tside, tmon); returns 1 if it does. It always lands on the own side and when
   fx.eff_up is 0; otherwise the evasion chance of a basic attack. */
s32 battle_special_lands(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleState* b = &g_battle;
    BattleMonster* am = &b->side[side].monster[mon];
    BattleMonster* tm = &b->side[tside].monster[tmon];
    const MonsterDef* def = am->slot->def;
    MonsterStats* ts = &tm->slot->stats;
    s32 chance;

    if ((tm->stance >> 3) & 1) {
        chance = ts->luck * 0x14;
    } else {
        chance = (ts->luck * 10) / 2;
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

/* RUN step of special kind 3: when the effect is over, applies the statuses to the targets it landed on (`mask_b`). The
   others and the excluded monsters show a miss, and missed targets gain 2 experience and 500 score. */
s32 battle_run_special_status(s32 side, s32 mon, s32 mask, s32 mask_b)
{
    s32 mask2;
    s32 sub;
    s32 tside;
    s32 tmon;
    s32 rest;

    rest = mask & ~mask_b;
    sub = mask_b;
    mask2 = g_battle.excluded | rest;
    if (effect_slot_status(g_battle.fx_slot) != 0) {
        battle_mon_cues(3, side, mon);
        return 0;
    }
    while (battle_mask_pop(&sub, &tside, &tmon) != 0) {
        battle_fx_special_status(side, mon, tside, tmon);
    }
    while (battle_mask_pop(&mask2, &tside, &tmon) != 0) {
        battle_popup_spawn(0, battle_mon_model_slot(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    mask2 = rest;
    while (battle_mask_pop(&mask2, &tside, &tmon) != 0) {
        battle_add_exp(tside, tmon, 2);
        battle_add_score(tside, 500);
    }
    return 1;
}

/* Applies the special's status (fx.eff_val, argument eff_val2) to one target; 250 score for one set on an enemy. */
void battle_fx_special_status(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleState* b = &g_battle;
    const MonsterDef* def;
    s32 value;
    s32 value2;
    s32 k;
    s32 applied;

    def = b->side[side].monster[mon].slot->def;
    value = def->fx.eff_val;
    value2 = def->fx.eff_val2;
    applied = battle_apply_status(&b->side[tside].monster[tmon], value, value2);
    if (value2 != 0 && applied > 0) {
        if (side != tside) {
            battle_add_score(side, BATTLE_SCORE_STATUS);
        }
        /* The same slip as battle_fx_skill_status: value is a status number, so this popup never shows. */
        for (k = 4; k < 8; k++) {
            if (value & (1 << k)) {
                battle_popup_spawn(k + 3, battle_mon_model_slot(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
            }
        }
    }
}

/* RUN step of special kind 4: when the effect is over, revives every target; the excluded monsters show a miss. Returns
   1 when done. */
s32 battle_run_revive_plain(s32 side, s32 mon, s32 mask)
{
    s32 mask2;
    s32 tside;
    s32 tmon;

    mask2 = g_battle.excluded;
    if (effect_slot_status(g_battle.fx_slot) != 0) {
        battle_mon_cues(3, side, mon);
        return 0;
    }
    while (battle_mask_pop(&mask, &tside, &tmon) != 0) {
        battle_fx_revive_plain(side, mon, tside, tmon);
    }
    while (battle_mask_pop(&mask2, &tside, &tmon) != 0) {
        battle_popup_spawn(0, battle_mon_model_slot(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    return 1;
}

/* Revives a down target with half its maximum HP: statuses cured, stats recomputed, 500 score. */
void battle_fx_revive_plain(s32 side, s32 mon, int tside, s32 tmon)
{
    BattleSide* tsd;
    BattleMonster* tm;
    const MonsterDef* def;
    ArmySlot* as;
    ArmySlotMonster* o;
    MonsterStats* st;
    MonsterRoster* roster;
    u32 heal;


    tsd = &g_battle.side[tside];
    as = army_slot_get(tside, tsd->army_slot);
    tm = &tsd->monster[tmon];
    o = tm->slot;
    st = &o->stats;
    def = o->def;
    roster = o->roster;
    heal = (u32) st->hp_max >> 1;
    if (st->hp == 0) {
        battle_apply_status(tm, BATTLE_STATUS_ALL, 0);
        battle_popup_spawn(6, battle_mon_model_slot(tside, tmon), heal, 0x14, 0xA, 0xA, 0xA);
        stats_compute(0, tside, as->marshal_def, as->marshal_rec, (u8*) &as->marshal, def, roster, st);
        st->hp = EFFECT_MIN((s32) heal, st->hp_max);
        battle_add_score(side, 500);
    }
}

/* RUN step of special kind 5: when the effect is over, changes every target's ATK; the excluded monsters show a miss.
   Returns 1 when done. */
s32 battle_run_attack(s32 side, s32 mon, s32 mask)
{
    s32 mask2;
    s32 tside;
    s32 tmon;

    mask2 = g_battle.excluded;
    if (effect_slot_status(g_battle.fx_slot) != 0) {
        battle_mon_cues(3, side, mon);
        return 0;
    }
    while (battle_mask_pop(&mask, &tside, &tmon) != 0) {
        battle_fx_attack(side, mon, tside, tmon);
    }
    while (battle_mask_pop(&mask2, &tside, &tmon) != 0) {
        battle_popup_spawn(0, battle_mon_model_slot(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    return 1;
}

/* Raises one target's ATK by fx.eff_val (to 9,999 at most) when fx.eff_up is set, otherwise lowers it. */
void battle_fx_attack(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleState* b = &g_battle;
    MonsterStats* ts;
    const struct MonsterDefFx* fx;
    s32 atk_left;

    fx = &b->side[side].monster[mon].slot->def->fx;
    ts = &b->side[tside].monster[tmon].slot->stats;

    if (fx->eff_up != 0) {
        ts->atk = EFFECT_MIN(ts->atk + fx->eff_val, 9999);
        return;
    }
    atk_left = ts->atk - fx->eff_val;
    ts->atk = EFFECT_MAX0(atk_left);
}

/* RUN step of special kind 6: when the effect is over, changes every target's initiative; the excluded monsters show a
   miss. Returns 1 when done. */
s32 battle_run_initiative(s32 side, s32 mon, s32 mask)
{
    s32 mask2;
    s32 tside;
    s32 tmon;

    mask2 = g_battle.excluded;
    if (effect_slot_status(g_battle.fx_slot) != 0) {
        battle_mon_cues(3, side, mon);
        return 0;
    }
    while (battle_mask_pop(&mask, &tside, &tmon) != 0) {
        battle_fx_initiative(side, mon, tside, tmon);
    }
    while (battle_mask_pop(&mask2, &tside, &tmon) != 0) {
        battle_popup_spawn(0, battle_mon_model_slot(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    return 1;
}

/* With fx.eff_up set lowers one target's initiative by fx.eff_val (it acts earlier; 1 at least), otherwise raises it
   (255 at most). */
void battle_fx_initiative(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleState* b = &g_battle;
    const struct MonsterDefFx* fx;
    MonsterStats* ts;

    fx = &b->side[side].monster[mon].slot->def->fx;
    ts = &b->side[tside].monster[tmon].slot->stats;

    if (fx->eff_up != 0) {
        ts->initiative = EFFECT_MAX(ts->initiative - fx->eff_val, 1);
        return;
    }
    ts->initiative = EFFECT_MIN(ts->initiative + fx->eff_val, 0xFF);
}

/* RUN step of special kind 7: when the effect is over, changes every target's energy; the excluded monsters show a
   miss. Returns 1 when done. */
s32 battle_run_energy(s32 side, s32 mon, s32 mask)
{
    s32 mask2;
    s32 tside;
    s32 tmon;

    mask2 = g_battle.excluded;
    if (effect_slot_status(g_battle.fx_slot) != 0) {
        battle_mon_cues(3, side, mon);
        return 0;
    }
    while (battle_mask_pop(&mask, &tside, &tmon) != 0) {
        battle_fx_energy(side, mon, tside, tmon);
    }
    while (battle_mask_pop(&mask2, &tside, &tmon) != 0) {
        battle_popup_spawn(0, battle_mon_model_slot(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    return 1;
}

/* Gives one target fx.eff_val energy (12 at most) when fx.eff_up is set, otherwise takes it away. */
void battle_fx_energy(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleState* b = &g_battle;
    const MonsterDef* def = b->side[side].monster[mon].slot->def;
    BattleMonster* tm = &b->side[tside].monster[tmon];
    s32 energy_left;

    if (def->fx.eff_up != 0) {
        tm->energy = EFFECT_MIN(tm->energy + def->fx.eff_val, 12);
        return;
    }
    energy_left = tm->energy - def->fx.eff_val;
    tm->energy = EFFECT_MAX0(energy_left);
}

/* RUN step of card effect 0: the card's sound cues while the effect runs, then heals every target; the excluded
   monsters show a miss. Returns 1 when done. */
s32 battle_run_heal(s32 side, s32 mon, s32 mask)
{
    BattleState* b = &g_battle;
    s32 mask2;
    s32 tside;
    s32 tmon;

    mask2 = b->excluded;
    if (effect_slot_status(b->fx_slot) != 0) {
        battle_skill_cues(side, mon, b->skill_slot);
        return 0;
    }
    while (battle_mask_pop(&mask, &tside, &tmon) != 0) {
        battle_fx_heal(side, mon, tside, tmon);
    }
    while (battle_mask_pop(&mask2, &tside, &tmon) != 0) {
        battle_popup_spawn(0, battle_mon_model_slot(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    return 1;
}

/* Heals one target by the card's value in percent of its maximum HP (plus the user's power for categories 5-9); with a
   sub_effect it also cures every status. */
void battle_fx_heal(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleState* b = &g_battle;
    BattleMonster* am = &b->side[side].monster[mon];
    BattleMonster* tm;
    MonsterStats* o;
    const SkillDef* sk;
    s32 heal;

    sk = skill_def_get(am->slot->stats.skill[b->skill_slot].id);
    tm = &b->side[tside].monster[tmon];
    o = &tm->slot->stats;
    heal = (o->hp_max * sk->value) / 100;
    if (sk->category >= 5 && sk->category <= 9) {
        heal += am->power;
    }
    battle_popup_spawn(6, battle_mon_model_slot(tside, tmon), heal, 0x14, 0xA, 0xA, 0xA);
    o->hp = EFFECT_MIN(o->hp + heal, o->hp_max);
    if (sk->sub_effect != 0) {
        battle_apply_status(tm, BATTLE_STATUS_ALL, 0);
    }
}

/* RUN step of card effect 1: the card's cues while the effect runs, then revives every target; the excluded monsters
   show a miss. Returns 1 when done. */
s32 battle_run_revive(s32 side, s32 mon, s32 mask)
{
    BattleState* b = &g_battle;
    s32 mask2;
    s32 tside;
    s32 tmon;

    mask2 = b->excluded;
    if (effect_slot_status(b->fx_slot) != 0) {
        battle_skill_cues(side, mon, b->skill_slot);
        return 0;
    }
    while (battle_mask_pop(&mask, &tside, &tmon) != 0) {
        battle_fx_revive(side, mon, tside, tmon);
    }
    while (battle_mask_pop(&mask2, &tside, &tmon) != 0) {
        battle_popup_spawn(0, battle_mon_model_slot(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    return 1;
}

/* Revives a down target with half its maximum HP (plus the user's power for categories 5-9): statuses cured, stats
   recomputed, 500 score. */
void battle_fx_revive(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleState* b = &g_battle;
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

    sk = skill_def_get(am->slot->stats.skill[b->skill_slot].id);
    tsd = &b->side[tside];
    as = army_slot_get(tside, tsd->army_slot);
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
        battle_apply_status(tm, BATTLE_STATUS_ALL, 0);
        battle_popup_spawn(6, battle_mon_model_slot(tside, tmon), heal, 0x14, 0xA, 0xA, 0xA);
        stats_compute(0, tside, as->marshal_def, as->marshal_rec, (u8*) &as->marshal, def, roster, st);
        st->hp = EFFECT_MIN((s32) heal, st->hp_max);
        battle_add_score(side, 500);
    }
}

/* RUN step of card effect 2: the targets' reactions and the card's cues while the effect runs, then the damage on every
   target; the excluded monsters show a miss. Returns 1 when done. */
s32 battle_run_damage(s32 side, s32 mon, s32 mask)
{
    BattleState* b = &g_battle;
    s32 mask_copy;
    s32 mask2;
    s32 tside;
    s32 tmon;
    s32 result;

    mask_copy = mask;
    mask2 = b->excluded;
    if (effect_slot_status(b->fx_slot) != 0) {
        result = effect_slot_result(b->fx_slot);
        while (battle_mask_pop(&mask_copy, &tside, &tmon) != 0) {
            battle_mon_anim(tside, tmon, result);
        }
        battle_skill_cues(side, mon, b->skill_slot);
        return 0;
    }
    while (battle_mask_pop(&mask, &tside, &tmon) != 0) {
        battle_fx_damage(side, mon, tside, tmon);
    }
    while (battle_mask_pop(&mask2, &tside, &tmon) != 0) {
        battle_popup_spawn(0, battle_mon_model_slot(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    return 1;
}

/* Applies a damage card to one target: its value (plus the user's power for categories 5-9) / 10 +- 1 percent. A guard
   halves it. sub_effect 0 also sets a status, 6 drains energy. Then the score and the kill rewards. */
void battle_fx_damage(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleState* b = &g_battle;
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
    s32 val;
    u16 rating;
    s32 alive;
    s32 applied;
    s32 share;
    s32 k;

    sk = skill_def_get(st->skill[b->skill_slot].id);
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
        val = sk->value2;
        hi = val >> 8;
        lo = val & 0xFF;
        applied = battle_apply_status(tm, hi, lo);
        if (lo != 0 && applied > 0) {
            if (side != tside) {
                battle_add_score(side, BATTLE_SCORE_STATUS);
            }
            if (hi >= 4) {
                mask |= 1 << hi;
            }
        }
        break;
    case 6:
        val = tm->energy - sk->value2;
        tm->energy = EFFECT_MAX0(val);
        break;
    }
    if ((tm->stance >> 3) & 1) {
        dmg = dmg / 2;
    }
    battle_popup_spawn(4, battle_mon_model_slot(tside, tmon), dmg, 0x14, 0xA, 0xA, 0xA);
    val = ts->hp - dmg;
    ts->hp = EFFECT_MAX0(val);
    battle_add_score(side, dmg);
    if (ts->hp == 0) {
        rating = ts->rating;
        alive = 0;
        for (k = 0; k < 3; k++) {
            if (battle_mon_is_alive(side, k) != 0) {
                alive++;
            }
        }
        share = GAME_DIV((s32) rating, alive);
        if (st->level >= ts->level) {
            battle_add_exp(side, mon, 4);
        } else {
            battle_add_exp(side, mon, 8);
        }
        for (k = 0; k < 3; k++) {
            if (battle_mon_is_alive(side, k) != 0) {
                battle_add_exp(side, k, share);
            }
        }
        battle_add_score(side, (ts->rating * (tm->energy * 10 + 100)) / 100);
        if (ts->rating > st->rating) {
            battle_add_score(side, (ts->rating - st->rating) * 10);
        }
        battle_affinity_drift(side, mon, 1, 1);
        battle_affinity_drift(tside, tmon, 0, -1);
        battle_note_event(tside, tmon, 4);
    } else {
        battle_note_event(tside, tmon, 2);
    }
    for (k = 4; k < 8; k++) {
        if (mask & (1 << k)) {
            battle_popup_spawn(k + 3, battle_mon_model_slot(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
        }
    }
}

/* RUN step of card effect 3: the card's cues while the effect runs, then the status on every target; the excluded
   monsters show a miss. Returns 1 when done. */
s32 battle_run_skill_status(s32 side, s32 mon, s32 mask)
{
    BattleState* b = &g_battle;
    s32 mask2;
    s32 tside;
    s32 tmon;

    mask2 = b->excluded;
    if (effect_slot_status(b->fx_slot) != 0) {
        battle_skill_cues(side, mon, b->skill_slot);
        return 0;
    }
    while (battle_mask_pop(&mask, &tside, &tmon) != 0) {
        battle_fx_skill_status(side, mon, tside, tmon);
    }
    while (battle_mask_pop(&mask2, &tside, &tmon) != 0) {
        battle_popup_spawn(0, battle_mon_model_slot(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    return 1;
}

/* Applies a status card's status (value, argument value2) to one target; 250 score for one set on an enemy. */
void battle_fx_skill_status(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleState* b = &g_battle;
    const SkillDef* sk;
    s32 value;
    s32 value2;
    s32 k;
    s32 applied;

    sk = skill_def_get(b->side[side].monster[mon].slot->stats.skill[b->skill_slot].id);
    value = sk->value;
    value2 = sk->value2;
    applied = battle_apply_status(&b->side[tside].monster[tmon], value, value2);
    if (value2 != 0 && applied > 0) {
        if (side != tside) {
            battle_add_score(side, BATTLE_SCORE_STATUS);
        }
        /* Original slip: value is a status number (0..8), not a mask, so no bit 4..7 is ever set. So the status-name
           popup (message 0x41 + status) never shows for an effect-3 card. battle_fx_damage/battle_fx_buff build the
           mask. */
        for (k = 4; k < 8; k++) {
            if (value & (1 << k)) {
                battle_popup_spawn(k + 3, battle_mon_model_slot(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
            }
        }
    }
}

/* RUN step of card effect 4: the card's cues while the effect runs, then the ATK boost on every target; the excluded
   monsters show a miss. Returns 1 when done. */
s32 battle_run_buff(s32 side, s32 mon, s32 mask)
{
    BattleState* b = &g_battle;
    s32 mask2;
    s32 tside;
    s32 tmon;

    mask2 = b->excluded;
    if (effect_slot_status(b->fx_slot) != 0) {
        battle_skill_cues(side, mon, b->skill_slot);
        return 0;
    }
    while (battle_mask_pop(&mask, &tside, &tmon) != 0) {
        battle_fx_buff(side, mon, tside, tmon);
    }
    while (battle_mask_pop(&mask2, &tside, &tmon) != 0) {
        battle_popup_spawn(0, battle_mon_model_slot(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    return 1;
}

/* Raises one target's ATK by the card's value (plus the user's power for categories 5-9; 9,999 at most). sub_effect 0
   also sets a status. 5 adds half of the HP it takes from the living allies. 6 gives energy. */
void battle_fx_buff(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleMonster* am;
    BattleMonster* tm;
    MonsterStats* ts;
    BattleSide* sd;
    s32 power;
    s32 mask;
    BattleState* b;
    const SkillDef* sk;
    s32 k;


    b = &g_battle;
    sd = &b->side[side];
    am = &sd->monster[mon];

    sk = skill_def_get(am->slot->stats.skill[b->skill_slot].id);
    power = sk->value;
    mask = 0;
    tm = &b->side[tside].monster[tmon];
    ts = &tm->slot->stats;
    if (sk->category >= 5 && sk->category <= 9) {
        power += am->power;
    }
    switch (sk->sub_effect) {
    case 0: {
        s32 val = sk->value2;
        s32 hi = val >> 8;
        s32 lo = val & 0xFF;

        s32 applied = battle_apply_status(tm, hi, lo);

        if (lo != 0 && applied > 0) {
            if (side != tside) {
                battle_add_score(side, BATTLE_SCORE_STATUS);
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

            if (battle_mon_is_alive(side, x) != 0) {
                MonsterStats* o = &sd->monster[x].slot->stats;
                s32 amount = (o->hp * sk->value2) / 100;
                s32 val;

                power += amount / 2;
                battle_popup_spawn(4, battle_mon_model_slot(side, x), amount, 0x14, 0xA, 0xA, 0xA);
                val = o->hp - amount;
                o->hp = val & ((-val & ~val) >> 31);
            }
        }
        break;
    case 6:
        tm->energy = EFFECT_MIN(tm->energy + sk->value2, 12);
        break;
    }
    ts->atk = EFFECT_MIN(ts->atk + power, 9999);
    for (k = 4; k < 8; k++) {
        if (mask & (1 << k)) {
            battle_popup_spawn(k + 3, battle_mon_model_slot(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
        }
    }
}

/* RUN step of card effect 5: the card's cues while the effect runs, then the debuff on every target; the excluded
   monsters show a miss. Returns 1 when done. */
s32 battle_run_debuff(s32 side, s32 mon, s32 mask)
{
    BattleState* b = &g_battle;
    s32 mask2;
    s32 tside;
    s32 tmon;

    mask2 = b->excluded;
    if (effect_slot_status(b->fx_slot) != 0) {
        battle_skill_cues(side, mon, b->skill_slot);
        return 0;
    }
    while (battle_mask_pop(&mask, &tside, &tmon) != 0) {
        battle_fx_debuff(side, mon, tside, tmon);
    }
    while (battle_mask_pop(&mask2, &tside, &tmon) != 0) {
        battle_popup_spawn(0, battle_mon_model_slot(tside, tmon), 0, 0, 0xA, 0xA, 0xA);
    }
    return 1;
}

/* Lowers one target's ATK by the card's value (plus the user's power for categories 5-9) and its energy by value2. */
void battle_fx_debuff(s32 side, s32 mon, s32 tside, s32 tmon)
{
    BattleState* b = &g_battle;
    BattleMonster* am = &b->side[side].monster[mon];
    ArmySlotMonster* ts;
    const SkillDef* sk;
    s32 val;
    BattleMonster* tm;
    s32 power;

    sk = skill_def_get(am->slot->stats.skill[b->skill_slot].id);
    power = sk->value;
    tm = &b->side[tside].monster[tmon];
    ts = tm->slot;
    if (sk->category >= 5 && sk->category <= 9) {
        power += am->power;
    }
    val = ts->stats.atk - power;
    ts->stats.atk = val & ((-val & ~val) >> 31);
    val = tm->energy - sk->value2;
    tm->energy = val & ((-val & ~val) >> 31);
}

/* RUN step of a combination card used by `arg`: the card's cues while the effect runs. When the effect signals (result
   1), or is over, merges the monsters into slot `mon` and pauses the effect. Returns 1 then. */
s32 battle_run_summon_targets(s32 side, s32 arg, s32 mon)
{
    BattleState* b = &g_battle;
    s32 result;

    if (effect_slot_status(b->fx_slot) != 0) {
        result = effect_slot_result(b->fx_slot);
        battle_skill_cues(side, arg, b->skill_slot);
        if (result == 1) {
            battle_fx_summon_targets(side, mon);
            effect_slot_set_pause(b->fx_slot, 1);
            return 1;
        }
        return 0;
    }
    battle_fx_summon_targets(side, mon);
    return 1;
}

/* Merges the monsters in phase_scratch into combination result phase_arg in slot `mon` of `side`. The others are
   emptied and the result is built from their average experience. The merge is recorded on the side, and the new
   monster is loaded. */
void battle_fx_summon_targets(int side, s32 mon)
{
    BattleState* b = &g_battle;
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
    s32 alpha;

    as = army_slot_get(side, sd->army_slot);
    id = b->phase_arg;
    mask = b->phase_scratch;
    sm = &sd->summon;
    bit = (1 << mon) << (side * 8);
    n = 0;
    sum = 0;
    while (battle_mask_pop(&mask, &side2, &mon2) != 0) {
        if (b->side[side2].monster[mon2].slot != NULL) {
            n++;
            sum += b->side[side2].monster[mon2].slot->stats.exp;
        }
        battle_mon_init(&b->side[side2].monster[mon2], NULL);
        alpha = (mon2 == mon) ? 0x80 : 0;
        model_set_alpha(battle_mon_model_slot(side2, mon2), (u8) alpha);
    }
    if (n != 0) {
        sum = sum / (u32) n;
        sm->def = monster_def_get(id);
        sm->roster = roster_get(side, id);
        roster_init_from_def(1, sm->def, sm->roster);
        roster_grow((u16) sum, sm->def, sm->roster);
        stats_compute(1, side, as->marshal_def, as->marshal_rec, (u8*) &as->marshal, sm->def, sm->roster, &sm->stats);
        sm->id = id;
        battle_mon_init(bm, sm);
        monster_set_seen(side, id, 1);
        sd->merged_mask = b->phase_scratch >> (side * 8);
        sd->merged_into = mon;
        battle_attach_mask(0xA, bit);
        battle_load_assets(4);
        battle_setup_models(4);
    }
}

/* RUN step of a God card used by `arg`: the card's cues while the effect runs. When the effect signals (result 1), or
   is over, summons the God into slot `mon`. Returns 1 then. */
s32 battle_run_summon(s32 side, s32 arg, s32 mon)
{
    BattleState* b = &g_battle;
    s32 result;

    if (effect_slot_status(b->fx_slot) != 0) {
        result = effect_slot_result(b->fx_slot);
        battle_skill_cues(side, arg, b->skill_slot);
        if (result == 1) {
            battle_fx_summon(side, mon);
            return 1;
        }
        return 0;
    }
    battle_fx_summon(side, mon);
    return 1;
}

/* Summons God phase_scratch into slot `mon` of `side` from the side's average experience. The other monsters are
   emptied and the arena becomes a God arena. A God in the same slot on the other side takes its alternate form. */
void battle_fx_summon(int side, s32 mon)
{
    BattleState* b = &g_battle;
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
    s32 alpha;

    as = army_slot_get(side, sd->army_slot);
    mask = 0xFF << (side * 8);
    sm = &sd->summon;
    bit = (1 << mon) << (side * 8);
    id = b->phase_scratch;
    n = 0;
    sum = 0;
    while (battle_mask_pop(&mask, &side2, &mon2) != 0) {
        if (b->side[side2].monster[mon2].slot != NULL) {
            n++;
            sum += b->side[side2].monster[mon2].slot->stats.exp;
        }
        battle_mon_init(&b->side[side2].monster[mon2], NULL);
        alpha = (mon2 == mon) ? 0x80 : 0;
        model_set_alpha(battle_mon_model_slot(side2, mon2), (u8) alpha);
    }
    if (n != 0) {
        b->arena = (side == 0) ? ARENA_GOD_PLAYER : ARENA_GOD_ENEMY;
        if (b->side[side ^ 1].monster[mon].slot != NULL) {
            /* the other side has a God (0xA1-0xA3): it takes its alternate form, id + 0x13 */
            if (b->side[side ^ 1].monster[mon].slot->id >= 0xA1 && b->side[side ^ 1].monster[mon].slot->id <= 0xA3) {
                b->arena = ARENA_GOD_BOTH;
                b->side[side ^ 1].monster[mon].slot->id = b->side[side ^ 1].monster[mon].slot->id + 0x13;
                b->side[side ^ 1].monster[mon].slot->def = monster_def_get(b->side[side ^ 1].monster[mon].slot->id);
                id += 0x13;
            }
        }
        dbg_var_set(DBG_VAR_ARENA, b->arena);
        game_set_terrain(7);
        sum = sum / (u32) n;
        sm->def = monster_def_get(id);
        sm->roster = roster_get(side, id);
        roster_init_from_def(1, sm->def, sm->roster);
        roster_grow((u16) sum, sm->def, sm->roster);
        stats_compute(1, side, as->marshal_def, as->marshal_rec, (u8*) &as->marshal, sm->def, sm->roster, &sm->stats);
        sm->id = id;
        battle_mon_init(bm, sm);
        monster_set_seen(side, id, 1);
        sd->merged_mask = 0xFF;
        sd->merged_into = mon;
        battle_attach_mask(0xA, bit);
        battle_load_assets(4);
        battle_setup_models(4);
    }
}

/* Drives a target's hit reaction from the effect's result `mode`. 1-3 start the hit animation (set 2). While it plays,
   3 holds it near frames 11-16. 4 blends back to the idle animation. */
void battle_mon_anim(s32 side, s32 mon, s32 mode)
{
    s32 model;
    s32 state;
    s32 set;
    s32 dir;
    f32 frame;
    s32 react;

    model = battle_mon_model_slot(side, mon);
    state = model_get_set0(model);
    set = model_get_set(model, 1);
    dir = model_get_dir(model);
    frame = model_get_frame0(model);
    if ((u32) (mode - 1) <= 1 || mode == 3) {
        if (state == 2) {
            if (mode == 3) {
                if (dir == 1 && frame >= 11.0f) {
                    react = 0;
                    if (frame >= 16.0f) {
                        react = 1;
                    } else if ((s32) (5.0f * ((f32) HSD_Rand() / 65536.0f)) == 0) {
                        react = 1;
                    }
                    if (react != 0) {
                        model_set_frame0(model, frame - 2.0f);
                    }
                }
            } else {
                model_play_set(model, 2);
            }
        } else {
            if (set >= 0) {
                model_play_set(model, 2);
            } else {
                model_play_anim(model, 2);
            }
        }
    } else if (mode == 4 && state == 2) {
        model_set_speed0(model, 0.0f);
        if (set >= 0) {
            model_swap_anim_default(model);
        } else {
            model_cross_fade(model, 0, 0x10);
        }
        model_set_speed0(model, 0.5f);
    }
}

/* Turns a monster from facing the other side (t = 0) towards look_dir (t = 1), eased; Gods and their forms stay as they
   are. */
void battle_mon_turn(s32 side, s32 mon, f32 t)
{
    BattleState* b = &g_battle;
    s32 model;
    s32 id;

    model = battle_mon_model_slot(side, mon);
    id = model_get_index(model);
    {
        Vec dir;
        Vec rot;
        Vec facing = { 0.0f, 0.0f, 0.0f };
        f32 s;

        facing.z = (side == 0) ? -1.0f : 1.0f;
        dir = facing;
        if ((id >= 0xA1 && id <= 0xA3) || (id >= 0xB4 && id <= 0xB6)) {
            return;
        }
        s = math_sin((s32) (16384.0f * t));
        dir.x = b->look_dir.x * s + dir.x * (1.0f - s);
        dir.y = b->look_dir.y * s + dir.y * (1.0f - s);
        dir.z = b->look_dir.z * s + dir.z * (1.0f - s);
        math_dir_to_euler(&dir, &rot);
        model_set_rot(model, &rot);
    }
}

/* During the two windows of the attacker's animation (MonsterDef.anim_win) moves it towards the target and back. */
void battle_mon_lunge(s32 side_a, s32 mon_a, s32 side_b, s32 mon_b)
{
    BattleState* b = &g_battle;
    const MonsterDef* def = b->side[side_a].monster[mon_a].slot->def;
    s32 model;
    s32 frame;
    s32 i;

    model = battle_mon_model_slot(side_a, mon_a);
    if (model_is_loaded(model) != 0 && model_get_set0(model) == 1 && def->anim_win[0][0] < def->anim_win[0][1]
        && def->anim_win[1][0] < def->anim_win[1][1]) {
        frame = (s32) model_get_frame0(model);
        for (i = 0; i < 2; i++) {
            if (def->anim_win[i][0] <= frame && def->anim_win[i][1] >= frame) {
                f32 frac = (f32) (frame - def->anim_win[i][0]) / (f32) (def->anim_win[i][1] - def->anim_win[i][0]);

                if (i != 0) {
                    frac = 1.0f - frac;
                }
                battle_mon_move_toward(side_a, mon_a, side_b, mon_b, frac);
                return;
            }
        }
    }
}

/* Places monster a at fraction `t` of the way from its own place to 40 units short of monster b. */
void battle_mon_move_toward(s32 side_a, s32 mon_a, s32 side_b, s32 mon_b, f32 t)
{
    BattleState* b = &g_battle;
    Vec pos;
    Vec pos_a;
    Vec pos_b;
    Vec rot;
    Vec offset;

    math_dir_to_euler(&b->look_dir, &rot);
    rot.y += 3.1415927f;
    if (battle_mon_place(side_a, mon_a, &pos) != 0 && battle_mon_edge_point(side_a, mon_a, NULL, &pos_a) != 0
        && battle_mon_edge_point(side_b, mon_b, &rot, &pos_b) != 0) {
        pos_b.y = 0.0f;
        pos_a.y = 0.0f;
        PSVECSubtract(&pos_b, &pos_a, &offset);
        PSVECNormalize(&offset, &offset);
        PSVECScale(&offset, &offset, PSVECDistance(&pos_b, &pos_a) - 40.0f);
        pos.x += offset.x * t;
        pos.y += offset.y * t;
        pos.z += offset.z * t;
        model_set_pos(battle_mon_model_slot(side_a, mon_a), &pos);
    }
}

/* The battle's 3D pass, once a frame: the first call sets up the models and starts the intro's load wait. Once the
   loads are done the camera grid is fitted and the camera placed; then the monsters' fades. */
void battle_draw_3d(void)
{
    BattleState* b = &g_battle;

    if (!b->fl.init_done) {
        battle_setup_models(4);
        b->fl.init_done = 1;
        b->fl.go_pending = 0;
        b->fl.wait_load = 1;
    }
    if (!b->fl.go_done && b->fl.go_pending) {
        battle_cam_fit_positions();
        battle_cam_place(0, 1, 0);
        b->fl.go_done = 1;
    }
    battle_mons_fade();
}

/* Fades the monsters in, or dead ones out, one after the other: only the first one still fading moves. */
void battle_mons_fade(void)
{
    s32 fade = 1;
    s32 side;
    s32 mon;

    for (side = 0; side < BATTLE_SIDES; side++) {
        for (mon = 0; mon < BATTLE_MONSTERS; mon++) {
            if (battle_mon_fade(side, mon, fade) != 0) {
                fade = 0;
            }
        }
    }
}

/* Fades a monster in by 8 alpha a tick, or a dead one out, when `fade` is set, and tints a living one by its status
   (battle_status_tint). Returns 1 while it is fading. */
s32 battle_mon_fade(s32 side, s32 mon, s32 fade)
{
    /* Tint of the model while a status effect is active, indexed by BattleMonster status (8 entries of 5 bytes). Each
       is the blend mode of model_set_color_b and an RGB colour scaled by BattleState.hud_dim / 128. A function-local
       static (its place in .rodata is the parse position of this function). */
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
    BattleState* b = &g_battle;
    BattleMonster* m = &b->side[side].monster[mon];
    GXColor color;
    const BattleStatusTint* tint_def;
    const u8* rgb;
    s32 model;
    s32 alpha;
    s32 ret;
    s32 tint;
    s32 faded;
    s32 done;
    u8 sa;
    u8 sb;

    model = battle_mon_model_slot(side, mon);
    alpha = model_get_alpha(model);
    done = 0;
    if (alpha > 0 && alpha < 0x80) {
        done = 1;
    }
    tint = -1;
    ret = done != 0;
    if (fade_is_active(0) != 0) {
        fade = 0;
    }
    if (battle_mon_is_alive(side, mon) != 0) {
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
                faded = alpha - 8;
                model_set_alpha(model, (u8) (faded & ((-faded & ~faded) >> 31)));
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
        tint_def = &battle_status_tint[tint];
        rgb = tint_def->rgb;
        color.r = (rgb[0] * b->hud_dim) / 128;
        color.g = (rgb[1] * b->hud_dim) / 128;
        color.b = (rgb[2] * b->hud_dim) / 128;
        model_set_color_b(model, tint_def->blend, &color);
    } else {
        model_set_color_b(model, 4, NULL);
    }
    return ret;
}

/* Draws the battle's 2D HUD each frame: the target markers, the command menu rows and the info view. Then the command
   banner, the six HP plates, side 0's experience windows and the START summary. The title demo draws only its ranking
   pictures. */
void battle_draw_hud(void)
{
    BattleState* b = &g_battle;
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

    y1 = 0x18 - ((s32) (g_battle.top_plate_slide << 7) / 128);
    if (scene == SCENE_TITLE) {
        if (cmenu_draw_ranking_if_any() == 0) {
            battle_draw_image_u8(0, 6, 0, 0x80, 16.0f, 16.0f, 192.0f, 117.0f);
            battle_draw_image_u8(0, 6, 0, 0x80, 432.0f, 347.0f, 192.0f, 117.0f);
        }
    } else {
#ifdef TARGET_PC
        if (b->phase >= BATTLE_PHASE_TARGET_OWN_CAMERA && b->phase <= BATTLE_PHASE_TARGET_FOE && battle_menu_shown(b->acting)) {
#else
        if (b->phase >= BATTLE_PHASE_TARGET_OWN_CAMERA && b->phase <= BATTLE_PHASE_TARGET_FOE) {
#endif
            /* Target choice: a marker over each pickable monster, projected with camera 0's view. */
            view = HSD_CObjGetViewingMtxPtrDirect(cam_get_cobj(0));
#ifdef TARGET_PC
            if (battle_screen_view_hook != NULL) {
                view = battle_screen_view_hook(view);
            }
#endif
            mask = b->phase_scratch;
            while (battle_mask_pop(&mask, &side, &mon) != 0) {
                if (model_get_center(battle_mon_model_slot(side, mon), &pos) != 0 && math_world_to_view(&pos, view, &pos, NULL) != 0) {
                    battle_draw_portrait_cell(mon, (s32) (633.0f * pos.x / -pos.z), (s32) (633.0f * pos.y / pos.z), (u8) ((b->hud_dim * 3) / 4));
#ifdef TARGET_PC
                    /* PC build: the mouse clicks a target marker */
                    port_battle_marker_note(side, mon, (s32) (633.0f * pos.x / -pos.z), (s32) (633.0f * pos.y / pos.z));
#endif
                }
            }
        }
        /* The command menu rows of the human side's acting monster. */
        mask2 = b->menu_actor;
        if (battle_mask_pop(&mask2, &side2, &mon2) != 0 && b->side[side2].monster[mon2].slot != NULL) {
            block = (TextBlock*) game_arena_base;
            ui_text_block_clear(block);
            if (b->command_fade != 0) {
                battle_menu_row_build(block, side2, mon2, 0, 0, b->command_fade);
            }
            if (b->card_list_fade != 0) {
                battle_menu_row_build(block, side2, mon2, 1, 1, b->card_list_fade);
            }
            if (b->info_detail_fade != 0) {
                battle_menu_row_build(block, side2, mon2, 3, 0, b->info_detail_fade);
                battle_menu_row_build(block, side2, mon2, 2, 1, (u8) (0x80 - b->info_detail_fade));
            } else if (b->info_fade != 0) {
                battle_menu_row_build(block, side2, mon2, 2, 1, b->info_fade);
            }
#ifdef TARGET_PC
            if (battle_menu_shown(b->menu_actor))
#endif
            ui_text_block_draw(block, 0x1D0, 0x80, 0, 1);
        }
        /* The info view, the banner, the HP plates (side 0 at the bottom), the experience windows and the summary. */
        if (b->info_fade != 0 || b->info_detail_fade != 0) {
            battle_draw_action_hud(b->info_fade, b->info_detail_fade);
        }
        if (b->banner_fade != 0) {
            battle_draw_command_banner(b->banner_fade);
        }
        if (b->plate_fade != 0) {
            battle_draw_status_plate(0xE0, 0x178, BATTLE_VIEW_SIDE(0), 0, b->plate_fade);
            battle_draw_status_plate(0x10, 0x178, BATTLE_VIEW_SIDE(0), 1, b->plate_fade);
            battle_draw_status_plate(0x1B0, 0x178, BATTLE_VIEW_SIDE(0), 2, b->plate_fade);
            battle_draw_status_plate(0xE0, y1, BATTLE_VIEW_SIDE(1), 0, b->plate_fade);
            battle_draw_status_plate(0x10, y1, BATTLE_VIEW_SIDE(1), 1, b->plate_fade);
            battle_draw_status_plate(0x1B0, y1, BATTLE_VIEW_SIDE(1), 2, b->plate_fade);
        }
        if (b->result_fade != 0) {
            battle_draw_marshal_result(0xE0, 0x54, 0, b->result_fade);
            battle_draw_mon_result(0xE0, 0x100, 0, 0, b->result_fade);
            battle_draw_mon_result(0x10, 0x100, 0, 1, b->result_fade);
            battle_draw_mon_result(0x1B0, 0x100, 0, 2, b->result_fade);
        }
        if (b->summary_fade != 0) {
            battle_draw_summary(0xA0, 0x9C, b->summary_fade);
        }
        ui_boxes_draw(-1);
    }
}

/* Enables the entries of command-menu row `group` for the acting monster (`side`, `mon`) and adds them to text `block`
   (NULL for the turn's button check) on `page` with alpha `color`. Row 0 is the command menu, 1 the card list (whose
   names it fills in), 2 the information window and 3 its detail page. */
void battle_menu_row_build(TextBlock* block, s32 side, s32 mon, s32 group, int page, u8 color)
{
    BattleState* b = &g_battle;
    s32 mask = 0;
    BattleMenuEntry* e = battle_menu[group].e;
    s32 i;


    switch (group) {
    case 0:
        if (battle_mon_can_act(side, mon) != 0) {
            s32 fl = battle_mon_status_mask(side, mon);

            mask |= 1;
            if (!(fl & (1 << BATTLE_STATUS_CONFUSION))) {
                s32 special_ok = battle_special_ready(side, mon, NULL);
                s32 skill_count = battle_usable_skills(side, mon, NULL);

                if (special_ok != 0) {
                    mask |= 2;
                }
                if (skill_count != 0) {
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

        avail = battle_usable_skills(side, mon, &extra);
        for (i = 0; i < 3; i++) {
            s32 id = st->skill[i].id;
            const SkillDef* sk = skill_def_get(id);
            s32 n;

            if (sk != NULL && ((1 << i) & (avail | extra)) != 0) {
                if (avail & (1 << i)) {
                    mask |= 1 << i;
                }
                if (sk->max_uses != 0) {
                    n = text_format_codes(0x28, battle_menu_skill_codes[i], 0, "%d ", st->skill[i].uses);
                } else {
                    n = text_format_codes(0x28, battle_menu_skill_codes[i], 0, "- ");
                }
                battle_menu[1].e[i].text = (n + text_get_message(0x28 - n, &battle_menu_skill_codes[i][n], id + 0x552)) | 0x4000;
            } else {
                battle_menu_skill_codes[i][0] = 0x8000;
                battle_menu[1].e[i].text = 0x8000;
            }
        }
        mask |= 1 << i;
        break;
    }
    case 2:
        for (i = 0; i < 7; i++, e++) {
            if (e->name != NULL) {
                if (e->kind == 0 && battle_mon_present(b->phase_scratch, battle_hud_slot[b->phase_arg]) != 0) {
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
    for (i = 0, e = battle_menu[group].e; i < 7; i++, e++) {
        e->enabled = (mask & (1 << i)) != 0;
        if (e->text & 0x4000) {
            ui_text_block_set_text(block, page, (e->text << 8) | i, e->name, e->kind, e->enabled, color);
        } else if (e->text & 0x1FFF) {
            ui_text_block_set_msg(block, page, i, e->text, e->kind, e->enabled, color);
        } else {
            ui_text_block_set_text(block, page, i, NULL, e->kind, e->enabled, color);
        }
    }
}

/* Draws target marker `frame` (0-2, a 64-pixel cell of HUD image 8) centred on screen point (x, y). */
s32 battle_draw_portrait_cell(s32 frame, s32 x, s32 y, u8 alpha)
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
    prim.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
    prim.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X2;
    prim.hdr.count_m1 = 1;
    prim.hdr.tex_layers = 0;
    prim.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X2;
#ifdef TARGET_PC
    prim.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
    prim.hdr.next = NULL;
#endif
    prim_set_blend_mode(&prim.hdr, 0);
    prim_set_tex(&prim.hdr, (GameTexBuf*) desc, 0, 0, 0, 0, 0);
    prim_set_mtx(&prim.hdr, 2);
    {
        GXColor tinted = { 0x80, 0x80, 0x80, 0 };

        tinted.a = alpha;
        prim.color = tinted;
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

/* Draws the HP plate of monster `mon` of `side` at (x, y): portrait, HP numbers and bar, energy icons and the strip of
   status icons; the acting monster is highlighted. */
void battle_draw_status_plate(s32 x, s32 y, s32 side, s32 mon, u8 alpha)
{
    BattleState* b;
    BattleMonster* m;

    b = &g_battle;
    m = &b->side[side].monster[mon];
    if (m->slot != NULL) {
        ArmySlotMonster* slot = m->slot;
        f32 ratio = (f32) m->hp_shown / (f32) slot->stats.hp_max;
        GXColor c2;
        GXColor tinted = { 0, 0x80, 0, 0 };
        f32 bar;
        s32 mask;
        s32 count;
        s32 y2;
        u8 a2;
        s32 cx;
        s32 i;

        tinted.a = alpha;
        c2 = tinted;
        mask = battle_mon_status_mask(side, mon);
        count = 0;
        y2 = y + (BATTLE_VIEW_SIDE(side) == 0 ? -0x1C : 0x50); /* the icons above a bottom plate, below a top one */
        a2 = alpha;
        for (i = 0; i < BATTLE_STATUS_COUNT; i++) {
            if (mask & (1 << i)) {
                count++;
            }
        }
        if (b->acting_latch & ((1 << mon) << (side * 8))) {
            battle_fill_rect(1, x + 4, y + 4, 0xB8, 0x48, alpha | 0x80800000, 1);
            if (count != 0) {
                a2 = (u8) ((alpha * (0x80 - b->banner_fade)) / 128);
                battle_fill_rect(1, x + 4, y2 + 4, count * 0x14 + 4, 0x14, a2 | 0x80800000, 1);
            }
        }
        ui_draw_frame_alpha(1, (f32) x, (f32) y, 192.0f, 80.0f, alpha);
        if (count != 0) {
            cx = x;
            ui_draw_frame_alpha(1, (f32) x, (f32) y2, (f32) (count * 0x14 + 0xC), 28.0f, a2);
            for (i = 0; i < 8; i++) {
                if (mask & (1 << i)) {
                    s32 icon = b->icon_style < 0 ? 0x2C : 0x24;

                    ui_draw_icon_alpha(icon + i, (f32) (cx + 0x10), (f32) (y2 + 0xE), 20.0f, 20.0f, a2);
                    cx += 0x14;
                }
            }
        }
        BATTLE_NUM_C(0, (f32) (x + 0x4C), (f32) (y + 6), 18.0f, 22.0f, 8.0f, &c2, "%4d", m->hp_shown);
        BATTLE_NUM_A(0, (f32) (x + 0x78), (f32) (y + 8), 16.0f, 18.0f, 6.0f, alpha, "/%4d", slot->stats.hp_max);
        battle_draw_mon_portrait_alpha(side, mon, x + 8, y + 8, 0x40, 0x40, alpha);
        bar = EFFECT_MIN(EFFECT_MAX(ratio, 0.0f), 1.0f);
        battle_draw_highlight_bar(x + 0x54, y + 0x20, 0x48, 8, alpha | 0x800000, bar >= 1.0f ? 1 : 0, bar);
        ui_draw_frame_alpha(2, (f32) (x + 0x50), (f32) (y + 0x1C), 80.0f, 16.0f, alpha);
        ui_draw_icon_alpha(0x20, (f32) (x + 0xA8), (f32) (y + 0x24), -1.0f, -1.0f, alpha);
        for (i = 0; i < m->energy; i++) {
            ui_draw_icon_alpha(0x38, (f32) (x + ((i % 6) + 5) * 0x10 + 8), (f32) (y + ((i / 6) + 3) * 0x10 + 4), 16.0f, 16.0f, alpha);
        }
    }
}

/* Draws the marshal's experience window of `side` at (x, y): name, level and experience as they count up. Each stat
   that grew is shown with its old and new value, and a level-up badge. */
void battle_draw_marshal_result(s32 x, s32 y, int side, u8 alpha)
{
    BattleState* b = &g_battle;
    BattleSide* sd = &b->side[side];
    ArmySlot* slot;
    Formation* f;

    slot = army_slot_get(side, sd->army_slot);
    f = formation_get(side, slot->id & 0xF);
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
        n = text_get_message(0x100, codes, f->marshal + 0x172);
        sx = h = 24.0f;
        spacing = 0.0f;
        w = (f32) (n * 0x14 + 4);
        text_measure(n, codes, &w, &h, sx, -1.0f, spacing);
        if (w > 172.0f) {
            f32 k = 172.0f / w;

            w = 172.0f;
            sx *= k;
            spacing *= k;
        }
        ui_draw_frame_alpha(1, (f32) x, (f32) y, 192.0f, 140.0f, alpha);
        for (i = 0; i < 4; i++) {
            battle_draw_line(0xC, x + 0xA, y + 0x24 + i * 0x18, x + 0xB6, y + 0x24 + i * 0x18, alpha | 0x80808000);
        }
        text_draw_codes(&ca2, n, codes, 2.0f + ((f32) (x + 0x60) - w / 2.0f), (f32) (y + 0xA), sx, -1.0f, spacing);
        text_draw_codes(&cb2, n, codes, (f32) (x + 0x60) - w / 2.0f, (f32) (y + 8), sx, -1.0f, spacing);
        gap = 4.0f;
        ui_draw_icon_alpha(0x3F, (f32) (x + 0x14), (f32) (y + 0x30), 24.0f, 24.0f, alpha);
        BATTLE_NUM_C(0, (f32) (x + 0x20), (f32) (y + 0x28), 20.0f, 20.0f, gap, &cc2, "%2d", exp_to_level(now->exp));
        ui_draw_icon_alpha(0x40, (f32) (x + 0x58), (f32) (y + 0x30), 24.0f, 24.0f, alpha);
        BATTLE_NUM_C(0, (f32) (x + 0x64), (f32) (y + 0x28), 20.0f, 20.0f, gap, &cc2, "%5d", now->exp);
        if (now->stat_a != before->stat_a) {
            ui_draw_icon_alpha(0x39, (f32) (x + 0x14), (f32) (y + 0x48), 24.0f, 24.0f, alpha);
            BATTLE_NUM_A(0, (f32) (x + 0x20), (f32) (y + 0x40), 20.0f, 20.0f, gap, alpha, "%4d", now->stat_a);
            ui_draw_icon_rot(0x3A, 0, &cb2, (f32) (x + 0x6C), (f32) (y + 0x48), 16.0f, 16.0f, 1.5707964f);
            BATTLE_NUM_C(0, (f32) (x + 0x74), (f32) (y + 0x40), 20.0f, 20.0f, gap, &cd2, "%4d", before->stat_a);
        }
        if (now->stat_b != before->stat_b) {
            ui_draw_icon_alpha(0x34, (f32) (x + 0x14), (f32) (y + 0x60), 24.0f, 24.0f, alpha);
            BATTLE_NUM_A(0, (f32) (x + 0x20), (f32) (y + 0x58), 20.0f, 20.0f, gap, alpha, "%4d", now->stat_b);
            ui_draw_icon_rot(0x3A, 0, &cb2, (f32) (x + 0x6C), (f32) (y + 0x60), 16.0f, 16.0f, 1.5707964f);
            BATTLE_NUM_C(0, (f32) (x + 0x74), (f32) (y + 0x58), 20.0f, 20.0f, gap, &cd2, "%4d", before->stat_b);
        }
        if (now->stat_c != before->stat_c) {
            ui_draw_icon_alpha(0x38, (f32) (x + 0x14), (f32) (y + 0x78), 24.0f, 24.0f, alpha);
            BATTLE_NUM_A(0, (f32) (x + 0x20), (f32) (y + 0x70), 20.0f, 20.0f, gap, alpha, "%4d", now->stat_c);
            ui_draw_icon_rot(0x3A, 0, &cb2, (f32) (x + 0x6C), (f32) (y + 0x78), 16.0f, 16.0f, 1.5707964f);
            BATTLE_NUM_C(0, (f32) (x + 0x74), (f32) (y + 0x70), 20.0f, 20.0f, gap, &cd2, "%4d", before->stat_c);
        }
        if (exp_to_level(before->exp) > slot->marshal.level) {
            ui_draw_icon_alpha(0x48, (f32) (x + 0x60), (f32) (y - 0xE), -1.0f, -1.0f, (alpha * (b->hud_dim / 2)) / 64);
        }
    }
}

/* Draws monster `mon`'s experience window of `side` at (x, y): name, level and experience as they count up. Each stat
   that grew is shown with its old and new value, and a level-up badge. */
void battle_draw_mon_result(s32 x, s32 y, s32 side, s32 mon, u8 alpha)
{
    BattleState* b = &g_battle;
    BattleSide* sd = &b->side[side];
    ArmySlotMonster* m;
    MonsterRoster* before;
    MonsterRoster* now;

    if (sd->monster[mon].slot != NULL) {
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
        m = sd->monster[mon].slot;
        before = &sd->roster_before[mon];
        now = m->roster;
        n = text_get_message(0x100, codes, MON_MSG(m->id, m->id + 0xB7));
        sx = h = 24.0f;
        spacing = 0.0f;
        w = (f32) (n * 0x14 + 4);
        text_measure(n, codes, &w, &h, sx, -1.0f, spacing);
        if (w > 172.0f) {
            f32 k = 172.0f / w;

            w = 172.0f;
            sx *= k;
            spacing *= k;
        }
        ui_draw_frame_alpha(1, (f32) x, (f32) y, 192.0f, 160.0f, alpha);
        for (i = 0; i < 5; i++) {
            battle_draw_line(0xC, x + 0xA, y + 0x24 + i * 0x18, x + 0xB6, y + 0x24 + i * 0x18, alpha | 0x80808000);
        }
        text_draw_codes(&ca2, n, codes, 2.0f + ((f32) (x + 0x60) - w / 2.0f), (f32) (y + 0xA), sx, -1.0f, spacing);
        text_draw_codes(&cb2, n, codes, (f32) (x + 0x60) - w / 2.0f, (f32) (y + 8), sx, -1.0f, spacing);
        ui_draw_icon_alpha(0x3F, (f32) (x + 0x14), (f32) (y + 0x30), 24.0f, 24.0f, alpha);
        gap = 4.0f;
        BATTLE_NUM_C(0, (f32) (x + 0x20), (f32) (y + 0x28), 20.0f, 20.0f, gap, &cc2, "%2d", exp_to_level(before->exp));
        ui_draw_icon_alpha(0x40, (f32) (x + 0x58), (f32) (y + 0x30), 24.0f, 24.0f, alpha);
        BATTLE_NUM_C(0, (f32) (x + 0x64), (f32) (y + 0x28), 20.0f, 20.0f, gap, &cc2, "%5d", before->exp);
        if (before->hp != now->hp) {
            ui_draw_icon_alpha(0x34, (f32) (x + 0x14), (f32) (y + 0x48), 24.0f, 24.0f, alpha);
            BATTLE_NUM_A(0, (f32) (x + 0x20), (f32) (y + 0x40), 20.0f, 20.0f, gap, alpha, "%4d", before->hp);
            ui_draw_icon_rot(0x3A, 0, &cb2, (f32) (x + 0x6C), (f32) (y + 0x48), 16.0f, 16.0f, 1.5707964f);
            BATTLE_NUM_C(0, (f32) (x + 0x74), (f32) (y + 0x40), 20.0f, 20.0f, gap, &cd2, "%4d", now->hp);
        }
        if (before->atk != now->atk) {
            ui_draw_icon_alpha(0x36, (f32) (x + 0x14), (f32) (y + 0x60), 24.0f, 24.0f, alpha);
            BATTLE_NUM_A(0, (f32) (x + 0x20), (f32) (y + 0x58), 20.0f, 20.0f, gap, alpha, "%4d", before->atk);
            ui_draw_icon_rot(0x3A, 0, &cb2, (f32) (x + 0x6C), (f32) (y + 0x60), 16.0f, 16.0f, 1.5707964f);
            BATTLE_NUM_C(0, (f32) (x + 0x74), (f32) (y + 0x58), 20.0f, 20.0f, gap, &cd2, "%4d", now->atk);
        }
        if (before->def != now->def) {
            ui_draw_icon_alpha(0x37, (f32) (x + 0x14), (f32) (y + 0x78), 24.0f, 24.0f, alpha);
            BATTLE_NUM_A(0, (f32) (x + 0x20), (f32) (y + 0x70), 20.0f, 20.0f, gap, alpha, "%4d", before->def);
            ui_draw_icon_rot(0x3A, 0, &cb2, (f32) (x + 0x6C), (f32) (y + 0x78), 16.0f, 16.0f, 1.5707964f);
            BATTLE_NUM_C(0, (f32) (x + 0x74), (f32) (y + 0x70), 20.0f, 20.0f, gap, &cd2, "%4d", now->def);
        }
        if (before->energy != now->energy) {
            ui_draw_icon_alpha(0x38, (f32) (x + 0x14), (f32) (y + 0x90), 24.0f, 24.0f, alpha);
            BATTLE_NUM_A(0, (f32) (x + 0x20), (f32) (y + 0x88), 20.0f, 20.0f, gap, alpha, "%4d", before->energy);
            ui_draw_icon_rot(0x3A, 0, &cb2, (f32) (x + 0x6C), (f32) (y + 0x90), 16.0f, 16.0f, 1.5707964f);
            BATTLE_NUM_C(0, (f32) (x + 0x74), (f32) (y + 0x88), 20.0f, 20.0f, gap, &cd2, "%4d", now->energy);
        }
        if (exp_to_level(now->exp) > m->stats.level) {
            ui_draw_icon_alpha(0x48, (f32) (x + 0x60), (f32) (y - 0xE), -1.0f, -1.0f, (alpha * (b->hud_dim / 2)) / 64);
        }
    }
}

/* Draws the START summary at (x, y): each side's marshal portrait (or its first monster's) and shown score in its own
   column. */
void battle_draw_summary(s32 x, s32 y, u8 alpha)
{
    BattleState* b = &g_battle;
    u16 codes[0x100];
    f32 w;
    GXColor c2;
    f32 sx;
    f32 spacing;
    int n;
    s32 i;
    s32 j;

    ui_draw_frame_alpha(1, (f32) x, (f32) y, 320.0f, 168.0f, alpha);
    for (i = 0; i < BATTLE_SIDES; i++) {
        BattleSide* side = &b->side[i];

        sx = 24.0f;
        spacing = 0.0f;
        if (battle_draw_marshal_portrait(i, x + 0x10 + BATTLE_VIEW_SIDE(i) * 0xA0, y + 0x10, 0x80, 0x60, alpha) == 0) {
            GXColor tinted = { 0x80, 0x80, 0, 0 };

            tinted.a = alpha;
            c2 = tinted;
            ui_draw_frame(2, &c2, (f32) (x + 0x10 + BATTLE_VIEW_SIDE(i) * 0xA0), (f32) (y + 0x10), 128.0f, 96.0f);
            for (j = 0; j < BATTLE_MONSTERS; j++) {
                if (battle_draw_mon_portrait(i, j, x + 0x20 + BATTLE_VIEW_SIDE(i) * 0xA0, y + 0x10, 0x60, 0x60, &c2) != 0) {
                    break;
                }
            }
        }
        n = text_format_codes(0x100, codes, 1, "%6d", side->score_shown);
        text_measure(n, codes, &w, NULL, sx, -1.0f, spacing);
        if (w > 124.0f) {
            f32 k = 124.0f / w;

            w = 124.0f;
            sx *= k;
            spacing *= k;
        }
        text_draw_codes_alpha(alpha, n, codes, (f32) (x + 0x12 + BATTLE_VIEW_SIDE(i) * 0xA0), (f32) (y + 0x80), sx, -1.0f, spacing);
    }
    ui_draw_icon_alpha(0x47, (f32) (x + 0xA0), (f32) (y + 0x40), -1.0f, -1.0f, alpha);
}

/* Draws the side's marshal portrait in a frame at (x, y, w, h); returns 0 when there is none or it isn't loaded. */
s32 battle_draw_marshal_portrait(int side, s32 x, s32 y, s32 w, s32 h, u8 alpha)
{
    BattleState* b = &g_battle;
    ArmySlot* as;
    Formation* f;
    GXColor c2;
    s32 res;

    as = army_slot_get(side, b->side[side].army_slot);
    f = formation_get(side, as->id & 0xF);
    {
        GXColor tinted = { 0x80, 0x80, 0x80, 0 };
        tinted.a = alpha;
        c2 = tinted;
    }
    if (f == NULL || f->marshal >= MARSHAL_COUNT) {
        return 0;
    }
    res = battle_draw_image_u8(5, f->marshal, 0, alpha, (f32) (x + 4), (f32) (y + 4), (f32) (w - 8), (f32) (h - 8));
    c2.b = 0;
    ui_draw_frame(2, &c2, (f32) x, (f32) y, (f32) w, (f32) h);
    return res;
}

/* Draws a monster's card portrait in a frame at (x, y, w, h) with `alpha`; returns 0 for an empty slot or a missing
   image. */
s32 battle_draw_mon_portrait_alpha(s32 side, s32 mon, s32 x, s32 y, s32 w, s32 h, u8 alpha)
{
    BattleState* b = &g_battle;
    ArmySlotMonster* m;
    s32 res;

    m = b->side[side].monster[mon].slot;
    if (m == NULL) {
        return 0;
    }
    res = battle_draw_image_u8(1, m->id, 0, alpha, (f32) (x + 4), (f32) (y + 4), (f32) (w - 8), (f32) (h - 8));
    ui_draw_frame_alpha(2, (f32) x, (f32) y, (f32) w, (f32) h, alpha);
    return res;
}

/* Draws a monster's card portrait in a frame of colour `color` at (x, y, w, h); returns 0 for an empty slot or a
   missing image. */
s32 battle_draw_mon_portrait(s32 side, s32 mon, s32 x, s32 y, s32 w, s32 h, GXColor* color)
{
    BattleMonster* bm = &g_battle.side[side].monster[mon];
    ArmySlotMonster* m;
    s32 res;

    if (color == NULL) {
        return 0;
    }
    m = bm->slot;
    if (m == NULL) {
        return 0;
    }
    res = battle_draw_image_u8(1, m->id, 0, color->a, (f32) (x + 4), (f32) (y + 4), (f32) (w - 8), (f32) (h - 8));
    ui_draw_frame(2, color, (f32) x, (f32) y, (f32) w, (f32) h);
    return res;
}

/* Draws a bar of width w * scale at (x, y) in `color` (0xRRGGBBAA), bright in the middle and dark at the edges. `dim`
   scales it by hud_dim (the full HP bar's pulse). */
void battle_draw_highlight_bar(s32 x, s32 y, s32 w, s32 h, u32 color, s32 dim, f32 scale)
{
    BattleState* b = &g_battle;
    BarPrim prim;
    GXColor col;
    GXColor rgba = { 0, 0, 0, 0 };
    GXColor bright;
    GXColor dark;
    f32 x1;

    x1 = (f32) w * scale;
    rgba.r = (color >> 24) & 0xFF;
    rgba.g = (color >> 16) & 0xFF;
    rgba.b = (color >> 8) & 0xFF;
    rgba.a = color & 0xFF;
    prim.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    prim.hdr.count_m1 = 3;
    prim.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    col = rgba;
    prim.hdr.tex_layers = 0;
    prim.hdr.vtx_prog = 0x9B9B9B9B;
#ifdef TARGET_PC
    prim.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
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

/* Fills a screen rectangle with `color` (0xRRGGBBAA) in blend `mode`; `dim` scales it by hud_dim. */
void battle_fill_rect(s32 mode, s32 x, s32 y, s32 w, s32 h, u32 color, s32 dim)
{
    BattleState* b = &g_battle;
    GfxRectPrim prim;

    prim.hdr.flags = GFX_PRIM_RECT;
    prim.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_POS_X2;
    prim.hdr.count_m1 = 1;
    prim.hdr.tex_layers = 0;
    prim.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_POS_X2;
#ifdef TARGET_PC
    prim.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
    prim.hdr.next = NULL;
#endif
    prim_set_blend_mode(&prim.hdr, mode);
    prim_set_mtx(&prim.hdr, 2);
    {
        GXColor rgba = { 0, 0, 0, 0 };
        rgba.r = color >> 24;
        rgba.g = color >> 16;
        rgba.b = color >> 8;
        rgba.a = color;
        prim.color = rgba;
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

/* Draws a screen line of `width` from (x0, y0) to (x1, y1) in `color` (0xRRGGBBAA). */
void battle_draw_line(s32 width, s32 x0, s32 y0, s32 x1, s32 y1, u32 color)
{
    GfxRectPrim prim;

    x0 = (s32) ((f32) x0 - 320.0f);
    y0 = (s32) ((f32) y0 - 240.0f);
    x1 = (s32) ((f32) x1 - 320.0f);
    y1 = (s32) ((f32) y1 - 240.0f);
    gfx_set_line_width(width, 5);
    prim.hdr.flags = GFX_PRIM_LINE_STRIP;
    prim.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_POS_X2;
    prim.hdr.count_m1 = 1;
    prim.hdr.tex_layers = 0;
    prim.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_POS_X2;
#ifdef TARGET_PC
    prim.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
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
    gfx_set_line_width(-1, -1);
}

/* Draws image `index` of asset (kind, sub) whole at (x, y, w, h); returns 0 if it isn't loaded. */
s32 battle_draw_image_u8(u8 kind, AssetSub sub, s32 index, u8 alpha, f32 x, f32 y, f32 w, f32 h)
{
    return battle_draw_image_ex_u8(kind, sub, index, alpha, x, y, w, h, 0.0f, 0.0f, -1.0f, -1.0f);
}

/* Draws the part (ox, oy)-(ex, ey) of image `index` of asset (kind, sub) at (x, y, w, h); negative values mean the
   whole image or its own size. Returns 0 if it isn't loaded. */
s32 battle_draw_image_ex_u8(u8 kind, AssetSub sub, s32 index, u8 alpha, f32 x, f32 y, f32 w, f32 h, f32 ox, f32 oy, f32 ex, f32 ey)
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
    prim.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
    prim.hdr.count_m1 = 1;
    prim.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X2;
    prim.hdr.tex_layers = 0;
    x -= 320.0f;
    y -= 240.0f;
    prim.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X2;
#ifdef TARGET_PC
    prim.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
    prim.hdr.next = NULL;
#endif
    prim_set_blend_mode(&prim.hdr, 0);
    prim_set_tex(&prim.hdr, (GameTexBuf*) desc, 0, 0, 0, 0, 0);
    prim_set_mtx(&prim.hdr, 2);
    {
        GXColor tinted = { 0x80, 0x80, 0x80, 0 };

        tinted.a = alpha;
        prim.color = tinted;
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

/* Draws image `index` of asset (kind, sub) whole at (x, y, w, h) with feathered edges; returns 0 if it isn't loaded. */
s32 battle_draw_image(u8 kind, AssetSub sub, s32 index, u8 alpha, f32 x, f32 y, f32 w, f32 h)
{
    return battle_draw_image_ex(kind, sub, index, alpha, x, y, w, h, 0.0f, 0.0f, -1.0f, -1.0f);
}

/* Draws the part (ox, oy)-(ex, ey) of an image at (x, y, w, h) with its outer 15 percent fading out on every side.
   Negative values mean the whole image or its own size. */
s32 battle_draw_image_ex(u8 kind, AssetSub sub, s32 index, u8 alpha, f32 x, f32 y, f32 w, f32 h, f32 ox, f32 oy, f32 ex, f32 ey)
{
    TplDescriptor* desc = asset_get_image(kind, sub, index);
    TplImage* img;
    FeatherPrim prim;
    GXColor tinted = { 0x80, 0x80, 0x80, 0 };
    f32 k = 0.15f;
    f32 iy0;
    f32 ix1;
    f32 ix0;
    f32 iy1;
    f32 x1;
    f32 y1;

    tinted.a = alpha;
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
    prim.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    prim.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    prim.hdr.count_m1 = 3;
    prim.hdr.tex_layers = 0;
    prim.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
#ifdef TARGET_PC
    prim.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
    prim.hdr.next = NULL;
#endif
    prim.hdr.flags |= GFX_PRIM_Z_ALWAYS;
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
    prim.v[0].color = prim.v[1].color = prim.v[2].color = prim.v[3].color = tinted;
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
    prim.v[1].color = prim.v[2].color = tinted;
    prim.v[0].color = prim.v[3].color = tinted;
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
    prim.v[2].color = prim.v[3].color = tinted;
    prim.v[0].color = prim.v[1].color = tinted;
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
    prim.v[0].color = prim.v[3].color = tinted;
    prim.v[1].color = prim.v[2].color = tinted;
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
    prim.v[0].color = prim.v[1].color = tinted;
    prim.v[2].color = prim.v[3].color = tinted;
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

/* Draws the information view (phases 0x7D, 0x7E) for side phase_scratch. It shows the Team Make Up panel of the chosen
   monster, the detail window of the chosen row, the tile cursor and the moving selection frame (hud_rect). */
void battle_draw_action_hud(u8 alpha, u8 fade_alpha)
{
    BattleState* b = &g_battle;
    s32 row;
    ArmySlot* slot;
    BattleMonster* mon;
    ArmySlot army;
    s32 px;
    s32 py;
    s32 i;
#ifdef TARGET_PC
    s32 shown = battle_menu_shown(b->menu_actor);
#endif

    row = battle_hud_slot[b->phase_arg];
    mon = b->side[b->phase_scratch].monster;
    slot = army_slot_get(b->phase_scratch, b->side[b->phase_scratch].army_slot);
    px = -1;
    py = -1;
    army.marshal_def = slot->marshal_def;
    army.marshal_rec = slot->marshal_rec;
    army.marshal = slot->marshal;
    army.id = slot->id;
    for (i = 0; i < BATTLE_MONSTERS; i++, mon++) {
        if (mon->slot != NULL) {
            army.monster[i] = *mon->slot;
        } else {
            army.monster[i].def = NULL;
            army.monster[i].roster = NULL;
            game_memset(&army.monster[i].stats, 0, sizeof(MonsterStats));
            army.monster[i].id = MONSTER_NONE;
        }
    }
#ifdef TARGET_PC
    if (shown)
#endif
    hud_draw_unit_panel(&army, 0x10, 0x10, row, b->phase_mode, alpha);
    cmenu_monster_msgs(&army.monster[row], b->phase_mode, b->info_row, &px, &py);
    if (px >= 0 && py >= 0 && b->phase == BATTLE_PHASE_INFO_DETAIL) {
        s32 stepped = b->marker_fade + 0x10;

        b->marker_fade = stepped < 0x80 ? stepped : 0x80;
    } else {
        s32 stepped = b->marker_fade - 0x10;

        b->marker_fade = stepped > 0 ? stepped : 0;
    }
    fade_alpha = (b->marker_fade * fade_alpha) / 128;
#ifdef TARGET_PC
    if (shown)
#endif
    if (b->marker_fade != 0) {
        cmenu_draw_info_window(b->phase_mode, b->info_row, px, py, fade_alpha);
    }
#ifdef TARGET_PC
    if (shown)
#endif
    if (b->phase == BATTLE_PHASE_INFO_DETAIL) {
        hud_draw_tile_cursor(0, 0x18, 0x102, 0x18, 0x50, alpha);
    } else {
        hud_draw_tile_cursor(1, 0x1D, 0x15A, 0xFE, 0x50, alpha);
    }
    if (ui_box_moving(0) == 0) {
        u32 color;
        s32 x;
        s32 y;
        s32 w;
        s32 h;

        color = alpha | (b->phase_scratch == 0 ? 0x808000 : 0x80008000);
#ifdef TARGET_PC
        /* hidden: the frame still slides (ui_box_moving gates the menus), drawn with alpha 0 */
        if (!shown) {
            color &= ~0xFF;
        }
#endif
        y = 0x15A;
        w = 0x50;
        h = 0x50;
        x = b->phase_arg * 0x57 + 0x1D;
        if (b->phase == BATTLE_PHASE_INFO_DETAIL) {
            x = 0x16;
            w = 0x10C;
            h = 0x20;
            y = b->info_row * 0x1C + 0xFE;
        }
        ui_box_queue_now(0, b->hud_rect[0] + 2, b->hud_rect[1] + 2, b->hud_rect[2] - 4, b->hud_rect[3] - 4, x + 2, y + 2,
                    w - 4, h - 4, color);
        b->hud_rect[0] = x;
        b->hud_rect[1] = y;
        b->hud_rect[2] = w;
        b->hud_rect[3] = h;
    }
}

/* Draws the command banner over the acting monster's plate column, by BattleState.banner. For a basic attack it is the
   monster's passive ability (Battle Art) name, message 0x1AB + id. Otherwise it is the special attack's name, the
   card's name or the flee message 0x43. */
void battle_draw_command_banner(u8 alpha)
{
    ArmySlotMonster* m;
    MonsterStats* st;
    s32 mask;
    s32 side;
    s32 mon;
    s32 w;
    s32 x;
    s32 y;
    u8 flags;
    BattleState* b = &g_battle;

    mask = b->banner_actor;
    x = 0x70;
    if (battle_mask_pop(&mask, &side, &mon) == 0) {
        return;
    }
    if (b->side[side].monster[mon].slot == NULL) {
        return;
    }
    m = b->side[side].monster[mon].slot;
    st = &m->stats;
    flags = b->banner;
    w = 0;
    if (!(flags & 0x80)) {
        w = 0x80;
        if (BATTLE_VIEW_SIDE(side)) {
            w -= b->top_plate_slide;
        }
        w = (w * b->plate_fade) / 128;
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
    y = (w * 0x50) / 128;
    y += 0x18;
    if (!BATTLE_VIEW_SIDE(side)) {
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

        n = text_get_message(0x100, buf, MON_MSG(m->id, m->id + 0x1AB));
        sx = 24.0f;
        sp = 0.0f;
        text_measure(n, buf, &tw, &th, sx, -1.0f, sp);
        if (tw > 176.0f) {
            f32 k = 176.0f / tw;

            tw = 176.0f;
            sx *= k;
            sp *= k;
        }
        tw += 16.0f;
        th += 8.0f;
        x -= (s32) (tw / 2.0f);
        ui_draw_frame_alpha(1, (f32) x, (f32) y, tw, th, alpha);
        text_draw_codes_alpha(alpha, n, buf, (f32) (x + 8), (f32) (y + 4), sx, -1.0f, sp);
        break;
    }
    case 1: {
        u16 buf[0x100];
        f32 tw;
        f32 th;
        f32 sx;
        f32 sp;
        int n;

        n = text_get_message(0x100, buf, MON_MSG(m->id, m->id + 0x266));
        sx = 24.0f;
        sp = 0.0f;
        text_measure(n, buf, &tw, &th, sx, -1.0f, sp);
        if (tw > 176.0f) {
            f32 k = 176.0f / tw;

            tw = 176.0f;
            sx *= k;
            sp *= k;
        }
        tw += 16.0f;
        th += 8.0f;
        x -= (s32) (tw / 2.0f);
        ui_draw_frame_alpha(1, (f32) x, (f32) y, tw, th, alpha);
        text_draw_codes_alpha(alpha, n, buf, (f32) (x + 8), (f32) (y + 4), sx, -1.0f, sp);
        break;
    }
    case 2: {
        u16 buf[0x100];
        f32 tw;
        f32 th;
        f32 sx;
        f32 sp;
        int n;

        n = text_get_message(0x100, buf, st->skill[b->skill_slot].id + 0x552);
        sx = 24.0f;
        sp = 0.0f;
        text_measure(n, buf, &tw, &th, sx, -1.0f, sp);
        if (tw > 176.0f) {
            f32 k = 176.0f / tw;

            tw = 176.0f;
            sx *= k;
            sp *= k;
        }
        tw += 16.0f;
        th += 8.0f;
        x -= (s32) (tw / 2.0f);
        ui_draw_frame_alpha(1, (f32) x, (f32) y, tw, th, alpha);
        text_draw_codes_alpha(alpha, n, buf, (f32) (x + 8), (f32) (y + 4), sx, -1.0f, sp);
        break;
    }
    case 3: {
        u16 buf[0x100];
        f32 tw;
        f32 th;
        f32 sx;
        f32 sp;
        int n;

        n = text_get_message(0x100, buf, 0x43);
        sx = 24.0f;
        sp = 0.0f;
        text_measure(n, buf, &tw, &th, sx, -1.0f, sp);
        if (tw > 176.0f) {
            f32 k = 176.0f / tw;

            tw = 176.0f;
            sx *= k;
            sp *= k;
        }
        tw += 16.0f;
        th += 8.0f;
        x -= (s32) (tw / 2.0f);
        ui_draw_frame_alpha(1, (f32) x, (f32) y, tw, th, alpha);
        text_draw_codes_alpha(alpha, n, buf, (f32) (x + 8), (f32) (y + 4), sx, -1.0f, sp);
        break;
    }
    }
}

/* Restarts the pre-battle intro; with `load` also loads both marshals' portraits and their monsters' card pictures.
   Called by the map and challenge mode before they push the battle. */
s32 battle_intro_reset(s32 load)
{
    BattleState* b = &g_battle;
    Formation* f;
    ArmySlot* as;
    s32 i;
    s32 j;
    int slot;

    if (load != 0) {
        for (i = 0; i < BATTLE_SIDES; i++) {
            slot = battle_side_army_slot(i);
            as = army_slot_get(i, slot);
            f = formation_get(i, as->id & 0xF);
            if (f != NULL && f->marshal < MARSHAL_COUNT) {
                asset_load(5, f->marshal, f->marshal);
            }
            for (j = 0; j < BATTLE_MONSTERS; j++) {
                if (f->monster[j] < MONSTER_NONE) {
                    asset_load(1, f->monster[j], monster_card_number(f->monster[j]));
                }
            }
        }
    }
    b->intro_frame = 0;
    return 1;
}

/* Steps the pre-battle intro (50 frames, the start sound on the first) once the loads are done; returns 1 while it
   runs. */
s32 battle_intro_update(void)
{
    BattleState* b = &g_battle;

    if (dvd_request_find(DVD_CAT_ASSET, 1) != NULL) {
        return 1;
    }
    if (b->intro_frame < 0x32) {
        if (b->intro_frame == 0) {
            snd_play(SE_BATTLE_START);
        }
        b->intro_frame++;
        return 1;
    }
    return 0;
}

/* Draws the pre-battle intro if it has started; returns 0 otherwise. */
s32 battle_intro_draw(void)
{
    BattleState* b = &g_battle;

    if (b->intro_frame == 0) {
        return 0;
    }
    battle_draw_intro(b->intro_frame);
    return 1;
}

/* Draws intro frame `t`: the screen darkens, the two team plates slide in and later fade out growing, and the emblem
   spins in at the centre. */
void battle_draw_intro(u8 t)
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
    battle_fill_rect(0, 0, 0, 0x280, 0x1E0, fade, 0);
    grow = 1.0f + grow;
    battle_draw_team_plate(0, 0xA0 - off, 0x78 - off, alpha, grow);
    battle_draw_team_plate(1, off + 0x1E0, off + 0x168, alpha, grow);
    ui_draw_icon_rot(0x47, 0, &c2, 320.0f, 240.0f, 48.0f + size, 40.0f + size, (3.1415927f * (f32) -spin) / 32768.0f);
}

/* Draws a side's intro plate around (x, y) at `scale`: the marshal's portrait and name (green for side 0, red for side
   1) and the three monster pictures. */
void battle_draw_team_plate(s32 side, s32 x, s32 y, u8 alpha, f32 scale)
{
    ArmySlot* as = army_slot_get(side, battle_side_army_slot(side));
    Formation* f = formation_get(side, as->id & 0xF);
    f32 frame_w = 128.0f * scale;
    f32 icon = 96.0f * scale;
    f32 max_w = 226.0f * scale;
    f32 q;
    f32 sx = 40.0f * scale;
    f32 spacing = 0.0f;
    f32 w;
    f32 h;
    int n;
    GXColor col[2] = { { 0, 0x80, 0, 0x80 }, { 0x80, 0, 0, 0x80 } };
    u16 codes[0x100];

    if (f != NULL) {
        battle_draw_image(5, f->marshal, 0, alpha, (f32) x - frame_w / 2.0f, (f32) y - icon, frame_w, icon);
        if (f->marshal < MARSHAL_COUNT) {
            n = text_get_message(0x100, codes, f->marshal + 0x172);
            text_measure(n, codes, &w, &h, sx, 40.0f * scale, spacing);
            if (w > max_w) {
                f32 k = max_w / w;

                w = max_w;
                sx *= k;
                spacing *= k;
            }
            col[side].a = alpha;
            text_draw_codes(&col[side], n, codes, (f32) (0x140 - (x - 0x140)) - w / 2.0f, (f32) y - h / 2.0f, sx, 40.0f * scale,
                        spacing);
        }
        q = icon / 2.0f;
        battle_draw_image(1, f->monster[1], 0, alpha, ((f32) x - icon) - q, (f32) y - q, icon, icon);
        battle_draw_image(1, f->monster[0], 0, alpha, (f32) x - q, (f32) y, icon, icon);
        battle_draw_image(1, f->monster[2], 0, alpha, (f32) x + q, (f32) y - q, icon, icon);
    }
}

/* Sets which army slot (0-7) fights for `side`; returns 0 for a bad argument. */
s32 battle_side_set_army_slot(s32 side, s32 slot)
{
    BattleState* b = &g_battle;

    if (side < 0 || side >= BATTLE_SIDES) {
        return 0;
    }
    if (slot < 0 || slot >= 8) {
        return 0;
    }
    b->side[side].army_slot = slot;
    return 1;
}

/* Returns the army slot fighting for `side`, or -1 for a bad side. */
s32 battle_side_army_slot(s32 side)
{
    BattleState* b = &g_battle;

    if (side < 0 || side >= BATTLE_SIDES) {
        return -1;
    }
    return b->side[side].army_slot;
}

/* Returns a side's battle score. */
s32 battle_side_score(s32 side)
{
    BattleState* b = &g_battle;

    if (side < 0 || side >= BATTLE_SIDES) {
        return 0;
    }
    return b->side[side].score;
}

/* Returns the last battle's winner: 0, 1, or 2 for a draw. */
s32 battle_get_winner(void)
{
    return g_battle.winner;
}

/* Sets whether the computer plays `side` (`value` 0 or 1); returns 0 for a bad argument. */
s32 battle_side_set_cpu(s32 side, s32 value)
{
    BattleState* b = &g_battle;

    if (side < 0 || side >= BATTLE_SIDES) {
        return 0;
    }
    if (value < 0 || value >= 2) {
        return 0;
    }
    b->side[side].cpu = value == 1;
    return 1;
}

/* Returns 1 if the computer plays `side`, or -1 for a bad side. */
s32 battle_side_is_cpu(s32 side)
{
    BattleState* b = &g_battle;

    if (side < 0 || side >= BATTLE_SIDES) {
        return -1;
    }
    return b->side[side].cpu != 0;
}

/* Assigns the six battle monsters their model slots: 0-5 with flags bit 0x10. Otherwise monster 0 uses slot army_slot
   (army_slot
   + 8 for side 1) and monsters 1 and 2 use 0x10-0x13. */
void battle_assign_model_slots(s32 flags)
{
    BattleState* b = &g_battle;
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

/* Returns the model slot of monster `mon` of `side`, or -1 for a bad argument. */
s32 battle_mon_model_slot(s32 side, s32 mon)
{
    BattleState* b = &g_battle;

    if (side < 0 || side >= BATTLE_SIDES) {
        return -1;
    }
    if (mon < 0 || mon >= BATTLE_MONSTERS) {
        return -1;
    }
    return b->side[side].model_slot[mon];
}

/* Takes the lowest monster bit (side 0 first) out of *mask and returns its side and monster; returns 0 when the mask is
   empty. */
s32 battle_mask_pop(s32* mask, s32* side, s32* mon)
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

/* Returns 1 if the monster passes every BATTLE_FILTER_* test in `flags` (alive, down, class, night adept). */
s32 battle_mon_filter(s32 flags, s32 side, s32 mon)
{
    s32 i;

    if ((flags & BATTLE_FILTER_ALIVE) && battle_mon_is_alive(side, mon) == 0) {
        return 0;
    }
    if ((flags & BATTLE_FILTER_DOWN) && battle_mon_is_down(side, mon) == 0) {
        return 0;
    }
    for (i = 0; i < 7; i++) {
        if ((flags & BATTLE_FILTER_CLASS(i)) && battle_mon_is_class(side, mon, i) == 0) {
            return 0;
        }
    }
    if ((flags & BATTLE_FILTER_NIGHT_ADEPT) && battle_mon_has_night_adept(side, mon) == 0) {
        return 0;
    }
    return 1;
}

/* Returns the monsters of `mask` that pass battle_mon_filter(flags). */
s32 battle_mask_filter(s32 flags, s32 mask)
{
    s32 side;
    s32 mon;
    s32 result = 0;

    while (battle_mask_pop(&mask, &side, &mon) != 0) {
        if (battle_mon_filter(flags, side, mon) != 0) {
            result |= (1 << mon) << (side * 8);
        }
    }
    return result;
}

/* Starts a popup of `kind` over model slot `slot`. A number counts up to `target` in `duration` ticks; the popup fades
   in over age_max ticks, waits `delay`, then fades out over `hold`. Returns 0 when all 18 are in use. */
s32 battle_popup_spawn(s32 kind, s32 slot, s32 target, s32 duration, s32 delay, s32 age_max, s32 hold)
{
    BattlePopup* p = g_battle.popup;
    s32 i;

    if (slot < 0 || slot >= 0x14) {
        return 0;
    }
    if (kind < 0 || kind >= BATTLE_POPUP_FREE) {
        return 0;
    }
    for (i = 0; i < BATTLE_POPUPS; i++, p++) {
        if (p->kind == BATTLE_POPUP_FREE) {
            s32 steps;

            p->shown = 0;
            p->target = target;
            steps = 1;
            if (duration > 1) {
                steps = duration;
            }
            p->step = (steps - 1 + target) / steps;
            p->age = 0;
            p->age_max = age_max > 1 ? age_max : 1;
            p->hold = p->hold_initial = hold > 1 ? hold : 1;
            p->delay = delay;
            p->row = battle_popup_rows(slot);
            p->model_slot = slot;
            p->kind = kind;
            return 1;
        }
    }
    return 0;
}

/* Returns how many rows the running popups over model slot `slot` take (a critical hit takes two), so a new one stacks
   above them. */
s32 battle_popup_rows(s32 slot)
{
    BattlePopup* p = g_battle.popup;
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

/* Steps every running popup once a tick and frees the finished ones; returns 1 while any is running. */
s32 battle_popups_update(void)
{
    s32 active = 0;
    s32 i;
    s32 cur;
    s32 limit;
    BattlePopup* p = g_battle.popup;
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

/* Draws the running popups over their monsters, projected with camera 0's view and sorted back to front. */
void battle_popups_draw(void)
{
    BattleState* b = &g_battle;
    BattlePopup* p = b->popup;
    MtxPtr view;
    s32 n;
    s32 j;
    s32 i;

    PopupSort e[BATTLE_POPUPS];
    s32 rank[BATTLE_POPUPS];
    Vec pos;

    view = HSD_CObjGetViewingMtxPtrDirect(cam_get_cobj(0));
#ifdef TARGET_PC
    if (battle_screen_view_hook != NULL) {
        view = battle_screen_view_hook(view);
    }
#endif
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
                battle_popup_draw(&b->popup[e[j].index], &e[j].view);
            }
        }
    }
}

/* Draws one popup at view position `pos`. It is a number (damage 4, critical 5, healing 6), a fixed message (kinds
   0-3), a status name with its icon (7-10) or a result (11-13). */
void battle_popup_draw(BattlePopup* p, Vec* pos)
{
    BattleState* b = &g_battle;
    s32 n;
    s32 count;
    s32 sx;
    s32 y;
    s32 left;
    u8 fade;
    s32 len;

    GXColor col = { 0x80, 0x80, 0x80, 0x80 };
    u16 buf[0x100];
    u16 buf2[0x100];

    if (p == NULL || pos == NULL) {
        return;
    }
    switch (p->kind) {
    case 0:
        count = n = text_get_message(0x100, buf, 0x41);
        break;
    case 1:
        count = n = text_get_message(0x100, buf, 0x42);
        break;
    case 2:
        count = n = text_get_message(0x100, buf, 0x43);
        break;
    case 3:
        count = n = text_get_message(0x100, buf, 0x44);
        break;
    case 7:
    case 8:
    case 9:
    case 10: {
        s16 code = text_space_code() | 0x2000;
        s32 msg = p->kind + 0x3E;

        count = 0;
        buf[count++] = code;
        buf[count++] = code;
        count += text_get_message(0x100 - count, buf + count, msg);
        n = count;
        break;
    }
    case 11:
    case 12:
    case 13: {
        s16 code = text_space_code() | 0x2000;
        s32 msg = p->kind + 0x3F;

        count = 0;
        buf[count++] = code;
        buf[count++] = code;
        count += text_get_message(0x100 - count, buf + count, msg);
        n = count;
        break;
    }
    default:
        n = text_format_codes(0x100, buf, 0, "%d", p->target);
        if (n == 0) {
            return;
        }
        count = text_format_codes(0x100, buf, 0, "%*d", n, p->shown);
        if (count == 0) {
            return;
        }
        break;
    }
    sx = (s32) ((633.0f * pos->x) / -pos->z);
    y = (s32) ((633.0f * pos->y) / pos->z);
    sx += 320.0f;
    y += 240.0f;
    y -= 12;
    y -= p->row * 24;
    len = n * 12;
    left = sx - len / 2;
    if (EFFECT_MAX(left, 16) < (s32) (624.0f - (f32) len)) {
        n = 16;
        if (left > 16) {
            n = left;
        }
    } else {
        n = (s32) (624.0f - (f32) len);
    }
    y = EFFECT_MIN(EFFECT_MAX(y, 16), 0x1B8);
    fade = GAME_DIV((p->age << 7), p->age_max);
    if (fade >= 0x80) {
        fade = GAME_DIV((p->hold << 7), p->hold_initial);
    }
    col.a = fade;
    switch (p->kind) {
    case 1:
        ui_draw_icon_alpha(0x37, (f32) (n + 12), (f32) (y + 12), 20.0f, 20.0f, fade);
        col.r = col.g = 0x60;
        break;
    case 2:
        ui_draw_icon_alpha(0x3C, (f32) (n + 12), (f32) (y + 12), 20.0f, 20.0f, fade);
        break;
    case 5: {
        s32 x2;
        s32 y2;
        s32 w;

        w = text_get_message(0x100, buf2, 0x49) * 12;
        y2 = y - 0x14;
        left = sx - w / 2;
        x2 = EFFECT_MIN(EFFECT_MAX(left, 16), (s32) (624.0f - (f32) w));
        y2 = EFFECT_MIN(EFFECT_MAX(y2, 16), 0x1B8);
        if (p->target != 0) {
            col.g = 0x80 - (p->shown << 7) / p->target;
        }
        col.b = 0;
        text_draw_msg(&col, 0x49, (f32) x2, (f32) y2, -1.0f, -1.0f, 0.0f);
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
        ui_draw_icon_alpha(icon, (f32) (n + 12), (f32) (y + 12), -1.0f, -1.0f, fade);
        col.g = 0;
        break;
    }
    case 8: {
        s32 icon = 0x29;

        if (b->icon_style < 0) {
            icon = 0x31;
        }
        ui_draw_icon_alpha(icon, (f32) (n + 12), (f32) (y + 12), -1.0f, -1.0f, fade);
        col.b = 0;
        break;
    }
    case 9: {
        s32 icon = 0x2A;

        if (b->icon_style < 0) {
            icon = 0x32;
        }
        ui_draw_icon_alpha(icon, (f32) (n + 12), (f32) (y + 12), -1.0f, -1.0f, fade);
        col.r = col.b = 0x60;
        break;
    }
    case 10: {
        s32 icon = 0x2B;

        if (b->icon_style < 0) {
            icon = 0x33;
        }
        ui_draw_icon_alpha(icon, (f32) (n + 12), (f32) (y + 12), -1.0f, -1.0f, fade);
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
    text_draw_codes(&col, count, buf, (f32) n, (f32) y, -1.0f, -1.0f, 0.0f);
}

/* Moves a monster's model to its standing place (battle_mon_place). */
s32 battle_mon_put_in_place(s32 side, s32 mon)
{
    Vec pos;

    if (battle_mon_place(side, mon, &pos) != 0) {
        return model_set_pos(battle_mon_model_slot(side, mon), &pos);
    }
    return 0;
}

/* Writes a monster's standing place to *out: side 0 at +z, side 1 mirrored, monster 0 in the middle and 1, 2 to either
   side, spaced by the models' sizes. Returns 0 for a bad argument. */
s32 battle_mon_place(s32 side, s32 mon, Vec* out)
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
    id0 = model_get_index(battle_mon_model_slot(side, 0));
    id1 = model_get_index(battle_mon_model_slot(side, 1));
    id2 = model_get_index(battle_mon_model_slot(side, 2));
    d0 = monster_def_get(id0);
    d1 = monster_def_get(id1);
    d2 = monster_def_get(id2);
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

/* Writes the point half the model's height up and half its depth in front of a monster's standing place to *out, turned
   by `rot` (the model's own rotation if NULL). */
s32 battle_mon_edge_point(s32 side, s32 mon, Vec* rot, Vec* out)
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
    slot = battle_mon_model_slot(side, mon);
    if (battle_mon_place(side, mon, out) == 0) {
        return 0;
    }
    if (rot == NULL) {
        if (model_get_rot(slot, &rot_local) == 0) {
            return 0;
        }
        rot = &rot_local;
    }
    if (monster_get_size(model_get_index(slot), (f32*) &off) == 0) {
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

/* The original's constant pool has -1.0f between pi (battle_model_front_point) and 0.5f (battle_mon_edge_point), from
 * code the linker dropped. Unreferenced here; the linker drops it as well. Matching shape: docs/hard-functions.md,
 * effect_dead_neg_one. */
f32 effect_dead_neg_one(f32 x);
f32 effect_dead_neg_one(f32 x)
{
    return x * -1.0f;
}

/* Writes the front point of the first monster of `mask`, facing back along look_dir, to *out. */
s32 battle_model_front_point(s32 mask, Vec* out)
{
    Vec rot;
    s32 side;
    s32 mon;

    math_dir_to_euler(&g_battle.look_dir, &rot);
    rot.y += 3.1415927f;
    if (battle_mask_pop(&mask, &side, &mon) != 0) {
        return battle_mon_edge_point(side, mon, &rot, out);
    }
    return 1;
}

/* Writes the model centre of the first monster of `mask` to *out; returns 0 if there is none. */
s32 battle_model_center(s32 mask, Vec* out)
{
    s32 side;
    s32 mon;

    if (battle_mask_pop(&mask, &side, &mon) != 0) {
        return model_get_center(battle_mon_model_slot(side, mon), out);
    }
    return 0;
}

/* Writes the average model centre of the monsters of `mask` to *out; returns 0 if none has one. */
s32 battle_mask_center(s32 mask, Vec* out)
{
    Vec center;
    s32 side;
    s32 mon;
    s32 n = 0;

    if (out == NULL) {
        return 0;
    }
    out->x = out->y = out->z = 0.0f;
    while (battle_mask_pop(&mask, &side, &mon) != 0) {
        if (model_get_center(battle_mon_model_slot(side, mon), &center) != 0) {
            n++;
            out->x += center.x;
            out->y += center.y;
            out->z += center.z;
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

/* Reads the rotation of the first monster of `mask` into *out. */
s32 battle_model_get_rot(s32 mask, Vec* out)
{
    s32 side;
    s32 mon;

    if (battle_mask_pop(&mask, &side, &mon) != 0) {
        return model_get_rot(battle_mon_model_slot(side, mon), out);
    }
    return 0;
}

/* Sets the rotation of the first monster of `mask`. */
s32 battle_model_set_rot(s32 mask, Vec* rot)
{
    s32 side;
    s32 mon;

    if (battle_mask_pop(&mask, &side, &mon) != 0) {
        return model_set_rot(battle_mon_model_slot(side, mon), rot);
    }
    return 0;
}

/* Sets attach point `index` of the first monster of `mask` to joint `value`. */
s32 battle_model_set_attach_joint(s32 mask, s32 index, s32 value)
{
    s32 side;
    s32 mon;

    if (battle_mask_pop(&mask, &side, &mon) != 0) {
        return model_set_attach_joint(battle_mon_model_slot(side, mon), index, value);
    }
    return 0;
}

/* Reads the world position of attach point `index` of the first monster of `mask` into *out. */
s32 battle_model_attach_pos(s32 mask, s32 index, Vec* out)
{
    s32 side;
    s32 mon;

    if (battle_mask_pop(&mask, &side, &mon) != 0) {
        return model_get_attach_pos(battle_mon_model_slot(side, mon), index, out);
    }
    return 0;
}

/* Starts an afterimage trail on the model of the first monster of `mask`. */
s32 battle_model_afterimage(s32 mask, u16 life, s32 blend, GXColor* color_from, GXColor* color_to, u8* part_mask, s32 flag)
{
    s32 side;
    s32 mon;

    if (battle_mask_pop(&mask, &side, &mon) != 0) {
        return model_spawn_afterimage(battle_mon_model_slot(side, mon), life, blend, color_from, color_to, part_mask, flag);
    }
    return 0;
}

