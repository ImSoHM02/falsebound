/*
 * Scene and frame unit (0x8009C110-0x8009F10C). It holds the scene switcher and
 * its per-scene dispatchers (update, 3D pass, HUD pass, enter, exit), the system
 * state accessors, the debug menu, the disc error and pause screens. It also has
 * the frame present/wait functions that main() calls once per frame.
 * See docs/game-structs.md, section 2 and 3.
 */
#include <stdlib.h>
#include <dolphin/mtx.h>
#include <dolphin/vi.h>
#include <game/asset_path.h>
#include <game/camera.h>
#include <game/gdiv.h>
#include <game/card_data.h>
#include <game/dvd_file.h>
#include <game/game.h>
#include <game/gxstate.h>
#include <game/light.h>
#include <game/marshal.h>
#include <game/math.h>
#include <game/model.h>
#include <game/pad.h>
#include <game/save.h>
#include <game/sound_if.h>
#include <game/sys_init.h>
#include <game/text.h>
#include <game/hub.h>
#include <game/ui.h>
#include <game/scene.h>
#include <game/battle.h>
#include <game/card_menu.h>
#include <game/effect_module.h>
#include <game/event.h>
#include <game/map.h>
#include <game/thp.h>
#include <game/title.h>
#include <game/fade.h>
#include <sysdolphin/baselib/initialize.h>
#include <sysdolphin/baselib/random.h>
#include <sysdolphin/baselib/state.h>
#include <sysdolphin/baselib/video.h>

#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#define MIN(a, b) (((a) < (b)) ? (a) : (b))

/* One row of the debug menu: the value slot it edits (also the scene id for rows 0..10) and its Shift-JIS name. */
typedef struct DebugMenuEntry {
    s32 id;
    const char* name;
} DebugMenuEntry;

static const DebugMenuEntry debug_menu[16] = {
    { 0, "\x83\x76\x83\x8C\x83\x72\x83\x85\x81\x5B" },
    { 1, "\x83\x60\x81\x5B\x83\x80\x95\xD2\x90\xAC" },
    { 2, "\x83\x60\x83\x83\x83\x8C\x83\x93\x83\x57" },
    { 3, "\x83\x6F\x83\x67\x83\x8B" },
    { 4, "\x83\x8B\x81\x5B\x83\x67" },
    { 5, "\x83\x8F\x81\x5B\x83\x8B\x83\x68\x81\x45\x83\x7D\x83\x62\x83\x76" },
    { 6, "\x83\x8D\x81\x5B\x83\x4A\x83\x8B\x81\x45\x83\x7D\x83\x62\x83\x76" },
    { 7, "\x8E\x9E\x8A\xD4" },
    { 8, "\x83\x5E\x83\x43\x83\x67\x83\x8B" },
    { 9, "\x83\x43\x83\x78\x83\x93\x83\x67" },
    { 10, "\x83\x80\x81\x5B\x83\x72\x81\x5B" },
    { 11, "\x83\x49\x81\x5B\x83\x67\x81\x45\x83\x75\x83\x89\x81\x5B" },
    { 12, "\x83\x5C\x83\x74\x83\x67\x81\x45\x83\x74\x83\x48\x81\x5B\x83\x4A\x83\x58" },
    { 13, "\x83\x54\x83\x45\x83\x93\x83\x68" },
    { 14, "\x83\x8D\x81\x5B\x83\x68" },
    { 15, "\x83\x5A\x81\x5B\x83\x75" },
};

GameSysState g_sys;

/* Position and velocity of the bouncing fade-screen logo (fade_screen_text). */
static s32 dbg_y;
static s32 dbg_x;
static s32 dbg_vx = 16;
static s32 dbg_vy = 16;

/*
 * Colour of the full-screen overlay that the debug options draw over the HUD
 * (alpha = level * 8 + 0x30). main() builds the same colour with the same
 * helper (game/main.c), expanded in place.
 */
static inline GXColor overlay_color_for(const GXColor* base, int level)
{
    GXColor color = *base;
    color.a = level * 8 + 0x30;
    return color;
}

/* A prim with four textured corners: header, one colour, then (uv, position) per corner. */
typedef struct GfxQuad4Prim {
    GfxPrim hdr;
    GXColor color;
    struct {
        GfxUV uv;
        Vec pos;
    } v[4];
    GfxPrimTex tex; /* blend and texture of the layer (prim_set_blend_mode, prim_set_slot_tex) */
    u32 pad;
} GfxQuad4Prim; /* size 0x70, the tag of the prim */

/* Colour and texture coordinates of the four corners of a full texture (0x24 bytes). */
typedef struct QuadTexTemplate {
    GXColor color;
    GfxUV uv[4];
} QuadTexTemplate;

static inline Vec rotation_y(f32 angle);

/* Functions of this unit (see also game/scene.h). */
void scene_exit(int scene);
void scene_switch_sound(int scene, int unused);
void map_stage_setup(int arg);
void scene_unload_assets(int scene);
void scene_register_assets(int scene);
void scene_enter(int scene);
void scene_reset_common(void);
void scene_switch(int scene, int op);
void scene_request_pop(void);
void scene_request_push(int scene, int arg);
void scene_request_replace(int scene, int arg);
s32 sys_frame_retraces_get(void);
u32 sys_frame_count_get(void);
void vi_retrace_callback(u32 retrace);
int card_screen_step(void);
void card_screen_start(int mode);
void dbg_format_value(int index, int size, char* buf);
void dbg_menu_draw(void);
int dbg_var_set(int index, int value);
void dbg_overlay_set(int level);
int dbg_var_get(int index);
int card_screen_draw(void);
void scene_neg_update(void);
void sys_core_init(void);

/* Kind of battle that battle_enter sets up (the first argument). */
typedef enum BattleKind {
    BATTLE_FROM_MAP = 0xC,
    BATTLE_FROM_MENU = 0xD,
    BATTLE_DEBUG = 0x11
} BattleKind;

