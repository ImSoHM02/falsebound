/*
 * Event script player: byte-code scripts that open dialogue windows, show
 * pictures, fade the screen, load models and effects, move the camera and play
 * sounds and movies (see event.h). One script runs at a time; its state
 * is the single EvtState at 0x801D10B8.
 *
 * Built with -inline off,deferred and the functions in descending address
 * order. The rodata templates of the locals are created at parse time, i.e. in
 * reverse function order. The float and string pool follows in code order.
 */
#include <game/event.h>

/*
 * Console-only views of four callees. The original calls pass `kind - 1` to asset_release / asset_load without
 * narrowing it themselves, and use the returns of text_newline_code / text_space_code unextended. So this unit saw an
 * int first parameter and int returns. The definitions take a u8 and return a u16, and both narrow or zero-extend
 * inside the callee: asset_path.c narrows its kind on entry, text.c returns a zero-extended halfword. The values are
 * the same: the kinds passed are 0..5 and the text codes are zero-extended halfwords. The header declarations are
 * renamed while they are read so the int views can be declared below; the PC build uses the headers' own prototypes.
 */
#ifndef TARGET_PC
#define asset_release asset_release_hdr
#define asset_load asset_load_hdr
#endif
#include <game/asset_path.h>
#ifndef TARGET_PC
#undef asset_release
#undef asset_load
int asset_release(int kind, AssetSub sub);
s32 asset_load(int kind, AssetSub sub, int id);
#endif
#include <game/camera.h>
#include <game/dvd_file.h>
#include <game/effect_module.h>
#include <game/gxstate.h>
#include <game/light.h>
#include <game/model.h>
#include <game/pad.h>
#include <game/sound_if.h>
#include <game/sys_init.h>
#ifndef TARGET_PC
#define text_space_code text_space_code_hdr
#define text_newline_code text_newline_code_hdr
#endif
#include <game/text.h>
#ifndef TARGET_PC
#undef text_space_code
#undef text_newline_code
int text_space_code(void); /* TextState.space_code */
int text_newline_code(void); /* TextState.newline_code */
#endif
#include <game/scene.h>
#include <game/game.h>
#include <game/ui.h>

/* The script bytes and the table of script offsets: rodata of the neighbouring unit (see the header). */
extern u8 evt_commands[];
extern u16 evt_offsets[];

/* The script commands (the handler table evt_cmd_table is indexed by the first byte of a command). */
u8* evt_cmd_no_shadow(u8* pc, int* wait);
u8* evt_cmd_mark(u8* pc, int* wait);
u8* evt_cmd_end(u8* pc, int* wait);
u8* evt_cmd_return(u8* pc, int* wait);
u8* evt_cmd_call(u8* pc, int* wait);
u8* evt_cmd_jump(u8* pc, int* wait);
u8* evt_cmd_sound_fade(u8* pc, int* wait);
u8* evt_cmd_sound(u8* pc, int* wait);
u8* evt_cmd_picture_alpha(u8* pc, int* wait);
u8* evt_cmd_curtain_color(u8* pc, int* wait);
u8* evt_cmd_curtain_alpha(u8* pc, int* wait);
u8* evt_cmd_window(u8* pc, int* wait);
u8* evt_cmd_talk(u8* pc, int* wait);
u8* evt_cmd_effect(u8* pc, int* wait);
u8* evt_cmd_camera(u8* pc, int* wait);
u8* evt_cmd_joint_mask(u8* pc, int* wait);
u8* evt_cmd_anim(u8* pc, int* wait);
u8* evt_cmd_picture(u8* pc, int* wait);
u8* evt_cmd_wait(u8* pc, int* wait);
u8* evt_cmd_unload(u8* pc, int* wait);
u8* evt_cmd_load(u8* pc, int* wait);

/* 16-bit big-endian value at p[i], p[i + 1]. */
#define EVT_U16(p, i) ((u16)(((p)[i] << 8) | (p)[(i) + 1]))
#define EVT_S16(p, i) ((s16)(((p)[i] << 8) | (p)[(i) + 1]))
/* 8-bit value at p[i], read as an int (the u8 locals it initialises are truncated again where they are used). */
#define EVT_U8(p, i) ((int) (p)[i])
/* The same, read at p and stepping p past it. */
#define EVT_NEXT8(p) ((int) *(p)++)

/* Ids of the 51 scripts, as category * 10000 + number (a message or movie id). */
static const u32 evt_ids[EVT_SCRIPT_COUNT] = {
    0x00000000, 0x000186A0, 0x00989680, 0x00B87A9A,
    0x00B87AA4, 0x00E52FE0, 0x01038D50, 0x015EF3C0,
    0x017ED7D0, 0x018CBA8A, 0x019C23D0, 0x019C4AE0,
    0x019C71F0, 0x019C71FA, 0x019C9900, 0x01AB3F00,
    0x01C9C380, 0x01D38780, 0x01D471E0, 0x01DD7290,
    0x01DD729A, 0x01DEF944, 0x01E07FD0, 0x01E73690,
    0x01ECB4D0, 0x01ECDBEA, 0x01EE8990, 0x01EEB0A0,
    0x01EED7B0, 0x01EED7BA, 0x01EEFEC0, 0x01EFE920,
    0x03938700, 0x03A169B0, 0x03A2F050, 0x04C63AA0,
    0x04C63AAA, 0x04C63AB4, 0x00A1E55A, 0x00A36C04,
    0x00F44B10, 0x00F44B1A, 0x00F47220, 0x01038D5A,
    0x01328C90, 0x055D4A80, 0x055D4A81, 0x055D4A82,
    0x055D4A83, 0x055D4A84, 0x055D4A85,
};

#ifdef TARGET_PC
/* PC: ids and script count come from the disc at start; a light id past script 51 is 0 (the console reads on). */
extern const u32* port_evt_ids;
extern int port_evt_count;
extern const u32* port_evt_light_ids;
#define EVT_ID_TABLE port_evt_ids
#define EVT_ID_COUNT port_evt_count
#define EVT_LIGHT_ID(s) ((s) < EVT_SCRIPT_COUNT ? port_evt_light_ids[s] : 0u)
#else
#define EVT_ID_TABLE evt_ids
#define EVT_ID_COUNT EVT_SCRIPT_COUNT
#define EVT_LIGHT_ID(s) evt_ids[s]
#endif

/* Default top-left corners of the three portrait windows. */
static const s16 evt_win_pos[3][2] = { { 0x10, 0x170 }, { 0x10, 0xC0 }, { 0x10, 0x10 } };

/* Model ids of the 24 loose-file models the load command can name (command kind 0, slot >= 0x14). */
static const u16 evt_model_ids[24] = {
    0x07D0, 0x07D1, 0x0834, 0x0898, 0x0899, 0x08FC, 0x0960, 0x0A28,
    0x0A8C, 0x0AF0, 0x0B54, 0x0B55, 0x0B56, 0x0BB8, 0x0BB9, 0x0BBA,
    0x0C80, 0x0C81, 0x0CE4, 0x0E74, 0x0E75, 0x0ED8, 0x0F3C, 0x125C,
};

EvtState evt_state;

