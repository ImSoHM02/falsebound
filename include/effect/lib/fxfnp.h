/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * Declarations for the path funnel effects (src/effect/lib/funnel/fx_fnp_update.inc, z064, z154, z068): the update
 * calls bodies that sit after it in the module. File-scope tags so the prototypes name the same types as the
 * definitions (a tag first seen in a parameter list would be local to it).
 */
#ifndef EFFECT_LIB_FXFNP_H
#define EFFECT_LIB_FXFNP_H

#include <dolphin/types.h>

struct FxBands5Scratch;
struct FxBands5Work;
struct FxFnBandDrawWork_fxfnbanddrawn2;
struct FxFnHelixDrawWork_fxfnhelixdrawr1;
struct FxFnHelixScratch;
struct FxFnLineDrawWork_fxfnlinedrawn2;
struct FxFnLineScratch;
struct FxFnScratch;
struct FxGrid9Scratch;
struct FxGrid9Work;
struct FxLattice5Scratch;
struct FxLattice5Work;
struct FxLine9Scratch;
struct FxLine9Work;
struct FxRings2DrawWorkR1;
struct FxRings2Scratch;
struct FxRings2ScratchR1;
struct FxRings2Work;
struct FxShells2Scratch_fxshells2placer2;
struct FxShells2Work_fxshells2placer2;
static void fx_rings2_place(void* unused, struct FxRings2Work* w, struct FxRings2Scratch* s);
static void fx_line9_place(void* unused, struct FxLine9Work* w, struct FxLine9Scratch* s);
static void fx_grid9_place(void* unused, struct FxGrid9Work* w, struct FxGrid9Scratch* s);
static void fx_shells2_place_r2(void* unused, struct FxShells2Work_fxshells2placer2* w, struct FxShells2Scratch_fxshells2placer2* s);
static void fx_lattice5_place(void* unused, struct FxLattice5Work* w, struct FxLattice5Scratch* s);
static void fx_rings2_draw_r1(void* unused, struct FxRings2DrawWorkR1* w, struct FxRings2ScratchR1* s);
static void fx_fnline_draw_n2(FxWaveHost230* host, struct FxFnLineDrawWork_fxfnlinedrawn2* w, struct FxFnLineScratch* s);
static void fx_fnband_draw_n2(void* unused, struct FxFnBandDrawWork_fxfnbanddrawn2* w, struct FxFnScratch* s);
static void fx_fnhelix_draw_r1(FxWaveHost230* host, struct FxFnHelixDrawWork_fxfnhelixdrawr1* w, struct FxFnHelixScratch* s);
static void fx_bands5_draw(FxWaveHost230* host, struct FxBands5Work* w, struct FxBands5Scratch* s);
struct FxFn40Scratch_fxswarm40drawr2;
struct FxOrbs64ScratchR1;
struct FxOrbs64ScratchR2;
struct FxOrbs64WorkR1;
struct FxOrbs64WorkR2;
struct FxSwarm128fScratch_fxswarm128fdrawt1;
struct FxSwarm128fWork_fxswarm128fdrawt1;
struct FxSwarm40DrawWork_fxswarm40drawr2;
struct FxTrailDrawScratch;
struct FxTrailDrawWork;
struct FxTrailPlaceScratch;
struct FxTrailPlaceWork;
static void fx_orbs64_place_a_r1(void* unused, struct FxOrbs64WorkR1* w, struct FxOrbs64ScratchR1* s);
static void fx_orbs64_place_b_r1(void* unused, struct FxOrbs64WorkR2* w, struct FxOrbs64ScratchR2* s);
static void fx_trail_place_p1(void* unused, struct FxTrailPlaceWork* w, struct FxTrailPlaceScratch* s);
static void fx_swarm40_draw_r2(FxWaveHost230* host, struct FxSwarm40DrawWork_fxswarm40drawr2* w, struct FxFn40Scratch_fxswarm40drawr2* s);
static void fx_swarm128f_draw_t1(FxWaveHost230* host, struct FxSwarm128fWork_fxswarm128fdrawt1* w, struct FxSwarm128fScratch_fxswarm128fdrawt1* s);
static void fx_trail_draw_p1(FxWaveHost230* host, struct FxTrailDrawWork* w, struct FxTrailDrawScratch* s);
static s32 fx_ribbon_quads_n1(Vec* out, Vec* a, Vec* b, f32 wa, f32 wb, f32 k);

#endif /* EFFECT_LIB_FXFNP_H */
