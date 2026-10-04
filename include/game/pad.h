/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Game-side pad layer (src/game/pad.c): thin accessors over HSD's
 * HSD_PadCopyStatus[4] plus the stick adjustment pass that runs after every
 * HSD_PadRenewStatus.
 */
#ifndef GAME_PAD_H
#define GAME_PAD_H

#include <dolphin/types.h>
#include <sysdolphin/baselib/controller.h>

/* Number of controller ports the game reads. */
#define GAME_PAD_COUNT 4

/*
 * Game pad state, one instance at 0x801B99E8 (.bss, 0x108 bytes). The raw
 * queue is handed to HSD_PadInit (five entries, fn_8009301C); the word behind
 * it selects how fn_80092DC8 post-processes the clamped stick values.
 */
typedef struct GamePadState {
    /* 0x000 */ HSD_PadData queue[5];
    /* 0x104 */ s32 stick_mode; /* 0 = untouched, 1 = widen the dead zone (see fn_80092DC8); set by fn_80092D9C */
} GamePadState;                 /* size 0x108 */

extern GamePadState game_pad;

/* Analog values, index = controller port 0..3 (raw HSD_PadCopyStatus fields). */
u8 fn_80092A08(s32 port, s32 kind); /* u8 analog by kind: 0 analogA, 1 analogB, 2 analogL, 3 analogR */
u8 fn_80092A98(u8 port);            /* analogR (+0x1D) */
u8 fn_80092AB4(u8 port);            /* analogL (+0x1C) */
u8 fn_80092AD0(u8 port);            /* analogB (+0x1F) */
u8 fn_80092AEC(u8 port);            /* analogA (+0x1E) */
s8 fn_80092B08(s32 port, s32 kind); /* s8 stick by kind: 0 stickX, 1 stickY, 2 subStickX, 3 subStickY */
u8 fn_80092BA8(u8 port);            /* subStickY (+0x1B) */
u8 fn_80092BC4(u8 port);            /* subStickX (+0x1A) */
u8 fn_80092BE0(u8 port);            /* stickY (+0x19) */
u8 fn_80092BFC(u8 port);            /* stickX (+0x18) */

/* Digital queries, kind is a PadQueryKind (game.h). */
u32 fn_80092C18(u32 port_mask, s32 kind, u32 bits); /* OR of fn_80092C84 over the ports set in port_mask */
u32 fn_80092C84(s32 port, s32 kind, u32 bits);
u32 fn_80092D30(u8 port); /* release */
u32 fn_80092D4C(u8 port); /* repeat */
u32 fn_80092D68(u8 port); /* trigger */
u32 fn_80092D84(u8 port); /* button */

int fn_80092D9C(s32 mode);                 /* set game_pad.stick_mode (0..2), returns 1, or 0 when out of range */
void fn_80092DC8(void);                    /* clamp and adjust the sticks of all four ports */
s32 fn_80092FC0(void);                     /* per-frame pad update: HSD_PadRenewStatus, fn_80092DC8, returns HSD_PadGetResetSwitch */
void fn_80092FE8(s32 start, s32 interval); /* set the repeat timing */
void fn_80093008(s32 start, s32 interval);
void fn_8009301C(void);                    /* pad init */

#endif /* GAME_PAD_H */
