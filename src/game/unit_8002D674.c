/*
 * Mission hub scene (SCENE_HUB = 5): the story map between two missions. See
 * include/game/unit_8002D674.h for the structures and docs/game-structs.md.
 *
 * Build notes (docs/matching-notes.md, "game/unit_8002D674.c"):
 *  - This unit only matches with `-inline deferred,auto`, which emits the functions
 *    and the data in reverse source order. The functions are therefore written in
 *    reverse address order, and the .bss objects in reverse order of their addresses.
 *  - The `static` helpers (hub_draw_*, hub_init_icons) are inlined into their callers
 *    but the compiler also emits them as functions; the linker strips those copies.
 *    The copies still matter: they are why the .rodata pool has the unsigned
 *    int-to-float constant and 1.0f ahead of hub_draw_hud's own literals.
 */
#include <stdio.h>
#include <game/card.h>
#include <game/gdiv.h>
#include <game/dvd_file.h>
#include <game/map.h>
#include <game/marshal.h>
#include <game/pad.h>
#include <game/text.h>
#include <game/unit_8002D674.h>

/* symbols.txt still calls these g_hub / lbl_80195F7C (proposed names: g_hub, g_hub_script). */
#define g_hub_script lbl_80195F7C

/*
 * Functions of other units (not matched yet). fn_800ACB0C and fn_800ABB84 take the
 * alpha last: the call sites only match when the alpha is evaluated after the floats.
 */
int TestBit(u32 flags, int bit);
int fn_8002CC58(u8* p, u8 limit, u8 step);
int fn_8002CBC8(u8* p, u8 limit, u8 step);
f32 fn_8002C6C4(int x, int y, int a, int b, GXColor* color, int msg);
void fn_8002C2B0(int x, int y, int a, int b, int c, GXColor* color, int msg);
void fn_8002B1D4(HubSprite* s);
void fn_8002B388(HubBar* bar, void* arg);
void fn_8002ACF0(HubFade* fade);
void fn_8002B8A0(HudPanel* panel);
void fn_8002BBE4(HudPanel* panel, int row, int icon, u16 msg);
void fn_8002BC50(HudPanel* panel, int x, int y, int alpha);
int fn_8002B758(HubScript* s);
int fn_8002B7C8(u16 offset);
HubCmd* fn_8002B818(int index);
MissionScript* fn_8002B848(void);
void* fn_8002B86C(void);
void* fn_8002B888(void);
void fn_8002D298(int a, int b, u32 flags);
void fn_80026D88(int layer, int x, int y, int w, int h, u8 alpha);
void fn_800ACB0C(int style, f32 x, f32 y, f32 w, f32 h, u8 alpha);
void fn_800ABB84(int id, f32 x, f32 y, f32 sx, f32 sy, u8 alpha);
void fn_800ACC30(int a, int b, int c, int d, int e);
void fn_800AC5FC(int a, int b, int c, int d);
GameTexImage** asset_get_image(u8 group, u8 index, int sub);
int asset_release(u8 kind, u8 sub);
s32 asset_load(u8 kind, u8 sub, int id);
void snd_play(int id);
int snd_get_vol_a(void);
void snd_set_vol_a(int v);
int snd_get_vol_b(void);
void snd_set_vol_b(int v);
int snd_get_stereo(void);
void snd_set_stereo(int v);
u8 fn_800A6D40(void);
int fn_800A6D2C(u8 v);
int fn_800A6D1C(void);
int fn_800A6D08(u8 v);
u32 fn_800A6DAC(void);
int fn_800A6D98(u32 v);
int fn_800A7218(void);
int fn_800A71DC(void);
int fn_800A523C(void);
ArmySlot* fn_800A67E8(int side, int slot);
Formation* fn_800A6A88(int side, int formation);
void dbg_var_set(int scene, int value);
void scene_request_replace(int scene, int arg);
void scene_request_push(int scene, int arg);
void card_screen_start(int mode);
int card_screen_step(void);
void card_screen_draw(void);
void fn_800D378C(u32 id);
int fn_800D02FC(void);
void fn_800D00D8(int a, int b, int c, int d, int e);
int fn_800CFFE8(int a);
int fn_800CFFBC(void);
int fn_800D34AC(int index);
int fn_800D3480(void);
void fn_800A66F4(int level, const MonsterDef* def, MonsterRoster* roster);
const MonsterDef* fn_800A58D4(int id);
MonsterRoster* fn_800A6C94(int side, int id);
void fn_800A7770(int side, int id, int flag);
void fn_800A6EBC(int id);
void fn_800A7DD8(int id);
void fn_800A7228(int side, int id, int v);
void fn_800A75D8(int side, int id, int v);
void fn_800A73AC(int side, int id, int v);
int fn_800A5580(int id);
void fn_800A7EB8(void);
void fn_800A7B1C(void);
u32 sys_frame_count_get(void);

static void hub_draw_icons(HubScene* hh);
static void hub_draw_bg(HubScene* hh);
static void hub_draw_info(HubScene* hw);
static void hub_init_icons(HubScene* p);

/*
 * .bss: -inline deferred lays the objects out in reverse order of definition.
 * hub_icon_state (0x8019606C, 0x14 bytes, the end of the unit's .bss) has no user here.
 */
u8 hub_icon_state[HUB_ICON_COUNT];
static int hub_panel_cur;      /* index of the panel that is shown; the other one slides out */
static HudPanel hub_panel[2];
HubScript g_hub_script;
HubScene g_hub;

/* The 20 location icons: position on the 640 x 480 hub picture and the image index. */
HubIcon g_hub_icons[HUB_ICON_COUNT] = {
    { 0x41, 0x26, 1 },    { 0x54, 0x67, 2 },    { 0x72, 0x34, 3 },    { 0xB4, 0x28, 4 },
    { 0xE5, 0x42, 5 },    { 0x60, 0xC8, 0xC },  { 0xD5, 0xB1, 8 },    { 0x80, 0x134, 0x11 },
    { 0x93, 0xFC, 0xD },  { 0x122, 0x6A, 6 },   { 0xB4, 0x28, 4 },    { 0x123, 0xE5, 0xB },
    { 0x3E, 0x106, 0x10 }, { 0x10B, 0x10C, 0xE }, { 0xC3, 0x150, 0x12 }, { 0x116, 0x179, 0x13 },
    { 0x149, 0xB1, 9 },   { 0x162, 0xEC, 0xF }, { 0x13B, 0x3B, 7 },   { 0x140, 0xDE, 0xA },
};