/* Initialises the system state (debug option ranges and defaults included) and installs the VI retrace callback. */
void sys_core_init(void)
{
    GameSysState* s = &g_sys;
    int i;

    game_memset(s, 0, sizeof(GameSysState));
    g_sys.min_retraces = 2;
    g_sys.frame_retraces = 2;
    for (i = 0; i < 16; i++) {
        s->debug_var[i] = 0;
        s->debug_max[i] = 0;
        s->debug_digits[i] = 0;
        s->debug_base[i] = 10;
    }
    s->debug_max[0] = 0x14;
    s->debug_digits[0] = 2;
    s->debug_max[1] = 2;
    s->debug_digits[1] = 1;
    s->debug_max[2] = 6;
    s->debug_digits[2] = 1;
    s->debug_max[3] = 0x14;
    s->debug_digits[3] = 2;
    s->debug_max[4] = 3;
    s->debug_digits[4] = 1;
    s->debug_max[5] = 0x17;
    s->debug_digits[5] = 2;
    s->debug_max[6] = 0x1E;
    s->debug_digits[6] = 2;
    s->debug_max[7] = 4;
    s->debug_digits[7] = 1;
    s->debug_var[DBG_VAR_TITLE_ARG] = 1;
    s->debug_max[8] = 2;
    s->debug_digits[8] = 1;
    s->debug_max[9] = 0x64;
    s->debug_digits[9] = 2;
    s->debug_max[10] = 3;
    s->debug_digits[10] = 1;
    s->debug_max[11] = 7;
    s->debug_digits[11] = 1;
    s->debug_max[12] = 2;
    s->debug_digits[12] = 1;
    s->debug_var[DBG_VAR_SOUND] = 0x9000;
    s->debug_max[13] = 0x10000;
    s->debug_digits[13] = 4;
    s->debug_base[13] = 16;
    s->debug_max[14] = 0x64;
    s->debug_digits[14] = 2;
    s->debug_max[15] = 0x64;
    s->debug_digits[15] = 2;
    s->debug_digit_sel = 0;
    s->debug_row = 0;
    s->prev_scene = -3;
    s->cur_scene = -3;
    s->next_scene = -3;
    s->scene_stack[0] = -3;
    s->flag_unk80 = 1;
    s->flag_lockstep = 0;
    s->flag_step = 1;
    s->flag_disc_error = 0;
    s->flag_paused = 0;
    s->flag_fatal_error = 0;
    s->flag_fade_enabled = 0;
    s->flag_fade_color = 0;
    s->started = 0;
    s->fade_level = 0;
    s->save_busy = 0;
    HSD_VISetUserPostRetraceCallback(vi_retrace_callback);
    VIWaitForRetrace();
}

/* HUD pass of the debug menu (scene -1). */
void dbg_menu_draw(void)
{
    int width;
    GameSysState* s = &g_sys;
    u16 buf[0x100];
    char str[0x100];
    int page;
    int id;
    int row;
    int n;

    page = s->debug_page * 0x14;
    for (row = 0; row < 0x14; row++) {
        if (page + row >= 0x10) {
            break;
        }
        id = debug_menu[page + row].id;
        n = text_get_message(0x100, buf, id + 5);
        if (n != 0) {
            int y = (row + 1) * 24;

            width = n * 24;
            if (s->debug_row == row) {
                text_draw_box(0, y, width, 24, NULL);
                if (s->debug_max[id] != 0) {
                    text_draw_box(s->debug_digit_sel * 24 + 320, y, 24, 24, NULL);
                }
            }
            text_draw_codes_alpha_at(0x80, n, buf, 0.0f, (f32)y);
            if (s->debug_max[id] != 0) {
                dbg_format_value(id, 0x100, str);
                text_printf(0x80, 1, str, 320.0f, (f32)y);
            }
        }
    }
    card_screen_draw();
    ui_boxes_draw(-1);
}

/* Formats debug_var[index] into buf in the row's base and digit count. */
void dbg_format_value(int index, int size, char* buf)
{
    GameSysState* s = &g_sys;

    switch (s->debug_base[index]) {
    case 8:
        snprintf(buf, size, "%0*o", s->debug_digits[index], s->debug_var[index]);
        break;
    case 10:
        snprintf(buf, size, "%0*d", s->debug_digits[index], s->debug_var[index]);
        break;
    case 16:
        snprintf(buf, size, "%0*X", s->debug_digits[index], s->debug_var[index]);
        break;
    default:
        snprintf(buf, size, "?%0*d?", s->debug_digits[index], s->debug_var[index]);
        break;
    }
}

/* Update of scenes -1 and -2: the debug menu's input, and the hand-over to the requested scene once the fade is
   done. */
