/*
 * The game's main(): start-up, then the endless per-frame loop (one iteration
 * is one displayed frame, 2 retraces = 30 Hz). See docs/game-structs.md
 * section 2.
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

#define HSD_PAD_START 0x1000

/* Colour of the debug overlay quad (alpha is set from the debug level). */
static const GXColor overlay_color = { 0x80, 0x80, 0x80, 0x00 };
/* Colour and (u0, v0) / (u1, v1) of the full-screen snapshot quad. */
static const DrawQuadTex snapshot_tex0 = { { 0x80, 0x80, 0x80, 0x80 }, 0.0f, 0.0f };
static const DrawQuadUV snapshot_uv1 = { 1.0f, 1.0f };

#define SNAPSHOT_QUAD                                                                              \
    {                                                                                              \
        DrawQuad q;                                                                                \
        q.flags = 0x807;                                                                           \
        q.layers = 1;                                                                              \
        q.tag = 0x48;                                                                              \
        q.extra = 0;                                                                               \
        q.flags |= 0x40000;                                                                        \
        q.unk4 = 0;                                                                                \
        q.unk8 = 0;                                                                                \
        q.unkC = 0x9D9DB;                                                                          \
        fn_8009F69C(&q, 0);                                                                        \
        fn_8009FAD4(&q, 2);                                                                        \
        q.tex0 = snapshot_tex0;                                                                    \
        q.x0 = -320.0f;                                                                            \
        q.y0 = -240.0f;                                                                            \
        q.z0 = 633.0f;                                                                             \
        q.uv1 = snapshot_uv1;                                                                      \
        q.x1 = 320.0f;                                                                             \
        q.y1 = 240.0f;                                                                             \
        q.z1 = 633.0f;                                                                             \
        fn_800A0C3C(&q);                                                                           \
    }

void main(void) {
    volatile int snapshot_valid = 0;
    volatile int sound_paused = 0;
    volatile int frame_index;

    game_init();
    frame_index = 0;
    for (;;) {
        volatile int disc = fn_8009E018();
        volatile int paused = fn_8009D7F4();
        volatile u32 start_retrace = VIGetRetraceCount();
        volatile u32 elapsed;

        if (fn_80092FC0()) {
            int do_reset = 1;
            if (fn_8009E25C() && fn_800D380C()) {
                do_reset = 0;
            }
            if (do_reset) {
                int no_disc = DVDCheckDisk() == 0;
                fn_8008F5A8();
                OSResetSystem(no_disc, 0, 0);
            }
        }
        fn_8009D9A4();
        fn_800923C0();

    again:
        if (sound_paused) {
            fn_8009E150();
            if (disc < 0 || disc == 1) {
                fn_800CA3C4();
                sound_paused = 0;
                goto again;
            }
            if (fn_80094460(1)) {
                fn_800A1E80(0);
                if (snapshot_valid && fn_8009F6CC()) SNAPSHOT_QUAD
                fn_8009DD88(disc);
                fn_800A1A44(0);
                fn_80094440();
            }
        } else if (paused) {
            fn_8009E150();
            if (disc >= 0 && disc != 1) {
                fn_800CA43C();
                fn_8009D854(1);
                sound_paused = 1;
                goto again;
            }
            if (fn_80092C84(0, PAD_Q_TRIGGER, HSD_PAD_START)) {
                fn_8009D814(0);
            }
            if (fn_80094460(1)) {
                fn_800A1E80(0);
                if (snapshot_valid && fn_8009F6CC()) SNAPSHOT_QUAD
                fn_8009DB5C();
                fn_800A1A44(0);
                fn_80094440();
            }
        } else {
            if (disc >= 0 && disc != 1) {
                fn_800CA43C();
                fn_8009D854(1);
                sound_paused = 1;
            } else if (fn_80094460(0)) {
                fn_8009C268();
            }
            fn_8009E150();
            if (fn_80094460(0)) {
                fn_8009360C();
                fn_800A3740(-1);
                fn_800A1E80(1);
                fn_8009C72C();
                fn_800A1A44(1);
                fn_800A1E80(0);
                fn_8009C6E0();
                fn_800A1A44(0);
                fn_800A36B0(-1);
                fn_80094440();
            }
            if (fn_80094460(1)) {
                fn_800A1E80(0);
                fn_8009C598();
                if (fn_8009E1A8()) {
                    fn_8009FB84(0, 0.0f, 0.5f);
                }
                if (snapshot_valid) {
                    int level = fn_8009E1E8();
                    if (level > 0) {
                        GXColor color = overlay_color;
                        color.a = level * 8 + 0x30;
                        fn_8009FCE8(0, color);
                    }
                }
                fn_80094E50();
                fn_8009D9A8();
                fn_800A1A44(0);
                fn_80094440();
            }
            if (fn_8009D874() || fn_8009D834()) {
                snapshot_valid = fn_8009F6DC(0, 1);
                fn_8009D854(0);
            } else {
                snapshot_valid = 0;
            }
        }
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