void hub_enter(s32 arg)
{
    HubScene* h = &g_hub;
    HubScene* p;
    char name[0x20];

    h->flags = 0;
    h->unk14 = 0;
    h->story = fn_800A7218();
    h->mission = fn_800A71DC();
    h->stage = fn_800A523C();
    if ((h->story == 0 && h->mission == 0x16) || (h->story == 1 && h->mission == 0x15)
        || (h->story == 2 && h->mission == 0xA)) {
        h->mode = 0;
    } else {
        h->mode = 4;
    }
    asset_release(0, 2);
    asset_load(0, 2, 0);
    sprintf(name, "map%003d_map_%003d.dat", h->stage, h->stage);
    dvd_request_queue_simple(0x40000000, name, fn_8002B888(), -1, NULL, NULL);
    sprintf(name, "map%003dW.dat", h->stage);
    dvd_request_queue_simple(0x40000000, name, fn_8002B86C(), -1, NULL, NULL);
    if (h->story == 0) {
        sprintf(name, "y%02d.lsc", h->mission + 1);
    } else if (h->story == 1) {
        sprintf(name, "s%02d.lsc", h->mission + 1);
    } else if (h->story == 2) {
        sprintf(name, "j%02d.lsc", h->mission + 1);
    }
    dvd_request_queue_simple(0x40000000, name, fn_8002B848(), -1, hub_on_script_loaded, NULL);
    hub_panel_cur = 0;
    fn_8002BC50(&hub_panel[0], 0x1AA, 0xE4, 0x80);
    fn_8002BC50(&hub_panel[1], 0x1AA, 0xE4, 0);
    hub_panel[0].flags |= 1;
    if (!(fn_800A6DAC() & 2)) {
        h->fade.flags = 1;
        h->fade.unk4 = 0;
        h->fade.rgb[0] = h->fade.rgb[1] = h->fade.rgb[2] = 0;
        h->fade.alpha = 0x80;
        h->fade.step = 0x10;
    } else {
        snd_play(0x1003);
        h->fade.alpha = 0;
    }
    p = &g_hub;
    hub_init_icons(p);
    fn_800ACC30(0, 0, 0x386C, 0xDAFA, 0xFFFF);
    fn_800ACC30(1, 0, 0x386C, 0xDAFA, 0xFFFF);
    fn_800ACC30(2, 0, 0x386C, 0xDAFA, 0xFFFF);
    fn_800AC5FC(0, 0, 0x800C, 0xFFFF);
    h->bg.flags = 0x80000;
    h->bg.draw_count = 0;
    h->bg.blend = 0;
    h->bg.group = 0;
    h->bg.index = 2;
    h->bg.sub = 0;
    h->bg.image = asset_get_image(0, 2, 0);
    h->bg.u0 = 0.0f;
    h->bg.v0 = 0.0f;
    h->bg.u1 = 1.0f;
    h->bg.v1 = 1.0f;
    h->bg.color[0] = 0x80;
    h->bg.color[1] = 0x80;
    h->bg.color[2] = 0x80;
    h->bg.color[3] = 0x80;
    h->bg.x = -320.0f;
    h->bg.y = -240.0f;
    h->bg.w = 640.0f;
    h->bg.h = 480.0f;
    p->info_flags = 0;
    p->unkC8 = 0;
    p->info_alpha = 0;
    p->info_x = 0x6E;
    p->info_y = 0x6E;
    p->info_w = 0x1A4;
    p->info_h = 0x5A;
    p->info_msg = 0x583;
    hub_init_options();
    h->ui_alpha = 0;
    h->text_alpha = 0;
    h->timer = 0;
}

void hub_draw_3d(void)
{
}

