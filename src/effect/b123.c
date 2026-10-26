/*
 * Effect module b123. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxvolley.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/surge/fx_surge_init_dead.inc"
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x12A0 */
#include "effect/lib/surge/fx_surge_step.inc" /* @text 0x1500 */
#include "effect/lib/surge/fx_surge_sparks_place.inc" /* @text 0x1F1C */
#include "effect/lib/sprite/fx_sparks128_draw_r1.inc" /* @text 0x21C0 */
#include "effect/lib/misc/fx_streak1_place.inc" /* @text 0x24CC */
#include "effect/lib/surge/fx_surge_streak_draw.inc" /* @text 0x2594 */
#include "effect/lib/surge/fx_surge_bursts_place.inc" /* @text 0x2994 */
#include "effect/lib/surge/fx_surge_bursts_draw.inc" /* @text 0x2F04 */
#include "effect/lib/prim/fx_pulses4_step.inc" /* @text 0x36E4 */
#include "effect/lib/surge/fx_surge_pulses_draw.inc" /* @text 0x388C */
#include "effect/lib/volley/fx_volley_init.inc"
#include "effect/lib/volley/fx_volley_step_r1.inc" /* @text 0x3EDC */
#include "effect/lib/volley/fx_volley_place.inc" /* @text 0x484C */
#include "effect/lib/volley/fx_volley_disc_draw.inc" /* @text 0x4B1C */
#include "effect/lib/volley/fx_volley_trail_place.inc" /* @text 0x5070 */
#include "effect/lib/volley/fx_volley_trail_draw.inc" /* @text 0x52D0 */
#include "effect/lib/volley/fx_volley_sparks_place.inc" /* @text 0x5634 */
#include "effect/lib/ring/fx_pairs128_draw_r5.inc" /* @text 0x584C */
#include "effect/lib/ring/fx_motes96_place_r1.inc" /* @text 0x5C14 */
#include "effect/lib/orb/fx_orbs3_draw_r3.inc" /* @text 0x5E34 */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light34.inc" /* @text 0x4 */
static s32 fx_surge_init_p2(FxWaveCtl* ctl, s32 unused, FxSurgeWork* w);
static s32 fx_volley_init_p1(FxWaveCtl* ctl, s32 cmd, FxVolleyWork* w);

/* The controller, the surge's work area (+0x30C) and the volley's (after it). */
typedef struct FxB123Top {
    /* 0x0000 */ FxWaveCtl ctl;
    /* 0x02D0 */ u8 pad2d0[0x30C - 0x2D0];
    /* 0x030C */ FxSurgeWork s;
    /* 0x23A0 */ FxVolleyWork v;
} FxB123Top;

/* The camera copies at the head of FxSurgeWork: the saved eye and interest (cam_eye, cam_at) and the shaken ones. */
typedef struct FxB123Cam {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ Vec cam[4];
} FxB123Cam;

/* The start's attachment points (an inline helper in the original, as in b128: its values are temporaries). */
static inline void fx_b123_attach_points(void)
{
    s32 t0;
    s32 t1;

    t0 = effect_get_arg_c();
    t1 = effect_get_arg_b();
    battle_model_set_attach_joint(t0, 0, 0x16);
    battle_model_set_attach_joint(t0, 1, 0x15);
    battle_model_set_attach_joint(t0, 2, 0x23);
    battle_model_set_attach_joint(t0, 3, 0x24);
    battle_model_set_attach_joint(t0, 4, 0x25);
    battle_model_set_attach_joint(t0, 5, 0x26);
    battle_model_set_attach_joint(t1, 0, 1);
}

/*
 * The effect function of b123: the surge of b132 (red light) followed by a volley of four shots. The start saves the
 * camera's eye and interest, runs both inits and sets attachment points 0x16, 0x15 (the surge's streak) and 0x23..0x26
 * of the first target and 1 of the second. Each frame the surge runs from frame 0x1E (closing at 0x3C, fading at 0x5A);
 * shots that have not started take their start point (attachment point i + 2) and the volley runs from frame 0x49, its
 * impact from 0x7C, fading from 0xA0. From frame 0x7D to 0xAE the camera bobs by (8 - 8 (f - 0x7D) / 50) sin(f * 0x4000)
 * and is put back otherwise until the volley is over; the effect ends at frame 0x12C.
 */