/* The script commands, indexed by the first byte of a command. */
EvtCmdFn evt_cmd_table[21] = {
    evt_cmd_load, evt_cmd_unload, evt_cmd_wait, evt_cmd_picture, evt_cmd_anim, evt_cmd_joint_mask, evt_cmd_camera,
    evt_cmd_effect, evt_cmd_talk, evt_cmd_window, evt_cmd_curtain_alpha, evt_cmd_curtain_color, evt_cmd_picture_alpha, evt_cmd_sound,
    evt_cmd_sound_fade, evt_cmd_jump, evt_cmd_call, evt_cmd_return, evt_cmd_end, evt_cmd_mark, evt_cmd_no_shadow,
};

/* Archive member offsets (word i is the start of member i, the next word its end). */
u32 evt_scene_mrg_offsets[25] = {
    0x00000000, 0x00001BC0, 0x00027D60, 0x000714E0,
    0x00129000, 0x00131960, 0x0017D240, 0x001B6620,
    0x001DC6E0, 0x00208B80, 0x00241F60, 0x0024BF00,
    0x00264060, 0x0026EF00, 0x00278EC0, 0x002BCA40,
    0x002C7EE0, 0x002DCEE0, 0x00309460, 0x0033E060,
    0x0035B5C0, 0x0037B340, 0x003AF940, 0x003ECB20,
    0x0040A3C0,
};
/* Member offsets of Texture/EVENT.MRG for the load command (word i is the start of member i, the next word its end). */
u32 evt_texture_mrg_offsets[10] = {
    0x00000000, 0x00025840, 0x0004B080, 0x000708C0,
    0x00096100, 0x000BB940, 0x000E1180, 0x001069C0,
    0x0012C200, 0x001D5140,
};

/* Starts the script whose id is `id`. Returns 0 when no script has that id. */
int evt_start_id(u32 id)
{
    int i;

    for (i = 0; i < EVT_ID_COUNT; i++) {
        if (id == EVT_ID_TABLE[i]) {
            break;
        }
    }
    if (i >= EVT_ID_COUNT) {
        return 0;
    }
    return evt_start(i);
}

/* Starts script `index` (a negative index plays entry 0). Returns 0 when the index is out of range. */
int evt_start(int index)
{
    EvtState* g = &evt_state;
    EvtWindow* w = g->win;
    EvtModel* m;
    u32 unused;
    int i;

    if (index >= EVT_ID_COUNT) {
        return 0;
    }
    /* up to the trailing padding (0x1D4 on the GameCube); the pointer members make the struct larger on x64 */
    game_memset(g, 0, GAME_OFFSETOF(EvtState, pad1D4));
    g->script = index;
    g->pc = evt_commands + evt_offsets[index >= 0 ? index + 1 : 0];
    for (i = 0; i < EVT_WINDOW_COUNT; i++, w++) {
        if (i < 3) {
            w->x = evt_win_pos[i][0];
            w->y = evt_win_pos[i][1];
        } else {
            w->x = 0;
            w->y = 0;
        }
        w->text = 0xFFFF;
        w->old_text = 0xFFFF;
        w->face = 0xFF;
        w->old_face = 0xFF;
        w->wide = 0;
        w->closing = 0;
        w->wrap = 1;
        w->kind = 5;
        w->color[0] = 0x80;
        w->color[1] = 0x80;
        w->color[2] = 0x80;
    }
    for (i = 0; i < EVT_SCREEN_COUNT; i++) {
        g->screen[i].kind = 0xFF;
        g->screen[i].sub = 0xFF;
        g->screen[i].index = 0xFF;
    }
    for (i = 0; i != EVT_MODEL_COUNT; i++) {
        g->model[i].kind = 3;
        g->model[i].id = 0xFF;
        g->model[i].arg = 0xFF;
        g->model[i].handle = 0xFF;
    }
    for (i = 0; i < EVT_MODEL_COUNT; i++) {
        g->anim[i] = 0xFF;
    }
    g->arena = (uintptr_t) game_arena_base + 0xD38000;
    g->sel = 0xFF;
    ui_frame_set_palette(1, -1, -1, -1, -1);
    ui_frame_set_palette(2, -1, -1, -1, -1);
    return evt_run();
}

/* Stops the script. Returns 1 when one was running. */
int evt_stop(void)
{
    if (evt_state.pc == NULL) {
        return 0;
    }
    evt_state.pc = NULL;
    return 1;
}

/* Runs the script's commands until one waits or the script ends. */
int evt_run(void)
{
    EvtState* g = &evt_state;
    u8* next;
    int wait;

    if (g->pc == NULL) {
        return 0;
    }
    for (;;) {
        next = evt_cmd_table[*g->pc](g->pc + 1, &wait);
        switch (wait) {
        case 0:
            g->pc = next;
            continue;
        case 1:
            g->pc = next;
            return 1;
        case 2:
            return 1;
        default:
            return 0;
        }
    }
}

/* Command 0, load: a model slot, a member of Model/SCENE.MRG into the scene arena, an image group or an effect
   module. */
u8* evt_cmd_load(u8* pc, int* wait)
{
    EvtState* g = &evt_state;
    u8 kind = EVT_U8(pc, 0);
    u8 sub = EVT_U8(pc, 1);
    u16 id = EVT_U16(pc, 2);
    int n;
    int i;
    u32 size;
    u32 start;

    *wait = 0;
    switch (kind) {
    case 0: {
        u8 slot = sub;

        model_set_track_bounds(slot, 1);
        model_set_fog(slot, 0);
        model_set_paused(slot, 0);
        model_set_pobj_mask(slot, NULL);
        model_set_pos(slot, NULL);
        model_set_rot(slot, NULL);
        model_set_unk_c0(slot, NULL);
        model_set_scale(slot, NULL);
        model_set_color_a(slot, 0, NULL);
        model_set_color_b(slot, 4, NULL);
        model_set_default_set(slot, 0);
        model_play_anim(slot, 0);
        model_set_dir(slot, 1);
        model_set_speed0(slot, -1.0f);
        if (slot >= 0x14) {
            if (asset_load_mode.mode != 0) {
                if (id >= 0x18) {
                    return NULL;
                }
                start = evt_scene_mrg_offsets[id];
                size = evt_scene_mrg_offsets[id + 1] - start;
                model_empty(slot, 0x270F);
                g->arena -= size;
                if (g->arena < (uintptr_t) game_arena_base + 0xB68000) {
                    return NULL;
                }
                model_request_load(slot, "Model/SCENE.MRG", (void*) g->arena, size, start);
            } else {
                model_load(slot, evt_model_ids[id]);
            }
        } else {
            model_load(slot, id);
        }
        break;
    }
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
        asset_load(kind - 1, sub, id);
        break;
    case 4:
        if (asset_load_mode.mode != 0) {
            switch (id) {
            case 0x17:
                n = 0;
                break;
            case 0x19:
                n = 1;
                break;
            case 0x65:
                n = 2;
                break;
            case 0xCA:
                n = 3;
                break;
            case 0xCB:
                n = 4;
                break;
            case 0xCC:
                n = 5;
                break;
            case 0xCD:
                n = 6;
                break;
            case 0xCE:
                n = 7;
                break;
            case 0x190:
                n = 8;
                break;
            default:
                return NULL;
            }
            if (n >= 9) {
                return NULL;
            }
            for (i = 0; i < MODEL_PLACEMENTS; i++) {
                model_empty(i + MODEL_SLOT_SCENERY, MODEL_ID_NONE);
            }
            start = evt_texture_mrg_offsets[n];
            size = evt_texture_mrg_offsets[n + 1] - start;
            g->arena -= size;
            if (g->arena < (uintptr_t) game_arena_base + 0xB68000) {
                return NULL;
            }
            asset_load_file(3, sub, "Texture/EVENT.MRG", (void*) g->arena, size, start);
        } else {
            asset_load(3, sub, id);
        }
        break;
    case 7:
    case 8: {
        int group = id + 1;

        kind -= 7;
        effect_module_load(kind, sub, 0, 0);
        if (kind == 0 && snd_set_group_bank(group, sub + 1, 0) != 0 && asset_load_mode.mode == 0) {
            snd_load_cues(SND_KIND_MONSTER, sub, 0);
        }
        break;
    }
    case 9: {
        int scene = sys_scene_get(1);
        int stage = dbg_var_get(DBG_VAR_STAGE);

        if (scene == SCENE_MAP) {
            map_stage_setup(stage | 0x8000);
            model_set_default_set(MODEL_SLOT_POINTER, 0);
            model_play_anim(MODEL_SLOT_POINTER, 0);
            model_set_dir(MODEL_SLOT_POINTER, 1);
        }
        break;
    }
    }
    return pc + 4;
}

