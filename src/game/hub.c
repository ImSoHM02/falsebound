/*
 * Mission hub scene (SCENE_HUB = 5): the story map between two missions. See
 * include/game/hub.h for the structures and docs/game-structs.md.
 *
 * Build notes (docs/matching-notes.md, "game/hub.c"):
 *  - This unit only matches with `-inline deferred,auto`, which emits the functions
 *    and the data in reverse source order. The functions are therefore written in
 *    reverse address order, and the .bss objects in reverse order of their addresses.
 *  - The `static` helpers (hub_draw_*, hub_init_icons) are inlined into their callers.
 *    The compiler also emits them as functions, and the linker strips those copies.
 *    The copies still matter: they are why the .rodata pool has the unsigned
 *    int-to-float constant and 1.0f ahead of hub_draw_hud's own literals.
 */
#include <stdio.h>
#include <game/card.h>
#include <game/gdiv.h>
#include <game/dvd_file.h>
#include <game/map_types.h>
#include <game/marshal.h>
#include <game/pad.h>
#include <game/text.h>
#include <game/hub.h>
#include <game/asset_path.h>
#include <game/card_data.h>
#include <game/event.h>
#include <game/hud.h>
#include <game/sound_if.h>
#include <game/ui.h>
#include <game/scene.h>
#include <game/game.h>

static void hub_draw_icons(HubScene* hh);
static void hub_draw_bg(HubScene* hh);
static void hub_draw_info(HubScene* hw);
static void hub_init_icons(HubScene* hub);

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

/* Enters the story hub (scene 5). Queues the stage's terrain files and the mission's script (y/s/jNN.lsc of mission +
 * 1) and sets up the picture, icons, panels and windows. On a fresh entry (GameData.flags bit 1 clear) it starts black.
 * After a story's last mission it skips the mission title (mode 0 at once instead of 4). */
