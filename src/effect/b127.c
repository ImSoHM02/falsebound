/*
 * Effect module b127. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/ring/fx_chain_init_p2.inc" /* @text 0x8EC */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x1344 */
#include "effect/lib/ring/fx_chain_step_p1.inc" /* @text 0x15A4 */
#include "effect/lib/ring/fx_chain_place.inc" /* @text 0x1CDC */
#include "effect/lib/ring/fx_chain_draw.inc" /* @text 0x1F9C */
#include "effect/lib/ring/fx_pairs128_place.inc" /* @text 0x25E4 */
#include "effect/lib/ring/fx_pairs128_draw_r1.inc" /* @text 0x286C */
#include "effect/lib/ring/fx_motes128b_place.inc" /* @text 0x2C34 */
#include "effect/lib/orb/fx_orbs3_draw.inc" /* @text 0x2E34 */
#include "effect/lib/ring/fx_grid4x96_place.inc" /* @text 0x3518 */
#include "effect/lib/ring/fx_grid4x96_draw.inc" /* @text 0x3724 */
/* The orb library's start state: not called (stripped), its literals stay. */
#define fx_dual128_init_p1 fx_dual128_init_lib
#include "effect/lib/init/fx_dual128_init_p1.inc"
#undef fx_dual128_init_p1
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x3B8C */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x3DBC */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x3F64 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x42FC */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x4478 */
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
/* @text 0x38 _unresolved (size 0x53C) */

/* The module's own orb start is defined after _unresolved. */
static s32 fx_dual128_init_p7(FxWaveCtl* ctl, s32 unused, FxDual128Work* w);

#define CH_INIT fx_chain_init_p2
#define CH_LOCALS s32 f;
#define CH_ORB_INIT fx_dual128_init_p7
#define CH_STEP fx_chain_step_p1
#define CH_TEX 0x19
#define CH_INIT_PRE cam_get_eye(0, &c->cam[0]); cam_get_interest(0, &c->cam[1]);
#define CH_POS w->ctl.src.y = w->ctl.src.y - 2.0f; \
    if (w->ctl.src.z < 0.0f) { \
        w->ctl.src.x = w->ctl.src.x - 2.0f; \
    } else { \
        w->ctl.src.x += 2.0f; \
    }
#define CH_AFTER_STEP dbg_overlay_set(1);
#define CH_O_START 0xA
#define CH_C_START 0x32
#define CH_O_END 0x50
#define CH_ON 0x64
#define CH_S5 0x74
#define CH_SA 0x82
#define CH_SB 0x96
#define CH_END 0x12C
#define CH_DONE_ELSE else { \
        f32 t; \
        f32 amp; \
        f32 s2; \
        f32 zero = 0.0f; \
        f = w->ctl.frame; \
        if (f >= 0x76 && f < 0x9B) { \
            fn_800A99F4(f << 13); \
            s2 = fn_800A99F4((w->ctl.frame << 14) + 0x4000); \
            t = 5.0f * (f32)(f - 0x76); \
            amp = (5.0f - t / 37.0f) * s2; \
            fn_800A99F4(w->ctl.frame * 0x3000 + 0x4000); \
            c->cam[2] = c->cam[0]; \
            c->cam[3] = c->cam[1]; \
            c->cam[2].y = c->cam[2].y + amp; \
            c->cam[3].y = c->cam[3].y + amp; \
            c->cam[2].x = c->cam[2].x + zero; \
            c->cam[3].x = c->cam[3].x + zero; \
            c->cam[2].z = c->cam[2].z + zero; \
            c->cam[3].z = c->cam[3].z + zero; \
            cam_set_eye(0, &c->cam[2]); \
            cam_set_interest(0, &c->cam[3]); \
        } else { \
            cam_set_eye(0, &c->cam[0]); \
            cam_set_interest(0, &c->cam[1]); \
        } \
    }
#include "effect/lib/ring/chain_unresolved.inc"

#include "effect/lib/init/fx_dual128_init_p7.inc" /* @text 0x574 */
