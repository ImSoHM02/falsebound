/*
 * The game's main(): start-up, then the endless per-frame loop. One iteration
 * is one displayed frame; a frame lasts GameSysState.min_retraces (2) vertical
 * retraces, so logic and drawing run at 30 Hz. See docs/game-structs.md,
 * section 2.
 *
 * Build note: this unit only matches when the compiler inlines the two
 * `static inline` helpers below (-inline auto, or any mode that honours
 * `inline`); the rest of the game code is built with -inline off
 * (docs/matching-notes.md). The seven volatile locals of main() stay in memory
 * in the original (they are reloaded after every call).
 */
#include <dolphin/dvd.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <game/camera.h>
#include <game/dvd_file.h>
#include <game/game.h>
#include <game/gxstate.h>
#include <game/light.h>
#include <game/pad.h>
#include <game/save.h>
#include <game/sound_if.h>
#include <game/sys_init.h>
#include <game/unit_80094AD8.h>
#include <game/unit_8009C110.h>

/* Colour of the debug overlay quad (the alpha is filled in from the debug level). */
static const GXColor overlay_color = { 0x80, 0x80, 0x80, 0x00 };
/* Neutral colour with (u0, v0) = (0, 0), and (u1, v1) = (1, 1), of the full-screen snapshot quad. */
static const DrawQuadTex snapshot_tex0 = { { 0x80, 0x80, 0x80, 0x80 }, 0.0f, 0.0f };
static const DrawQuadUV snapshot_uv1 = { 1.0f, 1.0f };

static inline GXColor overlay_color_for(int level) {
    GXColor color = overlay_color;
    color.a = level * 8 + 0x30;
    return color;
}

/* Draws the snapshot of the last frame over the whole HUD screen (behind the pause and disc error screens). */
static inline void draw_snapshot_quad(void) {
    DrawQuad q;
    q.flags = 0x807;
    q.tag = 0x48;
    q.layers = 1;
    q.extra = 0;
    q.unkC = 0x9D9DB;
    q.unk8 = 0;
    q.unk4 = 0;
    q.flags |= 0x40000;
    prim_set_main_tex((GfxPrim*)&q, 0);
    prim_set_mtx((GfxPrim*)&q, 2);
    q.tex0 = snapshot_tex0;
    q.x0 = -320.0f;
    q.y0 = -240.0f;
    q.z0 = 633.0f;
    q.uv1 = snapshot_uv1;
    q.x1 = 320.0f;
    q.y1 = 240.0f;
    q.z1 = 633.0f;
    gfx_draw_prim((GfxPrim*)&q);
}

void main(void) {
    volatile int snapshot_valid = 0; /* the previous frame was captured into the snapshot texture */
    volatile int disc_error = 0;     /* the disc error screen is up (sound paused) */
    volatile int frame_index;        /* counts loop iterations, never read */

    game_init();
    frame_index = 0;
    for (;;) {
        volatile int disc = fn_8009E018();   /* drive state: < 0 or 1 = fine, 0 fatal, 2..6 errors */
        volatile int paused = fn_8009D7F4(); /* SYSFLAG_PAUSED */
        volatile u32 start_retrace = VIGetRetraceCount();
        volatile u32 elapsed;

        /* Soft reset, unless the memory card screen is busy writing. */
        if (game_pad_update()) {
            int do_reset = 1;
            if (fn_8009E25C() && save_is_busy()) {
                do_reset = 0;
            }
            if (do_reset) {
                int no_disc = DVDCheckDisk() == 0;
                game_shutdown();
                OSResetSystem(no_disc, 0, 0);
            }
        }
        fn_8009D9A4();
        dvd_loader_tick();

    again:
        if (disc_error) {
            /* Disc error screen: no game logic, the scene is not drawn. */
            fn_8009E150();
            if (disc < 0 || disc == 1) {
                fn_800CA3C4();
                disc_error = 0;
                goto again;
            }
            if (cam_select(1)) {
                gfx_begin_frame(0);
                if (snapshot_valid && tex_slot_main_get()) {
                    draw_snapshot_quad();
                }
                fn_8009DD88(disc);
                gfx_end_frame(0);
                cam_end_current();
            }
        } else if (paused) {
            /* Pause screen: START unpauses. */
            fn_8009E150();
            if (disc >= 0 && disc != 1) {
                fn_800CA43C();
                fn_8009D854(1);
                disc_error = 1;
                goto again;
            }
            if (game_pad_query(0, PAD_Q_TRIGGER, HSD_PAD_START)) {
                fn_8009D814(0);
            }
            if (cam_select(1)) {
                gfx_begin_frame(0);
                if (snapshot_valid && tex_slot_main_get()) {
                    draw_snapshot_quad();
                }
                fn_8009DB5C();
                gfx_end_frame(0);
                cam_end_current();
            }
        } else {
            /* Normal frame: one logic tick, then the 3D passes, then the HUD pass. */
            if (disc >= 0 && disc != 1) {
                fn_800CA43C();
                fn_8009D854(1);
                disc_error = 1;
            } else if (cam_select(0)) {
                fn_8009C268(); /* scene update */
            }
            fn_8009E150();
            if (cam_select(0)) {
                cam_update_model_cam();
                light_begin(-1);
                gfx_begin_frame(1);
                fn_8009C72C(); /* scene 3D pass */
                gfx_end_frame(1);
                gfx_begin_frame(0);
                fn_8009C6E0();
                gfx_end_frame(0);
                light_end(-1);
                cam_end_current();
            }
            if (cam_select(1)) {
                gfx_begin_frame(0);
                fn_8009C598(); /* scene 2D / HUD pass */
                if (fn_8009E1A8()) {
                    gfx_draw_screen_copy(0, 0.0f, 0.5f);
                }
                if (snapshot_valid) {
                    int level = fn_8009E1E8();
                    if (level > 0) {
                        GXColor color = overlay_color_for(level);

                        gfx_draw_main_tex_fullscreen(0, &color);
                    }
                }
                fn_80094E50();
                fn_8009D9A8();
                gfx_end_frame(0);
                cam_end_current();
            }
            /* Capture the finished frame for the pause / disc error screens. */
            if (fn_8009D874() || fn_8009D834()) {
                snapshot_valid = tex_slot_main_capture(0, 1);
                fn_8009D854(0);
            } else {
                snapshot_valid = 0;
            }
        }

        /* End of frame: finish the XFB copy, then wait for the retraces. */
        fn_8009E130();
        fn_8009D9A0();
        fn_8009E100();
        fn_8009D99C();
        elapsed = fn_8009E094(start_retrace);
        fn_8009D924(fn_8009D8B4() ? 0 : elapsed);
        fn_8009D8D4(fn_8009D8F4());
        fn_8009D948();
        frame_index++;
    }
}
