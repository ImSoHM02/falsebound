/*
 * Effect module b124. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxduet.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/duet/fx_duet_init_lib.inc"
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xD38 */
#include "effect/lib/duet/fx_duet_step.inc" /* @text 0xF98 */
#include "effect/lib/duet/fx_duet_place.inc" /* @text 0x1ABC */
#include "effect/lib/volley/fx_volley_disc_draw_r2.inc" /* @text 0x1D40 */
#include "effect/lib/duet/fx_duet_rings_place.inc" /* @text 0x2294 */
#include "effect/lib/ring/fx_pairs128_place_r2.inc" /* @text 0x24D8 */
#include "effect/lib/ring/fx_pairs128_draw_r4.inc" /* @text 0x2760 */
#include "effect/lib/ring/fx_motes96_place.inc" /* @text 0x2B28 */
#include "effect/lib/orb/fx_orbs3_draw_r2.inc" /* @text 0x2D48 */
#include "effect/lib/duet/fx_duet_motes_place.inc" /* @text 0x342C */
#include "effect/lib/duet/fx_duet_motes_draw.inc" /* @text 0x372C */
#include "effect/lib/misc/fx_streaks_place.inc" /* @text 0x3A7C */
#include "effect/lib/duet/fx_duet_streaks_draw.inc" /* @text 0x3BB0 */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light3.inc" /* @text 0x4 */
static s32 fx_duet_init(FxWaveCtl* ctl, s32 cmd, FxDuetWork* w);
/* The start's attachment points (an inline helper in the original, as in b123 and b128: its values are temporaries). */
static inline void fx_b124_attach_points(void)
{
    s32 t0;
    s32 t1;

    t0 = effect_get_arg_c();
    t1 = effect_get_arg_b();
    battle_model_set_attach_joint(t0, 0, 0x1B);
    battle_model_set_attach_joint(t0, 1, 0x1A);
    battle_model_set_attach_joint(t0, 2, 0x16);
    battle_model_set_attach_joint(t0, 3, 0x15);
    battle_model_set_attach_joint(t1, 0, 1);
}

/*
 * The effect function of b124: two shots from attachment points 0x1B and 0x16 of the first target (the streaks follow
 * the lines 0x1A-0x1B and 0x15-0x16) at attachment point 1 of the second. The start saves the camera's eye and
 * interest. The start call returns 0 at once (no frame runs on it). The second streak starts growing at frame 0x3E,
 * the first at 0x43; the duet runs from frame 0x32, its impact from 0x47, the streaks end at 0x5F and the fade-out
 * starts at 0x64. From frame 0x46 to 0x77 the camera bobs by (8 - 8 (f - 0x46) / 50) sin(f * 0x4000) and is put back
 * otherwise until the effect is over; it ends at frame 0x12C.
 */
s32 _unresolved(FxDuetTop* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxDuetWork* d = &w->d;
    Vec dir;
    s32 f;
    s32 t0;
    s32 t1;
    s32 ret;

    if (cmd >= 0) {
        cam_get_eye(0, &d->cam[0]);
        cam_get_interest(0, &d->cam[1]);
        fx_duet_init(&w->ctl, cmd, d);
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
        fx_b124_attach_points();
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
    battle_model_attach_pos(t0, 0, &d->b[0]);
    battle_model_attach_pos(t0, 1, &d->a[0]);
    battle_model_attach_pos(t0, 2, &d->b[1]);
    battle_model_attach_pos(t0, 3, &d->a[1]);
    battle_model_attach_pos(t0, 0, &d->pos[0]);
    battle_model_attach_pos(t0, 2, &d->pos[1]);
    if (w->ctl.frame >= 0x3E && d->on[1] < 13) {
        d->on[1]++;
    }
    if (w->ctl.frame >= 0x43 && d->on[0] < 13) {
        d->on[0]++;
    }
    if (w->ctl.frame >= 0x32 && d->stage < 0x10000) {
        fx_duet_step(&w->ctl, cmd, d);
    }
    if (w->ctl.frame >= 0x47 && d->stage < 5) {
        d->stage = 5;
    }
    if (w->ctl.frame >= 0x5F && d->stage < 0xFFFE) {
        d->stage = 0xFFFE;
    }
    if (w->ctl.frame >= 0x64 && d->stage < 0xFFFF) {
        d->stage = 0xFFFF;
    }
    if (d->stage == 0x10000) {
        w->ctl.done = 0x10000;
    } else {
        f = w->ctl.frame;
        if (f >= 0x46 && f < 0x78) {
            f32 amp;
            f32 t;
            f32 dz;
            f32 dx;

            dx = 0.0f * math_sin(f << 13);
            t = 8.0f * (f32)(f - 0x46);
            amp = (8.0f - t / 50.0f) * math_sin((w->ctl.frame << 14) + 0x4000);
            dz = 0.0f * math_sin(w->ctl.frame * 0x3000 + 0x4000);
            d->cam[2] = d->cam[0];
            d->cam[3] = d->cam[1];
            d->cam[2].y = d->cam[2].y + amp;
            d->cam[3].y = d->cam[3].y + amp;
            d->cam[2].x = d->cam[2].x + dx;
            d->cam[3].x = d->cam[3].x + dx;
            d->cam[2].z = d->cam[2].z + dz;
            d->cam[3].z = d->cam[3].z + dz;
            cam_set_eye(0, &d->cam[2]);
            cam_set_interest(0, &d->cam[3]);
        } else {
            cam_set_eye(0, &d->cam[0]);
            cam_set_interest(0, &d->cam[1]);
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
#include "effect/lib/duet/fx_duet_init.inc" /* @text 0x574 */
