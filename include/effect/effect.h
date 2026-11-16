/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/rel-modules.md and docs/game-structs.md list the evidence). No game
 * data is reproduced here, only layouts, offsets and field meanings.
 *
 * Common ground of the effect REL modules (src/effect/<b|z><slot>.c, one file
 * per module; the loader is src/game/effect_module.c, its types are in
 * game/effect_module.h). Module names are <archive letter><slot, 3 digits>
 * (as the build slices them); the REL header id is in docs/rel-modules.md.
 *
 * Every module exports three functions that the loader finds through the REL
 * header (so they are named exactly like this in the object file):
 *   void _prolog(void)               at text +0, run when the first effect of the module starts
 *   void _epilog(void)               at text +4, run when the last effect of the module ended
 *   int  _unresolved(void*, int)     the effect entry: (work, cmd) = EffectEntry
 * In the retail build _prolog is an empty function; _epilog is empty or releases
 * what the effect allocated.
 *
 * Protocol of the entry function (docs/rel-modules.md, "Runtime behaviour"):
 *   cmd >= 0                 create: the effect starts, `cmd` is the argument given to
 *                            effect_start; the work area is not initialised
 *   EFFECT_CMD_TICK (-1)     one frame
 *   EFFECT_CMD_PAUSE (-2)    pause request; returning EFFECT_RESULT_DONE parks the slot
 *   EFFECT_CMD_STOP (-3)     stop request
 * The return value is EFFECT_RESULT_DONE (5) when the effect is finished
 * (the slot is freed at once); other values are only remembered (effect_slot_result).
 * The loader reads the arguments the caller published with effect_get_arg_c and
 * effect_get_arg_b (EffectSlot.arg_c, arg_b): modules call these to get them.
 *
 * `work` is the effect slot's work area, EFFECT_WORK_SIZE bytes in the game
 * arena that nothing initialises, so every module lays out its own state at
 * the start of it (the module's source defines the struct and says what it
 * is). The modules draw, move the camera and animate models through the
 * imports from main.dol; they do not change game state directly.
 *
 * Port note: in the retail build every module has the same three symbol
 * names, since each is linked into its own REL. The static PC build must
 * give them unique names; it does that on the compile command line
 * (-D_prolog=..., -D_epilog=..., -D_unresolved=...), the sources keep the
 * retail names.
 */
#ifndef EFFECT_EFFECT_H
#define EFFECT_EFFECT_H

#include <dolphin/types.h>
#include <game/effect_module.h>

#define EFFECT_WORK_SIZE 0x8000 /* bytes of the per-slot work area */

/*
 * Stage numbers of the effect controllers. The entry function pushes the stage up at fixed frames (1, 2, 3 ...); the parts keep
 * looping while the stage is below their closing stage and wind down after it. The last stages are fixed:
 */
#define FX_STAGE_CLOSE_EARLY 0xFFFD /* an earlier closing stage (the rite template's first) */
#define FX_STAGE_CLOSE 0xFFFE       /* closing: looping parts finish their lap and stop */
#define FX_STAGE_END 0xFFFF         /* the end starts: lights and alphas fade out */
#define FX_STAGE_DONE 0x10000       /* everything has stopped; copied into the controller's done flag */

/* The effect entry function (_unresolved of the module). */
typedef int (*EffectEntry)(void* work, int cmd);

#endif /* EFFECT_EFFECT_H */
