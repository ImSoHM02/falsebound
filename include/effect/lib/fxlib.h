/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types and names recovered from the game's
 * own code (docs/rel-modules.md and docs/effect-lib.md list the evidence).
 *
 * Shared declarations of the effect library: the function bodies that many
 * effect REL modules carry in identical form (found by tools/module_bodies.py).
 * Each body is written once in src/effect/lib/<group>/<name>.inc and every
 * module that has it includes the file at the position where the module's
 * .text has it (the module's .rodata pool order follows the include order),
 * see docs/effect-lib.md. The bodies are `static` in each module; this header
 * declares all of them so that a module source needs no prototypes of its own
 * (a static function that is declared and not defined in a module is harmless).
 */
#ifndef EFFECT_LIB_FXLIB_H
#define EFFECT_LIB_FXLIB_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <game/camera.h>
#include <game/gxstate.h>
#include <game/light.h>
#include <game/unit_8009C110.h>

/* billboard */
/*
 * The four corners (out[0..3], camera space) of a screen-aligned strip from a
 * to b whose width is wa at a and wb at b; *zrange (two floats, [0] the
 * running minimum, [1] the candidate) keeps the smaller value. Returns *zrange.
 */
static f32 fx_strip_quad(Vec* out, Vec* a, Vec* b, f32* zrange, f32 wa, f32 wb);

#endif /* EFFECT_LIB_FXLIB_H */
