/*
 * Effect module b119 (slot 119 of B_MODULE.MRG, REL header id 122): a trail of 48 glowing
 * particles that follows a path between two attachment points of the battle model, shedding
 * rings (8 points per particle) and sparks (16 short segments per particle); bluish.
 * Protocol and naming: effect/effect.h.
 */
#include <effect/effect.h>
#include <effect/imports.h>
#include <effect/lib/fxdiv.h>
#include <game/asset_path.h>
#include <game/camera.h>
#include <game/gxstate.h>
#include <game/light.h>
#include <game/math.h>
#include <game/sin.h>
#include <dolphin/mtx.h>
#include <effect/lib/fxlib.h>

/* The trail's bodies under this module's own names (src/effect/lib/tr48). */
#define fx_tr48_init fx_tr48_init_b119
#define fx_tr48_step fx_tr48_step_b119
#define fx_tr48_trail_place fx_tr48_trail_place_b119
#define fx_tr48_trail_draw fx_tr48_trail_draw_b119
#define fx_tr48_rings_place fx_tr48_rings_place_b119
#define fx_tr48_rings_draw fx_tr48_rings_draw_b119
#define fx_tr48_sparks_place fx_tr48_sparks_place_b119
#define fx_tr48_sparks_draw fx_tr48_sparks_draw_b119
#include <effect/lib/fxtr48.h>

#include "effect/lib/pool_prefix.inc"
#include "effect/lib/tr48/fx_tr48_init_dead.inc"
#include "effect/lib/tr48/tr48_bodies.inc"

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

static int fx_tr48_init(FxTr48Work* w, int cmd, FxTr48Fx* fx);

#define TR48_JOINT0 0xA
#define TR48_JOINT1 0xE
#define TR48_JOINT2 0x11
#define TR48_JOINT3 0x14
#define TR48_JOINT4 0x17
#define TR48_JOINT5 0x1A
#define TR48_JOINT6 0x1D
#define TR48_JOINT7 0xB
#define TR48_FRAME_RUN 0x47
#define TR48_FRAME_END 0x96
#include "effect/lib/tr48/tr48_unresolved.inc"

#define TR48_TRAIL_R 0x40
#define TR48_TRAIL_G 0x80
#define TR48_TRAIL_B 0xFF
#define TR48_RING_R 0x60
#define TR48_RING_G 0x70
#define TR48_RING_B 0x80
#define TR48_RING_A 0x10
#define TR48_SPARK_R 0x40
#define TR48_SPARK_G 0x60
#define TR48_SPARK_B 0x80
#define TR48_TEX_U0 0x20
#define TR48_TEX_V0 0x20
#include "effect/lib/tr48/tr48_init.inc"