/* Command 1, unload: empties a model slot or releases an image group. */
u8* evt_cmd_unload(u8* pc, int* wait)
{
    u8 kind = EVT_U8(pc, 0);
    u8 slot = EVT_U8(pc, 1);
    u8* next = pc + 2;

    *wait = 0;
    switch (kind) {
    case 0:
        model_empty(slot, 0x270F);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        asset_release(kind - 1, slot);
        break;
    }
    return next;
}

/* Command 2, wait: one frame, loads, curtain, picture, window, button A, model animation, n frames or the portrait
   window closing. */
u8* evt_cmd_wait(u8* pc, int* wait)
{
    int i;
    EvtState* g = &evt_state;
    int cmd = EVT_NEXT8(pc);
    u8 arg = EVT_NEXT8(pc);

    *wait = 0;
    switch (cmd) {
    case 0:
        *wait = 1;
        break;
    case 1: {
        int sel = arg < 10 ? arg : -1;
        int busy;

        busy = 0;
        for (i = 0; i < 10; i++) {
            if (sel < 0 || sel == i) {
                switch (i) {
                case 0:
                    if (dvd_request_find(DVD_CAT_MODEL, 1) != NULL) {
                        busy = 1;
                    }
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                    if (dvd_request_find(DVD_CAT_ASSET, 1) != NULL) {
                        busy = 1;
                    }
                    break;
                case 7:
                case 8:
                    if (effect_module_search(-1, -1, 1) != NULL) {
                        busy = 1;
                    }
                    break;
                }
            }
        }
        if (busy != 0) {
            *wait = 2;
        } else {
            *wait = 0;
        }
        break;
    }
    case 2: {
        int sel = arg < 2 ? arg : -1;
        int busy;

        busy = 0;
        for (i = 0; i < 2; i++) {
            if ((sel < 0 || sel == i) && g->curtain[i].alpha != g->curtain[i].goal) {
                busy = 1;
                break;
            }
        }
        if (busy != 0) {
            *wait = 2;
        } else {
            *wait = 0;
        }
        break;
    }
    case 3: {
        int sel = -1;
        int i;
        EvtScreen* s = g->screen;
        int busy;

        if (arg < 10) {
            sel = arg;
        }
        busy = 0;
        for (i = 0; i < 10; i++, s++) {
            if ((sel < 0 || sel == i) && s->kind < 9 && s->sub < 0xFF && s->alpha != s->goal) {
                busy = 1;
                break;
            }
        }
        if (busy != 0) {
            *wait = 2;
        } else {
            *wait = 0;
        }
        break;
    }
    case 4:
        if (evt_window_busy(arg) != 0) {
            *wait = 2;
        } else {
            *wait = 0;
        }
        break;
    case 5:
        if (game_pad_query(0, PAD_Q_TRIGGER, PAD_BUTTON_A) != 0) {
            g->sel = 0xFF;
            *wait = 1;
            snd_play(SE_PAGE);
        } else {
            g->sel = arg;
            *wait = 2;
        }
        break;
    case 6: {
        int slot = arg;
        int play_set = model_get_set(slot, 0);
        int default_set = model_get_set(slot, 2);
        int frame = (int) model_get_frame0(slot);
        int last = model_get_anim_length(slot, -1) - 1;

        if (default_set >= 0 && default_set != play_set) {
            *wait = 2;
        } else if (last > 0 && frame < last) {
            *wait = 2;
        } else {
            *wait = 0;
        }
        break;
    }
    case 7:
        if (g->wait != 0) {
            g->wait--;
            if (g->wait == 0) {
                *wait = 1;
                break;
            }
        } else {
            g->wait = arg;
        }
        *wait = 2;
        break;
    case 8:
        *wait = 2;
        if (g->sel < 3 && evt_window_busy(g->sel) == 0 && game_pad_query(0, PAD_Q_TRIGGER, PAD_BUTTON_A) != 0) {
            EvtWindow* w = &g->win[g->sel];

            evt_talk(g->sel, 0xFFFF, w->kind, w->face, w->wide);
            g->sel = 0xFF;
            snd_play(SE_PAGE);
        }
        break;
    }
    return pc;
}

