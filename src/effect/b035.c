/*
 * Effect module b035. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0xAA4 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xC40 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0xEA0 */
#include "effect/lib/mb/fx_mb_init_p1.inc" /* @text 0x121C */
#include "effect/lib/mb/fx_mb_update.inc" /* @text 0x1770 */
#include "effect/lib/mb/fx_mb_place.inc" /* @text 0x1FFC */
#include "effect/lib/mb/fx_mb_draw.inc" /* @text 0x2274 */
#include "effect/lib/ring/fx_motes128e_place.inc" /* @text 0x280C */
#include "effect/lib/funnel/fx_swarm128g_draw.inc" /* @text 0x2A4C */
#include "effect/lib/funnel/fx_orbit64b_place_r3.inc" /* @text 0x2E78 */
#include "effect/lib/funnel/fx_orbit64_draw_r2.inc" /* @text 0x32CC */
#include "effect/lib/ring/fx_band2b_place.inc" /* @text 0x3688 */
#include "effect/lib/ring/fx_disc_draw_r1.inc" /* @text 0x37D8 */
#include "effect/lib/flare/fx_flare_init_dead.inc"
#include "effect/lib/flare/fx_flare_draw.inc" /* @text 0x3B5C */
#include "effect/lib/mb/fx_mb_dead.inc"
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

/* The flare init of this module is expanded inside `_unresolved` (the original has no function for it). */
static inline s32 fx_flare_init_p3(FxWaveCtl* ctl, s32 cmd, FxFlareWork* w)
{
    s32 ret;
    s32 i;

    w->tex = (GameTexBuf*)asset_get_image(4, 0, 0x17);
    w->stage = 0;
    w->frame = 0;
    w->half_w = 14.0f;
    w->half_h = 14.0f;
    w->fade_rate = 0x200;
    w->wob_x = 0.5f;
    w->wob_y = 0.5f;
    w->phase = 0;
    w->phase_rate = 0x382;
    for (i = 0; i < 10; i++) {
        w->prog[i] = (i + 1) * 0x3800 / 10;
        w->bias[i] = 10.0f;
        if (i == 0) {
            w->bias[i] = -10.0f;
        }
    }
    w->grow_x = 5.0f;
    w->grow_y = 2.0f;
    w->fade = 0;
    w->col[0] = 0x60;
    w->col[1] = 0x60;
    w->col[2] = 0xFF;
    w->alpha_max = 0x80;
    w->alpha = 0;
    ret = 5;
    if (w->tex != NULL) {
        ret = 0;
    }
    return ret;
}

#define MB_FLARE_INIT fx_flare_init_p3
#define MB_INIT fx_mb_init_p1
#define MB_T_FLRUN 0xA
#define MB_T_RUN 0xA
#define MB_T1 0x32
#define MB_T_MC 0x96
#define MB_T_FL 0xF0
#define MB_T2 0x78
#define MB_T3 0x98
#define MB_T5 0xBC
#define MB_T6 0xC8
#define MB_TB 0xFA
#define MB_TEND 0x12C
/* The mote start (at 0x834, in .init) is compiled after _unresolved; its literals all occur earlier in the pool. */
static s32 fx_mc_init(FxWaveCtl* ctl, s32 cmd, FxMcWork* w);
#include "effect/lib/mb/mb_unresolved.inc"
#include "effect/lib/mb/fx_mc_init.inc" /* @text 0x834 */
