/* Effect module b110: see effect/effect.h and docs/effect-lib.md. Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x3D8 */
#include "effect/lib/burst/fx_burst_p2_init.inc" /* @text 0x638 */
#include "effect/lib/burst/fx_burst_p2_update.inc" /* @text 0xA38 */
#include "effect/lib/burst/fx_burst_p2_place.inc" /* @text 0xEA0 */
#include "effect/lib/burst/fx_burst_p2_draw.inc" /* @text 0x1220 */
#include "effect/lib/burst/fx_burst_p2_motes_place.inc" /* @text 0x17BC */
#include "effect/lib/burst/fx_burst_p2_spray_draw.inc" /* @text 0x19FC */
#include "effect/lib/burst/fx_burst_q_init.inc" /* @text 0x1F6C */
#include "effect/lib/burst/fx_burst_q_update.inc" /* @text 0x247C */
#include "effect/lib/ring/fx_rings12_place.inc" /* @text 0x28F4 */
#include "effect/lib/burst/fx_burst_q_rings_draw.inc" /* @text 0x2B34 */
#include "effect/lib/ring/fx_pairs192_place.inc" /* @text 0x3024 */
#include "effect/lib/burst/fx_burst_q_pairs_draw.inc" /* @text 0x320C */
#include "effect/lib/common/fx_tail03_dead.inc"
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */

/*
 * The effect function of b110: the controller with the two end points and two parts, P (FxBurstP2, +0x30C: 128 motes
 * and 64 spray motes on two lines from the first target's attachment points 0 and 1, both lifted by 2) and Q (FxBurstQ,
 * after P). The start runs both inits (their results are ignored). Each frame updates the end points and line starts,
 * runs part P until it is over and part Q once part P has reached stage 4, and pushes the stages on at fixed frames;
 * it ends when part P is over, or after frame 250.
 */
s32 _unresolved(FxWaveCtl* ctl, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block before this function's own literals
     * (docs/effect-lib.md, "Float literals are pooled when a function is compiled"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxBurstP2* p = (FxBurstP2*)(ctl + 1);
    FxBurstQ* q = (FxBurstQ*)((u8*)p + 0x1648);
    Vec dir;
    s32 tgt_model;
    s32 src_model;
    s32 ret;

    if (cmd >= 0) {
        fx_burst_p2_init(ctl, cmd, p);
        fx_burst_q_init(ctl, cmd, q);
        ctl->done = 0;
        ctl->frame = 0;
        ctl->t = 0;
        ctl->scale.x = 1.0f;
        ctl->scale.y = 1.0f;
        ctl->scale.z = 1.0f;
        ctl->rx = 0;
        ctl->ry = 0;
        ctl->rz = 0;
        fx_set_target_joints2(0x3F, 0x49, 1);
        return 0;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    tgt_model = effect_get_arg_c();
    src_model = effect_get_arg_b();
    battle_model_attach_pos(tgt_model, 0, &ctl->src);
    battle_model_attach_pos(src_model, 0, &ctl->p2);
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
    battle_model_attach_pos(tgt_model, 0, &p->path[0]);
    p->path[0].y += 2.0f;
    battle_model_attach_pos(tgt_model, 1, &p->path[1]);
    p->path[1].y += 2.0f;
    if (ctl->frame >= 0 && p->stage < FX_STAGE_DONE) {
        fx_burst_p2_update(ctl, cmd, p);
    }
    if (p->stage >= 4 && q->stage < FX_STAGE_DONE) {
        fx_burst_q_update(ctl, cmd, q);
    }
    if (ctl->frame >= 0x32 && p->stage < 2) {
        p->stage = 2;
    }
    if (ctl->frame >= 0x9B && p->stage < FX_STAGE_END) {
        p->stage = FX_STAGE_END;
    }
    if (ctl->frame >= 0xAA && q->stage < FX_STAGE_END) {
        q->stage = FX_STAGE_END;
    }
    if (p->stage == FX_STAGE_DONE) {
        ctl->done = FX_STAGE_DONE;
    }
    if (ctl->frame > 0xFA) {
        ctl->done = FX_STAGE_DONE;
        ctl->running = 0;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->running != 0) {
        return EFFECT_RESULT_HIT_HOLD;
    }
    ret = EFFECT_RESULT_DONE;
    if (ctl->done != FX_STAGE_DONE) {
        ret = 0;
    }
    return ret;
}
