/* Effect module b123: see effect/effect.h and docs/effect-lib.md. Each @text line is the function at that .text offset. */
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
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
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
    s32 tgt_model;
    s32 src_model;

    tgt_model = effect_get_arg_c();
    src_model = effect_get_arg_b();
    battle_model_set_attach_joint(tgt_model, 0, 0x16);
    battle_model_set_attach_joint(tgt_model, 1, 0x15);
    battle_model_set_attach_joint(tgt_model, 2, 0x23);
    battle_model_set_attach_joint(tgt_model, 3, 0x24);
    battle_model_set_attach_joint(tgt_model, 4, 0x25);
    battle_model_set_attach_joint(tgt_model, 5, 0x26);
    battle_model_set_attach_joint(src_model, 0, 1);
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
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxSurgeWork* s = &w->s;
    FxVolleyWork* volley = (FxVolleyWork*)(s + 1);
    FxB123Cam* cam_copy = (FxB123Cam*)s;
    Vec dir;
    s32 frame_no;
    s32 i;
    s32 tgt_model;
    s32 src_model;
    s32 ret;

    if (cmd >= 0) {
        cam_get_eye(0, &s->cam_eye);
        cam_get_interest(0, &s->cam_at);
        fx_surge_init_p2(&w->ctl, cmd, s);
        fx_volley_init_p1(&w->ctl, cmd, volley);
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
    tgt_model = effect_get_arg_c();
    src_model = effect_get_arg_b();
    battle_model_attach_pos(tgt_model, 0, &w->ctl.src);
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
    battle_model_attach_pos(tgt_model, 0, &s->sb);
    battle_model_attach_pos(tgt_model, 1, &s->sa);
    if (w->ctl.frame >= 0x1E && s->stage < FX_STAGE_DONE) {
        fx_surge_step(&w->ctl, cmd, s);
    }
    for (i = 0; i < volley->count; i++) {
        if (volley->hit[i] <= 0) {
            battle_model_attach_pos(tgt_model, i + 2, &volley->pos[i]);
        }
    }
    if (w->ctl.frame >= 0x49 && volley->stage < FX_STAGE_DONE) {
        fx_volley_step_r1(&w->ctl, cmd, volley);
    }
    if (w->ctl.frame >= 0x3C && s->stage < FX_STAGE_CLOSE) {
        s->stage = FX_STAGE_CLOSE;
    }
    if (w->ctl.frame >= 0x5A && s->stage < FX_STAGE_END) {
        s->stage = FX_STAGE_END;
    }
    if (w->ctl.frame >= 0x7C && volley->stage < 5) {
        volley->stage = 5;
    }
    if (w->ctl.frame >= 0xA0 && volley->stage < FX_STAGE_END) {
        volley->stage = FX_STAGE_END;
    }
    if (volley->stage == FX_STAGE_DONE) {
        w->ctl.done = FX_STAGE_DONE;
    } else {
        frame_no = w->ctl.frame;
        if (frame_no >= 0x7D && frame_no < 0xAF) {
            f32 amp;
            f32 decay;
            f32 dz;
            f32 dx;

            /* The first test is never true inside this window (a leftover of another timing). */
            if (frame_no >= 0x1F && frame_no < 0x48) {
                dx = 0.0f * math_sin(frame_no << 13);
                amp = 3.0f * math_sin((w->ctl.frame << 14) + 0x4000);
                dz = 0.0f * math_sin(w->ctl.frame * 0x3000 + 0x4000);
            } else {
                dx = 0.0f * math_sin(frame_no << 13);
                decay = 8.0f * (f32)(frame_no - 0x7D);
                amp = (8.0f - decay / 50.0f) * math_sin((w->ctl.frame << 14) + 0x4000);
                dz = 0.0f * math_sin(w->ctl.frame * 0x3000 + 0x4000);
            }
            cam_copy->cam[2] = cam_copy->cam[0];
            cam_copy->cam[3] = cam_copy->cam[1];
            cam_copy->cam[2].y = cam_copy->cam[2].y + amp;
            cam_copy->cam[3].y = cam_copy->cam[3].y + amp;
            cam_copy->cam[2].x = cam_copy->cam[2].x + dx;
            cam_copy->cam[3].x = cam_copy->cam[3].x + dx;
            cam_copy->cam[2].z = cam_copy->cam[2].z + dz;
            cam_copy->cam[3].z = cam_copy->cam[3].z + dz;
            cam_set_eye(0, &cam_copy->cam[2]);
            cam_set_interest(0, &cam_copy->cam[3]);
        } else {
            cam_set_eye(0, &s->cam_eye);
            cam_set_interest(0, &s->cam_at);
        }
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.frame >= 0x12C) {
        return EFFECT_RESULT_DONE;
    }
    if (w->ctl.running != 0) {
        return EFFECT_RESULT_HIT_HOLD;
    }
    ret = EFFECT_RESULT_DONE;
    if (w->ctl.done != FX_STAGE_DONE) {
        ret = 0;
    }
    return ret;
}

#include "effect/lib/surge/fx_surge_init_p2.inc" /* @text 0x62C */
#include "effect/lib/volley/fx_volley_init_p1.inc" /* @text 0xC30 */
