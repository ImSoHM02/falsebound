/*
 * Effect module z088. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxfnp88.h>
/*
 * Initialised statics go to .rodata, as writable objects: _unresolved's zero template is not const (a const static's
 * copy is loaded in another order), yet it sits in .rodata with the literal pool (docs/effect-lib.md, "Writable colour
 * statics"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section data_type ".rodata" ".rodata"
#endif

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x1324 */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0x14C0 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x1754 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x19B4 */
#include "effect/lib/funnel/fx_fnp_init_z088.inc" /* @text 0x1D30 */
#include "effect/lib/funnel/fx_fnp_update_z088.inc" /* @text 0x21A8 */
#include "effect/lib/funnel/fx_funnel_rings2_r3.inc" /* @text 0x2CB4 */
#include "effect/lib/funnel/fx_fnfl_rings_draw_n1.inc" /* @text 0x2EE0 */
#include "effect/lib/funnel/fx_funnel_mesh_r2.inc" /* @text 0x3370 */
#include "effect/lib/funnel/fx_fnband_draw_n4.inc" /* @text 0x353C */
#include "effect/lib/funnel/fx_funnel_line_r3.inc" /* @text 0x3ACC */
#include "effect/lib/funnel/fx_fnline_draw_n5.inc" /* @text 0x3D24 */
#include "effect/lib/ring/fx_shells2_place_r3.inc" /* @text 0x4070 */
#include "effect/lib/funnel/fx_fnhelix_draw_n3.inc" /* @text 0x42A0 */
#include "effect/lib/funnel/fx_funnel_lattice_r4.inc" /* @text 0x466C */
#include "effect/lib/funnel/fx_lattice5_draw_r4.inc" /* @text 0x488C */
#include "effect/lib/funnel/fx_fn_update2_r1.inc" /* @text 0x4BB8 */
#include "effect/lib/funnel/fx_fn_init2_z088_dead.inc"
#include "effect/lib/orb/fx_model8_mtx_r1.inc" /* @text 0x52C4 */
#include "effect/lib/funnel/fx_fnscreen_draw_r1.inc" /* @text 0x55EC */
#include "effect/lib/funnel/fx_funnel_orbs40_r1.inc" /* @text 0x5954 */
#include "effect/lib/funnel/fx_swarm40_draw_r1.inc" /* @text 0x5C10 */
#include "effect/lib/funnel/fx_orbit64_place_r1.inc" /* @text 0x6124 */
#include "effect/lib/funnel/fx_orbit64_draw_r1.inc" /* @text 0x64B4 */
#include "effect/lib/funnel/fx_funnel_orbs_r1.inc" /* @text 0x6870 */
#include "effect/lib/funnel/fx_swarm128f_draw_r1.inc" /* @text 0x6AD4 */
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
#include "effect/lib/init/fx_collect_targets_z088.inc" /* @text 0x30 */
/*
 * The effect function of z088 (Blue-Eyes Ultimate Dragon's special attack): the path funnel (FxFnPWork_z088, +0x30C)
 * runs three funnels, one from each of the first target's attachment points 0-2 (the three heads), to a walker on the
 * path through the second mask's points; the funnel's second part (+0x560, fx_fn_update2_r1) is centred on the same
 * three points. The start collects the targets and starts both parts (the second in mode 0); on the first frame the
 * mean of the second mask's points becomes p2. Each frame the heads' points are re-read while the funnel's stage is
 * below 0xFFFE, the walker point becomes p20, and the stages follow the frame number: second part 1 at 0x14, funnel
 * 2 at 0x1E, 4 at 0x31, the second part restarted in mode 1 at 0x37, the walker moves from 0x3C, funnel 0xFFFD,
 * 0xFFFE, 0xFFFF at 0x8C, 0x96, 0xA0, second part 0xFFFF at 0xAA; the effect closes at 0xAF and ends after 0xC8
 * frames (or when the funnel's stage reaches 0x10000).
 */
/* @text 0x17C _unresolved (size 0x554) */
struct FxFnInit2Work_z088;
static s32 fx_collect_targets_z088(void* arg, s32 cmd);
static s32 fx_fnp_init_z088(FxOrb64Ctl* ctl, s32 cmd, FxFnPWork_z088* w);
static s32 fx_fn_init2_z088(void* unused0, s32 unused1, struct FxFnInit2Work_z088* w, s32 mode);
static void fx_fnp_update_z088(FxOrb64Ctl* ctl, s32 unused, FxFnPWork_z088* w);

