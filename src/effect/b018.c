/*
 * Effect module b018. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/wave/fx_wave_init.inc" /* @text 0x458 */
/* @text 0xBD4 fn_68_BD4 (size 0x1F8) */

/* Start state of the trail work area of effect b018: 128 trails spread round the ring, with the ring constants. */
static s32 fn_68_BD4(void* unused0, s32 unused1, FxTrailWork* w)
{
    s32 i;

    w->tex = (GameTexBuf*)fn_8008FC84(4, 0, 0x26);
    w->tick = 0;
    w->flag18 = 1;
    w->mode = 0;
    for (i = 0; i < 128; i++) {
        w->prog[i] = (i * -0x5800) / 128;
        w->laps[i] = 0;
    }
    w->base = 0x300;
    w->speed = 0x3C;
    w->radius = 24.0f;
    w->width = 0.4f;
    w->k32c = 0.1f;
    w->step = 0x600;
    w->height = 0.0f;
    w->height = 0.0f;
    w->h338[0] = 0x20;
    w->h338[1] = 0x20;
    w->h338[2] = 0;
    w->h338[3] = 0;
    w->h338[4] = 0x20;
    w->h338[5] = 0x20;
    w->col_a[0] = 0x40;
    w->col_a[1] = 0x40;
    w->col_a[2] = 0x80;
    w->alpha = 0xFF;
    w->col_b[0] = 0x40;
    w->col_b[1] = 0x40;
    w->col_b[2] = 0x80;
    w->alpha_b = 0xFF;
    return w->tex ? 0 : 5;
}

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
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x48CC */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x4A64 */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x4C20 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x428) */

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
    Vec p1;
    Vec p0;
    Vec dir;
    FxWaveWork* wv = &w->wave;
    FxTrailWork* tr = (FxTrailWork*)(wv + 1);
    s32 t0;
    s32 t1;

    if (cmd >= 0) {
        fx_wave_init(&w->ctl, cmd, wv);
        fn_68_BD4(w, cmd, tr);
        w->ctl.done = 0;
        w->ctl.frame = 0;
        w->ctl.t = 0;
        w->ctl.scale.x = 1.0f;
        w->ctl.scale.y = 1.0f;
        w->ctl.scale.z = 1.0f;
        w->ctl.rx = 0;
        w->ctl.ry = 0;
        w->ctl.rz = 0;
        t0 = fn_800A8684();
        t1 = fn_800A86A4();
        fn_800ACEB0(t0, 0, 0x50);
        fn_800ACEB0(t0, 1, 0x26);
        fn_800ACEB0(t1, 0, 1);
        return 0;
    }
    w->ctl.running = 0;
    fn_80093340(w->ctl.view);
    fn_800930D8(w->ctl.base);
    t0 = fn_800A8684();
    t1 = fn_800A86A4();
    fn_800ACE40(t0, 0, &p0);
    fn_800ACE40(t0, 1, &p1);
    if (w->ctl.frame < 0x3C) {
        PSVECAdd(&p0, &p1, &w->ctl.src);
        w->ctl.src.x = w->ctl.src.x * 0.5f;
        w->ctl.src.y = w->ctl.src.y * 0.5f;
        w->ctl.src.z = w->ctl.src.z * 0.5f;
    }
    fn_800ACE40(t1, 0, &w->ctl.p2);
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
        if (wv->fade >= 0x8000) {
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
    if (w->ctl.done == 0x10000) {
        return 5;
    }
    return 0;
}
