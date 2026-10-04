/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project (docs/sound-splits.md, docs/game-structs.md).
 *
 * Entry points of the Konami sound driver (0x800DAF34-0x800E3264) that the
 * game's interface layer (src/game/sound_if.c) calls. The driver keeps all its
 * state behind one pointer (lbl_801D1704, a 0x32A28 byte object at 0x80251760):
 * 8 groups of 0x6020 bytes at the start (one loaded sound bank each), the
 * voice table at +0x30640 (0x40 bytes per voice) and the settings at +0x325B4.
 * Signatures are inferred from the call sites and from the first instructions
 * of the callees; the driver itself is not matched.
 */
#ifndef SOUND_DRIVER_H
#define SOUND_DRIVER_H

#include <dolphin/types.h>

/* 0x800DAF34: register the AX frame callback and un-pause every voice and group; returns 1 when all of them resumed. */
int fn_800DAF34(void);
/* 0x800DAFB0: pause every voice and group, unregister the AX callback; returns 1 when all of them paused. */
int fn_800DAFB0(void);
/* 0x800DB028: the volume at +0x325B8 of the driver state (set by fn_800DB23C), 0 to 0x7F. */
int fn_800DB028(void);
/* 0x800DB040: the volume at +0x325B4 (set by fn_800DB420), 0 to 0x7F. */
int fn_800DB040(void);
/* 0x800DB23C: store a volume (0 to 0x7F, else nothing happens) at +0x325B8 and rescale the voices it applies to. */
int fn_800DB23C(int volume);
/* 0x800DB420: the same for the volume at +0x325B4. */
int fn_800DB420(int volume);
/* 0x800DB99C: the output mode at +0x325C8 (0 mono, 1 stereo; see fn_800DB9B4). */
int fn_800DB99C(void);
/* 0x800DB9B4: switch the output mode with AXSetMode and OSSetSoundMode (0 mono, 1 stereo). */
void fn_800DB9B4(int stereo);
/* 0x800DD3A0: shut the driver down (AXQuit and friends). */
void fn_800DD3A0(void);
/* 0x800DDD20: nonzero while sound id has a voice (the interface layer returns it as a boolean). */
int fn_800DDD20(u16 id);
/*
 * 0x800E00AC: make group `group` (0 to 7) hold sound bank `bank` (an index into the bank pack
 * "sd_intr/grp.pac"): starts the DVD read; returns 1 on success, 0 when the pack is not open.
 */
int fn_800E00AC(int group, int bank);
/* 0x800E0224: is a bank loaded in this group (state at +0x544 of the group, != 0)? */
int fn_800E0224(int group);
/* 0x800E0248: stop every voice of the group and reset its state (a no-op for group >= 8). */
void fn_800E0248(int group);
/*
 * 0x800E0A5C: change the voice(s) of sound id `id` (> 0x7FFF): `time` is the duration (at least 5), `volume`
 * is clamped to 0..0x7F, `flags` & 0x9000 selects the kind of change.
 */
int fn_800E0A5C(u16 id, int time, int volume, int flags);
/* 0x800E0F68: set the volume (u8) of the voice stream that belongs to a group slot. */
void fn_800E0F68(int slot, int volume);
/* 0x800E25F4: the command dispatcher: switch on (cmd & 0xF000), plays or controls sound `id`. */
void fn_800E25F4(u16 id);
/* 0x800E2758: have the pack headers (grp.pac, str.pac) been read yet? */
int fn_800E2758(void);
/* 0x800E2790: initialise the driver: AIInit, ARInit, ARQInit, AXInit, clear the buffers, set up the voice tables. */
void fn_800E2790(void);

#endif /* SOUND_DRIVER_H */
