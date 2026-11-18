/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project (docs/sound-splits.md, docs/game-structs.md).
 *
 * Entry points of the Konami sound driver (0x800DAF34-0x800E3264) that the
 * game's interface layer (src/game/sound_if.c) calls. The driver keeps all its
 * state behind one pointer (g_sd, a 0x32A28 byte object at 0x80251760). It
 * holds 6 stream banks at the start, then 8 group banks of 0x6020 bytes at
 * +0x540 (one loaded sound bank each), the voice table at +0x30640 (0x40 bytes
 * per voice) and the volume settings at +0x325B4 (sound/driver_state.h).
 * Signatures follow the definitions in src/sound; where the game's calls
 * differ, the declaration says so.
 */
#ifndef SOUND_DRIVER_H
#define SOUND_DRIVER_H

#include <dolphin/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Register the AX frame callback and un-pause every voice and group; returns 1 when all of them resumed. */
int sd_resume_all(void);
/* Pause every voice and group, unregister the AX callback; returns 1 when all of them paused. */
int sd_pause_all(void);
/* Master volume A (g_sd->volume_a, set by sd_set_volume_a), 0 to 0x7F. */
int sd_get_volume_a(void);
/* Master volume B (g_sd->volume_b, set by sd_set_volume_b), 0 to 0x7F. */
int sd_get_volume_b(void);
/* Store a volume (0 to 0x7F, else nothing happens) as master volume A and rescale the voices it applies to. */
int sd_set_volume_a(int volume);
/* The same for master volume B. */
int sd_set_volume_b(int volume);
/* The output mode g_sd->stereo (0 mono, 1 stereo; see sd_set_output_mode). */
int sd_get_output_mode(void);
/* Switch the output mode with AXSetMode and OSSetSoundMode (0 mono, 1 stereo). */
int sd_set_output_mode(int stereo);
/* Shut the driver down (AXQuit and friends). */
void sd_shutdown(void);
/* Nonzero while sound id has a voice (the interface layer returns it as a boolean). */
int sd_sound_ready(u16 id);
/*
 * Make group `group` (0 to 7) hold sound bank `bank` (an index into the bank pack "sd_intr/grp.pac").
 * Starts the DVD read; returns 1 on success, 0 when the pack is not open.
 */
int sd_group_load_bank(int group, int bank);
/* Does this group hold a bank (its bank's sound count is != 0)? */
int sd_group_has_bank(int group);
/* Stop every voice of the group and reset its state (returns 0 for group >= 8). */
int sd_group_reset(int group);
/*
 * Fade the voices started by sound `id` (an 0x8nbb or 0x9nbb id: group n, sound bb): over `time` (at
 * least 5) the volume moves to `volume` (clamped to 0..0x7F). `flags` 0x8000 stops the voice when the fade ends,
 * 0x1000 only clears its "fading" state; returns 1 when a matching voice was found.
 */
int sd_sound_fade(u16 id, s32 time, int volume, int flags);
/*
 * Play sound `index` (a u8, below the bank's sound count) of the bank held by `group`, unless it is
 * already playing. The voice's volume is the group's volume scaled by master volume A. Returns 1 when the
 * sound plays. This is the one-shot (0x9nbb ids) path; sd_play_b is its twin for the 0x8nbb ids (master volume B).
 */
#ifdef __cplusplus
int sd_play_a(int group, u8 index); /* defined with a u8 parameter; the game's C caller passes an int */
#else
int sd_play_a(int group, int index);
#endif
/* The command dispatcher: switch on (cmd & 0xF000), plays or controls sound `id`. */
#ifdef __cplusplus
int sd_command(int cmd); /* defined with an int parameter (it masks the id itself); the game's C caller passes a u16 */
#else
int sd_command(u16 id);
#endif
/* Have both pack headers (sd_intr/grp.pac, sd_strm/str.pac) been read yet? */
int sd_headers_ready(void);
/* Initialise the driver: AIInit, ARInit, ARQInit, AXInit, clear the buffers, set up the voice tables. */
int sd_init(void);

#ifdef __cplusplus
}
#endif

#endif /* SOUND_DRIVER_H */