void scene_neg_update(void)
{
    GameSysState* s = &g_sys;
    u32 held;
    u32 pressed;
    u32 repeat;
    int id;
    int i;
    int j;
    int found;
    int value;
    u16 mask;
    u32 max;
    int base;
    int digits;
    u32 mul;
    int n;
    int top;
    int digit;
    int nd;
    int q;
    u32 cur;
    u32 rest;
    int dir;
    int old;
    int wrap;

    id = debug_menu[s->debug_row + s->debug_page * 0x14].id;
    held = game_pad_query_ports(5, PAD_Q_HELD, -1);
    pressed = game_pad_query_ports(5, PAD_Q_TRIGGER, -1);
    repeat = game_pad_query_ports(5, PAD_Q_REPEAT, -1);
    /* The memory card screen takes the input while it runs. */
    if (card_screen_step() >= 1) {
        return;
    }
    /* Fade finished and nothing loading: switch to the requested scene and fade in. */
    if (fade_frames_left(0) == 0) {
        if (dvd_any_pending() == 0) {
            scene_switch(s->next_scene, s->next_op);
            fade_set_auto_idle(0);
            fade_clear(1);
            fade_start(1, 0, 0, 0, 0x3C, 0);
            fade_set_auto_idle(1);
            fade_set_paused(1, 1);
        }
        return;
    }
    /* Move between rows and pages, and edit the selected row's value digit by digit. */
    if (repeat & PAD_DIR_UP_DOWN) {
        wrap = 16;
        dir = 1;
        old = s->debug_row;
        if (repeat & PAD_DIR_UP) {
            dir = -1;
        }
        if (s->debug_page + 1 < 1) {
            wrap = 16;
        }
        s->debug_row = (old + wrap + dir) % wrap;
        if (s->debug_row != old) {
            wrap = s->debug_page * 0x14;
            old = s->debug_row + wrap;
            if (old >= 0x10) {
                s->debug_row = 0;
                old = wrap;
            }
            id = debug_menu[old].id;
            if (s->debug_max[id] != 0 && s->debug_digit_sel >= s->debug_digits[id]) {
                s->debug_digit_sel = s->debug_digits[id] - 1;
            }
            snd_play(SE_CURSOR);
        }
    } else if (repeat & (PAD_STICK_LEFT | PAD_STICK_RIGHT)) {
        old = s->debug_page;
        s->debug_page = 0;
        if (s->debug_page != old) {
            snd_play(SE_PAGE);
        }
    } else if (s->debug_max[id] != 0) {
        max = s->debug_max[id];
        if (repeat & (PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT)) {
            digits = s->debug_digits[id];
            old = s->debug_digit_sel;
            dir = 1;
            if (repeat & PAD_BUTTON_LEFT) {
                dir = -1;
            }
            s->debug_digit_sel = GAME_MOD((old + digits + dir), digits);
            if (s->debug_digit_sel != old) {
                snd_play(SE_CURSOR);
            }
        } else if (repeat & (PAD_SUBSTICK_LEFT | PAD_SUBSTICK_RIGHT)) {
            cur = s->debug_var[id];
            dir = 1;
            if (repeat & PAD_SUBSTICK_LEFT) {
                dir = -1;
            }
            s->debug_var[id] = (cur + max + dir) % max;
            if (s->debug_var[id] != cur) {
                snd_play(SE_CURSOR);
            }
        } else if (repeat & (PAD_SUBSTICK_UP | PAD_SUBSTICK_DOWN)) {
            digits = s->debug_digits[id];
            cur = s->debug_var[id];
            base = s->debug_base[id];
            mul = 1;
            n = digits - s->debug_digit_sel;
            while (--n != 0) {
                mul *= base;
            }
            q = GAME_DIVU((max - 1), mul);
            top = GAME_MOD(q, base);
            if (top == 0) {
                if (max < mul * base) {
                    goto done;
                }
                top = base - 1;
            }
            q = GAME_DIVU(cur, mul);
            digit = GAME_MOD(q, base);
            rest = cur - digit * mul;
            if (repeat & PAD_SUBSTICK_UP) {
                nd = GAME_MOD((digit + base + 1), base);
            } else {
                nd = GAME_MOD((digit + base - 1), base);
                if (rest + nd * mul >= max) {
                    nd = top;
                }
            }
            if (rest + nd * mul >= max) {
                nd = 0;
            }
            rest += nd * mul;
            if (cur != rest) {
                snd_play(SE_CURSOR);
            }
            s->debug_var[id] = rest;
        }
    }
done:
    /* What A (and Y, X or B) does on the selected row. */
    switch (id) {
    case 3:
        value = s->debug_var[id];
        if (pressed & PAD_BUTTON_A) {
            scene_request_push(id, 0);
            snd_play(SE_DECIDE);
        }
        if (pressed & PAD_BUTTON_Y) {
            battle_side_set_army_slot(0, value);
            snd_play(SE_SET);
        }
        if (pressed & PAD_BUTTON_X) {
            battle_side_set_army_slot(1, value);
            snd_play(SE_SET);
        }
        break;
    case 4:
        game_set_story(s->debug_var[id]);
        if (pressed & PAD_BUTTON_A) {
            found = 0;
            game_set_terrain(7);
            game_set_terrain_bonus(7);
            game_set_time_of_day(0);
            game_set_flags(0);
            for (i = 0; i < 10; i++) {
                marshal_set_unlocked(0, i, 0);
                formation_set(0, i, 0x39, MONSTER_NONE, MONSTER_NONE, MONSTER_NONE);
            }
            mask = mission_get_required_mask();
            if ((held & PAD_TRIGGER_R) || mask == 0) {
                mask = 0xFFFF;
            }
            for (j = 0; j < 10; j++) {
                if (mask & (1 << j)) {
                    start_unit_give(j);
                    marshal_set_army_slot(0, j, found);
                    army_slot_refresh(0, found, j, 1);
                    found++;
                }
            }
            while (found < 8) {
                army_slot_refresh(0, found, 10, 1);
                found++;
            }
            mission_setup_enemy();
            snd_play(SE_SET);
        }
        break;
    case 5:
        game_set_mission(s->debug_var[id]);
        /* fall through */
    case 6:
        if (pressed & PAD_BUTTON_A) {
            found = 0;
            game_set_terrain(7);
            game_set_terrain_bonus(7);
            game_set_time_of_day(0);
            game_set_flags(0);
            for (i = 0; i < 10; i++) {
                marshal_set_unlocked(0, i, 0);
                formation_set(0, i, 0x39, MONSTER_NONE, MONSTER_NONE, MONSTER_NONE);
            }
            mask = mission_get_required_mask();
            if ((held & PAD_TRIGGER_R) || mask == 0) {
                mask = 0xFFFF;
            }
            for (j = 0; j < 10; j++) {
                if (mask & (1 << j)) {
                    start_unit_give(j);
                    marshal_set_army_slot(0, j, found);
                    army_slot_refresh(0, found, j, 1);
                    found++;
                }
            }
            while (found < 8) {
                army_slot_refresh(0, found, 10, 1);
                found++;
            }
            mission_setup_enemy();
            scene_request_push(id, 0);
            snd_play(SE_DECIDE);
        }
        break;
    case 7:
        game_set_time_of_day(s->debug_var[id]);
        break;
    case 9:
        if (evt_is_running() == 0 && (pressed & PAD_BUTTON_A)) {
            evt_start(s->debug_var[id]);
            snd_play(SE_DECIDE);
        }
        break;
    case 11:
    case 12:
        break;
    case 13:
        if (pressed & PAD_BUTTON_Y) {
            snd_set_group_bank(SND_GROUP_COMMON, SND_BANK_COMMON, 1);
        }
        if (pressed & PAD_BUTTON_A) {
            snd_play((u16)s->debug_var[id]);
        }
        if (pressed & PAD_BUTTON_B) {
            snd_play(BGM_STOP_ALL);
        }
        break;
    case 14:
        if (pressed & PAD_BUTTON_A) {
            card_screen_start(2);
            snd_play(SE_DECIDE);
        }
        break;
    case 15:
        if (pressed & PAD_BUTTON_A) {
            card_screen_start(3);
            snd_play(SE_DECIDE);
        }
        break;
    default:
        if (pressed & PAD_BUTTON_A) {
            scene_request_push(id, 0);
            snd_play(SE_DECIDE);
        }
        break;
    }
}

/* Starts a memory card screen: 1 the NEW GAME check, 2 load, 3 to 5 save. */
void card_screen_start(int mode)
{
    g_sys.save_busy = mode;
    ui_frame_set_palette(0, -1, -1, -1, -1);
    ui_frame_set_palette(1, -1, -1, -1, -1);
    ui_frame_set_palette(2, -1, -1, -1, -1);
    ui_font_set_palette(0, -1, -1, -1);
    ui_boxes_reset();
    save_ctx_init();
}

/* Steps the running memory card screen once. Returns 0 when none runs, 1 while busy and 2 to 4 when it finished. */
int card_screen_step(void)
{
    GameSysState* s = &g_sys;

    ui_dash_step();
    switch (g_sys.save_busy) {
    case 1:
        switch (save_flow_check(0)) {
        case SAVE_FLOW_DONE:
            s->save_busy = 0;
            return 2;
        case SAVE_FLOW_CANCELLED:
            s->save_busy = 0;
            return 3;
        default:
            return 1;
        }
    case 2:
        switch (save_flow_load(0)) {
        case SAVE_FLOW_DONE:
            snd_set_vol_b(game_get_sound_b());
            snd_set_vol_a(game_get_sound_a());
            dbg_var_set(DBG_VAR_STORY, game_get_story());
            dbg_var_set(DBG_VAR_MISSION, game_get_mission());
            s->save_busy = 0;
            return 2;
        case SAVE_FLOW_ERASED:
            s->save_busy = 0;
            return 4;
        case SAVE_FLOW_CANCELLED:
            s->save_busy = 0;
            return 3;
        default:
            return 1;
        }
    case 3:
    case 4:
    case 5:
        switch (save_flow_save(s->save_busy - 3)) {
        case SAVE_FLOW_DONE:
            s->save_busy = 0;
            return 2;
        case SAVE_FLOW_CANCELLED:
            s->save_busy = 0;
            return 3;
        default:
            return 1;
        }
    default:
        return 0;
    }
}

/* Draws the memory card screen while one runs. Returns whether it did. */
int card_screen_draw(void)
{
    if (g_sys.save_busy == 0) {
        return 0;
    }
    save_msg_draw();
    return 1;
}

/* GameSysState.save_busy: non-zero while a memory card screen runs. */
int sys_save_busy(void)
{
    return g_sys.save_busy;
}

/* debug_var[index]; -1 when the index is out of range. */
int dbg_var_get(int index)
{
    GameSysState* s = &g_sys;

    if (index < 0 || index >= 16) {
        return -1;
    }
    return s->debug_var[index];
}

