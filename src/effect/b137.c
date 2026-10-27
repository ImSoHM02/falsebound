/*
 * Effect module b137. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxb7.h>
#include <effect/lib/fxslf.h>
#include <effect/lib/fxwb137.h>

#include "effect/lib/pool_prefix.inc"

/* b137's wave start with the library amp_r, uncalled: its literals open the pool (the module's own starts follow
 * _unresolved). */
#include "effect/lib/wave/fx_wave_init_lib137.inc"
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xF2C */
#include "effect/lib/line/fx_line_quads3.inc" /* @text 0x118C */
#include "effect/lib/wave/fx_wave_update_b137.inc" /* @text 0x1530 */
#include "effect/lib/wave/fx_wave_twist12_b137.inc" /* @text 0x2160 */
#include "effect/lib/arc/fx_arc_draw_b137.inc" /* @text 0x2584 */
#include "effect/lib/wave/fx_wave_rings12_b137.inc" /* @text 0x2D0C */
#include "effect/lib/b7/fx_b7_disc_draw_b137.inc" /* @text 0x2EE4 */
#include "effect/lib/wave/fx_wave_fields_b137.inc" /* @text 0x32F4 */
#include "effect/lib/wave/fx_wave_fields_draw_r1.inc" /* @text 0x35EC */
#include "effect/lib/wave/fx_wave_helices_b137.inc" /* @text 0x3920 */
#include "effect/lib/rite/fx_rite_w_draw_b137.inc" /* @text 0x3C10 */
/* Work area of the wave table in this module (fields at this module's offsets; see wave/fx_wave_table_v.inc). */
typedef struct FxWaveTblWork {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec center;
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x660 - 0x24];
    /* 0x660 */ Vec center2;
    /* 0x66c */ f32 radius0;
    /* 0x670 */ f32 radius1;
    /* 0x674 */ u8 padr[0x688 - 0x674];
    /* 0x688 */ s32 phase;
    /* 0x68c */ f32 amp;
} FxWaveTblWork;

typedef struct FxWaveTblScratch {
    /* 0x0000 */ u8 pad0[0x418c];
    /* 0x418c */ f32 sin_tab[2][17];
    /* 0x4214 */ f32 cos_tab[2][17];
} FxWaveTblScratch;

#include "effect/lib/wave/fx_wave_table_v.inc" /* @text 0x3F74 */
#include "effect/lib/wave/fx_wave_table_draw_b137.inc" /* @text 0x4088 */
#include "effect/lib/wave/fx_wave_ring_r1.inc" /* @text 0x4458 */
#include "effect/lib/wave/fx_wave_ring_draw_r2.inc" /* @text 0x4634 */
#include "effect/lib/ring/fx_halo33_place_r3.inc" /* @text 0x4948 */
#include "effect/lib/ring/fx_halo33_draw_r4.inc" /* @text 0x4B0C */
/* The arc library start (b082's), uncalled: its 0.2 and 128 sit here in the pool. */
#include "effect/lib/arc/fx_arc_init.inc"
#include "effect/lib/arc/fx_arc_step.inc" /* @text 0x4E18 */
#include "effect/lib/arc/fx_arc_place.inc" /* @text 0x5404 */
#include "effect/lib/arc/fx_arc_draw.inc" /* @text 0x569C */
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
/* @text 0x30 _unresolved (size 0x3E0): below */

/* The module's own starts (fx_arc_init_b137 at @text 0x410, fx_wave_init_b137 at @text 0x7F8) are compiled after
 * _unresolved: the wave start's 32.0 ends the pool. */
static s32 fx_arc_init_b137(FxWaveCtl* ctl, s32 cmd, FxArcWork* w);
static s32 fx_wave_init_b137(FxWaveCtl* ctl, s32 unused, FxWaveWork_b137* w);

/*
 * The effect function of b137: the start runs the wave start (fx_wave_init_b137) and the arc start
 * (fx_arc_init_b137), resets the controller and selects joint set 1 on both masks. Each frame the source is the first
 * mask's attachment point 0 and the second point the second mask's; the arc part steps from the first frame and is
 * closed at frame 120, the wave part runs from frame 25 (stage 1 at 54, 2 at 55, 4 at 56, 0xFFFF at 120, then its fade
 * grows by 0x800 a frame up to 0x8000); the effect ends after frame 300.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxSlfCtl* ctl = (FxSlfCtl*)arg;
    FxWaveWork_b137* wv = (FxWaveWork_b137*)(ctl + 1);
    FxArcWork* ar = (FxArcWork*)(wv + 1);
    Vec dir;
    s32 t0;
    s32 t1;
    s32 ret;

    if (cmd >= 0) {
        fx_wave_init_b137(arg, cmd, wv);
        fx_arc_init_b137(arg, cmd, ar);
        ctl->done = 0;
        ctl->frame = 0;
        ctl->t = 0;
        ctl->scale.x = 1.0f;
        ctl->scale.y = 1.0f;
        ctl->scale.z = 1.0f;
        ctl->rx = 0;
        ctl->ry = 0;
        ctl->rz = 0;
        fx_set_target_joints(1, 1);
        return 0;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    t0 = effect_get_arg_c();
    t1 = effect_get_arg_b();
    battle_model_attach_pos(t0, 0, &ctl->src);
    battle_model_attach_pos(t1, 0, &ctl->p2);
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
    if (ctl->frame >= 0 && ar->stage < 0x10000) {
        fx_arc_step(arg, cmd, ar);
    }
    if (ctl->frame >= 0x19 && wv->stage < 0x10000) {
        fx_wave_update_b137(arg, cmd, wv);
    }
    if (ctl->frame >= 0x78 && ar->stage < 0xFFFF) {
        ar->stage = 0xFFFF;
    }
    if (ctl->frame >= 0x36 && wv->stage < 1) {
        wv->stage = 1;
    }
    if (ctl->frame >= 0x37 && wv->stage < 2) {
        wv->stage = 2;
    }
    if (ctl->frame >= 0x38 && wv->stage < 4) {
        wv->stage = 4;
    }
    if (ctl->frame >= 0x78 && wv->stage < 0xFFFF) {
        wv->stage = 0xFFFF;
    }
    if (wv->stage == 0xFFFF) {
        if (wv->fade < 0x4000) {
            wv->fade += 0x800;
        } else {
            wv->fade += 0x800;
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
    if (ctl->frame > 0x12C) {
        return 5;
    }
    if (ctl->running != 0) {
        return 3;
    }
    ret = 5;
    if (ctl->done != 0x10000) {
        ret = 0;
    }
    return ret;
}

#include "effect/lib/arc/fx_arc_init_b137.inc"
#include "effect/lib/wave/fx_wave_init_b137.inc"
