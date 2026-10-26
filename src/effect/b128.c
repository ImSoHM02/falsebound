/*
 * Effect module b128. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxvolley.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/volley/fx_volley_init.inc" /* @text 0x548 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xBAC */
#include "effect/lib/volley/fx_volley_step.inc" /* @text 0xE0C */
#include "effect/lib/volley/fx_volley_place.inc" /* @text 0x177C */
#include "effect/lib/volley/fx_volley_disc_draw.inc" /* @text 0x1A4C */
#include "effect/lib/volley/fx_volley_trail_place.inc" /* @text 0x1FA0 */
#include "effect/lib/volley/fx_volley_trail_draw.inc" /* @text 0x2200 */
#include "effect/lib/volley/fx_volley_sparks_place.inc" /* @text 0x2564 */
#include "effect/lib/ring/fx_pairs128_draw_r8.inc" /* @text 0x277C */
#include "effect/lib/ring/fx_motes96_place_r1.inc" /* @text 0x2B44 */
#include "effect/lib/orb/fx_orbs3_draw_r3.inc" /* @text 0x2D64 */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light34.inc" /* @text 0x4 */

/* The controller and the volley's work area (+0x30C). */
typedef struct FxVolleyTop {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x2D0 */ u8 pad2d0[0x30C - 0x2D0];
    /* 0x30C */ FxVolleyWork v;
} FxVolleyTop;

/*
 * The start's attachment points: shots 0..11 start at points 0x3B, 0x44, 0x3C, 0x45, 0x3D, 0x46, 0x3F, 0x47, 0x40,
 * 0x39, 0x41, 0x3A of the first target, the impact at point 1 of the second. An inline helper in the original: its two
 * values are frontend temporaries (the arg_b result copy is coalesced into its variable, which MWCC only does for
 * temporaries), while the frame part's t0/t1 are the function's named locals (no coalescing there).
 */
static inline void fx_b128_attach_points(void)
{
    s32 t0;
    s32 t1;

    t0 = effect_get_arg_c();
    t1 = effect_get_arg_b();
    battle_model_set_attach_joint(t0, 0, 0x3B);
    battle_model_set_attach_joint(t0, 1, 0x44);
    battle_model_set_attach_joint(t0, 2, 0x3C);
    battle_model_set_attach_joint(t0, 3, 0x45);
    battle_model_set_attach_joint(t0, 4, 0x3D);
    battle_model_set_attach_joint(t0, 5, 0x46);
    battle_model_set_attach_joint(t0, 6, 0x3F);
    battle_model_set_attach_joint(t0, 7, 0x47);
    battle_model_set_attach_joint(t0, 8, 0x40);
    battle_model_set_attach_joint(t0, 9, 0x39);
    battle_model_set_attach_joint(t0, 10, 0x41);
    battle_model_set_attach_joint(t0, 11, 0x3A);
    battle_model_set_attach_joint(t1, 0, 1);
}

/*
 * The effect function of b128: the start saves the camera's eye and interest, runs the volley init and sets
 * attachment points 0..11 of the first target (the start points of the 12 shots) and 1 of the second. Each frame the
 * shots that have not started yet take their start point again, the volley runs from frame 0x28, its impact starts at
 * frame 0x58 (stage 5) and it fades from frame 0xAA; from frame 0x5A to 0xB3 the camera bobs up and down by
 * 3 sin(frame * 0x4000) (eye and interest together) and is put back afterwards. The effect ends after frame 0xFA or
 * when the volley is over.
 */
s32 _unresolved(FxVolleyTop* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxVolleyWork* v = &w->v;
    Vec dir;
    s32 f;
    s32 i;
    s32 t0;
    s32 t1;
    s32 ret;

    if (cmd >= 0) {
        cam_get_eye(0, &v->cam[0]);
        cam_get_interest(0, &v->cam[1]);
        fx_volley_init(&w->ctl, cmd, v);
        w->ctl.done = 0;
        w->ctl.frame = 0;
        w->ctl.t = 0;
        w->ctl.scale.x = 1.0f;
        w->ctl.scale.y = 1.0f;
        w->ctl.scale.z = 1.0f;
        w->ctl.rx = 0;
        w->ctl.ry = 0;
        w->ctl.rz = 0;
        fx_b128_attach_points();
        return 0;
    }
    w->ctl.running = 0;
    cam_copy_view_mtx(w->ctl.view);
    cam_get_billboard_mtx(w->ctl.base);
    t0 = effect_get_arg_c();
    t1 = effect_get_arg_b();
    battle_model_attach_pos(t0, 0, &w->ctl.src);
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
    for (i = 0; i < v->count; i++) {
        if (v->hit[i] <= 0) {
            battle_model_attach_pos(t0, i, &v->pos[i]);
        }
    }
    if (w->ctl.frame >= 0x28 && v->stage < 0x10000) {
        fx_volley_step(&w->ctl, cmd, v);
    }
    if (w->ctl.frame >= 0x58 && v->stage < 5) {
        v->stage = 5;
    }
    if (w->ctl.frame >= 0xAA && v->stage < 0xFFFF) {
        v->stage = 0xFFFF;
    }
    if (v->stage == 0x10000) {
        w->ctl.done = 0x10000;
    } else {
        f32 amp;
        f32 zero = 0.0f;

        f = w->ctl.frame;
        if (f >= 0x5A && f < 0xB4) {
            math_sin(f << 13);
            amp = 3.0f * math_sin((w->ctl.frame << 14) + 0x4000);
            math_sin(w->ctl.frame * 0x3000 + 0x4000);
            v->cam[2] = v->cam[0];
            v->cam[3] = v->cam[1];
            v->cam[2].y = v->cam[2].y + amp;
            v->cam[3].y = v->cam[3].y + amp;
            v->cam[2].x = v->cam[2].x + zero;
            v->cam[3].x = v->cam[3].x + zero;
            v->cam[2].z = v->cam[2].z + zero;
            v->cam[3].z = v->cam[3].z + zero;
            cam_set_eye(0, &v->cam[2]);
            cam_set_interest(0, &v->cam[3]);
        } else {
            cam_set_eye(0, &v->cam[0]);
            cam_set_interest(0, &v->cam[1]);
        }
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.frame > 0xFA) {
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