/* Sets debug_var[index] (index 0..15). Returns 0 when out of range. */
int dbg_var_set(int index, int value)
{
    GameSysState* s = &g_sys;

    if (index < 0 || index >= 16) {
        return 0;
    }
    s->debug_var[index] = value;
    return 1;
}

/* The AUTOBLUR level (debug_var[11]). */
int dbg_overlay_get(void)
{
    return g_sys.debug_var[DBG_VAR_AUTOBLUR];
}

/* Sets the AUTOBLUR level when it is within its range. */
void dbg_overlay_set(int level)
{
    GameSysState* s = &g_sys;

    if (level >= 0 && level < s->debug_max[11]) {
        s->debug_var[DBG_VAR_AUTOBLUR] = level;
    }
}

/* Whether SOFTFOCUS (debug_var[12]) is on. */
int dbg_rect_enabled(void)
{
    return g_sys.debug_var[DBG_VAR_SOFTFOCUS] != 0;
}

/* Begins a frame: the shadow pre-pass when allowed, then HSD_StartRender. */
void frame_begin(void)
{
    int run;

    run = 1;
    if (evt_is_running() != 0 && evt_no_shadow() != 0) {
        run = 0;
    }
    if (run != 0) {
        light_shadow_prepass();
    }
    HSD_StartRender(0);
}

/* End of frame on the HSD side. */
void frame_end_hsd(void)
{
    HSD_Init_803755A8();
}

/* End of frame: invalidates the HSD GX state and copies the frame to the XFB. */
void frame_end_xfb(void)
{
    HSD_StateInvalidate(-1);
    HSD_VICopyXFBAsync(0);
    HSD_VIFinishXFBCopy();
}

/* Waits until at least min_retraces retraces passed since `start` (with SYSFLAG_LOCKSTEP, a multiple of it). Returns
   how many passed. */
u32 vi_wait_frame(u32 start)
{
    u32 elapsed;

    do {
        VIWaitForRetrace();
        elapsed = VIGetRetraceCount() - start;
    } while (elapsed < g_sys.min_retraces || (g_sys.flag_lockstep && GAME_MODU(elapsed, g_sys.min_retraces) != 0));
    return elapsed;
}

/* Maps the DVD drive status to the disc error screen to show; 0 when the disc is ready. */
int disc_status_map(void)
{
    int status;
    int code;

    status = dvd_drive_status();
    code = -1;
    switch (status) {
    case -1:
        code = 0;
        break;
    case 1:
        code = 1;
        break;
    case 4:
        code = 2;
        break;
    case 5:
        code = 3;
        break;
    case 6:
        code = 4;
        break;
    case 8:
        code = 5;
        break;
    case 11:
        code = 6;
        break;
    }
    return code;
}

/* Draws the disc error screen for disc_status_map's result. */
void disc_error_draw(int disc)
{
    u16 buf[0x100];
    u16 saved_a[4];
    u16 saved_b[3];
    GfxRectPrim q;
    f32 x;
    f32 y;
    f32 sx;
    f32 sy;
    f32 spacing;
    f32 w;
    f32 h;
    int n;

    if (disc < 0 || disc >= 7) {
        return;
    }
    if (disc != 1 && disc != 5) {
        n = text_get_message(0x100, buf, disc + 0x2E);
        h = 24.0f;
        sx = 24.0f;
        sy = -1.0f;
        x = 320.0f;
        y = 240.0f;
        spacing = 0.0f;
        w = (f32)(n * 20 + 4);
        ui_frame_get_palette(1, &saved_a[0], &saved_a[1], &saved_a[2], &saved_a[3]);
        ui_frame_set_palette(1, -1, -1, -1, -1);
        q.hdr.flags = 7;
        q.hdr.tag = 0x30;
        q.hdr.count_m1 = 1;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x99B;
#ifdef TARGET_PC
        q.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
        q.hdr.next = NULL;
#endif
        q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        prim_set_blend_mode(&q.hdr, 0);
        prim_set_mtx(&q.hdr, 2);
        {
            GXColor dim = { 0, 0, 0, 0x40 };

            q.color = dim;
        }
        q.p0.x = -320.0f;
        q.p0.y = -240.0f;
        q.p0.z = 633.0f;
        q.p1.x = x;
        q.p1.y = y;
        q.p1.z = 633.0f;
        gfx_draw_prim(&q.hdr);
        text_measure(n, buf, &w, &h, sx, sy, spacing);
        if (w > 576.0f) {
            f32 scale = 576.0f / w;

            w = 576.0f;
            sx *= scale;
            spacing *= scale;
        }
        w += 16.0f;
        h += 8.0f;
        x -= w / 2.0f;
        y -= h / 2.0f;
        ui_draw_frame_alpha(1, x, y, w, h, 0x80);
        text_draw_codes_alpha(0x80, n, buf, 8.0f + x, 4.0f + y, sx, -1.0f, spacing);
        ui_frame_set_palette(1, saved_a[0], saved_a[1], saved_a[2], saved_a[3]);
    }
}

/* Draws the pause overlay. */
void pause_overlay_draw(void)
{
    u16 buf[0x100];
    u16 saved_a[4];
    u16 saved_b[3];
    GfxRectPrim q;
    int n;
    int w;
    int x;

    n = text_get_message(0x100, buf, 0x68);
    w = n * 0x18 + 0x10;
    x = 320 - w / 2;
    ui_frame_get_palette(1, &saved_a[0], &saved_a[1], &saved_a[2], &saved_a[3]);
    ui_font_get_palette(0, &saved_b[0], &saved_b[1], &saved_b[2]);
    ui_frame_set_palette(1, -1, -1, -1, -1);
    q.hdr.flags = 7;
    q.hdr.tag = 0x30;
    q.hdr.count_m1 = 1;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x99B;
#ifdef TARGET_PC
    q.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
    q.hdr.next = NULL;
#endif
    q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
    prim_set_blend_mode(&q.hdr, 0);
    prim_set_mtx(&q.hdr, 2);
    {
        GXColor dim = { 0, 0, 0, 0x40 };

        q.color = dim;
    }
    q.p0.x = -320.0f;
    q.p0.y = -240.0f;
    q.p0.z = 633.0f;
    q.p1.x = 320.0f;
    q.p1.y = 240.0f;
    q.p1.z = 633.0f;
    gfx_draw_prim(&q.hdr);
    ui_draw_frame_alpha(1, (f32)x, 224.0f, (f32)w, 32.0f, 0x80);
    ui_font_set_palette(0, -1, -1, 0xF800);
    text_draw_codes_alpha(0x80, n, buf, (f32)(x + 8), 228.0f, -1.0f, -1.0f, 0.0f);
    ui_frame_set_palette(1, saved_a[0], saved_a[1], saved_a[2], saved_a[3]);
    ui_font_set_palette(0, saved_b[0], saved_b[1], saved_b[2]);
}

