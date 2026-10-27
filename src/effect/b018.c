/*
 * Effect module b018. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* The library wave start, uncalled: its literals open the pool (this module's own start follows _unresolved). */
#include "effect/lib/wave/fx_wave_init_lib.inc"

#include "effect/lib/line/fx_line_quads.inc" /* @text 0xDCC */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x11D0 */
#include "effect/lib/wave/fx_wave_update.inc" /* @text 0x1430 */
#include "effect/lib/wave/fx_wave_rings16_pts.inc" /* @text 0x2030 */
#include "effect/lib/wave/fx_wave_rings16_draw.inc" /* @text 0x233C */
#include "effect/lib/wave/fx_wave_rings16.inc" /* @text 0x2790 */
#include "effect/lib/wave/fx_wave_discs_draw.inc" /* @text 0x29BC */
#include "effect/lib/wave/fx_wave_fields.inc" /* @text 0x2DE4 */
#include "effect/lib/wave/fx_wave_fields_draw.inc" /* @text 0x30AC */
#include "effect/lib/wave/fx_wave_helices.inc" /* @text 0x33E0 */
#include "effect/lib/wave/fx_wave_helices_draw.inc" /* @text 0x36B8 */
#include "effect/lib/wave/fx_wave_table.inc" /* @text 0x3A14 */
#include "effect/lib/wave/fx_wave_table_draw.inc" /* @text 0x3B28 */
#include "effect/lib/wave/fx_wave_ring.inc" /* @text 0x3F0C */
#include "effect/lib/wave/fx_wave_ring_draw.inc" /* @text 0x40E8 */
#include "effect/lib/wave/fx_wave_shape.inc" /* @text 0x43FC */
#include "effect/lib/wave/fx_wave_shape_draw.inc" /* @text 0x45C0 */
#include "effect/lib/trail/fx_trail_init_lib.inc"
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x48CC */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x4A64 */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x4C20 */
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
/* @text 0x30 _unresolved (size 0x428) */

/* The module's own starts (fx_wave_init at @text 0x458, fx_trail_init_b018 at @text 0xBD4) are compiled after _unresolved:
 * their new literals end the pool. */
#define FXTI_NAME fx_trail_init_b018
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
static s32 fx_wave_init(FxWaveCtl* ctl, s32 unused, FxWaveWork* w);
static s32 FXTI_NAME(void* unused0, s32 unused1, FxTrailWork* w);

/*
 * The work area of effect b018 (the wave): the controller with the two end points and the view matrices,
 * the wave state (rings, helices, discs) and the state of the 128 trails. It is an image of nothing on
 * disc: the module lays it out itself.
 */
typedef struct B018Work {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x2D0 */ u8 pad2d0[0x30C - 0x2D0];
    /* 0x30C */ FxWaveWork wave;
} B018Work;

s32 _unresolved(B018Work* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (as in wave/wr_unresolved.inc). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    Vec dir;
    Vec p0;
    Vec p1;
    FxWaveWork* wv = &w->wave;
    FxTrailWork* tr = (FxTrailWork*)(wv + 1);
    s32 t0;
    s32 t1;
    s32 ret;

    if (cmd >= 0) {
        fx_wave_init(&w->ctl, cmd, wv);
        fx_trail_init_b018(w, cmd, tr);
        w->ctl.done = 0;
        w->ctl.frame = 0;
        w->ctl.t = 0;
        w->ctl.scale.x = 1.0f;
        w->ctl.scale.y = 1.0f;
        w->ctl.scale.z = 1.0f;
        w->ctl.rx = 0;
        w->ctl.ry = 0;
        w->ctl.rz = 0;
        fx_set_target_joints2(0x50, 0x26, 1);
        return 0;
    }
    w->ctl.running = 0;
    cam_copy_view_mtx(w->ctl.view);
    cam_get_billboard_mtx(w->ctl.base);
    t0 = effect_get_arg_c();
    t1 = effect_get_arg_b();
    battle_model_attach_pos(t0, 0, &p0);
    battle_model_attach_pos(t0, 1, &p1);
    if (w->ctl.frame < 0x3C) {
        PSVECAdd(&p0, &p1, &w->ctl.src);
        w->ctl.src.x = w->ctl.src.x / 2.0f;
        w->ctl.src.y = w->ctl.src.y / 2.0f;
        w->ctl.src.z = w->ctl.src.z / 2.0f;
    }
    battle_model_attach_pos(t1, 0, &w->ctl.p2);
    PSVECSubtract(&w->ctl.p2, &w->ctl.src, &w->ctl.dir);
    if (w->ctl.frame == 0) {
        w->ctl.mid0 = w->ctl.src;
        w->ctl.dst = w->ctl.p2;
        w->ctl.dir0 = w->ctl.dir;
    }
    dir = w->ctl.dir;
    w->ctl.dirs.x = dir.x * (f32)w->ctl.t / 65536.0f;
    w->ctl.dirs.y = dir.y * (f32)w->ctl.t / 65536.0f;
    w->ctl.dirs.z = dir.z * (f32)w->ctl.t / 65536.0f;
    if (w->ctl.frame >= 0xA && tr->mode < 0x10000) {
        fx_trails_step((FxTrailHost*)w, cmd, tr);
    }
    if (w->ctl.frame >= 0xF && wv->stage < 0x10000) {
        fx_wave_update(&w->ctl, cmd, wv);
    }
    if (w->ctl.frame >= 0x28 && tr->mode < 0xFFFF) {
        tr->mode = 0xFFFF;
    }
    if (w->ctl.frame >= 0x32 && wv->stage < 1) {
        wv->stage = 1;
    }
    if (w->ctl.frame >= 0x3A && wv->stage < 2) {
        wv->stage = 2;
    }
    if (w->ctl.frame >= 0x3E && wv->stage < 3) {
        wv->stage = 4;
    }
    if (w->ctl.frame >= 0x7A && wv->stage < 0xFFFF) {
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
        w->ctl.done = 0x10000;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.running != 0) {
        return 3;
    }
    ret = 5;
    if (w->ctl.done != 0x10000) {
        ret = 0;
    }
    return ret;
}

#include "effect/lib/wave/fx_wave_init.inc"
#include "effect/lib/trail/fx_trail_init.inc"