void hub_draw_hud(void)
{
    HubScene* h = &g_hub;
    MissionScript* script = fn_8002B848(); /* unused, but the calls are in the original code */
    u32 frame = sys_frame_count_get();
    GXColor col = { 0x80, 0x80, 0x80, 0x00 };
    int i;
    HubScene* q; /* separate pointer variables, assigned in the call, give the helpers' parameters */
    HubScene* w; /* the register order the original has */

    h->bg.image = asset_get_image(h->bg.group, h->bg.index, h->bg.sub);
    hub_draw_bg(h);
    hub_draw_icons(q = &g_hub);
    if (TestBit(hub_panel[1 - hub_panel_cur].flags, 0x1F)) {
        s32* pi = hub_panel[0].icon;
        s32* pl = hub_panel[0].len;
        u16* pm = hub_panel[0].msg;
        int idx = 1 - hub_panel_cur;
        for (i = 0; i < 6; i++) {
            *(s32*)((u8*)pi + idx * 0x58 + i * 4) = 0;
            *(s32*)((u8*)pl + idx * 0x58 + i * 4) = 0;
            *(u16*)((u8*)pm + idx * 0x58 + i * 2) = 0;
        }
        if (h->mode == 2) {
            fn_8002BBE4(&hub_panel[idx], 1, 0, 0xAA);
            if (hub_panel[0].len[1] == hub_panel[1].len[1] && hub_panel[0].icon[1] == hub_panel[1].icon[1]
                && hub_panel[0].msg[1] == hub_panel[1].msg[1]) {
                hub_panel[0].flags |= 0x200000;
                hub_panel[1].flags |= 0x200000;
            }
            fn_8002BBE4(&hub_panel[1 - hub_panel_cur], 3, 1, 0xA9);
            if (hub_panel[0].len[3] == hub_panel[1].len[3] && hub_panel[0].icon[3] == hub_panel[1].icon[3]
                && hub_panel[0].msg[3] == hub_panel[1].msg[3]) {
                hub_panel[0].flags |= 0x800000;
                hub_panel[1].flags |= 0x800000;
            }
        } else if (h->mode != 1 && h->mode != 4) {
            if (fn_800A6DAC() & 2) {
                fn_8002BBE4(&hub_panel[1 - hub_panel_cur], 0, 0, 0xAB);
                if (hub_panel[0].len[0] == hub_panel[1].len[0] && hub_panel[0].icon[0] == hub_panel[1].icon[0]
                    && hub_panel[0].msg[0] == hub_panel[1].msg[0]) {
                    hub_panel[0].flags |= 0x100000;
                    hub_panel[1].flags |= 0x100000;
                }
                fn_8002BBE4(&hub_panel[1 - hub_panel_cur], 1, 3, 0xAC);
                if (hub_panel[0].len[1] == hub_panel[1].len[1] && hub_panel[0].icon[1] == hub_panel[1].icon[1]
                    && hub_panel[0].msg[1] == hub_panel[1].msg[1]) {
                    hub_panel[0].flags |= 0x200000;
                    hub_panel[1].flags |= 0x200000;
                }
                fn_8002BBE4(&hub_panel[1 - hub_panel_cur], 2, 4, 0xAD);
                if (hub_panel[0].len[2] == hub_panel[1].len[2] && hub_panel[0].icon[2] == hub_panel[1].icon[2]
                    && hub_panel[0].msg[2] == hub_panel[1].msg[2]) {
                    hub_panel[0].flags |= 0x400000;
                    hub_panel[1].flags |= 0x400000;
                }
                fn_8002BBE4(&hub_panel[1 - hub_panel_cur], 4, 0xA, 0xAE);
                if (hub_panel[0].len[4] == hub_panel[1].len[4] && hub_panel[0].icon[4] == hub_panel[1].icon[4]
                    && hub_panel[0].msg[4] == hub_panel[1].msg[4]) {
                    hub_panel[0].flags |= 0x1000000;
                    hub_panel[1].flags |= 0x1000000;
                }
            }
        }
        hub_panel_cur = 1 - hub_panel_cur;
        ((HudPanel*)((u8*)hub_panel + hub_panel_cur * 0x58))->flags &= 0x7FFFFFFF;
        ((HudPanel*)((u8*)hub_panel + hub_panel_cur * 0x58))->flags |= 1;
    }
    if (!fn_8002CC58(&hub_panel[hub_panel_cur].alpha, 0x80, 0x10)) {
        hub_panel[hub_panel_cur].flags &= ~0x100000;
        hub_panel[hub_panel_cur].flags &= ~0x200000;
        hub_panel[hub_panel_cur].flags &= ~0x400000;
        hub_panel[hub_panel_cur].flags &= ~0x800000;
        hub_panel[hub_panel_cur].flags &= ~0x1000000;
        hub_panel[hub_panel_cur].flags &= ~0x2000000;
    }
    if (!fn_8002CBC8(&hub_panel[1 - hub_panel_cur].alpha, 0, 0x10)) {
        hub_panel[1 - hub_panel_cur].flags &= ~0x100000;
        hub_panel[1 - hub_panel_cur].flags &= ~0x200000;
        hub_panel[1 - hub_panel_cur].flags &= ~0x400000;
        hub_panel[1 - hub_panel_cur].flags &= ~0x800000;
        hub_panel[1 - hub_panel_cur].flags &= ~0x1000000;
        hub_panel[1 - hub_panel_cur].flags &= ~0x2000000;
        hub_panel[1 - hub_panel_cur].flags &= ~1;
    }
    if (TestBit(hub_panel[1 - hub_panel_cur].flags, 0)) {
        fn_8002B8A0(&hub_panel[1 - hub_panel_cur]);
    }
    if (TestBit(hub_panel[hub_panel_cur].flags, 0)) {
        fn_8002B8A0(&hub_panel[hub_panel_cur]);
    }
    fn_800ACB0C(1, 410.0f, 416.0f, 146.0f, 48.0f, h->ui_alpha);
    col.a = h->ui_alpha;
    fn_8002C6C4(0x1F6, 0x1A8, 3, 0x1E, &col, 0xA8);
    fn_800ABB84(8, 434.0f, 440.0f, 32.0f, 32.0f, h->ui_alpha);
    if (h->mode == 2) {
        fn_8002CC58(&h->ui_alpha, 0x80, 0x10);
    } else {
        fn_8002CBC8(&h->ui_alpha, 0, 0x10);
    }
    if (TestBit(h->info_flags, 0)) {
        hub_draw_info(w = &g_hub);
    }
    if (TestBit(h->opt_flags, 0)) {
        hub_draw_options();
    }
    if (TestBit(h->fade.flags, 0)) {
        fn_8002ACF0(&h->fade);
    }
    if (h->mode == 4) {
        hub_draw_intro_text();
    }
    if (h->mode == 1) {
        card_screen_draw();
    }
}

/* The info window (message 0x583 in a frame): fades in and out and draws itself. */
static void hub_draw_info(HubScene* hw)
{
    GXColor icol = { 0x80, 0x80, 0x80, 0x00 };

    if (TestBit(hw->info_flags, 14) && !fn_8002CC58(&hw->info_alpha, 0x80, 0x10)) {
        hw->info_flags &= ~0x4000;
    }
    if (TestBit(hw->info_flags, 15) && !fn_8002CBC8(&hw->info_alpha, 0, 0x10)) {
        hw->info_flags &= ~0x8000;
        hw->info_flags &= ~1;
    }
    fn_800ACB0C(1, (f32)hw->info_x, (f32)hw->info_y, (f32)hw->info_w, (f32)hw->info_h, hw->info_alpha);
    icol.a = hw->info_alpha;
    icol.b = 0x10;
    fn_8002C2B0(hw->info_x + 8, hw->info_y + 8, 3, 0x11, 0x18, &icol, 0x5C5);
}

/* Draws the background picture. */
static void hub_draw_bg(HubScene* hh)
{
    fn_8002B1D4(&hh->bg);
}