/* Draws the logo or loading text over the screen while a scene switch fades. */
void fade_screen_text(void)
{
    GameSysState* s = &g_sys;
    int x;
    int y;

    sys_scene_get(1);
    if (s->fade_state != 0 && s->flag_fade_enabled) {
        if (s->flag_fade_color) {
            ui_draw_clock_alpha(sys_frame_count_get() * 60, dbg_x + 320, dbg_y + 240, s->fade_level);
            dbg_x += dbg_vx;
            x = dbg_x;
            dbg_y += dbg_vy;
            if (((dbg_x >= 0) ? dbg_x : -x) > 240) {
                dbg_x = MIN(MAX(dbg_x, -240), 240);
                dbg_vx *= -1;
            }
            y = dbg_y;
            if (((dbg_y >= 0) ? dbg_y : -y) > 160) {
                dbg_y = MIN(MAX(dbg_y, -160), 160);
                dbg_vy *= -1;
            }
        } else {
            u16 buf[0x100];
            int n;

            n = text_get_message(0x100, buf, s->started ? 0x69 : 0x6A);
            text_draw_codes_alpha_at(s->fade_level, n, buf, 32.0f, 424.0f);
        }
    }
}

/* Empty debug hooks; the retail build stripped their code. */
void dbg_nop3(void)
{
}

/* Another empty debug hook. */
void dbg_nop2(void)
{
}

/* Another empty debug hook. */
void dbg_nop1(void)
{
}

/* VI post-retrace callback: stores the retrace count and advances HSD_Rand and rand once per retrace. */
void vi_retrace_callback(u32 retrace)
{
    g_sys.vi_stamp = retrace;
    HSD_Rand();
    rand();
}

/* Frame counter, one tick per game frame. */
u32 sys_frame_count_get(void)
{
    return g_sys.frame_count;
}

/* Advances the frame counter. Returns the new value. */
u32 sys_frame_count_inc(void)
{
    return ++g_sys.frame_count;
}

/* Stores the retraces the last frame took, at least min_retraces. Returns it. */
int sys_frame_retraces_set(int elapsed)
{
    GameSysState* s = &g_sys;
    int retraces = MAX(elapsed, s->min_retraces);

    s->frame_retraces = retraces;
    return retraces;
}

/* Retraces the last frame took. */
s32 sys_frame_retraces_get(void)
{
    return g_sys.frame_retraces;
}

/* GameSysState.flags bit 0x80. The getters and setters below test or set one SYSFLAG_* bit each. */
int sys_flag80_get(void)
{
    return g_sys.flag_unk80 != 0;
}

/* SYSFLAG_LOCKSTEP: frames last a multiple of min_retraces. */
void sys_lockstep_set(int on)
{
    GameSysState* s = &g_sys;

    s->flag_lockstep = on ? 1 : 0;
}

int sys_lockstep_get(void)
{
    return g_sys.flag_lockstep != 0;
}

/* SYSFLAG_STEP. */
void sys_step_set(int on)
{
    GameSysState* s = &g_sys;

    s->flag_step = on ? 1 : 0;
}

int sys_step_get(void)
{
    return g_sys.flag_step != 0;
}

/* SYSFLAG_DISC_ERROR: the disc error screen is up. */
void sys_disc_error_set(int on)
{
    GameSysState* s = &g_sys;

    s->flag_disc_error = on ? 1 : 0;
}

int sys_disc_error_get(void)
{
    return g_sys.flag_disc_error != 0;
}

/* SYSFLAG_PAUSED. */
void sys_paused_set(int on)
{
    GameSysState* s = &g_sys;

    s->flag_paused = on ? 1 : 0;
}

int sys_paused_get(void)
{
    return g_sys.flag_paused != 0;
}

/* Requests replacing the current scene (arg < 0 keeps the level's argument). */
void scene_request_replace(int scene, int arg)
{
    GameSysState* s = &g_sys;

    fade_start(0, 1, 0, 0, 0x3C, 0);
    g_sys.cur_scene = -2;
    g_sys.next_scene = scene;
    g_sys.next_op = 0;
    if (arg >= 0) {
        s->scene_stack_arg[s->stack_depth] = arg;
    }
}

/* Requests pushing a scene; its argument is stored one level up. */
void scene_request_push(int scene, int arg)
{
    GameSysState* s = &g_sys;

    if (s->stack_depth + 1 < SCENE_STACK_MAX) {
        fade_start(0, 1, 0, 0, 0x3C, 0);
        s->cur_scene = -2;
        s->next_scene = scene;
        s->next_op = 1;
        s->scene_stack_arg[s->stack_depth + 1] = arg;
    }
}

/* Requests popping back to the scene below. */
void scene_request_pop(void)
{
    GameSysState* s = &g_sys;

    if (s->stack_depth != 0) {
        fade_start(0, 1, 0, 0, 0x3C, 0);
        s->cur_scene = -2;
        s->next_scene = s->scene_stack[s->stack_depth - 1];
        s->next_op = -1;
    }
}

/* Switches scenes; op is the change of stack depth (1 push, 0 replace, -1 pop). Runs the old scene's exit, the common
   reset and the new scene's enter; the stored level arguments skip the exit or the enter in some push and pop cases. */
void scene_switch(int scene, int op)
{
    GameSysState* s = &g_sys;
    int old_arg;
    int fade;

    old_arg = s->scene_stack_arg[s->stack_depth];
    s->prev_scene = s->scene_stack[s->stack_depth];
    s->stack_depth += op;
    s->scene_stack[s->stack_depth] = scene;
    s->cur_scene = scene;
    if (s->scene_stack_arg[s->stack_depth] == 0 || op <= 0) {
        scene_exit(s->prev_scene);
    }
    scene_reset_common();
    if (old_arg == 0 || op >= 0) {
        scene_enter(s->cur_scene);
    }
    fade = 0;
    switch (scene) {
    case SCENE_TITLE:
        if (snd_group_loaded(SND_GROUP_COMMON) == 0) {
            fade = 1;
        }
        break;
    case 7:
        break;
    case SCENE_MAP:
        fade = 1;
        break;
    }
    s->next_op = 0;
    s->fade_state = 2;
    s->flag_fade_enabled = fade;
    s->flag_fade_color = ui_images_loaded() != 0;
    s->fade_level = 0;
    scene_switch_sound(scene, 1);
}

/* Common scene reset: camera, lights and every model slot back to their defaults. */
void scene_reset_common(void)
{
    int i;

    cam_set_eye_interest(0, NULL, NULL);
    light_set_shadow_cull_dist(0.0f);
    light_set_shadow_blur_passes(0);
    light_set_shadow_blur(0.5f);
    for (i = 0; i < MODEL_SLOT_COUNT; i++) {
        model_set_visible(i, 0);
        model_set_track_bounds(i, 0);
        model_set_cull(i, 1);
        model_set_blob_shadow(i, 0);
        model_set_user_flag(i, 0);
        model_set_shadow_pass(i, 0);
        model_set_fog(i, 0);
        model_set_paused(i, 0);
        model_set_pobj_mask(i, NULL);
        model_set_pos(i, NULL);
        model_set_rot(i, NULL);
        model_set_unk_c0(i, NULL);
        model_set_scale(i, NULL);
        model_set_color_a(i, 0, NULL);
        model_set_color_b(i, 4, NULL);
        model_set_default_set(i, 0);
        model_play_anim(i, 0);
        model_set_dir(i, 1);
        model_set_speed0(i, -1.0f);
    }
    cam_stop_model_cam();
    effect_free_slots(-1, -1);
    evt_stop();
}