/* Command 3, picture: shows an image in a picture slot, or puts a model slot in the scene's draw list. */
u8* evt_cmd_picture(u8* pc, int* wait)
{
    EvtState* g = &evt_state;
    u8 kind = EVT_U8(pc, 1);
    u8 i = EVT_U8(pc, 0);
    u8 sub = EVT_U8(pc, 2);
    u8 index = EVT_U8(pc, 3);
    u8* next = pc + 4;

    *wait = 0;
    switch (kind) {
    case 0:
        if (i < EVT_SCREEN_COUNT) {
            g->anim[i] = sub;
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        if (i < EVT_SCREEN_COUNT) {
            EvtScreen* s = &g->screen[i];

            s->kind = kind - 1;
            s->sub = sub;
            s->index = index;
            s->alpha = 0x80;
            s->goal = 0x80;
        }
        break;
    }
    return next;
}

/* Command 4, anim: plays, cross-fades or sets the default animation of a model slot. */
u8* evt_cmd_anim(u8* pc, int* wait)
{
    int slot = EVT_NEXT8(pc);
    u8 mode = EVT_NEXT8(pc);
    int dir = EVT_NEXT8(pc);
    u8 set = EVT_NEXT8(pc);

    *wait = 0;
    model_set_dir(slot, dir);
    switch (mode) {
    case 4:
        break;
    case 0:
        model_set_default_set(slot, set);
        model_play_anim(slot, set);
        break;
    case 1:
        model_set_default_set(slot, set);
        break;
    case 2:
        model_play_set(slot, set);
        break;
    case 3:
        model_play_anim(slot, set);
        break;
    }
    return pc;
}

/* Command 5, joint mask: turns one joint bit (or all) of a model slot on or off. */
u8* evt_cmd_joint_mask(u8* pc, int* wait)
{
    int idx;
    int sh;
    u8* next = pc + 3;
    u8 mask[0x20];
    u8 slot = EVT_U8(pc, 0);
    u8 bit = EVT_U8(pc, 1);
    u8 on = EVT_U8(pc, 2);

    *wait = 0;
    if (bit >= 0xFF) {
        if (on != 0) {
            game_memset(mask, 0xFF, 0x20); /* x64-safe: pointer-free */
            model_set_pobj_mask(slot, mask);
        } else {
            model_set_pobj_mask(slot, NULL);
        }
    } else {
        idx = bit / 8;
        sh = bit % 8;
        model_get_pobj_mask(slot, mask);
        if (on != 0) {
            mask[idx] |= 1 << sh;
        } else {
            mask[idx] &= ~(1 << sh);
        }
        model_set_pobj_mask(slot, mask);
    }
    return next;
}

/* Command 6, camera: starts the camera animation of a model slot. */
u8* evt_cmd_camera(u8* pc, int* wait)
{
    u8 model = *pc++;
    u8 anim_set = *pc++;

    *wait = 0;
    cam_start_model_cam(model, anim_set, 0.0f, 1.0f);
    return pc;
}

/* Command 7, effect: starts an effect at a place, or stops one place (or all) with arg 0xFF. */
u8* evt_cmd_effect(u8* pc, int* wait)
{
    EvtState* g = &evt_state;
    u8 i = EVT_U8(pc, 0);
    u8 kind = EVT_U8(pc, 1);
    u8 id = EVT_U8(pc, 2);
    u8 arg = EVT_U8(pc, 3);
    u16 arg_b = EVT_U16(pc, 4);
    u16 arg_c = EVT_U16(pc, 6);
    EvtModel* m;
    int n;

    *wait = 0;
    if (arg < 0xFF) {
        if (i < EVT_MODEL_COUNT) {
            m = &g->model[i];
            m->kind = kind;
            m->id = id;
            m->arg = arg;
            m->handle = effect_start_simple(kind, id, arg, arg_b, arg_c);
        }
    } else if (i < EVT_MODEL_COUNT) {
        m = &g->model[i];
        if (m->handle < 0xFF) {
            effect_slot_free(m->handle);
            m->kind = 3;
            m->id = 0xFF;
            m->arg = 0xFF;
            m->handle = 0xFF;
        }
    } else {
        effect_free_slots(-1, -1);
        m = g->model;
        for (n = 0; n < EVT_MODEL_COUNT; n++, m++) {
            m->kind = 3;
            m->id = 0xFF;
            m->handle = 0xFF;
        }
    }
    return pc + 8;
}

/* Command 8, talk: shows a message and a face in a window. */
u8* evt_cmd_talk(u8* pc, int* wait)
{
    EvtState* g = &evt_state;
    EvtWindow* w;
    u8 i = EVT_U8(pc, 0);
    u8 face = EVT_U8(pc, 1);
    u16 text = EVT_U16(pc, 2);
    int n;

    if (i < EVT_WINDOW_COUNT) {
        w = &g->win[i];
        w->text = text;
        w->face = face;
        if (face < 0xFF) {
            if (w->old_face < 0xFF && w->old_face != face) {
                w->face_xfade = 0x80;
            }
            w->face_goal = 0x80;
        } else {
            w->face_goal = 0;
        }
        if (text < 0xFFFF) {
            if (w->old_text < 0xFFFF && w->old_text != text) {
                w->text_xfade = 0x80;
            }
            w->text_goal = 0x80;
        } else {
            w->text_goal = 0;
        }
        if (w->closing) {
            w->face_alpha = w->face_goal;
            w->text_alpha = w->text_goal;
        }
    } else {
        w = g->win;
        for (n = 0; n < EVT_WINDOW_COUNT; n++, w++) {
            w->text = 0xFFFF;
            w->face = 0xFF;
            w->face_goal = 0;
            w->face_xfade = 0;
            w->text_goal = 0;
            w->text_xfade = 0;
        }
    }
    *wait = 0;
    return pc + 4;
}

/* Command 9, window: sets a window's flags, colour and position. */
u8* evt_cmd_window(u8* pc, int* wait)
{
    u8 cg;
    u8 cr;
    u8 flags;
    int n;
    u8 cb;
    s16 y;
    u8 i;
    EvtWindow* w;
    EvtState* g;
    s16 x;

    g = &evt_state;
    i = EVT_U8(pc, 0);
    flags = EVT_U8(pc, 1);
    cr = EVT_U8(pc, 2);
    cg = EVT_U8(pc, 3);
    cb = EVT_U8(pc, 4);
    x = EVT_S16(pc, 5);
    y = EVT_S16(pc, 7);

    if (i < EVT_WINDOW_COUNT) {
        w = &g->win[i];
        w->x = x;
        w->y = y - 10;
        w->text = 0xFFFF;
        w->old_text = 0xFFFF;
        w->face = 0xFF;
        w->old_face = 0xFF;
        w->face_alpha = 0;
        w->face_goal = 0;
        w->face_xfade = 0;
        w->text_alpha = 0;
        w->text_goal = 0;
        w->text_xfade = 0;
        w->wide = flags >> 7;
        w->closing = flags >> 6;
        w->wrap = flags >> 5;
        w->kind = flags;
        w->color[0] = cr;
        w->color[1] = cg;
        w->color[2] = cb;
    } else {
        w = g->win;
        for (n = 0; n < EVT_WINDOW_COUNT; n++, w++) {
            if (n < 3) {
                w->x = evt_win_pos[n][0];
                w->y = evt_win_pos[n][1];
            } else {
                w->x = 0;
                w->y = 0;
            }
            w->text = 0xFFFF;
            w->old_text = 0xFFFF;
            w->face = 0xFF;
            w->old_face = 0xFF;
            w->face_alpha = 0;
            w->face_goal = 0;
            w->face_xfade = 0;
            w->text_alpha = 0;
            w->text_goal = 0;
            w->text_xfade = 0;
            w->wide = 0;
            w->closing = 0;
            w->wrap = 1;
            w->kind = 5;
            w->color[0] = 0x80;
            w->color[1] = 0x80;
            w->color[2] = 0x80;
        }
    }
    *wait = 0;
    return pc + 9;
}

/* Command 10: the curtain alpha and its goal. */
u8* evt_cmd_curtain_alpha(u8* pc, int* wait)
{
    EvtState* g = &evt_state;
    u8 i = EVT_U8(pc, 0);
    u8 alpha = EVT_U8(pc, 1);
    u8 goal = EVT_U8(pc, 2);
    u8* next = pc + 3;

    *wait = 0;
    if (i < 2) {
        g->curtain[i].alpha = alpha;
        g->curtain[i].goal = goal;
    }
    return next;
}

/* Command 11: the curtain colour. */
u8* evt_cmd_curtain_color(u8* pc, int* wait)
{
    EvtState* g = &evt_state;
    u8 i = EVT_U8(pc, 0);
    u8 red = EVT_U8(pc, 1);
    u8 green = EVT_U8(pc, 2);
    u8 blue = EVT_U8(pc, 3);
    u8* next = pc + 4;

    *wait = 0;
    if (i < 2) {
        g->curtain_color[i] = (red << 24) | (green << 16) | (blue << 8);
    }
    return next;
}

/* Command 12: a picture's alpha and its goal. */
u8* evt_cmd_picture_alpha(u8* pc, int* wait)
{
    EvtState* g = &evt_state;
    u8 i = EVT_U8(pc, 0);
    u8 alpha = EVT_U8(pc, 1);
    u8 goal = EVT_U8(pc, 2);
    u8* next = pc + 3;

    *wait = 0;
    if (i < EVT_SCREEN_COUNT) {
        g->screen[i].alpha = alpha;
        g->screen[i].goal = goal;
    }
    return next;
}

/* Command 13: plays a sound. */
u8* evt_cmd_sound(u8* pc, int* wait)
{
    u16 id = EVT_U16(pc, 0);

    *wait = 0;
    snd_play(id);
    return pc + 2;
}

/* Command 14: fades a sound's volume over time, optionally stopping it at the end. */
u8* evt_cmd_sound_fade(u8* pc, int* wait)
{
    int vol = EVT_U8(pc, 0);
    u8 mode = pc[1];
    u16 id = EVT_U16(pc, 2);
    u16 time = EVT_U16(pc, 4);

    *wait = 0;
    snd_fade(id, time, (u8) vol, mode != 0 ? 0x1000 : 0x8000);
    return pc + 6;
}

/* Command 15: jumps to an offset in the command block. */
u8* evt_cmd_jump(u8* pc, int* wait)
{
    u8* next = evt_commands + EVT_U16(pc, 0);

    *wait = 0;
    return next;
}

/* Command 16: calls a subroutine; a fifth nested call is skipped. */
u8* evt_cmd_call(u8* pc, int* wait)
{
    EvtState* g = &evt_state;
    u16 off = EVT_U16(pc, 0);
    u8* next = pc + 2;
    u8 depth = g->depth;

    if (depth < EVT_STACK_DEPTH) {
        g->depth = depth + 1;
        g->ret[depth] = next;
        next = evt_commands + off;
    }
    *wait = 0;
    return next;
}

/* Command 17: returns from a call; outside a call it does nothing. */
u8* evt_cmd_return(u8* pc, int* wait)
{
    EvtState* g = &evt_state;

    if (g->depth != 0) {
        g->depth--;
        pc = g->ret[g->depth];
    }
    *wait = 0;
    return pc;
}

/* Command 18: ends the script. */
u8* evt_cmd_end(u8* pc, int* wait)
{
    *wait = 3;
    return pc;
}

/* Command 19: stores a mark that nothing reads. */
u8* evt_cmd_mark(u8* pc, int* wait)
{
    evt_state.mark = evt_commands + EVT_U16(pc, 0);
    *wait = 0;
    return pc + 2;
}

/* Command 20: sets the flag that skips the shadow pre-pass. */
u8* evt_cmd_no_shadow(u8* pc, int* wait)
{
    EvtState* g = &evt_state;
    u8* next = pc + 1;

    g->no_shadow = pc[0] ? 1 : 0;
    *wait = 0;
    return next;
}

/* Per-frame update: fades the curtains, pictures and window faces and texts, steps the models and runs the sound cues.
   Always returns 0. */
int evt_update(void)
{
    EvtState* g = &evt_state;
    EvtWindow* w = g->win;
    EvtScreen* s = g->screen;
    int i;
    int stepped;

    if (g->pc == NULL) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (g->curtain[i].alpha != g->curtain[i].goal) {
            if (g->curtain[i].alpha < g->curtain[i].goal) {
                stepped = g->curtain[i].alpha + 8;
                g->curtain[i].alpha = stepped < g->curtain[i].goal ? stepped : g->curtain[i].goal;
            } else {
                stepped = g->curtain[i].alpha - 8;
                g->curtain[i].alpha = stepped > g->curtain[i].goal ? stepped : g->curtain[i].goal;
            }
        }
    }
    for (i = 0; i < EVT_MODEL_COUNT; i++) {
        if (g->anim[i] < 0x28) {
            model_update(g->anim[i]);
        }
    }
    for (i = 0; i < EVT_SCREEN_COUNT; i++, s++) {
        if (s->kind < 9 && s->sub < 0xFF) {
            if (s->alpha != s->goal) {
                if (s->alpha < s->goal) {
                    stepped = s->alpha + 8;
                    s->alpha = stepped < s->goal ? stepped : s->goal;
                } else {
                    stepped = s->alpha - 8;
                    s->alpha = stepped > s->goal ? stepped : s->goal;
                }
            }
        }
    }
    for (i = 0; i < EVT_WINDOW_COUNT; i++, w++) {
        if (w->text < 0xFFFF || w->old_text < 0xFFFF || w->face < 0xFF || w->old_face < 0xFF) {
            if (w->closing) {
                w->y -= 2;
            } else {
                if (w->face_alpha != w->face_goal) {
                    if (w->face_alpha < w->face_goal) {
                        stepped = w->face_alpha + 8;
                        w->face_alpha = stepped < w->face_goal ? stepped : w->face_goal;
                    } else {
                        stepped = w->face_alpha - 8;
                        w->face_alpha = stepped > w->face_goal ? stepped : w->face_goal;
                    }
                }
                if (w->face_alpha == w->face_goal) {
                    if (w->face_xfade != 0) {
                        stepped = w->face_xfade - 8;
                        w->face_xfade = stepped > 0 ? stepped : 0;
                    }
                    if (w->face_xfade == 0) {
                        w->old_face = w->face;
                    }
                }
                if (w->text_alpha != w->text_goal) {
                    if (w->text_alpha < w->text_goal) {
                        stepped = w->text_alpha + 8;
                        w->text_alpha = stepped < w->text_goal ? stepped : w->text_goal;
                    } else {
                        stepped = w->text_alpha - 8;
                        w->text_alpha = stepped > w->text_goal ? stepped : w->text_goal;
                    }
                }
                if (w->text_alpha == w->text_goal) {
                    if (w->text_xfade != 0) {
                        stepped = w->text_xfade - 8;
                        w->text_xfade = stepped > 0 ? stepped : 0;
                    }
                    if (w->text_xfade == 0) {
                        w->old_text = w->text;
                    }
                }
            }
        }
    }
    for (i = 0; i < EVT_MODEL_COUNT; i++) {
        evt_run_cues(i);
    }
    return 0;
}