/* Clears the icon mask and sets up the sprite the location icons are drawn with. */
static void hub_init_icons(HubScene* p)
{
    p->unk74 = 0;
    p->unk78 = 0;
    p->icon_mask = 0;
    p->blink = 0;
    p->icon.flags = 0x80000;
    p->icon.draw_count = 0;
    p->icon.blend = 0;
    p->icon.group = 0;
    p->icon.index = 2;
    p->icon.sub = 1;
    p->icon.u0 = 0.0f;
    p->icon.v0 = 0.0f;
    p->icon.u1 = 1.0f;
    p->icon.v1 = 1.0f;
    p->icon.color[0] = 0x10;
    p->icon.color[1] = 0x80;
    p->icon.color[2] = 0x10;
    p->icon.color[3] = 0x40;
}

/* Pulses the location icons and draws the ones the story has switched on. */
static void hub_draw_icons(HubScene* hh)
{
    HubIcon* ic;
    int i;

    if (sys_frame_count_get() % 30 < 15) {
        fn_8002CBC8(&hh->blink, 0, 8);
    } else {
        fn_8002CC58(&hh->blink, 0x40, 8);
    }
    hh->icon.color[3] = hh->blink;
    ic = g_hub_icons;
    i = 0;
    for (; i < HUB_ICON_COUNT; i++, ic++) {
        if (TestBit(hh->icon_mask, i)) {
            GameTexImage** img = asset_get_image(0, 2, ic->image);
            f32 fw;
            f32 fh;
            hh->icon.image = img;
            fw = (f32)(*img)->width;
            fh = (f32)(*img)->height;
            hh->icon.x = -320.0f + (f32)ic->x;
            hh->icon.y = -240.0f + (f32)ic->y;
            hh->icon.w = fw;
            hh->icon.h = fh;
            fn_8002B1D4(&hh->icon);
        }
    }
}

void hub_update(void)
{
    HubScene* h = &g_hub;

    if (TestBit(h->flags, 0xB)) {
        dbg_var_set(8, 1);
        scene_request_replace(8, 0);
        h->flags &= ~HUBFLAG_TO_TITLE;
        return;
    }
    if (TestBit(h->flags, 0xA)) {
        dbg_var_set(1, 0);
        scene_request_push(1, 0);
        h->flags &= ~HUBFLAG_OPEN_CARDS;
        return;
    }
    if (TestBit(h->flags, 0)) {
        snd_play(0x1036);
        dbg_var_set(6, h->stage);
        fn_800A7EB8();
        fn_800A7B1C();
        scene_request_push(6, 0);
        h->flags &= ~HUBFLAG_START_MISSION;
        g_hub_script.pc++;
        return;
    }
    if (h->mode == 2) {
        hub_update_menu();
    } else if (h->mode == 1) {
        int r;
        if (TestBit(h->flags, 0x12)) {
            card_screen_start(3);
            h->flags &= ~HUBFLAG_SAVE_A;
        }
        if (TestBit(h->flags, 0x13)) {
            card_screen_start(4);
            h->flags &= ~HUBFLAG_SAVE_B;
        }
        r = card_screen_step();
        if (r >= 4 || r < 2) {
            return;
        }
        if (TestBit(h->flags, 0x1F)) {
            h->mode = 9;
        } else {
            hub_panel[1 - hub_panel_cur].flags |= 0x80000000;
            h->mode = 0;
        }
    } else if (h->mode == 9) {
        if (!(fn_800A6DAC() & 0x80)) {
            switch (h->story) {
            case 0:
                fn_800D378C(0x04C63AA0);
                break;
            case 1:
                fn_800D378C(0x04C63AAA);
                break;
            case 2:
                fn_800D378C(0x04C63AB4);
                break;
            }
            fn_800A6D98(fn_800A6DAC() | 0x80);
        }
        if (fn_800D02FC() == 0) {
            h->flags |= HUBFLAG_TO_TITLE;
            fn_800A6D98(fn_800A6DAC() & ~0x80);
        }
    } else if (h->mode == 4) {
    } else if (h->mode == 7) {
        if (!(fn_800A6DAC() & 0x80)) {
            fn_800D378C(0x04A19BA0);
            fn_800A6D98(fn_800A6DAC() | 0x80);
        }
        if (fn_800D02FC() == 0) {
            h->flags |= HUBFLAG_TO_TITLE;
            fn_800A6D98(fn_800A6DAC() & ~0x80);
        }
    } else {
        fn_800A6D98(fn_800A6DAC() & ~0x400);
        while (!(fn_800A6DAC() & 0x400)) {
            hub_script_step();
        }
        hub_update_menu();
    }
}

void hub_exit(void)
{
    asset_release(0, 2);
}

HubScript* hub_get_script(void)
{
    return &g_hub_script;
}

void hub_on_script_loaded(DvdRequest* req, int ok)
{
    MissionScript* script;

    script = fn_8002B848();
    if (ok == 1) {
        g_hub_script.entry_a = fn_8002B7C8(*(u16*)&script->pad128[0]);
        g_hub_script.entry_b = fn_8002B7C8(*(u16*)&script->pad128[2]);
        if (!(fn_800A6DAC() & 2)) {
            g_hub_script.pc = 0;
            g_hub_script.mode = 0;
            g_hub_script.sp = 0;
            g_hub_script.cmd = fn_8002B818(0);
            fn_800A6D98(fn_800A6DAC() | 1);
        } else {
            g_hub_script.mode = 2;
            g_hub_script.pc = g_hub_script.entry_a;
            g_hub_script.sp = 0;
            g_hub_script.cmd = fn_8002B818(g_hub_script.pc);
            hub_panel[1 - hub_panel_cur].flags |= 0x80000000;
        }
    }
}

/*
 * One step of the story script interpreter. GameData.flags (fn_800A6DAC / fn_800A6D98) are
 * used as the interpreter's own state: bit 7 (0x80) a command is in progress, bit 10 (0x400)
 * the interpreter yields for this frame (hub_update loops until it is set).
 */
