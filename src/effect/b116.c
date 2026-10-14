/*
 * Effect module b116. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/swirl/fx_swirl_init_dead.inc"
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x9EC */
#include "effect/lib/prim/fx_quad_screen_uv2.inc" /* @text 0xB88 */
#include "effect/lib/swirl/fx_swirl_update.inc" /* @text 0xF10 */
#include "effect/lib/swirl/fx_swirl_cyl_place.inc" /* @text 0x1A34 */
#include "effect/lib/swirl/fx_swirl_cyl_draw.inc" /* @text 0x1C48 */
#include "effect/lib/swirl/fx_swirl_b_place.inc" /* @text 0x23EC */
#include "effect/lib/swirl/fx_swirl_b_draw.inc" /* @text 0x2590 */
#include "effect/lib/swirl/fx_swirl_c_place.inc" /* @text 0x299C */
#include "effect/lib/swirl/fx_swirl_c_draw.inc" /* @text 0x2BE0 */
#include "effect/lib/swirl/fx_swirl_a_place.inc" /* @text 0x2FDC */
#include "effect/lib/swirl/fx_swirl_a_draw.inc" /* @text 0x3174 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x3BC) */

/*
 * The work area of effect b116 (the swirl): the controller with the two end points and the view matrices, then the
 * swirl state (cylinders and the three ring groups). It is an image of nothing on disc: the module lays it out itself.
 */
typedef struct B116Work {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x2D0 */ u8 pad2d0[0x30C - 0x2D0];
    /* 0x30C */ FxSwirlWork sw;
} B116Work;

s32 _unresolved(B116Work* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    Vec c;
    Vec b;
    Vec a;
    Vec dir;
    FxSwirlWork* sv = &w->sw;
    s32 s1;
    s32 t0;
    s32 t1;
    s32 ret;

    if (cmd >= 0) {
        fx_swirl_init_p1(&w->ctl, cmd, sv);
        w->ctl.done = 0;
        w->ctl.frame = 0;
        w->ctl.t = 0;
        w->ctl.scale.x = 1.0f;
        w->ctl.scale.y = 1.0f;
        w->ctl.scale.z = 1.0f;
        w->ctl.rx = 0;
        w->ctl.ry = 0;
        w->ctl.rz = 0;
        cmd = fn_800A8684();
        s1 = fn_800A86A4();
        fn_800ACEB0(cmd, 0, 0xA);
        fn_800ACEB0(cmd, 1, 8);
        fn_800ACEB0(cmd, 2, 0xB);
        fn_800ACEB0(s1, 0, 1);
        return 0;
    }
    w->ctl.running = 0;
    fn_80093340(w->ctl.view);
    fn_800930D8(w->ctl.base);
    t0 = fn_800A8684();
    t1 = fn_800A86A4();
    fn_800ACE40(t0, 0, &w->ctl.src);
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
    fn_800ACE40(t0, 0, &a);
    fn_800ACE40(t0, 1, &b);
    fn_800ACE40(t0, 2, &c);
    PSVECAdd(&a, &b, &w->ctl.src);
    PSVECAdd(&c, &w->ctl.src, &w->ctl.src);
    w->ctl.src.x = w->ctl.src.x / 3.0f;
    w->ctl.src.y = w->ctl.src.y / 3.0f;
    w->ctl.src.z = w->ctl.src.z / 3.0f;
    if (w->ctl.frame >= 0xA && sv->stage < 0x10000) {
        fx_swirl_update(&w->ctl, cmd, sv);
    }
    if (w->ctl.frame >= 0x57 && sv->stage < 4) {
        sv->stage = 4;
    }
    if (w->ctl.frame >= 0xB9 && sv->stage < 0xFFFF) {
        sv->stage = 0xFFFF;
    }
    if (sv->stage == 0xFFFF) {
        sv->fade += 0x500;
        if (sv->fade >= 0x4000) {
            sv->fade = 0x4000;
        }
    }
    if (sv->stage == 0x10000) {
        w->ctl.done = 0x10000;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.frame > 0x12C) {
        return 5;
    }
    if (w->ctl.running != 0) {
        return 3;
    }
    ret = 5;
    if (w->ctl.done != 0x10000) {
        ret = 0;
    }
    return ret;
}

#include "effect/lib/swirl/fx_swirl_init_p1.inc" /* @text 0x3EC */
