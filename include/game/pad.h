/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project (docs/game-structs.md).
 *
 * Callees from game/pad.c (0x80092A08-0x80093064): pad wrappers.
 */
#ifndef GAME_PAD_H
#define GAME_PAD_H

#include <dolphin/types.h>

/*
 * 0x80092C84: tests the buttons in mask for pad (0..3) against the HSD_PadStatus word that
 * kind selects (PadQueryKind in game.h); returns the masked bits, 0 for an invalid pad or kind.
 */
u32 fn_80092C84(int pad, int kind, u32 mask);

/*
 * 0x80092FC0: once per frame, polls the pads (HSD_PadRenewStatus, fn_80092DC8) and returns
 * the console reset switch state (HSD_PadGetResetSwitch).
 */
int fn_80092FC0(void);

#endif /* GAME_PAD_H */
