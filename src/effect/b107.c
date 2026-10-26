/*
 * Effect module b107. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxvolley.h>
#include <effect/lib/fxvgrid.h>

#include "effect/lib/pool_prefix.inc"

/* The vgrid start as an uncalled library copy: its literals open the pool (the module's own start, compiled into .init
 * after _unresolved, reuses them). */
#define fx_vgrid_init_b107 fx_vgrid_init_lib
#include "effect/lib/vgrid/fx_vgrid_init_b107.inc"
#undef fx_vgrid_init_b107

#include "effect/lib/vgrid/fx_vgrid_step_b107.inc" /* @text 0xD7C */
#include "effect/lib/grid/fx_grid24_place_n2.inc" /* @text 0x17E4 */
#include "effect/lib/vgrid/fx_vgrid_grid_draw_b107.inc" /* @text 0x1C80 */
#include "effect/lib/vgrid/fx_vgrid_place_b107.inc" /* @text 0x21D8 */
#include "effect/lib/vgrid/fx_vgrid_trail1_draw_b107.inc" /* @text 0x24A4 */
#include "effect/lib/volley/fx_volley_trail_place_r2.inc" /* @text 0x281C */
#include "effect/lib/vgrid/fx_vgrid_trail2_draw_b107.inc" /* @text 0x2A7C */
#include "effect/lib/vgrid/fx_vgrid_sparks_place_b107.inc" /* @text 0x2DF4 */
#include "effect/lib/sprite/fx_sparks128_draw_r3.inc" /* @text 0x2F74 */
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
/* @text 0x30 _unresolved (size 0x620) */

typedef struct B107Work {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x2D0 */ u8 pad2d0[0x30C - 0x2D0];
    /* 0x30C */ FxVgWork107 v;
} B107Work;

static s32 fx_vgrid_init_b107(FxWaveCtl* ctl, s32 cmd, FxVgWork107* w);

/*
 * b107: two shots from the attachment points of the first target to the second target, each with two trails, and a
 * burst of 128 sparks round the midpoint of the first target's attachment points 0x2F and 0x30 (the controller's source
 * is moved there every frame after the direction is taken). The sparks start at frame 0 and end from frame 0xF, start
 * again at 0x28 and end from 0x34; the shots leave at 0x24 and 0x43, the grid round the target starts at 0x38, the
 * fade-out at 0x87.
 */
s32 _unresolved(B107Work* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    Vec dir;
    Vec j[3]; /* j[2] unused: the retail frame has the third element (conversion slots from 0x38) */
    FxVgWork107* v = &w->v;
    s32 t0;
    s32 t1;
    u32 u;
    u32 i;
    s32 ret;

    if (cmd >= 0) {
        fx_vgrid_init_b107(&w->ctl, cmd, v);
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
        fx_set_target_joints2(0x2F, 0x30, 1);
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
    battle_model_attach_pos(t0, 0, &j[0]);
    battle_model_attach_pos(t0, 1, &j[1]);
    PSVECAdd(&j[0], &j[1], &w->ctl.src);
    w->ctl.src.x = w->ctl.src.x / 2.0f;
    w->ctl.src.y = w->ctl.src.y / 2.0f;
    w->ctl.src.z = w->ctl.src.z / 2.0f;
    if (w->ctl.frame == 0 && v->sp_mode == 0) {
        v->sp_mode = 1;
        v->sp_frame = 0;
        for (u = 0; u < 128; u++) {
            v->sp_prog[u] = ((s32)(u * -0x4000)) / 128;
            v->sp_lap[u] = 0;
        }
    }
    if (w->ctl.frame == 0xF && v->sp_mode == 1) {
        v->sp_mode = 2;
    }
    if (w->ctl.frame == 0x28) {
        v->sp_mode = 1;
        v->sp_frame = 0;
        for (i = 0; i < 128; i++) {
            v->sp_prog[i] = ((s32)(i * -0x4000)) / 128;
            v->sp_lap[i] = 0;
        }
    }
    if (w->ctl.frame == 0x34 && v->sp_mode == 1) {
        v->sp_mode = 2;
    }
    if (w->ctl.frame >= 0x24 && v->go[0] == 0) {
        v->go[0] = 1;
    }
    if (w->ctl.frame >= 0x43 && v->go[1] == 0) {
        v->go[1] = 1;
    }
    if (w->ctl.frame >= 0 && v->stage < 0x10000) {
        fx_vgrid_step_b107(&w->ctl, cmd, v);
    }
    if (w->ctl.frame >= 0x38 && v->stage < 1) {
        v->stage = 1;
    }
    if (w->ctl.frame >= 0x87 && v->stage < 0xFFFF) {
        v->stage = 0xFFFF;
    }
    if (v->stage == 0x10000) {
        w->ctl.done = 0x10000;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.frame >= 0xC4) {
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

#include "effect/lib/vgrid/fx_vgrid_init_b107.inc" /* @text 0x650 */