/* Plays the sound cues due at the current age of started effect i (EvtState.model[i]). */
int evt_run_cues(int i)
{
    EvtModel* m = &evt_state.model[i];

    if (m->handle < 0xFF && m->kind == 0 && effect_slot_status(m->handle) != 0) {
        int group = m->arg + 1;
        u16 anim = effect_slot_age(m->handle);
        SndCue* cue;
        int n;

        if (snd_group_loaded(group) == 0) {
            return 0;
        }
        cue = snd_get_cues(SND_KIND_MONSTER, m->id);
        if (cue == NULL) {
            return 0;
        }
        for (n = 0; n < 0x40; n++, cue++) {
            if (cue->type == SND_CUE_END) {
                break;
            }
            if (cue->anim == anim) {
                snd_play_in_group(group, cue->sound);
            }
        }
        return 1;
    }
    return 0;
}

/* 3D pass: the scene's lights and the models the script put on screen. Returns 0 when no script runs. */
int evt_draw_3d(void)
{
    EvtState* g = &evt_state;
    int i;

    if (g->pc == NULL) {
        return 0;
    }
    if (cam_push(NULL, NULL, NULL, NULL) != 0) {
        light_end(-1);
        switch (EVT_LIGHT_ID(g->script)) {
        case 0x55D4A83:
        case 0x55D4A80: {
            GXColor c0 = { 0x4E, 0x48, 0x1E, 0xFF };
            light_set_ambient(3, 4, &c0);
            light_begin(3);
        }
            {
                Vec3 p1 = { 2000.0f, 900.0f, 2000.0f };
                GXColor c1 = { 0xFF, 0xE1, 0xFF, 0xFF };
                light_set_infinite(4, 0xC, &c1, &p1);
                light_begin(4);
            }
            {
                GXColor c2 = { 0xFF, 0x9B, 0xFF, 0xFF };
                Vec3 p2 = { 0.0f, -100.0f, -100.0f };
                HSD_LightPointDesc d2 = { 0.99f, 1.0f, 0 };
                light_set_point(5, 0xC, &c2, &p2, &d2);
                light_begin(5);
            }
            break;
        case 0x55D4A84:
        case 0x55D4A81: {
            GXColor c0 = { 0x12, 0x20, 0x0A, 0xFF };
            light_set_ambient(3, 4, &c0);
            light_begin(3);
        }
            {
                Vec3 p1 = { 2000.0f, 900.0f, 2000.0f };
                GXColor c1 = { 0x00, 0xFF, 0x9B, 0xFF };
                light_set_infinite(4, 0xC, &c1, &p1);
                light_begin(4);
            }
            {
                GXColor c2 = { 0xFF, 0x9B, 0x00, 0xFF };
                Vec3 p2 = { 0.0f, -100.0f, -100.0f };
                HSD_LightPointDesc d2 = { 0.99f, 1.0f, 0 };
                light_set_point(5, 0xC, &c2, &p2, &d2);
                light_begin(5);
            }
            {
                GXColor c3 = { 0x9B, 0x9B, 0xFF, 0xFF };
                Vec3 p3 = { -100.0f, 200.0f, -100.0f };
                HSD_LightPointDesc d3 = { 0.99f, 1.0f, 0 };
                light_set_point(6, 0xC, &c3, &p3, &d3);
                light_begin(6);
            }
            break;
        case 0x55D4A85:
        case 0x55D4A82: {
            Vec3 p0 = { 2000.0f, 900.0f, 2000.0f };
            GXColor c0 = { 0xFF, 0xFF, 0x00, 0xFF };
            light_set_infinite(3, 0xC, &c0, &p0);
            light_begin(3);
        }
            {
                GXColor c1 = { 0xFF, 0xFF, 0xFF, 0xFF };
                Vec3 p1 = { 0.0f, -100.0f, 0.0f };
                HSD_LightPointDesc d1 = { 0.99f, 1.0f, 0 };
                light_set_point(4, 0xC, &c1, &p1, &d1);
                light_begin(4);
            }
            {
                GXColor c2 = { 0xFF, 0xFF, 0x00, 0xFF };
                Vec3 p2 = { -400.0f, 200.0f, -400.0f };
                HSD_LightPointDesc d2 = { 0.99f, 1.0f, 0 };
                light_set_point(5, 0xC, &c2, &p2, &d2);
                light_begin(5);
            }
            {
                GXColor c3 = { 0xFF, 0xFF, 0xFF, 0xFF };
                Vec3 p3 = { -5000.0f, 1000.0f, 4000.0f };
                HSD_LightPointDesc d3 = { 0.99f, 1.0f, 0 };
                light_set_point(6, 0xC, &c3, &p3, &d3);
                light_begin(6);
            }
            break;
        default: {
            GXColor c0 = { 0xFF, 0xFF, 0xFF, 0xFF };
            light_set_ambient(3, 4, &c0);
            light_begin(3);
        } break;
        }
        for (i = 0; i < EVT_MODEL_COUNT; i++) {
            if (g->anim[i] < 0x28 && model_capture_simple(g->anim[i], 0) != NULL) {
                model_capture_end();
            }
        }
        for (i = 0; i < EVT_MODEL_COUNT; i++) {
            EvtModel* m = &g->model[i];
            if (m->handle < 0xFF) {
                effect_update(m->kind, m->id);
            }
        }
        cam_pop();
    }
    return 1;
}