void hub_enter(s32 arg)
{
    HubScene* h = &g_hub;
    HubScene* p;
    char name[0x20];

    h->flags = 0;
    h->unk14 = 0;
    h->story = game_get_story();
    h->mission = game_get_mission();
    h->stage = mission_get_stage();
    if ((h->story == 0 && h->mission == 0x16) || (h->story == 1 && h->mission == 0x15)
        || (h->story == 2 && h->mission == 0xA)) {
        h->mode = HUB_MODE_MENU;
    } else {
        h->mode = HUB_MODE_INTRO;
    }
    asset_release(0, 2);
    asset_load(0, 2, 0);
    sprintf(name, "map%003d_map_%003d.dat", h->stage, h->stage);
    dvd_request_queue_simple(DVD_ID_FILE, name, map_get_terrain_file(), -1, NULL, NULL);
    sprintf(name, "map%003dW.dat", h->stage);
    dvd_request_queue_simple(DVD_ID_FILE, name, map_get_world_file(), -1, NULL, NULL);
    if (h->story == 0) {
        sprintf(name, "y%02d.lsc", h->mission + 1);
    } else if (h->story == 1) {
        sprintf(name, "s%02d.lsc", h->mission + 1);
    } else if (h->story == 2) {
        sprintf(name, "j%02d.lsc", h->mission + 1);
    }
    dvd_request_queue_simple(DVD_ID_FILE, name, map_get_script(), -1, hub_on_script_loaded, NULL);
    hub_panel_cur = 0;
    hud_panel_init(&hub_panel[0], 0x1AA, 0xE4, 0x80);
    hud_panel_init(&hub_panel[1], 0x1AA, 0xE4, 0);
    hub_panel[0].flags |= HUD_PANEL_SHOWN;
    if (!(game_get_flags() & GAME_FLAG_HUB_INTRO_DONE)) {
        h->fade.flags = FADE_ACTIVE;
        h->fade.draw_count = 0;
        h->fade.rgb[0] = h->fade.rgb[1] = h->fade.rgb[2] = 0;
        h->fade.alpha = 0x80;
        h->fade.step = 0x10;
    } else {
        snd_play(BGM_MENU);
        h->fade.alpha = 0;
    }
    p = &g_hub;
    hub_init_icons(p);
    ui_frame_set_palette(0, 0, 0x386C, 0xDAFA, 0xFFFF);
    ui_frame_set_palette(1, 0, 0x386C, 0xDAFA, 0xFFFF);
    ui_frame_set_palette(2, 0, 0x386C, 0xDAFA, 0xFFFF);
    ui_font_set_palette(0, 0, 0x800C, 0xFFFF);
    h->bg.flags = HUD_SCREEN;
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
    p->info_draw_count = 0;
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

/* The hub has no 3D pass. */
void hub_draw_3d(void)
{
}

/* Draws the hub every frame: the picture and icons, and the button plates (rebuilt for the mode when flagged). Then
 * the bottom plate shown in the options, the info and options windows, the fade, the mission title (mode 4) and the
 * card screen (mode 1). */
void hub_draw_hud(void)
{
    HubScene* h = &g_hub;
    MissionScript* script = map_get_script(); /* unused, but the calls are in the original code */
    u32 frame = sys_frame_count_get();
    GXColor col = { 0x80, 0x80, 0x80, 0x00 };
    int i;
    HubScene* q; /* separate pointer variables, assigned in the call, give the helpers' parameters */
    HubScene* w; /* the register order the original has */

    h->bg.image = asset_get_image(h->bg.group, h->bg.index, h->bg.sub);
    hub_draw_bg(h);
    hub_draw_icons(q = &g_hub);
    if (TestBit(hub_panel[1 - hub_panel_cur].flags, HUD_PANEL_BIT_SWAP)) {
        s32* pi = hub_panel[0].icon;
        s32* pl = hub_panel[0].len;
        u16* pm = hub_panel[0].msg;
        int idx = 1 - hub_panel_cur;
        for (i = 0; i < 6; i++) {
            *(s32*)((u8*)pi + idx * 0x58 + i * 4) = 0;
            *(s32*)((u8*)pl + idx * 0x58 + i * 4) = 0;
            *(u16*)((u8*)pm + idx * 0x58 + i * 2) = 0;
        }
        if (h->mode == HUB_MODE_OPTIONS) {
            hud_panel_set_row(&hub_panel[idx], 1, 0, 0xAA);
            if (hub_panel[0].len[1] == hub_panel[1].len[1] && hub_panel[0].icon[1] == hub_panel[1].icon[1]
                && hub_panel[0].msg[1] == hub_panel[1].msg[1]) {
                hub_panel[0].flags |= HUD_PANEL_ROW_LIT(1);
                hub_panel[1].flags |= HUD_PANEL_ROW_LIT(1);
            }
            hud_panel_set_row(&hub_panel[1 - hub_panel_cur], 3, 1, 0xA9);
            if (hub_panel[0].len[3] == hub_panel[1].len[3] && hub_panel[0].icon[3] == hub_panel[1].icon[3]
                && hub_panel[0].msg[3] == hub_panel[1].msg[3]) {
                hub_panel[0].flags |= HUD_PANEL_ROW_LIT(3);
                hub_panel[1].flags |= HUD_PANEL_ROW_LIT(3);
            }
        } else if (h->mode != HUB_MODE_SAVE && h->mode != HUB_MODE_INTRO) {
            if (game_get_flags() & GAME_FLAG_HUB_INTRO_DONE) {
                hud_panel_set_row(&hub_panel[1 - hub_panel_cur], 0, 0, 0xAB);
                if (hub_panel[0].len[0] == hub_panel[1].len[0] && hub_panel[0].icon[0] == hub_panel[1].icon[0]
                    && hub_panel[0].msg[0] == hub_panel[1].msg[0]) {
                    hub_panel[0].flags |= HUD_PANEL_ROW_LIT(0);
                    hub_panel[1].flags |= HUD_PANEL_ROW_LIT(0);
                }
                hud_panel_set_row(&hub_panel[1 - hub_panel_cur], 1, 3, 0xAC);
                if (hub_panel[0].len[1] == hub_panel[1].len[1] && hub_panel[0].icon[1] == hub_panel[1].icon[1]
                    && hub_panel[0].msg[1] == hub_panel[1].msg[1]) {
                    hub_panel[0].flags |= HUD_PANEL_ROW_LIT(1);
                    hub_panel[1].flags |= HUD_PANEL_ROW_LIT(1);
                }
                hud_panel_set_row(&hub_panel[1 - hub_panel_cur], 2, 4, 0xAD);
                if (hub_panel[0].len[2] == hub_panel[1].len[2] && hub_panel[0].icon[2] == hub_panel[1].icon[2]
                    && hub_panel[0].msg[2] == hub_panel[1].msg[2]) {
                    hub_panel[0].flags |= HUD_PANEL_ROW_LIT(2);
                    hub_panel[1].flags |= HUD_PANEL_ROW_LIT(2);
                }
                hud_panel_set_row(&hub_panel[1 - hub_panel_cur], 4, 0xA, 0xAE);
                if (hub_panel[0].len[4] == hub_panel[1].len[4] && hub_panel[0].icon[4] == hub_panel[1].icon[4]
                    && hub_panel[0].msg[4] == hub_panel[1].msg[4]) {
                    hub_panel[0].flags |= HUD_PANEL_ROW_LIT(4);
                    hub_panel[1].flags |= HUD_PANEL_ROW_LIT(4);
                }
            }
        }
        hub_panel_cur = 1 - hub_panel_cur;
        ((HudPanel*)((u8*)hub_panel + hub_panel_cur * 0x58))->flags &= 0x7FFFFFFF;
        ((HudPanel*)((u8*)hub_panel + hub_panel_cur * 0x58))->flags |= 1;
    }
    if (!step_up_u8(&hub_panel[hub_panel_cur].alpha, 0x80, 0x10)) {
        hub_panel[hub_panel_cur].flags &= ~HUD_PANEL_ROW_LIT(0);
        hub_panel[hub_panel_cur].flags &= ~HUD_PANEL_ROW_LIT(1);
        hub_panel[hub_panel_cur].flags &= ~HUD_PANEL_ROW_LIT(2);
        hub_panel[hub_panel_cur].flags &= ~HUD_PANEL_ROW_LIT(3);
        hub_panel[hub_panel_cur].flags &= ~HUD_PANEL_ROW_LIT(4);
        hub_panel[hub_panel_cur].flags &= ~HUD_PANEL_ROW_LIT(5);
    }
    if (!step_down_u8(&hub_panel[1 - hub_panel_cur].alpha, 0, 0x10)) {
        hub_panel[1 - hub_panel_cur].flags &= ~HUD_PANEL_ROW_LIT(0);
        hub_panel[1 - hub_panel_cur].flags &= ~HUD_PANEL_ROW_LIT(1);
        hub_panel[1 - hub_panel_cur].flags &= ~HUD_PANEL_ROW_LIT(2);
        hub_panel[1 - hub_panel_cur].flags &= ~HUD_PANEL_ROW_LIT(3);
        hub_panel[1 - hub_panel_cur].flags &= ~HUD_PANEL_ROW_LIT(4);
        hub_panel[1 - hub_panel_cur].flags &= ~HUD_PANEL_ROW_LIT(5);
        hub_panel[1 - hub_panel_cur].flags &= ~HUD_PANEL_SHOWN;
    }
    if (TestBit(hub_panel[1 - hub_panel_cur].flags, HUD_PANEL_BIT_SHOWN)) {
        hud_panel_draw(&hub_panel[1 - hub_panel_cur]);
    }
    if (TestBit(hub_panel[hub_panel_cur].flags, HUD_PANEL_BIT_SHOWN)) {
        hud_panel_draw(&hub_panel[hub_panel_cur]);
    }
    ui_draw_frame_alpha(1, 410.0f, 416.0f, 146.0f, 48.0f, h->ui_alpha);
    col.a = h->ui_alpha;
    hud_draw_msg_centered(0x1F6, 0x1A8, 3, 0x1E, &col, 0xA8);
    ui_draw_icon_alpha(8, 434.0f, 440.0f, 32.0f, 32.0f, h->ui_alpha);
    if (h->mode == HUB_MODE_OPTIONS) {
        step_up_u8(&h->ui_alpha, 0x80, 0x10);
    } else {
        step_down_u8(&h->ui_alpha, 0, 0x10);
    }
    if (TestBit(h->info_flags, HUBWIN_BIT_ACTIVE)) {
        hub_draw_info(w = &g_hub);
    }
    if (TestBit(h->opt_flags, HUBWIN_BIT_ACTIVE)) {
        hub_draw_options();
    }
    if (TestBit(h->fade.flags, FADE_BIT_ACTIVE)) {
        hud_draw_fade(&h->fade);
    }
    if (h->mode == HUB_MODE_INTRO) {
        hub_draw_intro_text();
    }
    if (h->mode == HUB_MODE_SAVE) {
        card_screen_draw();
    }
}

/* The info window (message 0x583 in a frame): fades in and out and draws itself. */
static void hub_draw_info(HubScene* hw)
{
    GXColor icol = { 0x80, 0x80, 0x80, 0x00 };

    if (TestBit(hw->info_flags, HUBWIN_BIT_OPENING) && !step_up_u8(&hw->info_alpha, 0x80, 0x10)) {
        hw->info_flags &= ~HUBWIN_OPENING;
    }
    if (TestBit(hw->info_flags, HUBWIN_BIT_CLOSING) && !step_down_u8(&hw->info_alpha, 0, 0x10)) {
        hw->info_flags &= ~HUBWIN_CLOSING;
        hw->info_flags &= ~HUBWIN_ACTIVE;
    }
    ui_draw_frame_alpha(1, (f32)hw->info_x, (f32)hw->info_y, (f32)hw->info_w, (f32)hw->info_h, hw->info_alpha);
    icol.a = hw->info_alpha;
    icol.b = 0x10;
    hud_draw_msg_wrapped(hw->info_x + 8, hw->info_y + 8, 3, 0x11, 0x18, &icol, 0x5C5);
}

/* Draws the background picture. */
static void hub_draw_bg(HubScene* hh)
{
    hud_draw_sprite(&hh->bg);
}

/* Clears the icon mask and sets up the sprite the location icons are drawn with. */
static void hub_init_icons(HubScene* hub)
{
    hub->unk74 = 0;
    hub->unk78 = 0;
    hub->icon_mask = 0;
    hub->blink = 0;
    hub->icon.flags = HUD_SCREEN;
    hub->icon.draw_count = 0;
    hub->icon.blend = 0;
    hub->icon.group = 0;
    hub->icon.index = 2;
    hub->icon.sub = 1;
    hub->icon.u0 = 0.0f;
    hub->icon.v0 = 0.0f;
    hub->icon.u1 = 1.0f;
    hub->icon.v1 = 1.0f;
    hub->icon.color[0] = 0x10;
    hub->icon.color[1] = 0x80;
    hub->icon.color[2] = 0x10;
    hub->icon.color[3] = 0x40;
}

/* Pulses the location icons and draws the ones the story has switched on. */
static void hub_draw_icons(HubScene* hh)
{
    HubIcon* ic;
    int i;

    if (sys_frame_count_get() % 30 < 15) {
        step_down_u8(&hh->blink, 0, 8);
    } else {
        step_up_u8(&hh->blink, 0x40, 8);
    }
    hh->icon.color[3] = hh->blink;
    ic = g_hub_icons;
    i = 0;
    for (; i < HUB_ICON_COUNT; i++, ic++) {
        if (TestBit(hh->icon_mask, i)) {
            TplDescriptor* img = asset_get_image(0, 2, ic->image);
            f32 fw;
            f32 fh;
            hh->icon.image = img;
            fw = (f32)img->image->width;
            fh = (f32)img->image->height;
            hh->icon.x = -320.0f + (f32)ic->x;
            hh->icon.y = -240.0f + (f32)ic->y;
            hh->icon.w = fw;
            hh->icon.h = fh;
            hud_draw_sprite(&hh->icon);
        }
    }
}

/* The hub's update, every frame. Carries out a requested scene change (title, card menu, the mission's map). Then by
 * mode: the options (2), the card save screen (1), the ending event (9) or the unused mode 7 event. Otherwise it runs
 * the story script until a command yields, then the menu input. */
void hub_update(void)
{
    HubScene* h = &g_hub;

    if (TestBit(h->flags, HUBBIT_TO_TITLE)) {
        dbg_var_set(DBG_VAR_TITLE_ARG, 1);
        scene_request_replace(SCENE_TITLE, 0);
        h->flags &= ~HUBFLAG_TO_TITLE;
        return;
    }
    if (TestBit(h->flags, HUBBIT_OPEN_CARDS)) {
        dbg_var_set(DBG_VAR_CARD_MENU_ARG, 0);
        scene_request_push(SCENE_CARD_MENU_A, 0);
        h->flags &= ~HUBFLAG_OPEN_CARDS;
        return;
    }
    if (TestBit(h->flags, HUBBIT_START_MISSION)) {
        snd_play(BGM_FADE_TRACK);
        dbg_var_set(DBG_VAR_STAGE, h->stage);
        mission_setup_player();
        mission_setup_enemy();
        scene_request_push(SCENE_MAP, 0);
        h->flags &= ~HUBFLAG_START_MISSION;
        g_hub_script.pc++;
        return;
    }
    if (h->mode == HUB_MODE_OPTIONS) {
        hub_update_menu();
    } else if (h->mode == HUB_MODE_SAVE) {
        int card_res;
        if (TestBit(h->flags, HUBBIT_SAVE_A)) {
            card_screen_start(3);
            h->flags &= ~HUBFLAG_SAVE_A;
        }
        if (TestBit(h->flags, HUBBIT_SAVE_B)) {
            card_screen_start(4);
            h->flags &= ~HUBFLAG_SAVE_B;
        }
        card_res = card_screen_step();
        if (card_res >= 4 || card_res < 2) {
            return;
        }
        if (TestBit(h->flags, HUBBIT_ENDING)) {
            h->mode = HUB_MODE_ENDING;
        } else {
            hub_panel[1 - hub_panel_cur].flags |= HUD_PANEL_SWAP;
            h->mode = HUB_MODE_MENU;
        }
    } else if (h->mode == HUB_MODE_ENDING) {
        if (!(game_get_flags() & GAME_FLAG_WAITING)) {
            switch (h->story) {
            case 0:
                evt_start_id(0x04C63AA0);
                break;
            case 1:
                evt_start_id(0x04C63AAA);
                break;
            case 2:
                evt_start_id(0x04C63AB4);
                break;
            }
            game_set_flags(game_get_flags() | GAME_FLAG_WAITING);
        }
        if (evt_is_running() == 0) {
            h->flags |= HUBFLAG_TO_TITLE;
            game_set_flags(game_get_flags() & ~GAME_FLAG_WAITING);
        }
    } else if (h->mode == HUB_MODE_INTRO) {
    } else if (h->mode == HUB_MODE_MOVIE) {
        if (!(game_get_flags() & GAME_FLAG_WAITING)) {
            evt_start_id(0x04A19BA0);
            game_set_flags(game_get_flags() | GAME_FLAG_WAITING);
        }
        if (evt_is_running() == 0) {
            h->flags |= HUBFLAG_TO_TITLE;
            game_set_flags(game_get_flags() & ~GAME_FLAG_WAITING);
        }
    } else {
        game_set_flags(game_get_flags() & ~GAME_FLAG_YIELD);
        while (!(game_get_flags() & GAME_FLAG_YIELD)) {
            hub_script_step();
        }
        hub_update_menu();
    }
}

/* Releases the hub's picture set. */
void hub_exit(void)
{
    asset_release(0, 2);
}

/* The mission script context shared by the hub and the map interpreters. */
HubScript* hub_get_script(void)
{
    return &g_hub_script;
}

/* Called when the mission script has loaded: converts the two entry words to command indices. Starts the script at
 * command 0 on a fresh entry, or at entry_a (the hub's resume point) when GameData.flags bit 1 is set. */
void hub_on_script_loaded(DvdRequest* req, int ok)
{
    MissionScript* script;

    script = map_get_script();
    if (ok == 1) {
        g_hub_script.entry_a = map_script_offset_to_index(script->resume_cmd);
        g_hub_script.entry_b = map_script_offset_to_index(script->start_cmd);
        if (!(game_get_flags() & GAME_FLAG_HUB_INTRO_DONE)) {
            g_hub_script.pc = 0;
            g_hub_script.mode = SCRIPT_MODE_START;
            g_hub_script.sp = 0;
            g_hub_script.cmd = (HubCmd*) map_script_cmd(0);
            game_set_flags(game_get_flags() | GAME_FLAG_SCRIPT_STARTED);
        } else {
            g_hub_script.mode = SCRIPT_MODE_HUB;
            g_hub_script.pc = g_hub_script.entry_a;
            g_hub_script.sp = 0;
            g_hub_script.cmd = (HubCmd*) map_script_cmd(g_hub_script.pc);
            hub_panel[1 - hub_panel_cur].flags |= HUD_PANEL_SWAP;
        }
    }
}

/*
 * One step of the story script interpreter. GameData.flags (game_get_flags / game_set_flags) are
 * used as the interpreter's own state. Bit 7 (0x80): a command is in progress. Bit 10 (0x400):
 * the interpreter yields for this frame (hub_update loops until it is set).
 */
void hub_script_step(void)
{
    HubScene* h = &g_hub;
    int op;
    int story;
    int mission;

    op = map_script_fetch((MapScriptCtx*) &g_hub_script);
    dbg_format_flags(0x19, 0xC, game_get_flags());
    g_hub.flags2 &= ~1;
    switch (op) {
    case SCRIPT_FETCH_MARKER: /* block marker (kind 0x4C): the script mode becomes w[0] (always here; the map's copy
                                 only below mode 4) */
        g_hub_script.mode = g_hub_script.cmd->arg.w[0];
        g_hub_script.pc++;
        break;
    case SCRIPT_OP_CUTSCENE: { /* run event script w[0] * 10000 + w[1] (category, number) and wait for it to end */
        HubCmd* cmd = g_hub_script.cmd;
        if (!(game_get_flags() & GAME_FLAG_WAITING)) {
            evt_start_id(cmd->arg.w[1] + cmd->arg.w[0] * 0x2710);
            game_set_flags(game_get_flags() | GAME_FLAG_WAITING);
        }
        if (evt_is_running() == 0) {
            g_hub_script.pc++;
            game_set_flags(game_get_flags() & ~GAME_FLAG_WAITING);
        } else {
            game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
        }
        break;
    }
    case SCRIPT_OP_FADE_BLACK: { /* b[0] 0: fade to black, 1: fade back in; b[1] frames (step 0x80 / b[1]) */
        HubCmd* cmd = g_hub_script.cmd;
        if (!(game_get_flags() & GAME_FLAG_WAITING)) {
            h->fade.rgb[0] = h->fade.rgb[1] = h->fade.rgb[2] = 0;
            h->fade.step = GAME_DIV(0x80, cmd->arg.b[1]);
            if (cmd->arg.b[0] == 0) {
                h->fade.flags |= FADE_ACTIVE;
                h->fade.flags |= FADE_OUT;
            } else {
                h->fade.flags |= FADE_IN;
            }
            game_set_flags(game_get_flags() | GAME_FLAG_WAITING);
        } else if ((cmd->arg.b[0] == 0 && h->fade.alpha == 0x80) || (cmd->arg.b[0] == 1 && h->fade.alpha == 0)) {
            game_set_flags(game_get_flags() & ~GAME_FLAG_WAITING);
            g_hub_script.pc++;
        }
        game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
        break;
    }
    case SCRIPT_OP_FADE_WHITE: { /* the same fade to white */
        HubCmd* cmd = g_hub_script.cmd;
        if (!(game_get_flags() & GAME_FLAG_WAITING)) {
            h->fade.rgb[0] = h->fade.rgb[1] = h->fade.rgb[2] = 0x80;
            h->fade.step = GAME_DIV(0x80, cmd->arg.b[1]);
            if (cmd->arg.b[0] == 0) {
                h->fade.flags |= FADE_ACTIVE;
                h->fade.flags |= FADE_OUT;
            } else {
                h->fade.flags |= FADE_IN;
            }
            game_set_flags(game_get_flags() | GAME_FLAG_WAITING);
        } else if ((cmd->arg.b[0] == 0 && h->fade.alpha == 0x80) || (cmd->arg.b[0] == 1 && h->fade.alpha == 0)) {
            game_set_flags(game_get_flags() & ~GAME_FLAG_WAITING);
            g_hub_script.pc++;
        }
        game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
        break;
    }
    case SCRIPT_OP_DIALOGUE: { /* dialogue: window b[2], message w[0] (0xFFFF none), portrait group b[3] (0 marshal, 1
                                  monster), portrait w[2]; waits */
        HubCmd* cmd = g_hub_script.cmd;
        int kind;
        if (!(game_get_flags() & GAME_FLAG_WAITING)) {
            if (cmd->arg.b[3] == 0) {
                kind = 5;
            } else if (cmd->arg.b[3] == 1) {
                kind = 1;
            }
            evt_talk(cmd->arg.b[2], cmd->arg.w[0], kind, cmd->arg.w[2], 1);
            game_set_flags(game_get_flags() | GAME_FLAG_WAITING);
        }
        if ((cmd->arg.w[0] == 0xFFFF && evt_window_busy(-1) == 0) || (cmd->arg.w[0] != 0xFFFF && evt_portrait_selected() == 0)) {
            g_hub_script.pc++;
            game_set_flags(game_get_flags() & ~GAME_FLAG_WAITING);
        } else {
            game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
        }
        break;
    }
    case SCRIPT_OP_WAIT: { /* w[0] == 0: wait for the loading to finish, else wait w[0] frames */
        HubCmd* cmd = g_hub_script.cmd;
        if (cmd->arg.w[0] == 0) {
            if (dvd_request_find(DVD_CAT_ASSET, 1) == 0) {
                g_hub_script.pc++;
            }
        } else {
            if (!(game_get_flags() & GAME_FLAG_WAITING)) {
                game_set_flags(game_get_flags() | GAME_FLAG_WAITING);
                g_hub_script.wait = cmd->arg.w[0];
            }
            if (g_hub_script.wait != 0) {
                g_hub_script.wait--;
            } else {
                game_set_flags(game_get_flags() & ~GAME_FLAG_WAITING);
                g_hub_script.pc++;
            }
        }
        game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
        break;
    }
    case SCRIPT_OP_GOTO: /* jump to the command at offset w[0] */
        g_hub_script.pc = map_script_offset_to_index(g_hub_script.cmd->arg.w[0]);
        break;
    case SCRIPT_OP_SET_FLAG: /* script flag b[0] = b[1] */
        g_hub_script.flag[g_hub_script.cmd->arg.b[0]] = g_hub_script.cmd->arg.b[1];
        g_hub_script.pc++;
        break;
    case SCRIPT_OP_RETURN: /* return from a subroutine */
        if (g_hub_script.sp != 0) {
            g_hub_script.sp--;
        }
        g_hub_script.pc = map_script_offset_to_index(g_hub_script.stack[g_hub_script.sp]);
        break;
    case SCRIPT_OP_RETURN_ALL: /* restart at the first return-stack entry */
        g_hub_script.sp = 0;
        g_hub_script.pc = map_script_offset_to_index(g_hub_script.stack[g_hub_script.sp]);
        break;
    case SCRIPT_OP_GIVE: { /* b[2] 0: monster w[0] at level b[3] (owned and seen; no popup here), 1: skill card w[0],
                              else: the story's start unit w[0] */
        HubCmd* cmd = g_hub_script.cmd;
        if (cmd->arg.b[2] == 0) {
            roster_init_from_def(cmd->arg.b[3], monster_def_get(cmd->arg.w[0]), roster_get(0, cmd->arg.w[0]));
            monster_set_owned(0, cmd->arg.w[0], 1);
        } else if (cmd->arg.b[2] == 1) {
            skill_card_add(cmd->arg.w[0]);
        } else {
            start_unit_give(cmd->arg.w[0]);
        }
        g_hub_script.pc++;
        break;
    }
    case SCRIPT_OP_REMOVE: { /* b[0] 0: take marshal b[1] out of the army and lock it; else take monster b[1] out of
                                every formation and clear its owned flag */
        HubCmd* cmd = g_hub_script.cmd;
        int i;
        Formation* f;
        if (cmd->arg.b[0] == 0) {
            marshal_set_army_slot(0, cmd->arg.b[1], 8);
            marshal_set_unlocked(0, cmd->arg.b[1], 0);
        } else {
            for (i = 0; i < 10; i++) {
                f = formation_get(0, i);
                if (f->monster[0] == MON_SCRIPT_ID(cmd, 3, cmd->arg.b[1])) {
                    f->monster[0] = MONSTER_NONE;
                }
                if (f->monster[1] == MON_SCRIPT_ID(cmd, 3, cmd->arg.b[1])) {
                    f->monster[1] = MONSTER_NONE;
                }
                if (f->monster[2] == MON_SCRIPT_ID(cmd, 3, cmd->arg.b[1])) {
                    f->monster[2] = MONSTER_NONE;
                }
            }
            roster_set_formation(0, MON_SCRIPT_ID(cmd, 3, cmd->arg.b[1]), 10);
            monster_set_owned(0, MON_SCRIPT_ID(cmd, 3, cmd->arg.b[1]), 0);
        }
        g_hub_script.pc++;
        break;
    }
    case SCRIPT_OP_ICON_SHOW: /* show location icon b[0] (the map interpreter does not handle 37/38) */
        h->icon_mask |= 1 << g_hub_script.cmd->arg.b[0];
        g_hub_script.pc++;
        break;
    case SCRIPT_OP_ICON_HIDE: /* hide location icon b[0] */
        h->icon_mask &= ~(1 << g_hub_script.cmd->arg.b[0]);
        g_hub_script.pc++;
        break;
    case SCRIPT_OP_SCENE: /* b[0] nonzero starts the dialogue host (event script -1, which evt_talk needs), 0 stops
                             it */
        if (g_hub_script.cmd->arg.b[0] != 0) {
            evt_start(-1);
        } else {
            evt_stop();
        }
        g_hub_script.pc++;
        break;
    case SCRIPT_OP_LOAD_PICTURE: { /* b[2] 0: load marshal portrait w[0], else the card picture of monster w[0] */
        HubCmd* cmd = g_hub_script.cmd;
        if (cmd->arg.b[2] == 0) {
            asset_load(5, cmd->arg.w[0], cmd->arg.w[0]);
        } else {
            asset_load(1, cmd->arg.w[0], monster_card_number(cmd->arg.w[0]));
        }
        g_hub_script.pc++;
        break;
    }
    case SCRIPT_OP_SOUND: /* play sound w[0] */
        snd_play(g_hub_script.cmd->arg.w[0]);
        g_hub_script.pc++;
        break;
    case SCRIPT_FETCH_SKIP: /* skip record that ends a section: after the last mission of a story save and play the
                               ending, else open the card menu once */
        story = game_get_story();
        mission = game_get_mission();
        if ((story == 0 && mission == 0x16) || (story == 1 && mission == 0x15) || (story == 2 && mission == 0xA)) {
            if (g_hub_script.mode == SCRIPT_MODE_HUB) {
                h->mode = HUB_MODE_SAVE;
                game_set_story_clear((1 << story) | game_get_story_clear());
                h->flags |= HUBFLAG_SAVE_B;
                h->flags |= HUBFLAG_ENDING;
                game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
                return;
            }
            g_hub_script.pc++;
        } else if (g_hub_script.mode == SCRIPT_MODE_HUB) {
            if (!(game_get_flags() & GAME_FLAG_CARDS_OPENED)) {
                game_set_flags(game_get_flags() | GAME_FLAG_CARDS_OPENED);
                h->flags |= HUBFLAG_OPEN_CARDS;
            }
            if (!(game_get_flags() & GAME_FLAG_HUB_INTRO_DONE)) {
                game_set_flags(game_get_flags() | GAME_FLAG_HUB_INTRO_DONE);
                game_set_flags(game_get_flags() | GAME_FLAG_WAITING);
                g_hub_script.wait = 10;
            }
            if (game_get_flags() & GAME_FLAG_WAITING) {
                if (g_hub_script.wait != 0) {
                    g_hub_script.wait--;
                } else {
                    game_set_flags(game_get_flags() & ~GAME_FLAG_WAITING);
                }
            }
        } else {
            g_hub_script.pc++;
        }
        game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
        break;
    case SCRIPT_OP_SET_FACILITIES: /* map-only opcodes and unknown ones only yield */
    default:
        game_set_flags(game_get_flags() | GAME_FLAG_YIELD);
        break;
    }
}

/* 1 when every deployed marshal still has at least one monster: no army slot with a valid marshal and no monsters. */
static inline int hub_army_ready(void)
{
    int i;
    ArmySlot* slot;
    Formation* f;

    for (i = 0; i < 8; i++) {
        slot = army_slot_get(0, i);
        if (slot != NULL) {
            f = formation_get(slot->id >> 4, slot->id & 0xF);
            if (f != NULL && f->marshal < MARSHAL_COUNT && slot->monster[0].id == MONSTER_NONE
                && slot->monster[1].id == MONSTER_NONE && slot->monster[2].id == MONSTER_NONE) {
                return 0;
            }
        }
    }
    return 1;
}

/* The hub menu's input on controller 1. Mode 0, once the intro has passed (GameData.flags bit 1): A opens the card
 * menu or closes the info window, Y the options, Z the save screen. START starts the mission; it is refused with the
 * info window when a marshal has no monsters. In mode 2 the options: up and down pick a row, left and right change it,
 * A keeps it and B restores the saved values. */
void hub_update_menu(void)
{
    HubScene* h = &g_hub;

    if (h->mode == HUB_MODE_MENU && (game_get_flags() & GAME_FLAG_HUB_INTRO_DONE) && !(game_get_flags() & GAME_FLAG_WAITING)) {
        if (game_pad_query(0, PAD_Q_TRIGGER, PAD_BUTTON_A)) {
            if (TestBit(h->info_flags, HUBWIN_BIT_ACTIVE)) {
                snd_play(SE_PAGE);
                h->info_flags |= HUBWIN_CLOSING;
            } else {
                snd_play(SE_DECIDE);
                h->flags |= HUBFLAG_OPEN_CARDS;
            }
        }
        if (game_pad_query(0, PAD_Q_TRIGGER, PAD_BUTTON_Y) && !TestBit(h->info_flags, HUBWIN_BIT_ACTIVE)) {
            snd_play(SE_DECIDE);
            h->mode = HUB_MODE_OPTIONS;
            h->opt_flags |= HUBWIN_ACTIVE;
            h->opt_flags &= ~HUBWIN_CLOSING;
            h->opt_flags |= HUBWIN_OPENING;
            h->opt_flags |= HUBWIN_OPEN_SOUND;
            hub_panel[1 - hub_panel_cur].flags |= HUD_PANEL_SWAP;
        }
        if (game_pad_query(0, PAD_Q_TRIGGER, PAD_TRIGGER_Z) && !TestBit(h->info_flags, HUBWIN_BIT_ACTIVE)) {
            snd_play(SE_DECIDE);
            h->mode = HUB_MODE_SAVE;
            h->flags |= HUBFLAG_SAVE_A;
            hub_panel[1 - hub_panel_cur].flags |= HUD_PANEL_SWAP;
        }
        if (game_pad_query(0, PAD_Q_TRIGGER, PAD_BUTTON_START)) {
            if (hub_army_ready()) {
                snd_play(SE_DECIDE);
                h->flags |= HUBFLAG_START_MISSION;
            } else {
                snd_play(SE_ERROR);
                h->info_flags |= HUBWIN_ACTIVE;
                h->info_flags &= ~HUBWIN_CLOSING;
                h->info_flags |= HUBWIN_OPENING;
            }
        }
    }
    if (h->mode == HUB_MODE_OPTIONS) {
        if (game_pad_query(0, PAD_Q_REPEAT, PAD_BUTTON_UP)) {
            snd_play(SE_CURSOR);
            h->opt_row--;
            if (h->opt_row == 0xFF) {
                h->opt_row = 3;
            }
        }
        if (game_pad_query(0, PAD_Q_REPEAT, PAD_BUTTON_DOWN)) {
            snd_play(SE_CURSOR);
            h->opt_row++;
            if (h->opt_row == 4) {
                h->opt_row = 0;
            }
        }
        if (game_pad_query(0, PAD_Q_REPEAT, PAD_BUTTON_LEFT)) {
            int vol;
            snd_play(SE_CURSOR);
            if (h->opt_row == 0) {
                h->opt_stereo--;
                if (h->opt_stereo == 0xFF) {
                    h->opt_stereo = 1;
                }
                snd_set_stereo(1 - h->opt_stereo);
            } else if (h->opt_row == 3) {
                h->opt_swap_off--;
                if (h->opt_swap_off == 0xFF) {
                    h->opt_swap_off = 1;
                }
                game_set_swap_off(h->opt_swap_off);
            } else if (h->opt_row == 1) {
                vol = snd_get_vol_b();
                if (vol != 0) {
                    snd_set_vol_b(vol - 1);
                }
            } else {
                vol = snd_get_vol_a();
                if (vol != 0) {
                    snd_set_vol_a(vol - 1);
                }
            }
        }
        if (game_pad_query(0, PAD_Q_REPEAT, PAD_BUTTON_RIGHT)) {
            int vol;
            snd_play(SE_CURSOR);
            if (h->opt_row == 0) {
                h->opt_stereo++;
                if (h->opt_stereo == 2) {
                    h->opt_stereo = 0;
                }
                snd_set_stereo(1 - h->opt_stereo);
            } else if (h->opt_row == 3) {
                h->opt_swap_off++;
                if (h->opt_swap_off == 2) {
                    h->opt_swap_off = 0;
                }
                game_set_swap_off(h->opt_swap_off);
            } else if (h->opt_row == 1) {
                vol = snd_get_vol_b();
                if (vol < 0x7F) {
                    snd_set_vol_b(vol + 1);
                }
            } else {
                vol = snd_get_vol_a();
                if (vol < 0x7F) {
                    snd_set_vol_a(vol + 1);
                }
            }
        }
        if (game_pad_query(0, PAD_Q_TRIGGER, PAD_BUTTON_A)) {
            snd_play(SE_DECIDE);
            h->mode = HUB_MODE_MENU;
            h->opt_flags |= HUBWIN_CLOSING;
            h->opt_flags &= ~HUBWIN_OPENING;
            hub_panel[1 - hub_panel_cur].flags |= HUD_PANEL_SWAP;
        }
        if (game_pad_query(0, PAD_Q_TRIGGER, PAD_BUTTON_B)) {
            snd_play(SE_CANCEL);
            h->mode = HUB_MODE_MENU;
            h->opt_flags |= HUBWIN_CLOSING;
            h->opt_flags &= ~HUBWIN_OPENING;
            hub_panel[1 - hub_panel_cur].flags |= HUD_PANEL_SWAP;
            h->opt_flags |= HUBWIN_CANCEL_SOUND;
        }
    }
}

/* Sets up the options window (closed) and its two volume bars at hub entry. */
void hub_init_options(void)
{
    HubScene* h = &g_hub;
    int i;

    h->opt_flags = 0;
    h->opt_draw_count = 0;
    h->opt_row = 0;
    h->opt_stereo = 0;
    h->opt_alpha = 0;
    h->opt_x = 0x6E;
    h->opt_w = 0x12C;
    h->opt_y = 0x4E;
    h->opt_h = 0x145;
    h->opt_swap_off = 0;
    for (i = 0; i < 2; i++) {
        h->bar[i].flags = HUD_SCREEN | HUD_BAR_MIRROR;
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

/* Draws the options window: stereo or mono, the two volume bars, SWAP MODE (ON or OFF, GameData.swap_off) and
 * the row cursor. Saves the settings when it opens and puts them back when B cancels. */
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
    f32 bar_w;

    if (TestBit(h->opt_flags, HUBWIN_BIT_OPENING) && !step_up_u8(&h->opt_alpha, 0x80, 0x10)) {
        h->opt_flags &= ~HUBWIN_OPENING;
    }
    if (TestBit(h->opt_flags, HUBWIN_BIT_CLOSING) && !step_down_u8(&h->opt_alpha, 0, 0x10)) {
        h->opt_flags &= ~HUBWIN_CLOSING;
        h->opt_flags &= ~HUBWIN_ACTIVE;
    }
    if (TestBit(h->opt_flags, HUBWIN_BIT_OPEN_SOUND)) {
        h->saved_se_vol = snd_get_vol_a();
        h->saved_bgm_vol = snd_get_vol_b();
        h->saved_stereo = snd_get_stereo();
        h->opt_stereo = 1 - h->saved_stereo;
        h->opt_swap_off = h->saved_swap_off = game_get_swap_off();
        h->opt_flags &= ~HUBWIN_OPEN_SOUND;
    }
    if (TestBit(h->opt_flags, HUBWIN_BIT_CANCEL_SOUND)) {
        snd_set_vol_a(h->saved_se_vol);
        snd_set_vol_b(h->saved_bgm_vol);
        snd_set_stereo(h->saved_stereo);
        h->opt_stereo = 1 - h->saved_stereo;
        game_set_swap_off(h->saved_swap_off);
        h->opt_flags &= ~HUBWIN_CANCEL_SOUND;
    }
    vol_b = snd_get_vol_b();
    vol_a = snd_get_vol_a();
    ui_draw_frame_alpha(1, (f32)h->opt_x, (f32)h->opt_y, (f32)h->opt_w, (f32)h->opt_h, h->opt_alpha);
    color.a = h->opt_alpha;
    w0 = hud_draw_msg_centered(h->opt_x + h->opt_w / 2, h->opt_y + 0x14, 0xC, 0x16, &color, 0xAF);
    if (h->opt_stereo == 0) {
        color.b = 0x10;
    } else {
        color.b = 0x80;
    }
    hud_draw_msg_centered(h->opt_x + h->opt_w / 4, h->opt_y + 0x34, 5, 0x1A, &color, 0xB0);
    if (h->opt_stereo == 1) {
        color.b = 0x10;
    } else {
        color.b = 0x80;
    }
    hud_draw_msg_centered(h->opt_x + h->opt_w * 3 / 4, h->opt_y + 0x34, 5, 0x1A, &color, 0xB1);
    color.b = 0x80;
    w1 = hud_draw_msg_centered(h->opt_x + h->opt_w / 2, h->opt_y + 0x5F, 0xC, 0x16, &color, 0xB2);

    bar_w = 242.0f * ((f32)vol_b / 127.0f);
    h->bar[0].c[0][3] = h->opt_alpha;
    h->bar[0].c[1][3] = h->opt_alpha;
    h->bar[0].c[2][3] = h->opt_alpha;
    h->bar[0].c[3][3] = h->opt_alpha;
    h->bar[0].v[1].x = h->bar[0].v[2].x = h->bar[0].v[0].x + bar_w;
    if (bar_w > 0.0f) {
        hud_draw_bar(&h->bar[0], NULL);
    }
    ui_draw_frame_alpha(2, (f32)(h->opt_x + 0x19), (f32)(h->opt_y + 0x7B), 250.0f, 28.0f, h->opt_alpha);
    w2 = hud_draw_msg_centered(h->opt_x + h->opt_w / 2, h->opt_y + 0xAA, 0xC, 0x16, &color, 0xB3);

    bar_w = 242.0f * ((f32)vol_a / 127.0f);
    h->bar[1].c[0][3] = h->opt_alpha;
    h->bar[1].c[1][3] = h->opt_alpha;
    h->bar[1].c[2][3] = h->opt_alpha;
    h->bar[1].c[3][3] = h->opt_alpha;
    h->bar[1].v[1].x = h->bar[1].v[2].x = h->bar[1].v[0].x + bar_w;
    if (bar_w > 0.0f) {
        hud_draw_bar(&h->bar[1], NULL);
    }
    ui_draw_frame_alpha(2, (f32)(h->opt_x + 0x19), (f32)(h->opt_y + 0xC6), 250.0f, 28.0f, h->opt_alpha);
    w3 = hud_draw_msg_centered(h->opt_x + h->opt_w / 2, h->opt_y + 0xF5, 0xC, 0x16, &color, 0xB4);
    if (h->opt_swap_off == 0) {
        color.b = 0x10;
    } else {
        color.b = 0x80;
    }
    hud_draw_msg_centered(h->opt_x + h->opt_w / 4, h->opt_y + 0x115, 5, 0x1A, &color, 0xB5);
    if (h->opt_swap_off == 1) {
        color.b = 0x10;
    } else {
        color.b = 0x80;
    }
    hud_draw_msg_centered(h->opt_x + h->opt_w * 3 / 4, h->opt_y + 0x115, 5, 0x1A, &color, 0xB6);
    color.b = 0x80;
    if (h->opt_row == 0) {
        hud_draw_tile_cursor(1, h->opt_x + h->opt_w / 2 - (int)w0, h->opt_y + 0x14, (int)(2.0f * w0), 0x19, h->opt_alpha);
    } else if (h->opt_row == 1) {
        hud_draw_tile_cursor(1, h->opt_x + h->opt_w / 2 - (int)w1, h->opt_y + 0x5F, (int)(2.0f * w1), 0x19, h->opt_alpha);
    } else if (h->opt_row == 2) {
        hud_draw_tile_cursor(1, h->opt_x + h->opt_w / 2 - (int)w2, h->opt_y + 0xAA, (int)(2.0f * w2), 0x19, h->opt_alpha);
    } else {
        hud_draw_tile_cursor(1, h->opt_x + h->opt_w / 2 - (int)w3, h->opt_y + 0xF5, (int)(2.0f * w3), 0x19, h->opt_alpha);
    }
}

/* Draws the mission title in mode 4 and fades it in for 60 frames, then out. It switches the hub to mode 0 after 120
 * frames on a fresh entry (centred title) or 90 on a resume (title at the bottom left). */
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
        step_up_u8(&h->text_alpha, 0x80, 8);
    } else if (h->timer >= 0x3C) {
        step_down_u8(&h->text_alpha, 0, 8);
    }
    if (!(game_get_flags() & GAME_FLAG_HUB_INTRO_DONE)) {
        if (h->timer == 0x78) {
            h->mode = HUB_MODE_MENU;
            hub_panel[1 - hub_panel_cur].flags |= HUD_PANEL_SWAP;
        }
    } else if (h->timer == 0x5A) {
        h->mode = HUB_MODE_MENU;
        hub_panel[1 - hub_panel_cur].flags |= HUD_PANEL_SWAP;
    }
    shadow.a = h->text_alpha;
    text.a = h->text_alpha;
    if (h->story == 0) {
        n = text_get_message(0x28, buf, h->mission + 0x658);
    } else if (h->story == 1) {
        n = text_get_message(0x28, buf, h->mission + 0x66F);
    } else if (h->story == 2) {
        n = text_get_message(0x28, buf, h->mission + 0x685);
    }
    if (n > 0x12) {
        size = 0x288 / n;
    } else {
        size = 0x24;
    }
    if (!(game_get_flags() & GAME_FLAG_HUB_INTRO_DONE)) {
        y = 0xDE;
        x = (0x280 - n * (size / 2)) / 2;
    } else {
        x = 0x18;
        y = 0x1A4;
    }
    text_draw_codes(&shadow, n, buf, (f32)(x + 2), (f32)(y + 2), (f32)size, 36.0f, 0.0f);
    text_draw_codes(&text, n, buf, (f32)x, (f32)y, (f32)size, 36.0f, 0.0f);
    h->timer = h->timer + 1;
}

