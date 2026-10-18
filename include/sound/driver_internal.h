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
int fn_800DB058(int volume);                    /* master volume C (0x325BC) */
int fn_800DB604(u32 kind, int index, int slot, int cmd);
u32 fn_800DB8A0(u32 flags, int owner);          /* effective volume of a voice owner */
void fn_800DB978(int a, int b);
int fn_800DBBA4(SndVoice* voice);               /* stop a voice (fade out if it is playing) */
int fn_800DBDB0(SndVoice* voice);               /* free a voice */
int fn_800DBE44(u32 priority);                  /* acquire an AX voice and a table slot, -1 if none */
int fn_800DC054(char* dir, char* name);         /* DVDConvertPathToEntrynum(dir + name) */
int fn_800DC094(void);                          /* ARAM bytes in use */
int fn_800DC138(int lo, int hi);                /* random number in [lo, hi] */
int fn_800DC190(void);                          /* rand */
void fn_800DC1D0(int seed);                     /* srand */
void fn_800DC1E8(void);                         /* AX frame callback */
void fn_800DC5FC(void);                         /* per-frame voice update */
void fn_800DD1F0(void);
int fn_800DD9F4(int stream);                    /* reset a stream record */

/* DDB3C unit */
int fn_800DDB3C(u32 mask);                      /* pause streams */
int fn_800DDEF0(u32 mask);                      /* resume streams */
int fn_800DE190(u32 mask);                      /* pause streams (soft) */
int fn_800DE348(u32 mask);                      /* stop streams */
int fn_800DE6C8(u32 mask, int slot, int time, int volume, u32 cmd, int mode); /* start a stream fade */
int fn_800DE948(u32 mask, int slot, int volume);
int fn_800DEBDC(int stream, int offset, int size);
#ifdef SND_SCRIPT_U16_ARG
/* unit_800DDB3C.cpp defines both with a u16 sound id: fn_800DEC70 hands it straight to fn_800DFEC8's u16 id */
int fn_800DEC44(u16 arg, int id);
int fn_800DEC70(u16 arg, int id);               /* run a script */
#else
/* the command dispatcher (unit_800E25F4.cpp) calls fn_800DEC44 through an int prototype (its command untruncated) */
int fn_800DEC44(int unused, int id);
int fn_800DEC70(int arg, int id);               /* run a script */
#endif
int fn_800DF684(int bank, int sound);
int fn_800DF6F8(int bank, int sound);
int fn_800DFC90(int stream, int id, int code, u32 flags);
void fn_800DFD28(void);
void fn_800DFEC8(u16 id, int path, int key, int offset, int slot, u32 mask, u32 flags, u32 fade, int a14, int a18, int a1C,
                int a20, int a24, u32 req_flags);

/* other driver units */
int fn_800E16C0(int volume);                    /* volume curve */
void fn_800E16F0(void);
int fn_800E03C8(u32 mask);
int fn_800E059C(u32 mask);
int fn_800E07A8(u32 mask);
void fn_800E09D8(int group);
int fn_800E164C(SndVoice* v, int cmd);
int fn_800E10BC(int group, int slot, u32 flags, int f3C, u16 f38, u16 ve_vol, u16 vol, u16 pan);
int fn_800E115C(int group, int slot, u32 flags, int f3C, u16 f38, u16 ve_vol, u16 vol, u16 pan);
#ifdef SND_FADE_INT_SLOT
/* unit_800E2CC0.cpp calls it through an int-slot prototype (it passes a voice's s32 slot without truncating) */
int fn_800E0C4C(int group, int slot, int time, int volume, int cmd);
#else
int fn_800E0C4C(int group, u8 slot, int time, int volume, int cmd);
#endif
int fn_800E0E14(int group, u8 slot);
int fn_800E2DA4(void);
int fn_800E2F58(int cmd);
int fn_800E2CC0(int cmd);          /* finish a fade command of a voice */
void fn_800E24EC(void* d, const void* s, int n);   /* copy halfwords (u16 elements); returns nothing */
int fn_800E0360(int group, int offset, int size);   /* place a group in ARAM */
void fn_800E2380(void);                             /* read the pack headers */
void fn_800E2494(u8* p, int v, int n);              /* fill bytes */
void fn_800E2570(u8* d, u8* s, int n);              /* copy bytes */

#ifdef __cplusplus
}
#endif

#endif /* SOUND_DRIVER_INTERNAL_H */
