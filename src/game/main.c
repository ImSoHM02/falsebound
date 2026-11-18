/*
 * The game's main(): start-up, then the endless per-frame loop. One iteration
 * is one displayed frame; a frame lasts GameSysState.min_retraces (2) vertical
 * retraces, so logic and drawing run at 30 Hz. See docs/game-structs.md,
 * section 2.
 *
 * Build note: this unit only matches when the compiler inlines the two
 * `static inline` helpers below (-inline auto, or any mode that honours
 * `inline`). The rest of the game code is built with -inline off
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
#include <game/fade.h>
#include <game/scene.h>

/* Colour of the debug overlay quad (the alpha is filled in from the debug level). */
static const GXColor overlay_color = { 0x80, 0x80, 0x80, 0x00 };
/* Neutral colour with (u0, v0) = (0, 0), and (u1, v1) = (1, 1), of the full-screen snapshot quad. */
static const DrawQuadTex snapshot_tex0 = { { 0x80, 0x80, 0x80, 0x80 }, 0.0f, 0.0f };
static const DrawQuadUV snapshot_uv1 = { 1.0f, 1.0f };

/* Colour of the AUTOBLUR overlay quad for a debug level: alpha level * 8 + 0x30. */
static inline GXColor overlay_color_for(int level) {
    GXColor color = overlay_color;
    color.a = level * 8 + 0x30;
    return color;
}

/* Draws the snapshot of the last frame over the whole HUD screen (behind the pause and disc error screens). */
static inline void draw_snapshot_quad(void) {
    DrawQuad q;
    q.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
    q.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X2;
    q.layers = 1;
    q.extra = 0;
    q.vtx_prog_lo = GFX_VTX_PROG_ONE_COLOR_UV_POS_X2;
    q.vtx_prog_hi = 0;
    q.next = 0;
    q.flags |= GFX_PRIM_Z_ALWAYS;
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

/* Entry point: game start-up, then the frame loop (soft reset, disc error and pause screens, one logic tick and the 3D
   and HUD passes, frame wait). Never returns. */
void main(void) {
    volatile int snapshot_valid = 0; /* the previous frame was captured into the snapshot texture */
    volatile int disc_error = 0;     /* the disc error screen is up (sound paused) */
    volatile int frame_index;        /* counts loop iterations, never read */

    game_init();
    frame_index = 0;
    for (;;) {
        volatile int disc = disc_status_map();   /* drive state: < 0 or 1 = fine, 0 fatal, 2..6 errors */
        volatile int paused = sys_paused_get(); /* SYSFLAG_PAUSED */
        volatile u32 start_retrace = VIGetRetraceCount();
        volatile u32 elapsed;

        /* Soft reset, unless the memory card screen is busy writing. */
        if (game_pad_update()) {
            int do_reset = 1;
            if (sys_save_busy() && save_is_busy()) {
                do_reset = 0;
            }
            if (do_reset) {
                int no_disc = DVDCheckDisk() == 0;
                game_shutdown();
                OSResetSystem(no_disc, 0, 0);
            }
        }
        dbg_nop3();
        dvd_loader_tick();

    again:
        if (disc_error) {
            /* Disc error screen: no game logic, the scene is not drawn. */
            frame_begin();
            if (disc < 0 || disc == 1) {
                snd_resume();
                disc_error = 0;
                goto again;
            }
            if (cam_select(1)) {
                gfx_begin_frame(0);
                if (snapshot_valid && tex_slot_main_get()) {
                    draw_snapshot_quad();
                }
                disc_error_draw(disc);
                gfx_end_frame(0);
                cam_end_current();
            }
        } else if (paused) {
            /* Pause screen: START unpauses. */
            frame_begin();
            if (disc >= 0 && disc != 1) {
                snd_pause();
                sys_disc_error_set(1);
                disc_error = 1;
                goto again;
            }
            if (game_pad_query(0, PAD_Q_TRIGGER, HSD_PAD_START)) {
                sys_paused_set(0);
            }
            if (cam_select(1)) {
                gfx_begin_frame(0);
                if (snapshot_valid && tex_slot_main_get()) {
                    draw_snapshot_quad();
                }
                pause_overlay_draw();
                gfx_end_frame(0);
                cam_end_current();
            }
        } else {
            /* Normal frame: one logic tick, then the 3D passes, then the HUD pass. */
            if (disc >= 0 && disc != 1) {
                snd_pause();
                sys_disc_error_set(1);
                disc_error = 1;
            } else if (cam_select(0)) {
                scene_update(); /* scene update */
            }
            frame_begin();
            if (cam_select(0)) {
                cam_update_model_cam();
                light_begin(-1);
                gfx_begin_frame(1);
                scene_draw_3d(); /* scene 3D pass */
                gfx_end_frame(1);
                gfx_begin_frame(0);
                scene_draw_3d_hudcam();
                gfx_end_frame(0);
                light_end(-1);
                cam_end_current();
            }
            if (cam_select(1)) {
                gfx_begin_frame(0);
                scene_draw_hud(); /* scene 2D / HUD pass */
                if (dbg_rect_enabled()) {
                    gfx_draw_screen_copy(0, 0.0f, 0.5f);
                }
                if (snapshot_valid) {
                    int level = dbg_overlay_get();
                    if (level > 0) {
                        GXColor color = overlay_color_for(level);

                        gfx_draw_main_tex_fullscreen(0, &color);
                    }
                }
                fade_draw();
                fade_screen_text();
                gfx_end_frame(0);
                cam_end_current();
            }
            /* Capture the finished frame for the pause / disc error screens. */
            if (sys_step_get() || sys_disc_error_get()) {
                snapshot_valid = tex_slot_main_capture(0, 1);
                sys_disc_error_set(0);
            } else {
                snapshot_valid = 0;
            }
        }

        /* End of frame: finish the XFB copy, then wait for the retraces. */
        frame_end_hsd();
        dbg_nop2();
        frame_end_xfb();
        dbg_nop1();
        elapsed = vi_wait_frame(start_retrace);
        sys_frame_retraces_set(sys_lockstep_get() ? 0 : elapsed);
        sys_lockstep_set(sys_flag80_get());
        sys_frame_count_inc();
        frame_index++;
    }
}