void hub_script_step(void)
{
    HubScene* h = &g_hub;
    int op;
    int story;
    int mission;

    op = fn_8002B758(&g_hub_script);
    fn_8002D298(0x19, 0xC, fn_800A6DAC());
    g_hub.flags2 &= ~1;
    switch (op) {
    case 0x4C6B: /* end-of-script marker: remembers the mode in the command and steps on */
        g_hub_script.mode = g_hub_script.cmd->arg.w[0];
        g_hub_script.pc++;
        break;
    case 12: { /* play the movie at disc offset w[1] + w[0] * 10000 and wait for it to end */
        HubCmd* c = g_hub_script.cmd;
        if (!(fn_800A6DAC() & 0x80)) {
            fn_800D378C(c->arg.w[1] + c->arg.w[0] * 0x2710);
            fn_800A6D98(fn_800A6DAC() | 0x80);
        }
        if (fn_800D02FC() == 0) {
            g_hub_script.pc++;
            fn_800A6D98(fn_800A6DAC() & ~0x80);
        } else {
            fn_800A6D98(fn_800A6DAC() | 0x400);
        }
        break;
    }
    case 13: { /* b[0] 0: fade to black, 1: fade back in; b[1] frames (step 0x80 / b[1]) */
        HubCmd* c = g_hub_script.cmd;
        if (!(fn_800A6DAC() & 0x80)) {
            h->fade.rgb[0] = h->fade.rgb[1] = h->fade.rgb[2] = 0;
            h->fade.step = GAME_DIV(0x80, c->arg.b[1]);
            if (c->arg.b[0] == 0) {
                h->fade.flags |= 1;
                h->fade.flags |= 0x8000;
            } else {
                h->fade.flags |= 0x4000;
            }
            fn_800A6D98(fn_800A6DAC() | 0x80);
        } else if ((c->arg.b[0] == 0 && h->fade.alpha == 0x80) || (c->arg.b[0] == 1 && h->fade.alpha == 0)) {
            fn_800A6D98(fn_800A6DAC() & ~0x80);
            g_hub_script.pc++;
        }
        fn_800A6D98(fn_800A6DAC() | 0x400);
        break;
    }
    case 14: { /* the same fade to white */
        HubCmd* c = g_hub_script.cmd;
        if (!(fn_800A6DAC() & 0x80)) {
            h->fade.rgb[0] = h->fade.rgb[1] = h->fade.rgb[2] = 0x80;
            h->fade.step = GAME_DIV(0x80, c->arg.b[1]);
            if (c->arg.b[0] == 0) {
                h->fade.flags |= 1;
                h->fade.flags |= 0x8000;
            } else {
                h->fade.flags |= 0x4000;
            }
            fn_800A6D98(fn_800A6DAC() | 0x80);
        } else if ((c->arg.b[0] == 0 && h->fade.alpha == 0x80) || (c->arg.b[0] == 1 && h->fade.alpha == 0)) {
            fn_800A6D98(fn_800A6DAC() & ~0x80);
            g_hub_script.pc++;
        }
        fn_800A6D98(fn_800A6DAC() | 0x400);
        break;
    }
    case 22: { /* dialogue window: message w[0], style b[3], waits until it is closed */
        HubCmd* c = g_hub_script.cmd;
        int v;
        if (!(fn_800A6DAC() & 0x80)) {
            if (c->arg.b[3] == 0) {
                v = 5;
            } else if (c->arg.b[3] == 1) {
                v = 1;
            }
            fn_800D00D8(c->arg.b[2], c->arg.w[0], v, c->arg.w[2], 1);
            fn_800A6D98(fn_800A6DAC() | 0x80);
        }
        if ((c->arg.w[0] == 0xFFFF && fn_800CFFE8(-1) == 0) || (c->arg.w[0] != 0xFFFF && fn_800CFFBC() == 0)) {
            g_hub_script.pc++;
            fn_800A6D98(fn_800A6DAC() & ~0x80);
        } else {
            fn_800A6D98(fn_800A6DAC() | 0x400);
        }
        break;
    }
    case 25: { /* w[0] == 0: wait for the loading to finish, else wait w[0] frames */
        HubCmd* c = g_hub_script.cmd;
        if (c->arg.w[0] == 0) {
            if (dvd_request_find(3, 1) == 0) {
                g_hub_script.pc++;
            }
        } else {
            if (!(fn_800A6DAC() & 0x80)) {
                fn_800A6D98(fn_800A6DAC() | 0x80);
                g_hub_script.wait = c->arg.w[0];
            }
            if (g_hub_script.wait != 0) {
                g_hub_script.wait--;
            } else {
                fn_800A6D98(fn_800A6DAC() & ~0x80);
                g_hub_script.pc++;
            }
        }
        fn_800A6D98(fn_800A6DAC() | 0x400);
        break;
    }
    case 27: /* jump to the command at offset w[0] */
        g_hub_script.pc = fn_8002B7C8(g_hub_script.cmd->arg.w[0]);
        break;
    case 28: /* script flag b[0] = b[1] */
        g_hub_script.flag[g_hub_script.cmd->arg.b[0]] = g_hub_script.cmd->arg.b[1];
        g_hub_script.pc++;
        break;
    case 30: /* return from a subroutine */
        if (g_hub_script.sp != 0) {
            g_hub_script.sp--;
        }
        g_hub_script.pc = fn_8002B7C8(g_hub_script.stack[g_hub_script.sp]);
        break;
    case 31: /* restart at the first return-stack entry */
        g_hub_script.sp = 0;
        g_hub_script.pc = fn_8002B7C8(g_hub_script.stack[g_hub_script.sp]);
        break;
    case 35: { /* b[2] 0: create monster w[0] (level b[3]) in the roster and mark it seen, 1 and 2: other roster changes */
        HubCmd* c = g_hub_script.cmd;
        if (c->arg.b[2] == 0) {
            fn_800A66F4(c->arg.b[3], fn_800A58D4(c->arg.w[0]), fn_800A6C94(0, c->arg.w[0]));
            fn_800A7770(0, c->arg.w[0], 1);
        } else if (c->arg.b[2] == 1) {
            fn_800A6EBC(c->arg.w[0]);
        } else {
            fn_800A7DD8(c->arg.w[0]);
        }
        g_hub_script.pc++;
        break;
    }
    case 36: { /* b[0] 0: take marshal b[1] out of the army and lock it; else take monster b[1] out of every formation and clear its owned flag */
        HubCmd* c = g_hub_script.cmd;
        int i;
        Formation* f;
        if (c->arg.b[0] == 0) {
            fn_800A7228(0, c->arg.b[1], 8);
            fn_800A75D8(0, c->arg.b[1], 0);
        } else {
            for (i = 0; i < 10; i++) {
                f = fn_800A6A88(0, i);
                if (f->monster[0] == c->arg.b[1]) {
                    f->monster[0] = MONSTER_NONE;
                }
                if (f->monster[1] == c->arg.b[1]) {
                    f->monster[1] = MONSTER_NONE;
                }
                if (f->monster[2] == c->arg.b[1]) {
                    f->monster[2] = MONSTER_NONE;
                }
            }
            fn_800A73AC(0, c->arg.b[1], 10);
            fn_800A7770(0, c->arg.b[1], 0);
        }
        g_hub_script.pc++;
        break;
    }
    case 37: /* show location icon b[0] */
        h->icon_mask |= 1 << g_hub_script.cmd->arg.b[0];
        g_hub_script.pc++;
        break;
    case 38: /* hide location icon b[0] */
        h->icon_mask &= ~(1 << g_hub_script.cmd->arg.b[0]);
        g_hub_script.pc++;
        break;
    case 40:
        if (g_hub_script.cmd->arg.b[0] != 0) {
            fn_800D34AC(-1);
        } else {
            fn_800D3480();
        }
        g_hub_script.pc++;
        break;
    case 43: {
        HubCmd* c = g_hub_script.cmd;
        if (c->arg.b[2] == 0) {
            asset_load(5, (u8)c->arg.w[0], c->arg.w[0]);
        } else {
            asset_load(1, (u8)c->arg.w[0], fn_800A5580(c->arg.w[0]));
        }
        g_hub_script.pc++;
        break;
    }
    case 64: /* play sound w[0] */
        snd_play(g_hub_script.cmd->arg.w[0]);
        g_hub_script.pc++;
        break;
    case -1: /* end of the script: after the last mission of a story save and play the ending, else open the card menu once */
        story = fn_800A7218();
        mission = fn_800A71DC();
        if ((story == 0 && mission == 0x16) || (story == 1 && mission == 0x15) || (story == 2 && mission == 0xA)) {
            if (g_hub_script.mode == 2) {
                h->mode = 1;
                fn_800A6D08((1 << story) | fn_800A6D1C());
                h->flags |= HUBFLAG_SAVE_B;
                h->flags |= HUBFLAG_ENDING;
                fn_800A6D98(fn_800A6DAC() | 0x400);
                return;
            }
            g_hub_script.pc++;
        } else if (g_hub_script.mode == 2) {
            if (!(fn_800A6DAC() & 8)) {
                fn_800A6D98(fn_800A6DAC() | 8);
                h->flags |= HUBFLAG_OPEN_CARDS;
            }
            if (!(fn_800A6DAC() & 2)) {
                fn_800A6D98(fn_800A6DAC() | 2);
                fn_800A6D98(fn_800A6DAC() | 0x80);
                g_hub_script.wait = 10;
            }
            if (fn_800A6DAC() & 0x80) {
                if (g_hub_script.wait != 0) {
                    g_hub_script.wait--;
                } else {
                    fn_800A6D98(fn_800A6DAC() & ~0x80);
                }
            }
        } else {
            g_hub_script.pc++;
        }
        fn_800A6D98(fn_800A6DAC() | 0x400);
        break;
    case 29:
    default:
        fn_800A6D98(fn_800A6DAC() | 0x400);
        break;
    }
}

