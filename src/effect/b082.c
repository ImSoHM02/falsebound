/*
 * Effect module b082. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* The library stream start, uncalled: its literals open the pool (this module's own start follows _unresolved). */
#include "effect/lib/streams/fx_streams_init_dead.inc"
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x109C */
#include "effect/lib/line/fx_line_quads3.inc" /* @text 0x12FC */
#include "effect/lib/streams/fx_streams_update.inc" /* @text 0x16A0 */
#include "effect/lib/funnel/fx_orbit64c_place_r2.inc" /* @text 0x267C */
#include "effect/lib/funnel/fx_orbit64c_draw_r3.inc" /* @text 0x2A70 */
#include "effect/lib/ring/fx_band2c_place.inc" /* @text 0x2DF4 */
#include "effect/lib/ring/fx_band2_draw_r1.inc" /* @text 0x2FB4 */
#include "effect/lib/streams/fx_streams32_place.inc" /* @text 0x33D4 */
#include "effect/lib/streams/fx_streams32_draw.inc" /* @text 0x37FC */
#include "effect/lib/ring/fx_sphere64_place.inc" /* @text 0x3D50 */
#include "effect/lib/orb/fx_helix64b_draw_r3.inc" /* @text 0x3FA4 */
#include "effect/lib/ring/fx_halo33b_place.inc" /* @text 0x42B8 */
#include "effect/lib/ring/fx_halo33_draw_r3.inc" /* @text 0x447C */
#include "effect/lib/streams/fx_streams80_place.inc" /* @text 0x4788 */
#include "effect/lib/trail/fx_streams80_draw.inc" /* @text 0x4BEC */
#include "effect/lib/ring/fx_rings16x2_place.inc" /* @text 0x4F8C */
#include "effect/lib/ring/fx_discs16_draw_r1.inc" /* @text 0x522C */
/* The arc start, uncalled: its 0.2 and 128 sit here in the pool (the real one follows _unresolved). */
#include "effect/lib/arc/fx_arc_init_dead.inc"
#include "effect/lib/arc/fx_arc_step.inc" /* @text 0x5650 */
#include "effect/lib/arc/fx_arc_place.inc" /* @text 0x5C3C */
#include "effect/lib/arc/fx_arc_draw.inc" /* @text 0x5ED4 */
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
/* @text 0x30 _unresolved (size 0x428): below */

/* The module's own starts (fx_streams_init at @text 0x458, fx_arc_init at @text 0xCBC) are compiled after
 * _unresolved. */
static s32 fx_streams_init(FxWaveCtl* ctl, s32 cmd, FxStreamsWork* w);
static s32 fx_arc_init(FxWaveCtl* ctl, s32 cmd, FxArcWork* w);

/*
 * The effect function of b082 (a stream burst with six lightning ribbons between the targets, see fxarc.h): the
 * controller with the two end points, the stream work area at +0x30C (FxStreamsWork) and the arc work area behind
 * it (+0xD2C). The start runs the stream init, then the arc init. Each frame it updates the end points, takes the
 * first target's first attachment point as the streams' origin, runs the streams and the arc, and pushes the
 * stages at 0, 0x3D, 0x41, 0x5A, 0x64 (which also starts the arc's end), 0x87 and 0xAA.
 */
s32 _unresolved(FxWaveCtl* ctl, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxStreamsWork* w = (FxStreamsWork*)((u8*)ctl + 0x30C);
    FxArcWork* ar = (FxArcWork*)((u8*)w + 0xA20);
    Vec dir;
    s32 a;
    s32 b;
    s32 ret;

    if (cmd >= 0) {
        ret = fx_streams_init(ctl, cmd, w);
        if (ret == 0) {
            ret = fx_arc_init(ctl, cmd, ar);
        }
        if (ret == 0) {
            ctl->done = 0;
            ctl->running = 0;
            ctl->frame = 0;
            ctl->t = 0;
            ctl->scale.x = 1.0f;
            ctl->scale.y = 1.0f;
            ctl->scale.z = 1.0f;
            ctl->rx = 0;
            ctl->ry = 0;
            ctl->rz = 0;
            fx_set_target_joints(1, 1);
            ret = 0;
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    a = effect_get_arg_c();
    b = effect_get_arg_b();
    battle_model_attach_pos(a, 0, &ctl->src);
    battle_model_attach_pos(b, 0, &ctl->p2);
    PSVECSubtract(&ctl->p2, &ctl->src, &ctl->dir);
    if (ctl->frame == 0) {
        ctl->mid0 = ctl->src;
        ctl->dst = ctl->p2;
        ctl->dir0 = ctl->dir;
    }
    dir = ctl->dir;
    ctl->dirs.x = dir.x * (f32)ctl->t / 65536.0f;
    ctl->dirs.y = dir.y * (f32)ctl->t / 65536.0f;
    ctl->dirs.z = dir.z * (f32)ctl->t / 65536.0f;
    battle_model_attach_pos(a, 0, &w->org_s);
    if (ctl->frame >= 0 && w->stage < 0x10000) {
        fx_streams_update(ctl, cmd, w);
    }
    if (ctl->frame >= 0 && ar->stage < 0x10000) {
        fx_arc_step(ctl, cmd, ar);
    }
    if (ctl->frame >= 0x64 && ar->stage < 0xFFFF) {
        ar->stage = 0xFFFF;
    }
    if (ctl->frame >= 0 && w->stage < 1) {
        w->stage = 1;
    }
    if (ctl->frame >= 0x3D && w->stage < 3) {
        w->stage = 3;
    }
    if (ctl->frame >= 0x41 && w->stage < 4) {
        w->stage = 4;
    }
    if (ctl->frame >= 0x5A && w->stage < 5) {
        w->stage = 5;
    }
    if (ctl->frame >= 0x64 && w->stage < 0xFFFE) {
        w->stage = 0xFFFE;
    }
    if (ctl->frame >= 0x87 && w->stage < 0xFFFF) {
        w->stage = 0xFFFF;
    }
    if (ctl->frame >= 0xAA && w->stage < 0x10000) {
        w->stage = 0x10000;
        ctl->running = 0;
    }
    if (w->stage == 0x10000) {
        ctl->done = 0x10000;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame >= 0x12C) {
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

#include "effect/lib/streams/fx_streams_init.inc"
#include "effect/lib/arc/fx_arc_init.inc"