/* 2D pass: curtains, pictures and windows. Returns 0 when no script runs. */
int evt_draw_2d(void)
{
    EvtState* g;
    EvtScreen* s;
    int i;
    int shown;
    int fh;
    int j;
    EvtWindow* w;
    GXColor fc2;
    GXColor tc2;

    g = &evt_state;
    w = g->win;
    s = g->screen;

    if (g->pc == NULL) {
        return 0;
    }
    for (i = 0; i < EVT_SCREEN_COUNT; i++, s++) {
        if (s->kind < 9 && s->sub < 0xFF) {
            evt_draw_image(s->kind, s->sub, s->index, 320, 240, -1, -1, 0, 0, -1, -1, s->alpha | 0x80808000);
        }
    }
    evt_fill_screen(g->curtain_color[0] | g->curtain[0].alpha, 0.0f, 0.0f, 640.0f, 480.0f);
    for (j = 0; j < EVT_WINDOW_COUNT; j++, w++) {
        shown = 0;
        if (w->face < 0xFF || w->old_face < 0xFF) {
            fh = w->kind == 1 ? 0x60 : 0x80;
            {
                GXColor fc = { 0x80, 0x80, 0, 0 };

                fc.a = w->face_alpha;
                fc2 = fc;
            }
            if (w->wide) {
                ui_draw_frame_alpha(1, (f32) w->x, (f32) w->y, 608.0f, 96.0f, w->face_alpha);
            } else {
                ui_draw_frame_alpha(1, (f32) w->x, (f32) w->y, 128.0f, 96.0f, w->face_alpha);
            }
            if (w->face < 0xFF && w->old_face < 0xFF && w->face != w->old_face) {
                evt_draw_image(w->kind, w->old_face, 0, w->x + 0x40, w->y + 0x30, fh - 8, 0x58, 0, 0, -1, -1, w->face_xfade | 0x80808000);
                evt_draw_image(w->kind, w->face, 0, w->x + 0x40, w->y + 0x30, fh - 8, 0x58, 0, 0, -1, -1, (0x80 - w->face_xfade) | 0x80808000);
            } else if (w->face < 0xFF) {
                evt_draw_image(w->kind, w->face, 0, w->x + 0x40, w->y + 0x30, fh - 8, 0x58, 0, 0, -1, -1, w->face_alpha | 0x80808000);
            } else if (w->old_face < 0xFF) {
                evt_draw_image(w->kind, w->old_face, 0, w->x + 0x40, w->y + 0x30, fh - 8, 0x58, 0, 0, -1, -1, w->face_alpha | 0x80808000);
            }
            if (w->kind == 1) {
                ui_draw_frame(2, &fc2, (f32) (w->x + 0x10), (f32) w->y, 96.0f, 96.0f);
            }
            ui_draw_frame(2, &fc2, (f32) w->x, (f32) w->y, 128.0f, 96.0f);
            shown = 1;
        }
        if (w->text < 0xFFFF || w->old_text < 0xFFFF) {
            GXColor tc = { 0, 0, 0, 0 };

            tc.r = w->color[0];
            tc.g = w->color[1];
            tc.b = w->color[2];
            tc.a = w->text_alpha;
            tc2 = tc;
            if (w->text < 0xFFFF && w->old_text < 0xFFFF && w->text != w->old_text) {
                tc2.a = w->text_xfade;
                if (w->wrap) {
                    evt_draw_msg_wrapped(shown, w->old_text, &tc2, (f32) (w->x + 0x80), (f32) w->y);
                } else {
                    evt_draw_msg_line(shown, w->old_text, &tc2, (f32) (w->x + 0x80), (f32) w->y);
                }
                tc2.a = 0x80 - w->text_xfade;
                if (w->wrap) {
                    evt_draw_msg_wrapped(shown, w->text, &tc2, (f32) (w->x + 0x80), (f32) w->y);
                } else {
                    evt_draw_msg_line(shown, w->text, &tc2, (f32) (w->x + 0x80), (f32) w->y);
                }
            } else if (w->text < 0xFFFF) {
                if (w->wrap) {
                    evt_draw_msg_wrapped(shown, w->text, &tc2, (f32) (w->x + 0x80), (f32) w->y);
                } else {
                    evt_draw_msg_line(shown, w->text, &tc2, (f32) (w->x + 0x80), (f32) w->y);
                }
            } else if (w->old_text < 0xFFFF) {
                if (w->wrap) {
                    evt_draw_msg_wrapped(shown, w->old_text, &tc2, (f32) (w->x + 0x80), (f32) w->y);
                } else {
                    evt_draw_msg_line(shown, w->old_text, &tc2, (f32) (w->x + 0x80), (f32) w->y);
                }
            }
            if (g->sel == j && w->face < 0xFF) {
                u32 icon = sys_frame_count_get() / 10 % 3 + 0x4A;

                ui_draw_icon_alpha(icon, (f32) (w->x + 0x250), (f32) (w->y + 0x50), 16.0f, 16.0f, 0x80);
            }
        }
    }
    evt_fill_screen(g->curtain_color[1] | g->curtain[1].alpha, 0.0f, 0.0f, 640.0f, 480.0f);
    if (sys_step_get() == 0) {
        tex_slot_main_capture(0, 1);
    }
    return 1;
}