static inline int hub_army_ready(void)
{
    int i;
    ArmySlot* a;
    Formation* f;

    for (i = 0; i < 8; i++) {
        a = fn_800A67E8(0, i);
        if (a != NULL) {
            f = fn_800A6A88(a->id >> 4, a->id & 0xF);
            if (f != NULL && f->marshal < MARSHAL_COUNT && a->monster[0].id == MONSTER_NONE
                && a->monster[1].id == MONSTER_NONE && a->monster[2].id == MONSTER_NONE) {
                return 0;
            }
        }
    }
    return 1;
}

void hub_update_menu(void)
{
    HubScene* h = &g_hub;

    if (h->mode == 0 && (fn_800A6DAC() & 2) && !(fn_800A6DAC() & 0x80)) {
        if (game_pad_query(0, 1, 0x100)) {
            if (TestBit(h->info_flags, 0)) {
                snd_play(0x9003);
                h->info_flags |= 0x8000;
            } else {
                snd_play(0x9002);
                h->flags |= HUBFLAG_OPEN_CARDS;
            }
        }
        if (game_pad_query(0, 1, 0x800) && !TestBit(h->info_flags, 0)) {
            snd_play(0x9002);
            h->mode = 2;
            h->opt_flags |= 1;
            h->opt_flags &= ~0x8000;
            h->opt_flags |= 0x4000;
            h->opt_flags |= 2;
            hub_panel[1 - hub_panel_cur].flags |= 0x80000000;
        }
        if (game_pad_query(0, 1, 0x10) && !TestBit(h->info_flags, 0)) {
            snd_play(0x9002);
            h->mode = 1;
            h->flags |= HUBFLAG_SAVE_A;
            hub_panel[1 - hub_panel_cur].flags |= 0x80000000;
        }
        if (game_pad_query(0, 1, 0x1000)) {
            if (hub_army_ready()) {
                snd_play(0x9002);
                h->flags |= HUBFLAG_START_MISSION;
            } else {
                snd_play(0x900A);
                h->info_flags |= 1;
                h->info_flags &= ~0x8000;
                h->info_flags |= 0x4000;
            }
        }
    }
    if (h->mode == 2) {
        if (game_pad_query(0, 2, 8)) {
            snd_play(0x9006);
            h->opt_row--;
            if (h->opt_row == 0xFF) {
                h->opt_row = 3;
            }
        }
        if (game_pad_query(0, 2, 4)) {
            snd_play(0x9006);
            h->opt_row++;
            if (h->opt_row == 4) {
                h->opt_row = 0;
            }
        }
        if (game_pad_query(0, 2, 1)) {
            int v;
            snd_play(0x9006);
            if (h->opt_row == 0) {
                h->opt_stereo--;
                if (h->opt_stereo == 0xFF) {
                    h->opt_stereo = 1;
                }
                snd_set_stereo(1 - h->opt_stereo);
            } else if (h->opt_row == 3) {
                h->opt_sub--;
                if (h->opt_sub == 0xFF) {
                    h->opt_sub = 1;
                }
                fn_800A6D2C(h->opt_sub);
            } else if (h->opt_row == 1) {
                v = snd_get_vol_b();
                if (v != 0) {
                    snd_set_vol_b(v - 1);
                }
            } else {
                v = snd_get_vol_a();
                if (v != 0) {
                    snd_set_vol_a(v - 1);
                }
            }
        }
        if (game_pad_query(0, 2, 2)) {
            int v;
            snd_play(0x9006);
            if (h->opt_row == 0) {
                h->opt_stereo++;
                if (h->opt_stereo == 2) {
                    h->opt_stereo = 0;
                }
                snd_set_stereo(1 - h->opt_stereo);
            } else if (h->opt_row == 3) {
                h->opt_sub++;
                if (h->opt_sub == 2) {
                    h->opt_sub = 0;
                }
                fn_800A6D2C(h->opt_sub);
            } else if (h->opt_row == 1) {
                v = snd_get_vol_b();
                if (v < 0x7F) {
                    snd_set_vol_b(v + 1);
                }
            } else {
                v = snd_get_vol_a();
                if (v < 0x7F) {
                    snd_set_vol_a(v + 1);
                }
            }
        }
        if (game_pad_query(0, 1, 0x100)) {
            snd_play(0x9002);
            h->mode = 0;
            h->opt_flags |= 0x8000;
            h->opt_flags &= ~0x4000;
            hub_panel[1 - hub_panel_cur].flags |= 0x80000000;
        }
        if (game_pad_query(0, 1, 0x200)) {
            snd_play(0x9001);
            h->mode = 0;
            h->opt_flags |= 0x8000;
            h->opt_flags &= ~0x4000;
            hub_panel[1 - hub_panel_cur].flags |= 0x80000000;
            h->opt_flags |= 4;
        }
    }
}

