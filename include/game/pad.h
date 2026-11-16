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
#include <dolphin/pad.h> /* PAD_BUTTON_*, PAD_TRIGGER_*, PAD_STICK_*: the bits of the button words game_pad_query returns */
#include <sysdolphin/baselib/controller.h>

/* Number of controller ports the game reads. */
#define GAME_PAD_COUNT 4

/* A direction on the D-pad or the main stick (menus accept either). */
#define PAD_DIR_LEFT (PAD_BUTTON_LEFT | PAD_STICK_LEFT)     /* 0x40001 */
#define PAD_DIR_RIGHT (PAD_BUTTON_RIGHT | PAD_STICK_RIGHT)  /* 0x80002 */
#define PAD_DIR_UP (PAD_BUTTON_UP | PAD_STICK_UP)           /* 0x10008 */
#define PAD_DIR_DOWN (PAD_BUTTON_DOWN | PAD_STICK_DOWN)     /* 0x20004 */
#define PAD_DIR_LEFT_RIGHT (PAD_DIR_LEFT | PAD_DIR_RIGHT)  /* 0xC0003 */
#define PAD_DIR_UP_DOWN (PAD_DIR_UP | PAD_DIR_DOWN)        /* 0x3000C */
#define PAD_DIR_ANY (PAD_DIR_LEFT_RIGHT | PAD_DIR_UP_DOWN) /* 0xF000F */

/*
 * Game pad state, one instance at 0x801B99E8 (.bss, 0x108 bytes). The raw
 * queue is handed to HSD_PadInit (five entries, game_pad_init); the word behind
 * it selects how game_pad_adjust_sticks post-processes the clamped stick values.
 */
typedef struct GamePadState {
    /* 0x000 */ HSD_PadData queue[5];
    /* 0x104 */ s32 stick_mode; /* 0 = untouched, 1 = widen the dead zone (see game_pad_adjust_sticks); set by game_pad_set_stick_mode */
} GamePadState;                 /* size 0x108 */

extern GamePadState game_pad;

/* Analog values, index = controller port 0..3 (raw HSD_PadCopyStatus fields). */
u8 game_pad_get_analog(s32 port, s32 kind); /* u8 analog by kind: 0 analogA, 1 analogB, 2 analogL, 3 analogR */
u8 game_pad_analog_r(u8 port);            /* analogR (+0x1D) */
u8 game_pad_analog_l(u8 port);            /* analogL (+0x1C) */
u8 game_pad_analog_b(u8 port);            /* analogB (+0x1F) */
u8 game_pad_analog_a(u8 port);            /* analogA (+0x1E) */
s8 game_pad_get_stick(s32 port, s32 kind); /* s8 stick by kind: 0 stickX, 1 stickY, 2 subStickX, 3 subStickY */
u8 game_pad_substick_y(u8 port);            /* subStickY (+0x1B) */
u8 game_pad_substick_x(u8 port);            /* subStickX (+0x1A) */
u8 game_pad_stick_y(u8 port);            /* stickY (+0x19) */
u8 game_pad_stick_x(u8 port);            /* stickX (+0x18) */

/*
 * Pad query used throughout the game (game_pad_query). kind selects which
 * HSD_PadStatus word is tested against mask (HSD_PAD_* bits, plus the
 * game's analog-stick-as-digital bits above 0x10000, see docs).
 */
typedef enum PadQueryKind {
    PAD_Q_HELD = 0,    /* HSD_PadStatus.button  (+0x00) */
    PAD_Q_TRIGGER = 1, /* HSD_PadStatus.trigger (+0x08) */
    PAD_Q_REPEAT = 2,  /* HSD_PadStatus.repeat  (+0x0C) */
    PAD_Q_RELEASE = 3  /* HSD_PadStatus.release (+0x10) */
} PadQueryKind;

/* Digital queries, kind is a PadQueryKind. */
u32 game_pad_query_ports(u32 port_mask, s32 kind, u32 bits); /* OR of game_pad_query over the ports set in port_mask */
u32 game_pad_query(s32 port, s32 kind, u32 bits);
u32 game_pad_released(u8 port); /* release */
u32 game_pad_repeat(u8 port); /* repeat */
u32 game_pad_trigger(u8 port); /* trigger */
u32 game_pad_held(u8 port); /* button */

int game_pad_set_stick_mode(s32 mode);                 /* set game_pad.stick_mode (0..2), returns 1, or 0 when out of range */
void game_pad_adjust_sticks(void);                    /* clamp and adjust the sticks of all four ports */
s32 game_pad_update(void);                     /* per-frame pad update: HSD_PadRenewStatus, game_pad_adjust_sticks, returns HSD_PadGetResetSwitch */
void game_pad_set_repeat(s32 start, s32 interval); /* set the repeat timing */
void game_pad_set_repeat_raw(s32 start, s32 interval);
void game_pad_init(void);                    /* pad init */

#endif /* GAME_PAD_H */