/* Calls the enter handler of a scene. */
void scene_enter(int scene)
{
    GameSysState* s = &g_sys;
    int prev;
    int found;
    int i;

    prev = sys_scene_get(-1);
    scene_register_assets(scene);
    switch (scene) {
    case SCENE_DEBUG_MENU:
        s->flag_fatal_error = 1;
        break;
    case SCENE_BATTLE_DEBUG:
        battle_enter(BATTLE_DEBUG, s->debug_var[DBG_VAR_PREVIEW_ARENA], (u32)s->debug_var[DBG_VAR_TIME] % 3);
        break;
    case SCENE_CARD_MENU_A:
        cmenu_enter(s->debug_var[DBG_VAR_CARD_MENU_ARG]);
        break;
    case SCENE_CARD_MENU_B:
        cmenu_enter(prev == 3 ? -1 : 0x80);
        break;
    case SCENE_BATTLE:
        {
            s32 arena = s->debug_var[DBG_VAR_ARENA];
            u32 story = (u32)s->debug_var[DBG_VAR_TIME] % 3;
            BattleKind kind = BATTLE_FROM_MENU;

            if (prev == 6 || prev == 2) {
                kind = BATTLE_FROM_MAP;
            }
            battle_enter(kind, arena, story);
        }
        break;
    case SCENE_HUB:
        hub_enter(s->debug_var[DBG_VAR_MISSION]);
        break;
    case SCENE_MAP:
        map_stage_setup(s->debug_var[DBG_VAR_STAGE]);
        map_enter(prev == 3);
        break;
    case SCENE_TITLE: {
        int dbg8 = s->debug_var[DBG_VAR_TITLE_ARG];
        int arg = dbg8 & 1;

        if (!(dbg8 & 2)) {
            if (prev == 3) {
                arg = 0;
            } else if (prev == 2) {
                arg = -1;
            }
        }
        title_enter(arg);
        s->debug_var[DBG_VAR_TITLE_ARG] = s->debug_var[DBG_VAR_TITLE_ARG] & 1;
        break;
    }
    case SCENE_MOVIE: {
        Vec eye = { 0.0f, 0.0f, 633.0f };
        Vec interest = { 0.0f, 0.0f, 0.0f };

        found = 0;
        if (snd_is_active() != 0) {
            found = 1;
        }
        effect_module_unload(-1, -1);
        for (i = 0; i < MODEL_SLOT_COUNT; i++) {
            model_empty(i, MODEL_ID_NONE);
        }
        movie_init(found);
        movie_open(s->debug_var[scene], 1);
        cam_set_eye_interest(-1, &eye, &interest);
        break;
    }
    }
}

/* Loads a scene's asset groups; only the map (scene 6) has any: its picture groups and the portraits and pictures of
   both sides' armies. */
void scene_register_assets(int scene)
{
    int i;
    int j;
    int k;
    s32 side;

    switch (scene) {
    case SCENE_BATTLE_DEBUG:
        break;
    case SCENE_CARD_MENU_A:
        break;
    case SCENE_CARD_MENU_B:
        break;
    case SCENE_BATTLE:
        break;
    case SCENE_HUB:
        break;
    case SCENE_MAP:
        for (i = 0; i < 10; i++) {
            asset_load(6, i, i);
        }
        for (i = 0; i < 8; i++) {
            asset_load(6, i + 10, i);
        }
        for (side = 0; side < 2; side++) {
            for (j = 0; j < ARMY_SLOTS; j++) {
                ArmySlot* slot = army_slot_get(side, j);
                Formation* f = formation_get(side, slot->id & 0xF);

                if (f != NULL && f->marshal < MARSHAL_COUNT) {
                    asset_load(5, f->marshal, f->marshal);
                }
                for (k = 0; k < ARMY_MONSTERS; k++) {
                    if (MON_IS_ROSTER(slot->monster[k].id)) {
                        asset_load(1, slot->monster[k].id, monster_card_number(slot->monster[k].id));
                    }
                }
            }
        }
        break;
    case SCENE_TITLE:
        break;
    case SCENE_MOVIE:
        break;
    }
}

/* Releases the map scene's asset groups; the other scenes have none here. */
void scene_unload_assets(int scene)
{
    switch (scene) {
    case SCENE_BATTLE_DEBUG:
        break;
    case SCENE_CARD_MENU_A:
        break;
    case SCENE_CARD_MENU_B:
        break;
    case SCENE_BATTLE:
        break;
    case SCENE_HUB:
        break;
    case SCENE_MAP:
        asset_release(1, 0xFF);
        asset_release(5, 0xFF);
        asset_release(2, 0xFF);
        asset_release(6, 0xFF);
        asset_release(3, 0xFF);
        break;
    case SCENE_TITLE:
        break;
    case SCENE_MOVIE:
        break;
    }
}

/* Stage set-up of the map scene: loads the scenery models into slots 0x14 and up and the units into slots 0 to 0xF. */
void map_stage_setup(int arg)
{
    int skip_units;
    int stage;
    ModelPlacement* p;
    int reload;
    int flag_a;
    int flag_b;
    s32 i;
    int j;
    int k;
    int bit;
    int n;
    int model;
    f32 pi = 3.1415927f;
    f32 deg = 180.0f;
    Vec pos;
    Vec rot;
    u8 mask[0x20];

    stage = arg & 0x7FFF;
    skip_units = (arg >> 15) & 1;
    p = ((StageDef*) stage_def_get(stage))->place;
    reload = 0;
    flag_a = 0;
    flag_b = 0;
    for (i = 0; i < MODEL_PLACEMENTS; i++, p++) {
        int slot;
        u16 model_id;

        slot = i + MODEL_SLOT_SCENERY;
        model_id = p->model_id;
        if ((p->flags_e >> 1) & 1) {
            model_set_visible(slot, 1);
        }
        if (PLACE_FOG_BITS(p) & 1) {
            model_set_fog(slot, 1);
            flag_a = 1;
        }
        if ((p->flags_f >> 3) & 1) {
            model_set_shadow_pass(slot, 1);
            flag_b = 1;
        }
        if (p->joint_mask[0] != 0) {
            game_memset(mask, 0, 0x20); /* x64-safe: pointer-free */
            for (bit = 0; bit < 32; bit++) {
                if (p->joint_mask[0] & (1 << bit)) {
                    mask[bit / 8] |= 1 << (bit % 8);
                }
            }
            model_set_pobj_mask(slot, mask);
        }
        if (model_id != model_get_id(slot)) {
            if (asset_load_mode.mode != 0) {
                reload = 1;
            } else {
                model_load(slot, model_id);
            }
        }
        pos.x = (f32)p->pos[0];
        pos.y = (f32)p->pos[1];
        pos.z = (f32)p->pos[2];
        model_set_pos(slot, &pos);
        rot.x = pi * (f32)p->rot_deg[0] / deg;
        rot.y = pi * (f32)p->rot_deg[1] / deg;
        rot.z = pi * (f32)p->rot_deg[2] / deg;
        model_set_rot(slot, &rot);
    }
    if (reload != 0) {
        model_load_scene(1, stage, 0);
    }
    if (skip_units == 0) {
        for (n = 0; n < MODEL_PLACEMENTS; n++) {
            if (flag_a != 0) {
                model_set_fog(n, 1);
            }
            if (flag_b != 0) {
                model_set_user_flag(n, 1);
            }
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < ARMY_SLOTS; j++) {
                ArmySlot* army = army_slot_get(i, j);

                if ((army->id & 0xF) < 10) {
                    for (k = 0; k < ARMY_MONSTERS; k++) {
                        int id = army->monster[k].id;

                        if (MON_IS_ROSTER(id)) {
                            model = monster_card_number(id);
                            model_set_visible(i * 8 + j, 1);
                            if (model != model_get_id(i * 8 + j)) {
                                model_load(i * 8 + j, model);
                            }
                            break;
                        }
                    }
                }
            }
        }
    }
}

