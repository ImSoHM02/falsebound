/*
 * Effect module b110. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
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

/*
 * The effect function of b110: the controller with the two end points and two parts, P (FxBurstP2, +0x30C: 128 motes
 * and 64 spray motes on two lines from the first target's attachment points 0 and 1, both lifted by 2) and Q (FxBurstQ,
 * after P). The start runs both inits (their results are ignored). Each frame updates the end points and line starts,
 * runs part P until it is over and part Q once part P has reached stage 4, and pushes the stages on at fixed frames;
 * it ends when part P is over, or after frame 250.
 */
s32 _unresolved(FxWaveCtl* ctl, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block before this function's own literals
     * (docs/effect-lib.md, "Float literals are pooled when a function is compiled"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxBurstP2* p = (FxBurstP2*)((u8*)ctl + 0x30C);
    FxBurstQ* q = (FxBurstQ*)((u8*)p + 0x1648);
    Vec dir;
    s32 ha;
    s32 hb;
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
    ha = effect_get_arg_c();
    hb = effect_get_arg_b();
    battle_model_attach_pos(ha, 0, &ctl->src);
    battle_model_attach_pos(hb, 0, &ctl->p2);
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
    battle_model_attach_pos(ha, 0, &p->path[0]);
    p->path[0].y += 2.0f;
    battle_model_attach_pos(ha, 1, &p->path[1]);
    p->path[1].y += 2.0f;
    if (ctl->frame >= 0 && p->stage < 0x10000) {
        fx_burst_p2_update(ctl, cmd, p);
    }
    if (p->stage >= 4 && q->stage < 0x10000) {
        fx_burst_q_update(ctl, cmd, q);
    }
    if (ctl->frame >= 0x32 && p->stage < 2) {
        p->stage = 2;
    }
    if (ctl->frame >= 0x9B && p->stage < 0xFFFF) {
        p->stage = 0xFFFF;
    }
    if (ctl->frame >= 0xAA && q->stage < 0xFFFF) {
        q->stage = 0xFFFF;
    }
    if (p->stage == 0x10000) {
        ctl->done = 0x10000;
    }
    if (ctl->frame > 0xFA) {
        ctl->done = 0x10000;
        ctl->running = 0;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->running != 0) {
        return 3;
    }
    ret = 5;
    if (ctl->done != 0x10000) {
        ret = 0;
    }
    return ret;
}