void hub_init_options(void)
{
    HubScene* h = &g_hub;
    int i;

    h->opt_flags = 0;
    h->unkE4 = 0;
    h->opt_row = 0;
    h->opt_stereo = 0;
    h->opt_alpha = 0;
    h->opt_x = 0x6E;
    h->opt_w = 0x12C;
    h->opt_y = 0x4E;
    h->opt_h = 0x145;
    h->opt_sub = 0;
    for (i = 0; i < 2; i++) {
        h->bar[i].flags = 0x180000;
        h->bar[i].draw_count = 0;
        h->bar[i].blend = 0;
        h->bar[i].c[0][1] = h->bar[i].c[1][1] = 0x20;
        h->bar[i].c[2][1] = h->bar[i].c[3][1] = 0x80;
        h->bar[i].c[0][0] = 0;
        h->bar[i].c[0][2] = 0;
        h->bar[i].c[0][3] = 0x80;
        h->bar[i].v[0].x = 0.0f;
        h->bar[i].v[0].y = 0.0f;
        h->bar[i].c[1][0] = 0;
        h->bar[i].c[1][2] = 0;
        h->bar[i].c[1][3] = 0x80;
        h->bar[i].v[1].x = 0.0f;
        h->bar[i].v[1].y = 0.0f;
        h->bar[i].c[2][0] = 0;
        h->bar[i].c[2][2] = 0;
        h->bar[i].c[2][3] = 0x80;
        h->bar[i].v[2].x = 0.0f;
        h->bar[i].v[2].y = 0.0f;
        h->bar[i].c[3][0] = 0;
        h->bar[i].c[3][2] = 0;
        h->bar[i].c[3][3] = 0x80;
        h->bar[i].v[3].x = 0.0f;
        h->bar[i].v[3].y = 0.0f;
        h->bar[i].v[0].x = h->bar[i].v[3].x = 4.0f + (-320.0f + (f32)(h->opt_x + 0x19));
        h->bar[i].v[0].y = h->bar[i].v[1].y = 4.0f + (-240.0f + (f32)(h->opt_y + 0x7B + i * 0x4B));
        h->bar[i].v[2].y = h->bar[i].v[3].y = 10.0f + h->bar[i].v[0].y;
    }
}

/* 1 when every deployed marshal still has at least one monster: no army slot with a valid marshal and no monsters. */