/* 3D pass of the current scene; also the movie frame of scene 10 and a placeholder for empty stage slots. */
void scene_draw_3d(void)
{
    int i;
    GfxOT* ot;
    int angle;
    int j;
    int scene;
    int slot;
    int k;
    int frame;
    int last_frame;
    Mtx mtx;

    scene = sys_scene_get(1);
    if (g_sys.fade_state == 0) {
        if (evt_no_shadow() == 0 || evt_draw_3d() == 0) {
            switch (scene) {
            case SCENE_DEBUG_MENU:
                break;
            case SCENE_CARD_MENU_A:
            case SCENE_CARD_MENU_B:
                cmenu_draw_3d();
                break;
            case SCENE_BATTLE:
                battle_draw_3d();
                break;
            case SCENE_HUB:
                hub_draw_3d();
                break;
            case SCENE_MAP:
                map_draw_3d();
                break;
            case SCENE_TITLE:
                title_draw_3d();
                break;
            case SCENE_MOVIE:
                frame = movie_get_cur_frame();
                last_frame = movie_get_frame_count() - 1;
                if (frame >= 0 && last_frame >= 0) {
                    if (movie_draw(3) != 0) {
                        static const GXColor tc = { 0x80, 0x80, 0x80, 0x80 };
                        static const GfxUV uv0 = { 0.0f, 0.0f };
                        static const GfxUV uv1 = { 1.0f, 0.0f };
                        static const GfxUV uv2 = { 1.0f, 1.0f };
                        static const GfxUV uv3 = { 0.0f, 1.0f };
                        GfxQuad4Prim p;

                        p.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
                        p.hdr.count_m1 = 3;
                        p.hdr.tag = 0x70;
                        p.hdr.tex_layers = 0;
                        p.hdr.vtx_prog = 0x9D9D9D9DBULL;
#ifdef TARGET_PC
                        p.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
                        p.hdr.next = NULL;
#endif
                        prim_set_blend_mode(&p.hdr, 0);
                        prim_set_slot_tex(&p.hdr, 3, 0, 0, 0, 1, 1);
                        p.color = tc;
                        p.v[0].uv = uv0;
                        p.v[1].uv = uv1;
                        p.v[2].uv = uv2;
                        p.v[3].uv = uv3;
                        p.v[0].pos.x = -320.0f;
                        p.v[0].pos.y = 240.0f;
                        p.v[0].pos.z = 0.0f;
                        p.v[1].pos.x = 320.0f;
                        p.v[1].pos.y = 240.0f;
                        p.v[1].pos.z = 0.0f;
                        p.v[2].pos.x = 320.0f;
                        p.v[2].pos.y = -240.0f;
                        p.v[2].pos.z = 0.0f;
                        p.v[3].pos.x = -320.0f;
                        p.v[3].pos.y = -240.0f;
                        p.v[3].pos.z = 0.0f;
                        gfx_submit(&p.hdr, gfx_get_ot(), 0);
                    }
                    if (frame > 0) {
                        movie_set_audio_on(1);
                    }
                }
                break;
            }
            for (i = 0; i < MODEL_PLACEMENTS; i++) {
                slot = i + MODEL_SLOT_SCENERY;
                if (model_get_id(slot) == 0x2710) {
                    static const Vec tab[3][4] = {
                        { { -124.294f, 114.0132f, -239.345f }, { -124.294f, 114.0132f, -363.089f }, { -124.294f, 35.9976f, -363.089f }, { -124.294f, 35.9976f, -239.345f } },
                        { { -218.75f, 114.0132f, -131.25f }, { -131.25f, 114.0132f, -218.75f }, { -131.25f, 35.9976f, -218.75f }, { -218.75f, 35.9976f, -131.25f } },
                        { { -362.862f, 114.0132f, -123.903f }, { -239.118f, 114.0132f, -123.903f }, { -239.118f, 35.9976f, -123.903f }, { -362.862f, 35.9976f, -123.903f } },
                    };
                    static const GXColor tc = { 0x80, 0x80, 0x80, 0x80 };
                    static const GfxUV uv0 = { 0.0f, 0.0f };
                    static const GfxUV uv1 = { 1.0f, 0.0f };
                    static const GfxUV uv2 = { 1.0f, 1.0f };
                    static const GfxUV uv3 = { 0.0f, 1.0f };
                    GfxQuad4Prim p;
                    Vec ry;

                    ot = gfx_get_ot();
                    angle = 0;
                    p.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
                    p.hdr.tag = 0x70;
                    p.hdr.count_m1 = 3;
                    p.hdr.tex_layers = 0;
                    p.hdr.vtx_prog = 0x9D9D9D9DBULL;
#ifdef TARGET_PC
                    p.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
                    p.hdr.next = NULL;
#endif
                    p.hdr.flags |= GFX_PRIM_OVERLAY;
                    prim_set_main_tex(&p.hdr, 0);
                    p.color = tc;
                    p.v[0].uv = uv0;
                    p.v[1].uv = uv1;
                    p.v[2].uv = uv2;
                    p.v[3].uv = uv3;
                    for (j = 0; j < 4; j++) {
                        ry = rotation_y(3.1415927f * (f32)angle / 32768.0f);
                        math_mtx_euler(mtx, &ry);
                        for (k = 0; k < 3; k++) {
                            PSMTXMultVec(mtx, (Vec*)&tab[k][0], &p.v[0].pos);
                            PSMTXMultVec(mtx, (Vec*)&tab[k][1], &p.v[1].pos);
                            PSMTXMultVec(mtx, (Vec*)&tab[k][2], &p.v[2].pos);
                            PSMTXMultVec(mtx, (Vec*)&tab[k][3], &p.v[3].pos);
                            gfx_submit(&p.hdr, ot, -1);
                        }
                        angle += 0x4000;
                    }
                } else {
                    model_draw_request_default(slot, 0);
                }
            }
            for (i = 0; i < 0x14; i++) {
                model_draw_request_default(i, 1);
                model_blob_shadow(i);
            }
            model_draw_afterimages(-1);
            effect_update(-1, -1);
            evt_draw_3d();
        }
    }
}

/* Second 3D pass with the HUD camera. */
void scene_draw_3d_hudcam(void)
{
    sys_scene_get(1);
    if (g_sys.fade_state == 0) {
        if (evt_is_running() != 0) {
            if (evt_no_shadow() != 0) {
                return;
            }
        }
    }
}