/* Draws a message word-wrapped to 40 glyphs a line; framed draws it left aligned, else centred. */
void evt_draw_msg_wrapped(int framed, int msg, GXColor* color, f32 x, f32 y)
{
    u16 punct[0x100];
    u16 text[0x100];
    u16 line[0x100];
    int nt;
    int i;
    u16 nl;
    u16 sp;
    int cnt;
    int len;
    int lines;
    int run;
    int flush;
    int j;
    int k;
    int n; /* the punctuation count first, then the line's y offset (the original reuses one variable) */

    nl = text_newline_code();
    sp = text_space_code();
    n = text_get_message(0x100, punct, 4);
    nt = text_get_message(0x100, text, msg);
    len = 0;
    lines = 0;
    cnt = n + text_format_codes(0x100 - n, &punct[n], 0, "!?");
    for (i = 0; i < cnt; i++) {
        punct[i] |= 0x2000;
    }
    x = 10.0f + x;
    y = 10.0f + y;
    i = 0;
    n = 0;
    while (i < nt) {
        flush = 0;
        run = 0;
        if (nl == (text[i] & 0x1FFF)) {
            flush = 1;
        } else {
            for (j = i; j < nt; j++, run++) {
                int code = text[j] & 0x1FFF;
                if (nl == code || sp == code) {
                    break;
                }
            }
            if (len + run > 0x28) {
                for (k = 0; k < cnt; k++) {
                    if (text[i] == (punct[k] & 0x1FFF)) {
                        text[i] = punct[k];
                        break;
                    }
                }
                if (k >= cnt) {
                    flush = 1;
                }
            }
        }
        if (flush) {
            if (framed) {
                evt_draw_codes_left(len, line, color, x, y + (f32) n, 24.0f, 24.0f, 1.0f);
            } else {
                evt_draw_codes_centred(len, line, color, 320.0f, y + (f32) n, 24.0f, 24.0f, 1.0f);
            }
            len = 0;
            n += 0x19;
            lines++;
        }
        run = run > 1 ? run : 1;
        for (j = 0; j < run; j++) {
            u16 code = text[i];
            if (nl != (code & 0x1FFF)) {
                line[len++] = code;
            }
            i++;
        }
    }
    if (framed) {
        evt_draw_codes_left(len, line, color, x, y + (f32) (lines * 0x19), 24.0f, 24.0f, 1.0f);
    } else {
        evt_draw_codes_centred(len, line, color, 320.0f, y + (f32) (lines * 0x19), 24.0f, 24.0f, 1.0f);
    }
}

/* Draws a message on one line; framed draws it left aligned, else centred. */
void evt_draw_msg_line(int framed, int msg, GXColor* color, f32 x, f32 y)
{
    u16 buf[0x100];
    int count = text_get_message(0x100, buf, msg);

    if (framed) {
        evt_draw_codes_left(count, buf, color, 10.0f + x, 10.0f + y, 24.0f, 24.0f, 1.0f);
    } else {
        evt_draw_codes_centred(count, buf, color, 320.0f, 10.0f + y, 24.0f, 24.0f, 1.0f);
    }
}

/* Draws a left-aligned line with a dark shadow, squeezed to fit 440 pixels. */
int evt_draw_codes_left(int count, u16* codes, GXColor* color, f32 x, f32 y, f32 sx, f32 sy, f32 spacing)
{
    GXColor shadow2;
    f32 width;
    GXColor shadow = { 0, 0, 0, 0 };

    shadow.r = color->r >> 4;
    shadow.g = color->b >> 4;
    shadow.b = color->b >> 4;
    shadow.a = color->a;
    shadow2 = shadow;
    width = 40.0f * sx;
    if (count == 0 || codes == NULL) {
        return 0;
    }
    text_measure(count, codes, &width, NULL, sx, sy, spacing);
    if (width > 440.0f) {
        sx *= 440.0f / width;
    }
    text_draw_codes(&shadow2, count, codes, x + 2.0f, y + 2.0f, sx, sy, spacing);
    text_draw_codes(color, count, codes, x, y, sx, sy, spacing);
    return 1;
}

