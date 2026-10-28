/*
 * Effect module z061. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxslf.h>
#include <effect/lib/fxwz061.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (size 0x3AC): after fx_collect_targets_n_z061 below */
#include "effect/lib/line/fx_line_quads.inc" /* @text 0x704 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xB08 */
#include "effect/lib/wave/fx_wave_init_z061.inc" /* @text 0xD68 */
#include "effect/lib/wave/fx_wave_update_z061.inc" /* @text 0x15BC */
#include "effect/lib/wave/fx_wave_rings16_pts_z061.inc" /* @text 0x2220 */
#include "effect/lib/wave/fx_wave_rings16_draw_z061.inc" /* @text 0x2538 */
#include "effect/lib/wave/fx_wave_rings16_r1.inc" /* @text 0x29A8 */
#include "effect/lib/wave/fx_wave_discs_draw_z061.inc" /* @text 0x2BD4 */
#include "effect/lib/wave/fx_wave_fields_r1.inc" /* @text 0x3004 */
#include "effect/lib/wave/fx_wave_fields_draw_z061.inc" /* @text 0x32CC */
#include "effect/lib/wave/fx_wave_helices_r1.inc" /* @text 0x3608 */
#include "effect/lib/wave/fx_wave_helices_draw_z061.inc" /* @text 0x38E0 */
/* Work area of the wave table in this module (fields at this module's offsets; see wave/fx_wave_table_v.inc). */
typedef struct FxWaveTblWork {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec center;
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x9e0 - 0x24];
    /* 0x9e0 */ Vec center2;
    /* 0x9ec */ f32 radius0;
    /* 0x9f0 */ f32 radius1;
    /* 0x9f4 */ u8 padr[0xa08 - 0x9f4];
    /* 0xa08 */ s32 phase;
    /* 0xa0c */ f32 amp;
} FxWaveTblWork;

typedef struct FxWaveTblScratch {
    /* 0x0000 */ u8 pad0[0x57b8];
    /* 0x57b8 */ f32 sin_tab[2][17];
    /* 0x5840 */ f32 cos_tab[2][17];
} FxWaveTblScratch;

#include "effect/lib/wave/fx_wave_table_v.inc" /* @text 0x3C48 */
#include "effect/lib/wave/fx_wave_table_draw_r1.inc" /* @text 0x3D5C */
#include "effect/lib/wave/fx_wave_ring_z061.inc" /* @text 0x4140 */
#include "effect/lib/wave/fx_wave_ring_draw_r1.inc" /* @text 0x432C */
#include "effect/lib/ring/fx_halo33_place_r4.inc" /* @text 0x4640 */
#include "effect/lib/ring/fx_halo33_draw_r5.inc" /* @text 0x4804 */
#include "effect/lib/trail/fx_trail_init_lib.inc"
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x4B10 */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x4CA8 */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x4E64 */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_n_z061.inc" /* @text 0x30 */

/* The trail start (fx_trail_init_z061 at @text 0x50C) is compiled after _unresolved: its new literals end the pool. */
#define FXTI_NAME fx_trail_init_z061
#define FXTI_SPREAD 0x5800
#define FXTI_BASE 0x300
#define FXTI_SPEED 0x3C
#define FXTI_RADIUS 24.0f
#define FXTI_WIDTH 0.4f
#define FXTI_K32C 0.1f
#define FXTI_STEP 0x600
#define FXTI_COL_A0 0x40
#define FXTI_COL_A1 0x40
#define FXTI_COL_A2 0x80
#define FXTI_COL_B0 0x40
#define FXTI_COL_B1 0x40
#define FXTI_COL_B2 0x80
static s32 FXTI_NAME(void* unused0, s32 unused1, FxTrailWork* w);

/*
 * The effect function of z061: the start collects the targets (fx_collect_targets_n_z061), then runs the wave start
 * (fx_wave_init_z061) and the trail start (fx_trail_init_z061) while each works. On the first frame it takes the first target's
 * attachment point 0 as the source and the second mask's points as the wave targets; each frame it runs the trails
 * from frame 10 and the wave from frame 15, closes the trails at frame 40, pushes the wave's stage on (1 at 50, 2 at
 * 58, 4 at 62, 0xFFFF at 122) and grows its closing fade (0x600 per frame up to 0x4000, then 0x300, to 0x8000).
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxSlfCtl* ctl = (FxSlfCtl*)arg;
    FxWaveWork_z061* wv = (FxWaveWork_z061*)(ctl + 1);
    FxTrailWork* tr = (FxTrailWork*)(wv + 1);
    Vec dir;
    s32 i;
    s32 ret;

    if (cmd >= 0) {
        ret = fx_collect_targets_n_z061(ctl, cmd);
        if (ret == 0) {
            ret = fx_wave_init_z061((FxWaveCtl*)ctl, cmd, wv);
        }
        if (ret == 0) {
            ret = fx_trail_init_z061(ctl, cmd, tr);
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    effect_get_arg_c();
    effect_get_arg_b();
    if (ctl->frame == 0) {
        model_get_attach_pos(ctl->a[0], 0, &ctl->src);
        for (i = 0; i < ctl->nb; i++) {
            model_get_attach_pos(ctl->b[i], 0, &wv->pts30[i]);
        }
    }
    PSVECSubtract(&ctl->p2, &ctl->src, &ctl->dir);
    if (ctl->frame == 0) {
        ctl->src0 = ctl->src;
        ctl->p20 = ctl->p2;
        ctl->dir0 = ctl->dir;
    }
    dir = ctl->dir;
    ctl->dirs.x = dir.x * (f32)ctl->t / 65536.0f;
    ctl->dirs.y = dir.y * (f32)ctl->t / 65536.0f;
    ctl->dirs.z = dir.z * (f32)ctl->t / 65536.0f;
    if (ctl->frame >= 0xA && tr->mode < 0x10000) {
        fx_trails_step((FxTrailHost*)ctl, cmd, tr);
    }
    if (ctl->frame >= 0xF && wv->stage < 0x10000) {
        fx_wave_update_z061((FxWaveCtl*)ctl, cmd, wv);
    }
    if (ctl->frame >= 0x28 && tr->mode < 0xFFFF) {
        tr->mode = 0xFFFF;
    }
    if (ctl->frame >= 0x32 && wv->stage < 1) {
        wv->stage = 1;
    }
    if (ctl->frame >= 0x3A && wv->stage < 2) {
        wv->stage = 2;
    }
    if (ctl->frame >= 0x3E && wv->stage < 3) {
        wv->stage = 4;
    }
    if (ctl->frame >= 0x7A && wv->stage < 0xFFFF) {
        wv->stage = 0xFFFF;
    }
    if (wv->stage == 0xFFFF) {
        if (wv->fade < 0x4000) {
            wv->fade += 0x600;
        } else {
            wv->fade += 0x300;
        }
        if (0x8000 <= wv->fade) {
            wv->fade = 0x8000;
        }
    }
    if (wv->stage == 0x10000) {
        ctl->done = 0x10000;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->running != 0) {
        return 3;
    }
    ret = 5;
    if (ctl->done != 0x10000) {
        ret = 0;
    }
    return ret;
}

#include "effect/lib/wave/fx_wave_init_lib061.inc"
#include "effect/lib/trail/fx_trail_init.inc"
