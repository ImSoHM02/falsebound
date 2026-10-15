/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * Declarations for the orbit-and-sphere burst (src/effect/lib/osb/fx_osb_update.inc, z299, z257): the update calls
 * bodies that sit after it in the module. File-scope tags so the prototypes name the same types as the definitions
 * (a tag first seen in a parameter list would be local to it).
 */
#ifndef EFFECT_LIB_FXOSB_H
#define EFFECT_LIB_FXOSB_H

#include <dolphin/types.h>

struct FxOrbit16Work;
struct FxOrbit16Scratch;
struct FxOrbit24Work;
struct FxOrbit24Scratch;
struct FxBand2bWork_fxband2bplacer2_fxband2bplacer3;
struct FxBand2bScratch_fxband2bplacer2_fxband2bplacer3;
struct FxOrbit16DrawWork;
struct FxOrbit16DrawScratch;
struct FxSphere13Work;
struct FxSphere13Scratch;
struct FxSphere13DrawWork;
struct FxSphere13DrawScratch;
struct FxScrBand2Work;
struct FxScrBand2Scratch;
struct FxOrbit64DrawWork_fxorbit64drawr3;
struct FxOrbit64Scratch_fxorbit64drawr3;
static void fx_orbit16_place(void* unused, struct FxOrbit16Work* w, struct FxOrbit16Scratch* s);
static void fx_sphere13_place(void* unused, struct FxSphere13Work* w, struct FxSphere13Scratch* s);
static void fx_orbit24_place(void* unused, struct FxOrbit24Work* w, struct FxOrbit24Scratch* s);
static void fx_band2b_place_r3(void* unused, struct FxBand2bWork_fxband2bplacer2_fxband2bplacer3* w, struct FxBand2bScratch_fxband2bplacer2_fxband2bplacer3* s);
static void fx_orbit16_draw(FxWaveHost230* host, struct FxOrbit16DrawWork* w, struct FxOrbit16DrawScratch* s);
static void fx_sphere13_draw(FxWaveHost230* host, struct FxSphere13DrawWork* w, struct FxSphere13DrawScratch* s);
static void fx_orbit64_draw_r3(FxWaveHost230* host, struct FxOrbit64DrawWork_fxorbit64drawr3* w, struct FxOrbit64Scratch_fxorbit64drawr3* s);
static void fx_scrband2_draw(FxWaveHost230* host, struct FxScrBand2Work* w, struct FxScrBand2Scratch* s);

#endif /* EFFECT_LIB_FXOSB_H */
