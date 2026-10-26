/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project (docs/sound-splits.md).
 *
 * Declarations shared by the Konami sound driver units (src/sound/*.cpp): the SDK headers wrapped for C++ and the
 * driver's own functions. Names are the fn_ addresses; roles are provisional (see the comments).
 */
#ifndef SOUND_DRIVER_INTERNAL_H
#define SOUND_DRIVER_INTERNAL_H

#ifdef __cplusplus
extern "C" {
#endif

/* The MSL headers (pulled in by dolphin/types.h) typedef wchar_t, which is a keyword in C++. */
#define wchar_t snd_wchar_t_unused
#include <dolphin/ai.h>
#include <dolphin/ar.h>
#include <dolphin/ax.h>
#include <dolphin/dvd.h>
#include <dolphin/os.h>

#undef wchar_t

int sprintf(char* s, const char* fmt, ...);

#include <game/gdiv.h> /* GAME_DIV / GAME_MOD: divisions whose divisor can be 0 (console divw does not trap) */
#include <sound/driver.h>
#include <sound/driver_state.h>

/* DAF34 unit */
int sd_set_volume_c(int volume);                    /* master volume C (0x325BC) */
int sd_fade_finish(u32 kind, int index, int slot, int cmd);
u32 sd_owner_volume(u32 flags, int owner);          /* effective volume of a voice owner */
void fn_800DB978(int a, int b);
int sd_voice_stop(SndVoice* voice);               /* stop a voice (fade out if it is playing) */
int sd_voice_free(SndVoice* voice);               /* free a voice */
int sd_voice_alloc(u32 priority);                  /* acquire an AX voice and a table slot, -1 if none */
int sd_path_entry(char* dir, char* name);         /* DVDConvertPathToEntrynum(dir + name) */
int sd_aram_used(void);                          /* ARAM bytes in use */
int sd_rand_range(int lo, int hi);                /* random number in [lo, hi] */
int sd_rand(void);                          /* rand */
void sd_srand(int seed);                     /* srand */
void sd_ax_callback(void);                         /* AX frame callback */
void sd_update_voices(void);                         /* per-frame voice update */
void sd_update_pitch(void);
int sd_stream_reset(int stream);                    /* reset a stream record */

/* DDB3C unit */
int sd_streams_pause_script(u32 mask);                      /* pause streams */
int sd_streams_resume(u32 mask);                      /* resume streams */
int sd_streams_pause(u32 mask);                      /* pause streams (soft) */
int sd_streams_stop(u32 mask);                      /* stop streams */
int sd_streams_fade(u32 mask, int slot, int time, int volume, u32 cmd, int mode); /* start a stream fade */
int sd_streams_set_volume(u32 mask, int slot, int volume);
int sd_stream_place(int stream, int offset, int size);
#ifdef SND_SCRIPT_U16_ARG
/* unit_800DDB3C.cpp defines both with a u16 sound id: sd_script_run hands it straight to sd_stream_request's u16 id */
int sd_script_run_ok(u16 arg, int id);
int sd_script_run(u16 arg, int id);               /* run a script */
#else
/* the command dispatcher (unit_800E25F4.cpp) calls sd_script_run_ok through an int prototype (its command untruncated) */
int sd_script_run_ok(int unused, int id);
int sd_script_run(int arg, int id);               /* run a script */
#endif
int sd_stream_start_checked(int bank, int sound);
int sd_stream_start(int bank, int sound);
int sd_event_post(int stream, int id, int code, u32 flags);
void sd_stream_requests_run(void);
void sd_stream_request(u16 id, int path, int key, int offset, int slot, u32 mask, u32 flags, u32 fade, int a14, int a18, int a1C,
                int a20, int a24, u32 req_flags);

/* other driver units */
int sd_volume_curve(int volume);                    /* volume curve */
void sd_poll(void);
int sd_groups_resume(u32 mask);
int sd_groups_pause(u32 mask);
int sd_groups_pause_script(u32 mask);
void sd_group_stop_voices(int group);
int sd_voice_fade_finish(SndVoice* v, int cmd);
int sd_play_check(int group, int slot, u32 flags, int f3C, u16 f38, u16 ve_vol, u16 vol, u16 pan);
int sd_play_voice(int group, int slot, u32 flags, int f3C, u16 f38, u16 ve_vol, u16 vol, u16 pan);
#ifdef SND_FADE_INT_SLOT
/* unit_800E2CC0.cpp calls it through an int-slot prototype (it passes a voice's s32 slot without truncating) */
int sd_group_sound_fade(int group, int slot, int time, int volume, int cmd);
#else
int sd_group_sound_fade(int group, u8 slot, int time, int volume, int cmd);
#endif
int sd_play_b(int group, u8 slot);
int sd_seq_step(void);
int sd_seq_start(int cmd);
int sd_reverb_setup(int cmd);          /* finish a fade command of a voice */
void sd_copy_halfwords(void* d, const void* s, int n);   /* copy halfwords (u16 elements); returns nothing */
int sd_group_place(int group, int offset, int size);   /* place a group in ARAM */
void sd_read_pack_headers(void);                             /* read the pack headers */
void sd_memset(u8* p, int v, int n);              /* fill bytes */
void sd_memcpy(u8* d, u8* s, int n);              /* copy bytes */

#ifdef __cplusplus
}
#endif

#endif /* SOUND_DRIVER_INTERNAL_H */
