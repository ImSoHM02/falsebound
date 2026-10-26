/*
 * Steps a pool of `n` timed afterimages (FxAfterimage, fxlib.h): each one whose window [start, end] holds `frame`
 * and whose `mask` bits are all clear in `frame` starts a model afterimage (battle_model_afterimage). Written like the library's
 * pool steps (`if (i != 0) ai++;`) and inlined into the module's _unresolved: the retail code keeps `ai` in a
 * register (addi rX,w,off) and reads `frame` before the first test, which only this shape gives
 * (docs/effect-lib.md, "Link lane 12"). Used by b057 and b061.
 */
static inline void fx_afterimages_step(FxAfterimage* ai, s32 n, s32 frame)
{
    s32 i;

    for (i = 0; i < n; i++) {
        if (i != 0) {
            ai++;
        }
        if (ai->start && !(frame & ai->mask) && frame >= ai->start && frame <= ai->end) {
            battle_model_afterimage(ai->target, ai->life, ai->blend, &ai->from, &ai->to, NULL, ai->flag);
        }
    }
}