/* Draws glyphs centred at x with a dark shadow. Returns 0 when there is nothing to draw. */
int evt_draw_codes_centred(int count, u16* codes, GXColor* color, f32 x, f32 y, f32 sx, f32 sy, f32 spacing)
{
    GXColor shadow2;
    f32 width;
    GXColor shadow = { 0, 0, 0, 0 };

    shadow.r = color->r >> 4;
    shadow.g = color->b >> 4;
    shadow.b = color->b >> 4;
    shadow.a = color->a;
    shadow2 = shadow;
    width = 40.0f * sx;
    if (count == 0 || codes == NULL) {
        return 0;
    }
    text_measure(count, codes, &width, NULL, sx, sy, spacing);
    x = x - width / 2.0f;
    text_draw_codes(&shadow2, count, codes, x + 2.0f, y + 2.0f, sx, sy, spacing);
    text_draw_codes(color, count, codes, x, y, sx, sy, spacing);
    return 1;
}

/* Draws part of an asset image centred at (x, y); a negative source rectangle takes the whole image. */
int evt_draw_image(u8 kind, AssetSub sub, int index, int x, int y, int w, int h, int sx0, int sy0, int sx1, int sy1, u32 color)
{
    TplDescriptor* tex = asset_get_image(kind, sub, index);
    TplImage* img;
    DrawQuad q;

    if (tex == NULL) {
        return 0;
    }
    img = tex->image;
    if (sx0 < 0) {
        sx0 = 0;
    }
    if (sy0 < 0) {
        sy0 = 0;
    }
    if (sx1 < 0) {
        sx1 = img->width;
    }
    if (sy1 < 0) {
        sy1 = img->height;
    }
    if (w < 0) {
        w = sx1 - sx0;
    }
    if (h < 0) {
        h = sy1 - sy0;
    }
    x = (int) ((f32) x - 320.0f);
    y = (int) ((f32) y - 240.0f);
    q.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
    q.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X2;
    q.layers = 1;
    q.extra = 0;
    q.vtx_prog_lo = GFX_VTX_PROG_ONE_COLOR_UV_POS_X2;
    q.vtx_prog_hi = 0;
    q.next = 0;
    q.flags |= GFX_PRIM_Z_ALWAYS;
    prim_set_blend_mode((GfxPrim*) &q, 0);
    prim_set_tex((GfxPrim*) &q, (GameTexBuf*) tex, 0, 0, 0, 0, 0);
    prim_set_mtx((GfxPrim*) &q, 2);
    q.tex0.color.r = (color >> 24) & 0xFF;
    q.tex0.color.g = (color >> 16) & 0xFF;
    q.tex0.color.b = (color >> 8) & 0xFF;
    q.tex0.color.a = color & 0xFF;
    q.tex0.u = (f32) sx0 / (f32) img->width;
    q.tex0.v = (f32) sy0 / (f32) img->height;
    q.uv1.u = (f32) sx1 / (f32) img->width;
    q.uv1.v = (f32) sy1 / (f32) img->height;
    q.x0 = (f32) (x - w / 2);
    q.y0 = (f32) (y - h / 2);
    q.z0 = 633.0f;
    q.x1 = (f32) (x + w / 2);
    q.y1 = (f32) (y + h / 2);
    q.z1 = 633.0f;
    gfx_draw_prim((GfxPrim*) &q);
    return 1;
}

/* Fills the whole 640 by 480 screen with an RGBA colour. */
void evt_fill_screen(u32 color, f32 x, f32 y, f32 w, f32 h)
{
    DrawRect rect;

    x -= 320.0f;
    y -= 240.0f;
    rect.flags = GFX_PRIM_RECT;
    rect.tag = GFX_PRIM_SIZE_ONE_COLOR_POS_X2;
    rect.layers = 1;
    rect.extra = 0;
    rect.vtx_prog_lo = GFX_VTX_PROG_ONE_COLOR_POS_X2;
    rect.vtx_prog_hi = 0;
    rect.next = 0;
    rect.flags |= GFX_PRIM_Z_ALWAYS;
    prim_set_blend_mode((GfxPrim*) &rect, 0);
    prim_set_mtx((GfxPrim*) &rect, 2);
    rect.color.r = (color >> 24) & 0xFF;
    rect.color.g = (color >> 16) & 0xFF;
    rect.color.b = (color >> 8) & 0xFF;
    rect.color.a = color & 0xFF;
    rect.x0 = x;
    rect.y0 = y;
    rect.z0 = 633.0f;
    rect.x1 = x + w;
    rect.y1 = y + h;
    rect.z1 = 633.0f;
    gfx_draw_prim((GfxPrim*) &rect);
}

/* Whether a script runs. */
int evt_is_running(void)
{
    return evt_state.pc != NULL;
}

/* Whether a script runs with its no-shadow flag set. */
int evt_no_shadow(void)
{
    if (evt_state.pc == NULL) {
        return 0;
    }
    return evt_state.no_shadow != 0;
}

/* Shows message text with a portrait face in window slot 0..2; another slot clears all windows. Returns 0 when no
   script runs. */
int evt_talk(int slot, int text, int kind, int face, int wide)
{
    EvtState* g = &evt_state;
    EvtWindow* w;
    int i;

    if (g->pc == NULL) {
        return 0;
    }
    if (slot >= 0 && slot < 3) {
        w = &g->win[slot];
        w->text = text;
        w->face = face;
        w->wide = wide != 0;
        w->closing = 0;
        w->wrap = 1;
        w->kind = kind;
        if (face >= 0 && face < 0xFF) {
            if (w->old_face < 0xFF && w->old_face != face) {
                w->face_xfade = 0x80;
            }
            w->face_goal = 0x80;
        } else {
            w->face_goal = 0;
        }
        if ((u16) text < 0xFFFF) {
            if (w->old_text < 0xFFFF && w->old_text != (u16) text) {
                w->text_xfade = 0x80;
            }
            w->text_goal = 0x80;
        } else {
            w->text_goal = 0;
        }
        g->sel = slot;
    } else {
        w = g->win;
        for (i = 0; i < EVT_WINDOW_COUNT; i++, w++) {
            w->text = 0xFFFF;
            w->face = 0xFF;
            w->face_goal = 0;
            w->face_xfade = 0;
            w->text_goal = 0;
            w->text_xfade = 0;
        }
    }
    return 1;
}

/* Whether a script runs and window sel (16 or more: any) is still showing or fading something. */
int evt_window_busy(int sel)
{
    EvtState* g = &evt_state;
    EvtWindow* w = g->win;
    int busy = 0;
    int i;

    if (g->pc == NULL) {
        return 0;
    }
    if (sel >= EVT_WINDOW_COUNT) {
        sel = -1;
    }
    for (i = 0; i < EVT_WINDOW_COUNT; i++, w++) {
        if (sel >= 0 && sel != i) {
            continue;
        }
        if (w->text < 0xFFFF || w->old_text < 0xFFFF || w->face < 0xFF || w->old_face < 0xFF) {
            if (w->closing) {
                if (w->y >= -0x22) {
                    busy = 1;
                    break;
                }
            } else if (w->face_alpha != w->face_goal || w->text_alpha != w->text_goal || w->face_xfade != 0 || w->text_xfade != 0) {
                busy = 1;
                break;
            }
        }
    }
    return busy;
}

/* Whether a script runs and the selected window is a portrait window. */
int evt_portrait_selected(void)
{
    if (evt_state.pc == NULL) {
        return 0;
    }
    return evt_state.sel < 3;
}