s32 _unresolved(FxB123Top* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxSurgeWork* s = &w->s;
    FxVolleyWork* v = (FxVolleyWork*)(s + 1);
    FxB123Cam* c = (FxB123Cam*)s;
    Vec dir;
    s32 f;
    s32 i;
    s32 t0;
    s32 t1;
    s32 ret;

    if (cmd >= 0) {
        cam_get_eye(0, &s->cam_eye);
        cam_get_interest(0, &s->cam_at);
        fx_surge_init_p2(&w->ctl, cmd, s);
        fx_volley_init_p1(&w->ctl, cmd, v);
        w->ctl.done = 0;
        w->ctl.running = 0;
        w->ctl.frame = 0;
        w->ctl.t = 0;
        w->ctl.scale.x = 1.0f;
        w->ctl.scale.y = 1.0f;
        w->ctl.scale.z = 1.0f;
        w->ctl.rx = 0;
        w->ctl.ry = 0;
        w->ctl.rz = 0;
        fx_b123_attach_points();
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
    battle_model_attach_pos(t0, 0, &s->sb);
    battle_model_attach_pos(t0, 1, &s->sa);
    if (w->ctl.frame >= 0x1E && s->stage < 0x10000) {
        fx_surge_step(&w->ctl, cmd, s);
    }
    for (i = 0; i < v->count; i++) {
        if (v->hit[i] <= 0) {
            battle_model_attach_pos(t0, i + 2, &v->pos[i]);
        }
    }
    if (w->ctl.frame >= 0x49 && v->stage < 0x10000) {
        fx_volley_step_r1(&w->ctl, cmd, v);
    }
    if (w->ctl.frame >= 0x3C && s->stage < 0xFFFE) {
        s->stage = 0xFFFE;
    }
    if (w->ctl.frame >= 0x5A && s->stage < 0xFFFF) {
        s->stage = 0xFFFF;
    }
    if (w->ctl.frame >= 0x7C && v->stage < 5) {
        v->stage = 5;
    }
    if (w->ctl.frame >= 0xA0 && v->stage < 0xFFFF) {
        v->stage = 0xFFFF;
    }
    if (v->stage == 0x10000) {
        w->ctl.done = 0x10000;
    } else {
        f = w->ctl.frame;
        if (f >= 0x7D && f < 0xAF) {
            f32 amp;
            f32 t;
            f32 dz;
            f32 dx;

            /* The first test is never true inside this window (a leftover of another timing). */
            if (f >= 0x1F && f < 0x48) {
                dx = 0.0f * math_sin(f << 13);
                amp = 3.0f * math_sin((w->ctl.frame << 14) + 0x4000);
                dz = 0.0f * math_sin(w->ctl.frame * 0x3000 + 0x4000);
            } else {
                dx = 0.0f * math_sin(f << 13);
                t = 8.0f * (f32)(f - 0x7D);
                amp = (8.0f - t / 50.0f) * math_sin((w->ctl.frame << 14) + 0x4000);
                dz = 0.0f * math_sin(w->ctl.frame * 0x3000 + 0x4000);
            }
            c->cam[2] = c->cam[0];
            c->cam[3] = c->cam[1];
            c->cam[2].y = c->cam[2].y + amp;
            c->cam[3].y = c->cam[3].y + amp;
            c->cam[2].x = c->cam[2].x + dx;
            c->cam[3].x = c->cam[3].x + dx;
            c->cam[2].z = c->cam[2].z + dz;
            c->cam[3].z = c->cam[3].z + dz;
            cam_set_eye(0, &c->cam[2]);
            cam_set_interest(0, &c->cam[3]);
        } else {
            cam_set_eye(0, &s->cam_eye);
            cam_set_interest(0, &s->cam_at);
        }
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.frame >= 0x12C) {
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

#include "effect/lib/surge/fx_surge_init_p2.inc" /* @text 0x62C */
#include "effect/lib/volley/fx_volley_init_p1.inc" /* @text 0xC30 */
