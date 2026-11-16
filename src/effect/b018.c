/* Effect module b018: see effect/effect.h and docs/effect-lib.md. Each @text line is the function at that .text offset. */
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
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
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
    /* 0x30C */ FxWaveWork wave;
} B018Work;

s32 _unresolved(B018Work* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (as in wave/wr_unresolved.inc). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    Vec dir;
    Vec joint_a;
    Vec joint_b;
    FxWaveWork* wave_work = &w->wave;
    FxTrailWork* trails = (FxTrailWork*)(wave_work + 1);
    s32 tgt_model;
    s32 src_model;
    s32 ret;

    if (cmd >= 0) {
        fx_wave_init(&w->ctl, cmd, wave_work);
        fx_trail_init_b018(w, cmd, trails);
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
    tgt_model = effect_get_arg_c();
    src_model = effect_get_arg_b();
    battle_model_attach_pos(tgt_model, 0, &joint_a);
    battle_model_attach_pos(tgt_model, 1, &joint_b);
    if (w->ctl.frame < 0x3C) {
        PSVECAdd(&joint_a, &joint_b, &w->ctl.src);
        w->ctl.src.x = w->ctl.src.x / 2.0f;
        w->ctl.src.y = w->ctl.src.y / 2.0f;
        w->ctl.src.z = w->ctl.src.z / 2.0f;
    }
    battle_model_attach_pos(src_model, 0, &w->ctl.p2);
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
    if (w->ctl.frame >= 0xA && trails->mode < 0x10000) {
        fx_trails_step((FxTrailHost*)w, cmd, trails);
    }
    if (w->ctl.frame >= 0xF && wave_work->stage < FX_STAGE_DONE) {
        fx_wave_update(&w->ctl, cmd, wave_work);
    }
    if (w->ctl.frame >= 0x28 && trails->mode < 0xFFFF) {
        trails->mode = 0xFFFF;
    }
    if (w->ctl.frame >= 0x32 && wave_work->stage < 1) {
        wave_work->stage = 1;
    }
    if (w->ctl.frame >= 0x3A && wave_work->stage < 2) {
        wave_work->stage = 2;
    }
    if (w->ctl.frame >= 0x3E && wave_work->stage < 3) {
        wave_work->stage = 4;
    }
    if (w->ctl.frame >= 0x7A && wave_work->stage < FX_STAGE_END) {
        wave_work->stage = FX_STAGE_END;
    }
    if (wave_work->stage == FX_STAGE_END) {
        if (wave_work->fade < 0x4000) {
            wave_work->fade += 0x600;
        } else {
            wave_work->fade += 0x300;
        }
        if (0x8000 <= wave_work->fade) {
            wave_work->fade = 0x8000;
        }
    }
    if (wave_work->stage == FX_STAGE_DONE) {
        w->ctl.done = FX_STAGE_DONE;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.running != 0) {
        return EFFECT_RESULT_HIT_HOLD;
    }
    ret = EFFECT_RESULT_DONE;
    if (w->ctl.done != FX_STAGE_DONE) {
        ret = 0;
    }
    return ret;
}

#include "effect/lib/wave/fx_wave_init.inc"
#include "effect/lib/trail/fx_trail_init.inc"
