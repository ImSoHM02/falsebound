/*
 * Effect module b007. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxb7.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/b7/fx_b7_part_init.inc" /* @text 0x450 */
#include "effect/lib/b7/fx_b7_b_init.inc" /* @text 0x670 */
#include "effect/lib/b7/fx_b7_a_init.inc" /* @text 0x998 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xE98 */
#include "effect/lib/b7/fx_b7_a_update.inc" /* @text 0x10F8 */
#include "effect/lib/b7/fx_b7_disc_place.inc" /* @text 0x1638 */
#include "effect/lib/b7/fx_b7_disc_draw.inc" /* @text 0x1884 */
#include "effect/lib/b7/fx_b7_rings_place.inc" /* @text 0x1C90 */
#include "effect/lib/b7/fx_b7_rings_draw.inc" /* @text 0x2170 */
#include "effect/lib/b7/fx_b7_band_place.inc" /* @text 0x28E4 */
#include "effect/lib/b7/fx_b7_band_draw.inc" /* @text 0x2B38 */
#include "effect/lib/b7/fx_b7_b_step.inc" /* @text 0x2F68 */
#include "effect/lib/b7/fx_b7_sprites_place.inc" /* @text 0x3350 */
#include "effect/lib/b7/fx_b7_sprites_draw.inc" /* @text 0x37B4 */
#include "effect/lib/b7/fx_b7_rings5_place.inc" /* @text 0x3D5C */
#include "effect/lib/b7/fx_b7_rings5_draw.inc" /* @text 0x4074 */
#include "effect/lib/b7/fx_b7_pairs_place.inc" /* @text 0x45E8 */
#include "effect/lib/b7/fx_b7_pairs_draw.inc" /* @text 0x48E0 */
#include "effect/lib/part/fx_part_step.inc" /* @text 0x4C1C */
#include "effect/lib/part/fx_part_place.inc" /* @text 0x4D20 */
#include "effect/lib/part/fx_part_draw.inc" /* @text 0x5118 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/b7/epilog_light34_dbg.inc" /* @text 0x4 */
/* @text 0x48 _unresolved (size 0x408) */
/*
 * The effect function of b007 (fxb7.h): part A (+0x30C) sends ten beams from the source (attachment point 0x31 of the
 * first target, lifted by 4) to the target, part B (after it) answers each hit with sprites, rings and strips at the
 * target, part C (the particle swarm, after part B) circles round the source from frame 0x13 and stops from frame
 * 0x1E. The start runs the three inits (their results are ignored). The beams leave at frames 0x2F, 0x39, 0x43 and
 * 0x4D (only the first four of the ten); the effect reports itself done at frame 0x99 and ends after frame 0x12C.
 */
s32 _unresolved(FxWaveCtl* ctl, s32 cmd)
{
    FxB7AWork* a = (FxB7AWork*)((u8*)ctl + 0x30C);
    FxB7BWork* b = (FxB7BWork*)((u8*)a + 0x15D8);
    FxB7PartInitWork* c = (FxB7PartInitWork*)((u8*)b + 0x1D4);
    Vec dir;
    s32 ha;
    s32 hb;
    s32 ret;

    if (cmd >= 0) {
        fx_b7_a_init(ctl, cmd, a);
        fx_b7_b_init(ctl, cmd, b);
        fx_b7_part_init(ctl, cmd, c);
        ctl->done = 0;
        ctl->frame = 0;
        ctl->t = 0;
        ctl->scale.x = 1.0f;
        ctl->scale.y = 1.0f;
        ctl->scale.z = 1.0f;
        ctl->rx = 0;
        ctl->ry = 0;
        ctl->rz = 0;
        fx_set_target_joints2(0x31, 0x32, 1);
        return 0;
    }
    ctl->running = 0;
    fn_80093340(ctl->view);
    fn_800930D8(ctl->base);
    ha = fn_800A8684();
    hb = fn_800A86A4();
    fn_800ACE40(ha, 0, &ctl->src);
    fn_800ACE40(hb, 0, &ctl->p2);
    ctl->src.y += 4.0f;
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
    c->center = ctl->src;
    fn_800ACE40(ha, 0, &c->joint0);
    fn_800ACE40(ha, 1, &c->joint1);
    if (a->stage < 0x10000) {
        fx_b7_a_update(ctl, cmd, a);
        fx_b7_b_step(ctl, cmd, b);
        if (ctl->frame >= 0x13 && c->mode < 0x10000) {
            fx_part_step((FxWaveHost230*)ctl, cmd, (FxPartWork*)c);
        }
    }
    fn_8009E1C4(1);
    if (ctl->frame >= 0x1E && c->mode < 0xFFFF) {
        c->mode = 0xFFFF;
    }
    if (ctl->frame == 0x2F && a->state[0] == 0) {
        a->state[0] = 1;
    }
    if (ctl->frame == 0x39 && a->state[1] == 0) {
        a->state[1] = 1;
    }
    if (ctl->frame == 0x43 && a->state[2] == 0) {
        a->state[2] = 1;
    }
    if (ctl->frame == 0x4D && a->state[3] == 0) {
        a->state[3] = 1;
    }
    if (ctl->frame == 0x99) {
        ctl->done = 0x10000;
        ctl->running = 0;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame > 0x12C) {
        return 5;
    }
    if (ctl->running != 0) {
        return 1;
    }
    ret = 5;
    if (ctl->done != 0x10000) {
        ret = 0;
    }
    return ret;
}
