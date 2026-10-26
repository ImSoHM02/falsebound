/*
 * Effect module b027. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxscr80.h>

#include "effect/lib/pool_prefix.inc"

/* The scr80 library start (b028's), uncalled (the linker strips it): its 128.0f precedes 8.0f and 6.0f in the pool. */
#include "effect/lib/scr80/fx_scr80_init.inc"
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0xF14 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x10B0 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1310 */
#include "effect/lib/scr80/fx_scr80_step.inc" /* @text 0x168C */
#include "effect/lib/orb/fx_disc_tables_place.inc" /* @text 0x22C8 */
#include "effect/lib/mb/fx_mb_draw_r2.inc" /* @text 0x25A4 */
#include "effect/lib/orb/fx_model8_mtx_r3.inc" /* @text 0x2B3C */
#include "effect/lib/funnel/fx_fnscreen_draw_r2.inc" /* @text 0x2E64 */
#include "effect/lib/part/fx_swarm128_place_r1.inc" /* @text 0x31CC */
#include "effect/lib/part/fx_swarm128_draw_r2.inc" /* @text 0x3414 */
/* b009's screen ribbon place, uncalled (the linker strips it): its 10, -320, 240 and 0.03125 stay in the pool. */
#include "effect/lib/scr9/fx_scr9_place.inc"
#include "effect/lib/funnel/fx_orbit64b_place_r2.inc" /* @text 0x3840 */
#include "effect/lib/scr80/fx_scr80_orbit_draw.inc" /* @text 0x3C94 */
#include "effect/lib/orb/fx_helix64_place.inc" /* @text 0x4030 */
#include "effect/lib/scr80/fx_scr80_helix_draw.inc" /* @text 0x423C */
#include "effect/lib/wave/fx_wave_pair.inc" /* @text 0x4534 */
#include "effect/lib/ring/fx_disc_draw.inc" /* @text 0x4684 */
#include "effect/lib/scr80/fx_scr80_swarm_place.inc" /* @text 0x4A08 */
#include "effect/lib/sprite/fx_sparks128_draw.inc" /* @text 0x4CBC */
#include "effect/lib/scr80/fx_s80b_init.inc" /* @text 0x4FC8 */
#include "effect/lib/scr80/fx_s80b_step.inc" /* @text 0x53E8 */
#include "effect/lib/scr80/fx_s80b_place.inc" /* @text 0x5698 */
#include "effect/lib/scr80/fx_s80b_draw.inc" /* @text 0x5A64 */
#include "effect/lib/scr80/fx_s80b_dead.inc"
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
/*
 * The effect function of b027: the scr80 beam (b028's effect with other constants) plus a column of sprites that rises
 * from attachment point 0x34 to 0x36 of the first target (FxS80BWork). The beam's source follows point 0x36 until frame
 * 0x40. Both parts run from frame 0; the column's ring B starts at frame 0x1B and ends at 0x1F, stage 3 at 0x36, its
 * fade-out at 0x5A; the beam reaches stage 2 at 0x38, 4 at 0x3C, its trail points stop restarting at 0x41, it fades
 * from 0x78 and is over at 0xA0. Each frame also sets debug variable 11 to 2 (dbg_overlay_set(2)).
 */
/* The module's own start (at 0x4E4) is compiled after _unresolved: its literals end the pool. */
static s32 fx_scr80_init_p1(void* unused0, s32 unused1, FxScr80Top* w);
s32 _unresolved(FxB027Top* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxScr80Top* b = &w->beam;
    FxS80BWork* c = (FxS80BWork*)(b + 1);
    Vec dir;
    s32 t0;
    s32 t1;
    s32 ret;

    if (cmd >= 0) {
        ret = fx_scr80_init_p1(&w->ctl, cmd, b);
        if (ret == 0) {
            ret = fx_s80b_init(&w->ctl, cmd, c);
        }
        if (ret == 0) {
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
            fx_set_target_joints2(0x36, 0x34, 1);
            ret = 0;
        }
        return ret;
    }
    w->ctl.running = 0;
    cam_copy_view_mtx(w->ctl.view);
    cam_get_billboard_mtx(w->ctl.base);
    t0 = effect_get_arg_c();
    t1 = effect_get_arg_b();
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
    dbg_overlay_set(2);
    battle_model_attach_pos(t0, 0, &b->sel[0]);
    battle_model_attach_pos(t0, 1, &b->sel[1]);
    if (w->ctl.frame < 0x40) {
        battle_model_attach_pos(t0, 0, &w->ctl.src);
    }
    if (w->ctl.frame >= 0 && b->stage < 0x10000) {
        fx_scr80_step(&w->ctl, cmd, b);
    }
    battle_model_attach_pos(t0, 0, &c->p38);
    battle_model_attach_pos(t0, 1, &c->p2C);
    if (w->ctl.frame >= 0 && c->stage < 0x10000) {
        fx_s80b_step(&w->ctl, cmd, c);
    }
    if (w->ctl.frame >= 0x1B && c->stage < 1) {
        c->stage = 1;
    }
    if (w->ctl.frame >= 0x1F && c->stage < 2) {
        c->stage = 2;
    }
    if (w->ctl.frame >= 0x36 && c->stage < 3) {
        c->stage = 3;
    }
    if (w->ctl.frame >= 0x5A && c->stage < 0xFFFF) {
        c->stage = 0xFFFF;
    }
    if (w->ctl.frame >= 0x38 && b->stage < 1) {
        b->stage = 1;
    }
    if (w->ctl.frame >= 0x38 && b->stage < 2) {
        b->stage = 2;
    }
    if (w->ctl.frame >= 0x3C && b->stage < 4) {
        b->stage = 4;
    }
    if (w->ctl.frame >= 0x41 && b->flag_a == 0) {
        b->flag_a = 1;
    }
    if (w->ctl.frame >= 0x78 && b->stage < 0xFFFF) {
        b->stage = 0xFFFF;
    }
    if (w->ctl.frame >= 0xA0 && b->stage < 0x10000) {
        b->stage = 0x10000;
        w->ctl.running = 0;
    }
    if (b->stage == 0x10000) {
        w->ctl.done = 0x10000;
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
#include "effect/lib/scr80/fx_scr80_init_p1.inc" /* @text 0x4E4 */