void hub_draw_options(void)
{
    HubScene* h = &g_hub;
    GXColor color = { 0x80, 0x80, 0x80, 0x00 };
    GXColor sel = { 0x80, 0x80, 0x10, 0x00 };  /* unused: kept for the two .rodata templates the original has */
    GXColor norm = { 0x80, 0x80, 0x80, 0x00 };
    int vol_b;
    int vol_a;
    f32 w0;
    f32 w1;
    f32 w2;
    f32 w3;
    f32 t;

    if (TestBit(h->opt_flags, 14) && !fn_8002CC58(&h->opt_alpha, 0x80, 0x10)) {
        h->opt_flags &= ~0x4000;
    }
    if (TestBit(h->opt_flags, 15) && !fn_8002CBC8(&h->opt_alpha, 0, 0x10)) {
        h->opt_flags &= ~0x8000;
        h->opt_flags &= ~1;
    }
    if (TestBit(h->opt_flags, 1)) {
        h->saved_se_vol = snd_get_vol_a();
        h->saved_bgm_vol = snd_get_vol_b();
        h->saved_stereo = snd_get_stereo();
        h->opt_stereo = 1 - h->saved_stereo;
        h->opt_sub = h->saved_sub = fn_800A6D40();
        h->opt_flags &= ~2;
    }
    if (TestBit(h->opt_flags, 2)) {
        snd_set_vol_a(h->saved_se_vol);
        snd_set_vol_b(h->saved_bgm_vol);
        snd_set_stereo(h->saved_stereo);
        h->opt_stereo = 1 - h->saved_stereo;
        fn_800A6D2C(h->saved_sub);
        h->opt_flags &= ~4;
    }
    vol_b = snd_get_vol_b();
    vol_a = snd_get_vol_a();
    fn_800ACB0C(1, (f32)h->opt_x, (f32)h->opt_y, (f32)h->opt_w, (f32)h->opt_h, h->opt_alpha);
    color.a = h->opt_alpha;
    w0 = fn_8002C6C4(h->opt_x + h->opt_w / 2, h->opt_y + 0x14, 0xC, 0x16, &color, 0xAF);
    if (h->opt_stereo == 0) {
        color.b = 0x10;
    } else {
        color.b = 0x80;
    }
    fn_8002C6C4(h->opt_x + h->opt_w / 4, h->opt_y + 0x34, 5, 0x1A, &color, 0xB0);
    if (h->opt_stereo == 1) {
        color.b = 0x10;
    } else {
        color.b = 0x80;
    }
    fn_8002C6C4(h->opt_x + h->opt_w * 3 / 4, h->opt_y + 0x34, 5, 0x1A, &color, 0xB1);
    color.b = 0x80;
    w1 = fn_8002C6C4(h->opt_x + h->opt_w / 2, h->opt_y + 0x5F, 0xC, 0x16, &color, 0xB2);

    t = 242.0f * ((f32)vol_b / 127.0f);
    h->bar[0].c[0][3] = h->opt_alpha;
    h->bar[0].c[1][3] = h->opt_alpha;
    h->bar[0].c[2][3] = h->opt_alpha;
    h->bar[0].c[3][3] = h->opt_alpha;
    h->bar[0].v[1].x = h->bar[0].v[2].x = h->bar[0].v[0].x + t;
    if (t > 0.0f) {
        fn_8002B388(&h->bar[0], NULL);
    }
    fn_800ACB0C(2, (f32)(h->opt_x + 0x19), (f32)(h->opt_y + 0x7B), 250.0f, 28.0f, h->opt_alpha);
    w2 = fn_8002C6C4(h->opt_x + h->opt_w / 2, h->opt_y + 0xAA, 0xC, 0x16, &color, 0xB3);

    t = 242.0f * ((f32)vol_a / 127.0f);
    h->bar[1].c[0][3] = h->opt_alpha;
    h->bar[1].c[1][3] = h->opt_alpha;
    h->bar[1].c[2][3] = h->opt_alpha;
    h->bar[1].c[3][3] = h->opt_alpha;
    h->bar[1].v[1].x = h->bar[1].v[2].x = h->bar[1].v[0].x + t;
    if (t > 0.0f) {
        fn_8002B388(&h->bar[1], NULL);
    }
    fn_800ACB0C(2, (f32)(h->opt_x + 0x19), (f32)(h->opt_y + 0xC6), 250.0f, 28.0f, h->opt_alpha);
    w3 = fn_8002C6C4(h->opt_x + h->opt_w / 2, h->opt_y + 0xF5, 0xC, 0x16, &color, 0xB4);
    if (h->opt_sub == 0) {
        color.b = 0x10;
    } else {
        color.b = 0x80;
    }
    fn_8002C6C4(h->opt_x + h->opt_w / 4, h->opt_y + 0x115, 5, 0x1A, &color, 0xB5);
    if (h->opt_sub == 1) {
        color.b = 0x10;
    } else {
        color.b = 0x80;
    }
    fn_8002C6C4(h->opt_x + h->opt_w * 3 / 4, h->opt_y + 0x115, 5, 0x1A, &color, 0xB6);
    color.b = 0x80;
    if (h->opt_row == 0) {
        fn_80026D88(1, h->opt_x + h->opt_w / 2 - (int)w0, h->opt_y + 0x14, (int)(2.0f * w0), 0x19, h->opt_alpha);
    } else if (h->opt_row == 1) {
        fn_80026D88(1, h->opt_x + h->opt_w / 2 - (int)w1, h->opt_y + 0x5F, (int)(2.0f * w1), 0x19, h->opt_alpha);
    } else if (h->opt_row == 2) {
        fn_80026D88(1, h->opt_x + h->opt_w / 2 - (int)w2, h->opt_y + 0xAA, (int)(2.0f * w2), 0x19, h->opt_alpha);
    } else {
        fn_80026D88(1, h->opt_x + h->opt_w / 2 - (int)w3, h->opt_y + 0xF5, (int)(2.0f * w3), 0x19, h->opt_alpha);
    }
}

void hub_draw_intro_text(void)
{
    HubScene* h = &g_hub;
    u16 buf[0x28];
    GXColor text = { 0x80, 0x80, 0x80, 0x00 };
    GXColor shadow = { 0x00, 0x00, 0x30, 0x00 };
    int size;
    int n;
    int x;
    int y;

    if (h->timer < 0x3C) {
        fn_8002CC58(&h->text_alpha, 0x80, 8);
    } else if (h->timer >= 0x3C) {
        fn_8002CBC8(&h->text_alpha, 0, 8);
    }
    if (!(fn_800A6DAC() & 2)) {
        if (h->timer == 0x78) {
            h->mode = 0;
            hub_panel[1 - hub_panel_cur].flags |= 0x80000000;
        }
    } else if (h->timer == 0x5A) {
        h->mode = 0;
        hub_panel[1 - hub_panel_cur].flags |= 0x80000000;
    }
    shadow.a = h->text_alpha;
    text.a = h->text_alpha;
    if (h->story == 0) {
        n = fn_800911B8(0x28, buf, h->mission + 0x658);
    } else if (h->story == 1) {
        n = fn_800911B8(0x28, buf, h->mission + 0x66F);
    } else if (h->story == 2) {
        n = fn_800911B8(0x28, buf, h->mission + 0x685);
    }
    if (n > 0x12) {
        size = 0x288 / n;
    } else {
        size = 0x24;
    }
    if (!(fn_800A6DAC() & 2)) {
        y = 0xDE;
        x = (0x280 - n * (size / 2)) / 2;
    } else {
        x = 0x18;
        y = 0x1A4;
    }
    fn_80091810(&shadow, n, buf, (f32)(x + 2), (f32)(y + 2), (f32)size, 36.0f, 0.0f);
    fn_80091810(&text, n, buf, (f32)x, (f32)y, (f32)size, 36.0f, 0.0f);
    h->timer = h->timer + 1;
}