s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "Swirl family pool and polishing"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    static Vec zero = { 0.0f, 0.0f, 0.0f };
    FxOrb64Ctl* ctl = (FxOrb64Ctl*)arg;
    FxFnPWork_z088* fw = (FxFnPWork_z088*)((u8*)ctl + 0x30C);
    FxFnUpd2bWork* bw = (FxFnUpd2bWork*)((u8*)fw + 0x254);
    Vec dir;
    s32 i;
    s32 ret;

    if (cmd >= 0) {
        ret = fx_collect_targets_z088(arg, cmd);
        if (ret == 0) {
            ret = fx_fnp_init_z088(ctl, cmd, fw);
        }
        if (ret == 0) {
            ret = fx_fn_init2_z088(ctl, cmd, (struct FxFnInit2Work_z088*)bw, 0);
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    effect_get_arg_c();
    effect_get_arg_b();
    if (ctl->frame == 0) {
        ctl->p2 = zero;
        for (i = 0; i < ctl->nb; i++) {
            model_get_attach_pos(ctl->b[i], 0, &fw->path[i]);
            PSVECAdd(&fw->path[i], &ctl->p2, &ctl->p2);
        }
        ctl->p2.x = ctl->p2.x / (f32)ctl->nb;
        ctl->p2.y = ctl->p2.y / (f32)ctl->nb;
        ctl->p2.z = ctl->p2.z / (f32)ctl->nb;
    }
    PSVECSubtract(&ctl->p2, &ctl->src, &ctl->dir);
    if (ctl->frame == 0) {
        ctl->src0 = ctl->src;
        ctl->p20 = ctl->p2;
        ctl->dir0 = ctl->dir;
    }
    dir = ctl->dir;
    ctl->dirs.x = dir.x * (f32)ctl->t / 65536.0f;
    ctl->dirs.y = dir.y * (f32)ctl->t / 65536.0f;
    ctl->dirs.z = dir.z * (f32)ctl->t / 65536.0f;
    if (ctl->frame >= 0 && fw->stage < 0x10000) {
        if (fw->stage < 0xFFFE) {
            model_get_attach_pos(ctl->a[0], 0, &fw->att[0]);
            model_get_attach_pos(ctl->a[0], 1, &fw->att[1]);
            model_get_attach_pos(ctl->a[0], 2, &fw->att[2]);
        }
        fx_fnp_update_z088(ctl, cmd, fw);
    }
    ctl->p20 = fw->b;
    if (ctl->frame >= 0 && bw->stage < 0x10000) {
        if (fw->stage < 0xFFFE) {
            model_get_attach_pos(ctl->a[0], 0, &bw->pt[0]);
            model_get_attach_pos(ctl->a[0], 1, &bw->pt[1]);
            model_get_attach_pos(ctl->a[0], 2, &bw->pt[2]);
        }
        fx_fn_update2_r1((FxWaveCtl*)ctl, cmd, bw);
    }
    if (ctl->frame >= 0x14 && bw->stage < 1) {
        bw->stage = 1;
    }
    if (ctl->frame >= 0x1E && fw->stage < 2) {
        fw->stage = 2;
    }
    if (ctl->frame >= 0x31 && fw->stage < 4) {
        fw->stage = 4;
    }
    if (ctl->frame >= 0x37 && bw->stage < 2) {
        fx_fn_init2_z088(ctl, cmd, (struct FxFnInit2Work_z088*)bw, 1);
        bw->stage = 2;
    }
    if (ctl->frame >= 0x3C && fw->moving == 0) {
        fw->moving = 1;
    }
    if (ctl->frame >= 0x8C && fw->stage < 0xFFFD) {
        fw->stage = 0xFFFD;
    }
    if (ctl->frame >= 0x96 && fw->stage < 0xFFFE) {
        fw->stage = 0xFFFE;
    }
    if (ctl->frame >= 0xA0 && fw->stage < 0xFFFF) {
        fw->stage = 0xFFFF;
    }
    if (ctl->frame >= 0xAA && bw->stage < 0xFFFF) {
        bw->stage = 0xFFFF;
    }
    if (ctl->frame >= 0xAF) {
        ctl->running = 0;
    }
    if (fw->stage == 0x10000) {
        ctl->done = 0x10000;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame > 0xC8) {
        return 5;
    }
    if (ctl->running != 0) {
        return 3;
    }
    ret = 5;
    if (ctl->done != 0x10000) {
        ret = 0;
    }
    return ret;
}
#include "effect/lib/funnel/fx_fn_init2_z088.inc" /* @text 0x6D0 */