/* Euler rotation vector (radians) for math_mtx_euler that turns about the Y axis only. */
static inline Vec rotation_y(f32 angle)
{
    Vec rot = { 0.0f, 0.0f, 0.0f };

    rot.y = angle;
    return rot;
}

/* HUD pass of the current scene. */
void scene_draw_hud(void)
{
    int scene;
    int level;

    scene = sys_scene_get(1);
    if (g_sys.fade_state == 0) {
        if (evt_no_shadow() == 0 || evt_draw_2d() == 0) {
            switch (scene) {
            case SCENE_DEBUG_MENU:
                dbg_menu_draw();
                break;
            case SCENE_BATTLE_DEBUG:
                level = dbg_overlay_get();
                if (level > 0) {
                    static const GXColor base = { 0x80, 0x80, 0x80, 0 };
                    GXColor color = overlay_color_for(&base, level);

                    gfx_draw_main_tex_fullscreen(0, &color);
                }
                tex_slot_main_capture(0, 1);
                break;
            case SCENE_CARD_MENU_A:
            case SCENE_CARD_MENU_B:
                cmenu_draw_hud();
                break;
            case SCENE_BATTLE:
                level = dbg_overlay_get();
                if (level > 0) {
                    static const GXColor base = { 0x80, 0x80, 0x80, 0 };
                    GXColor color = overlay_color_for(&base, level);

                    gfx_draw_main_tex_fullscreen(0, &color);
                }
                tex_slot_main_capture(0, 1);
                battle_popups_draw();
                battle_draw_hud();
                break;
            case SCENE_HUB:
                hub_draw_hud();
                break;
            case SCENE_MAP:
                map_draw_hud();
                break;
            case SCENE_TITLE:
                title_draw_hud();
                break;
            case SCENE_MOVIE:
                break;
            }
            evt_draw_2d();
        }
    }
}

/* One logic tick: the fade state machine, the scene's update handler, then the model slot update. */
void scene_update(void)
{
    GameSysState* s = &g_sys;
    int scene;
    int i;
    int ready;

    scene = sys_scene_get(0);
    switch (g_sys.fade_state) {
    case 2:
        ready = 1;
        if (s->flag_fade_enabled && s->fade_level < 0x80) {
            ready = 0;
            s->fade_level += 8;
        }
        if (!s->started && sys_frame_count_get() < 0x3C) {
            ready = 0;
        }
        if (snd_poll() == 0) {
            ready = 0;
        }
        if (dvd_any_pending() != 0) {
            ready = 0;
        }
        if (ready == 0) {
            return;
        }
        s->fade_state--;
        /* fall through */
    case 1:
        ready = 1;
        if (s->flag_fade_enabled && s->fade_level != 0) {
            ready = 0;
            s->fade_level -= 8;
        }
        if (ready == 0) {
            return;
        }
        fade_set_paused(1, 0);
        s->fade_state--;
        break;
    default:
        s->started = 1;
        break;
    }
    effect_module_mark_idle(-1, -1);
    if (evt_is_running() != 0) {
        if (evt_run() != 0) {
            evt_update();
            if (evt_no_shadow() != 0) {
                return;
            }
        } else {
            evt_stop();
        }
    }
    if (fade_is_active(1) == 0) {
        switch (scene) {
        case SCENE_NONE:
            break;
        case SCENE_TRANSITION:
        case SCENE_DEBUG_MENU:
            scene_neg_update();
            break;
        case SCENE_CARD_MENU_A:
        case SCENE_CARD_MENU_B:
            cmenu_update();
            break;
        case SCENE_BATTLE:
            battle_update();
            break;
        case SCENE_HUB:
            hub_update();
            break;
        case SCENE_MAP:
            if (game_pad_query(0, PAD_Q_TRIGGER, PAD_BUTTON_START) != 0) {
                sys_paused_set(1);
                sys_disc_error_set(1);
            }
            map_update();
            break;
        case SCENE_TITLE:
            title_update();
            break;
        case SCENE_MOVIE:
            if (game_pad_query(0, PAD_Q_TRIGGER, PAD_BUTTON_START) != 0) {
                scene_request_pop();
            }
            if (game_pad_query(0, PAD_Q_TRIGGER, PAD_BUTTON_A) != 0) {
                movie_restart();
            }
            if (game_pad_query(0, PAD_Q_TRIGGER, PAD_BUTTON_B) != 0) {
                movie_stop();
            }
            if (game_pad_query(0, PAD_Q_TRIGGER, PAD_BUTTON_Y) != 0) {
                movie_set_paused(1);
            }
            if (game_pad_query(0, PAD_Q_TRIGGER, PAD_BUTTON_X) != 0) {
                movie_set_paused(0);
            }
            if (game_pad_query(0, PAD_Q_TRIGGER, PAD_TRIGGER_Z) != 0) {
                Vec eye = { 0.0f, 0.0f, 633.0f };
                Vec interest = { 0.0f, 0.0f, 0.0f };
                cam_set_eye_interest(-1, &eye, &interest);
            }
            movie_update();
            break;
        }
    }
    for (i = 0; i < MODEL_SLOT_COUNT; i++) {
        if (model_is_visible(i) != 0) {
            model_update(i);
        }
    }
}

/* Plays the sound for a scene switch; `scene` is the scene being entered (scene_switch passes the new one). */
void scene_switch_sound(int scene, int unused)
{
    switch (scene) {
    case SCENE_TRANSITION:
    case SCENE_DEBUG_MENU:
        snd_play(BGM_STOP_ALL);
        break;
    case SCENE_CARD_MENU_B:
        snd_play(BGM_MENU);
        break;
    case SCENE_MAP:
        snd_play(BGM_FADE_TRACK);
        break;
    case SCENE_MOVIE:
        break;
    }
}

/* Scene exit: releases the second group of model slots, then runs the scene's own exit handler. */
void scene_exit(int scene)
{
    int i;

    if (scene >= 0) {
        for (i = 0; i < 0x14; i++) {
            model_empty(i + MODEL_SLOT_SCENERY, MODEL_ID_NONE);
        }
        scene_unload_assets(scene);
        switch (scene) {
        case SCENE_DEBUG_MENU:
            break;
        case SCENE_BATTLE_DEBUG:
            battle_exit();
            break;
        case SCENE_CARD_MENU_A:
            cmenu_exit();
            break;
        case SCENE_CARD_MENU_B:
            cmenu_exit();
            break;
        case SCENE_BATTLE:
            battle_exit();
            break;
        case SCENE_HUB:
            hub_exit();
            break;
        case SCENE_MAP:
            map_exit();
            snd_play(0x44);
            break;
        case SCENE_TITLE:
            title_exit();
            break;
        case SCENE_MOVIE:
            movie_shutdown();
            break;
        }
    }
}

/* A scene id: which > 0 the scene shown, which < 0 the scene the last switch left, 0 the scene being updated. */
int sys_scene_get(int which)
{
    GameSysState* s = &g_sys;
    u8 scene;

    if (which > 0) {
        scene = s->scene_stack[s->stack_depth];
    } else if (which < 0) {
        scene = s->prev_scene;
    } else {
        scene = s->cur_scene;
    }
    return (s8)scene;
}

