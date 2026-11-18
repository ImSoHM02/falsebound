/*
 * Effect module b084 (slot 84 of B_MODULE.MRG, REL header id 99): b119's trail (src/effect/lib/particle_trail:
 * the same bodies) with other joints and frames and orange colours.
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

/* The trail's bodies (src/effect/lib/particle_trail). */
#include <effect/lib/fxparticle_trail.h>

#include "effect/lib/pool_prefix.inc"
#include "effect/lib/particle_trail/fx_tr48_init_dead.inc"
#include "effect/lib/particle_trail/tr48_bodies.inc"

/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */

static int fx_tr48_init(FxTr48Work* w, int cmd, FxTr48Fx* fx);

#define TR48_JOINT0 0x25
#define TR48_JOINT1 0x2C
#define TR48_JOINT2 0x23
#define TR48_JOINT3 0x4A
#define TR48_JOINT4 0x17
#define TR48_JOINT5 0x4D
#define TR48_JOINT6 0x53
#define TR48_JOINT7 0x55
#define TR48_FRAME_RUN 0x22
#define TR48_FRAME_END 0x60
#include "effect/lib/particle_trail/tr48_unresolved.inc"

#define TR48_TRAIL_R 0xFF
#define TR48_TRAIL_G 0x60
#define TR48_TRAIL_B 0x20
#define TR48_RING_R 0xFF
#define TR48_RING_G 0x60
#define TR48_RING_B 0x10
#define TR48_RING_A 0x08
#define TR48_SPARK_R 0xFF
#define TR48_SPARK_G 0x40
#define TR48_SPARK_B 0x10
#define TR48_TEX_U0 0x60
#define TR48_TEX_V0 0x0
#include "effect/lib/particle_trail/tr48_init.inc"
