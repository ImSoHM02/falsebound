/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Loader for the effect modules (src/game/effect_module.c, 0x800A8684-0x800A99F4).
 * The effect code is not in main.dol: it lives in relocatable modules (OSModule
 * format) that are packed into effect/B_MODULE.MRG and effect/Z_MODULE.MRG, one
 * 0x8000-byte slot per module id. This unit loads a module into one of 16 module
 * entries with the DVD loader (dvd_file.h, request category 1). It links the module
 * with OSLink once the read finished, and runs effects out of it.
 *
 * Layout of the game arena (sys_init.h, game_arena_base A) as used here:
 *   module n (entry index)     A + 0xC8000 + n * 0x8000   (the REL image, read straight into place)
 *   effect slot j (0 to 3)     A + 0x148000 + j * 0x8000  (work area handed to the module's entry function)
 * Both are 0x8000 bytes. Module n's .bss comes from game_alloc (not from the arena).
 *
 * Calling convention of a linked module, with OSModuleHeader fields that OSLink
 * has turned into absolute addresses (the game uses `unresolved` as its main entry):
 *   prolog      void (void)            run when the first effect of a module starts
 *   epilog      void (void)            run when the last effect of a module ended
 *   unresolved  int (void* work, int cmd)  effect entry; see EffectCmd
 */
#ifndef GAME_EFFECT_MODULE_H
#define GAME_EFFECT_MODULE_H

#include <dolphin/os/OSModule.h>
#include <dolphin/types.h>
#include <game/dvd_file.h>

#define EFFECT_MODULE_COUNT 16 /* module entries */
#define EFFECT_SLOT_COUNT 4    /* simultaneously running effects */
#define EFFECT_KIND_COUNT 3    /* archive kinds: index into "bze" -> B_, Z_, E_ (no E_MODULE.MRG on the disc) */
#define EFFECT_KIND_NONE 3     /* kind of a free module entry */
#define EFFECT_ID_NONE 0xFFFF  /* id of a free module entry; valid ids are 0 to 0xFFFE */

/* State of a module entry (EffectModule.state). */
enum {
    EFFECT_MODULE_FREE = 0,
    EFFECT_MODULE_LOADING = 1, /* read queued, OSLink not done yet */
    EFFECT_MODULE_LINKED = 2,  /* linked and in use by an effect or by a caller that asked for it */
    EFFECT_MODULE_IDLE = 3     /* linked but no effect uses it; the first candidate to evict */
};

/* State of an effect slot (EffectSlot.state). */
enum {
    EFFECT_SLOT_FREE = 0,
    EFFECT_SLOT_RUNNING = 1,
    EFFECT_SLOT_WAITING = 2 /* answered a pause request (cmd -2) with EFFECT_RESULT_DONE; effect_slot_set_pause(slot, 0)
                               wakes it */
};

/*
 * Second argument of a module's effect entry function. A value >= 0 is the
 * creation call (the `arg` passed to effect_start); the negatives are the
 * per-frame calls from effect_update.
 */
enum {
    EFFECT_CMD_TICK = -1,  /* normal frame update */
    EFFECT_CMD_PAUSE = -2, /* slot.pause_req is set */
    EFFECT_CMD_STOP = -3   /* slot.stop_req is set */
};

/* The entry function returns this when the effect is finished. */
#define EFFECT_RESULT_DONE 5

/* Other results are kept in EffectSlot.result. Battle code reads them as the targets' hit reaction (battle_mon_anim):
   1-3 start the hit animation, and 3 while it plays holds it near frames 11-16 (the effect is still striking). */
#define EFFECT_RESULT_HIT_HOLD 3

/* One module entry, 12 bytes, 16 of them at the start of the state. */
typedef struct EffectModule {
    /* 0x0 */ u16 kind;     /* 0 to 2 = archive kind, 3 = free */
    /* 0x2 */ u16 id;       /* module id (slot number in the .MRG), 0xFFFF = free */
    /* 0x4 */ u8 priority;  /* eviction order: the lowest priority goes first (0 to 255) */
    /* 0x5 */ u8 state;     /* EFFECT_MODULE_* */
    /* 0x6 */ u8 pad_6[2];
    /* 0x8 */ void* bss;    /* game_alloc'd .bss block the module was linked with, NULL when not linked */
} EffectModule;             /* size 0xC */

typedef void (*EffectCallback)(void* user);

/* One running effect, 0x20 bytes, 4 of them at +0xC0 of the state. */
typedef struct EffectSlot {
    /* 0x00 */ u16 kind;  /* module (kind, id) the effect runs from */
    /* 0x02 */ u16 id;
    /* 0x04 */ s32 arg;   /* creation argument, passed to the entry function */
    /* 0x08 */ s32 arg_b; /* published through effect_get_arg_b before every entry call */
    /* 0x0C */ s32 arg_c; /* published through effect_get_arg_c before every entry call */
    /* 0x10 */ u32 count : 20;   /* number of entry calls so far */
    /* 0x10 */ u32 delay : 8;    /* frames to wait before the next call (effect_set_delay) */
    /* 0x10 */ u32 state : 2;    /* EFFECT_SLOT_* */
    /* 0x10 */ u32 pause_req : 1; /* the next call gets EFFECT_CMD_PAUSE (effect_slot_set_pause) */
    /* 0x10 */ u32 stop_req : 1;  /* the next call gets EFFECT_CMD_STOP (never set in main.dol) */
    /* 0x14 */ EffectCallback on_end; /* called with `user` when the slot is freed, may be NULL */
    /* 0x18 */ void* user;
    /* 0x1C */ s32 result; /* last value the entry function returned (effect_slot_result) */
} EffectSlot;              /* size 0x20 */

/* The loader state, one instance at 0x801BF220 (.bss, 0x1C8 bytes). */
typedef struct EffectModuleState {
    /* 0x000 */ EffectModule modules[EFFECT_MODULE_COUNT];
    /* 0x0C0 */ EffectSlot slots[EFFECT_SLOT_COUNT];
    /* 0x140 */ char dir[0x80]; /* loose-file directory with a trailing '/', "effect/org/" from effect_module_init; used
                                   by the non-retail load modes only */
    /* 0x1C0 */ s32 cur_arg_b;  /* EffectSlot.arg_b of the effect being called */
    /* 0x1C4 */ s32 cur_arg_c;  /* EffectSlot.arg_c of the effect being called */
} EffectModuleState;            /* size 0x1C8 */

extern EffectModuleState g_effect_modules;

/* 0x800A8684: the module-side getter of EffectModuleState.cur_arg_c. No caller in main.dol (called from the
   modules). */
s32 effect_get_arg_c(void);
/* 0x800A8694: sets cur_arg_c. */
void effect_set_arg_c(s32 value);
/* 0x800A86A4: the module-side getter of cur_arg_b. No caller in main.dol. */
s32 effect_get_arg_b(void);
/* 0x800A86B4: sets cur_arg_b. */
void effect_set_arg_b(s32 value);
/* 0x800A86C4: sets the delay (0 to 255 frames) of a running slot; 0 when the slot is invalid or free. */
int effect_set_delay(int slot, int delay);
/* 0x800A8750: the entry-call count of a slot, -1 when the slot is invalid or free. */
int effect_slot_age(int slot);
/* 0x800A879C: the last entry result of a slot, -1 when the slot is invalid or free. */
int effect_slot_result(int slot);
/* 0x800A87E4: summary of the slots matching (kind, id); a negative value is a wildcard. Bit 0 any running, bit 1 any
   waiting, bit 2 any pause request, bit 3 any stop request. 0 when none matches. */
int effect_slots_status(int kind, int id);
/* 0x800A88F0: the same summary for one slot (0 for an invalid or free slot). */
int effect_slot_status(int slot);
/* 0x800A8974: wake a waiting slot and/or set its pause request; 0 when the slot cannot take it. */
int effect_slot_set_pause(int slot, int pause);
/* 0x800A89F4: free every slot matching (kind, id); returns the OR of their effect_slot_free results. */
int effect_free_slots(int kind, int id);
/* 0x800A8A7C: free one slot (runs on_end, runs the module's epilog and marks it idle when it was the last user); 1 when
   it was in use. */
int effect_slot_free(int slot);
/* 0x800A8BA8: start an effect from a loaded module in the last free slot. Returns the slot number, or -1 (no module, no
   free slot, or the entry function finished at once). */
int effect_start(int kind, int id, int arg, s32 arg_b, s32 arg_c, EffectCallback on_end, void* user);
/* 0x800A8D74: effect_start without a callback. */
int effect_start_simple(int kind, int id, int arg, s32 arg_b, s32 arg_c);
/* 0x800A8D9C: per-frame update of the running slots matching (kind, id) (negative = any). */
void effect_update(int kind, int id);
/* 0x800A8F48: DVD request callback; OSLinks the module that was read. */
void effect_module_read_done(DvdRequest* req, int ok);
/* 0x800A90AC: load a module (kind, id) with the given priority (negative or above 255 keeps the old one); force reloads
   it. Returns 1 when it is loaded or queued. */
int effect_module_load(int kind, int id, int priority, int force);
/* 0x800A93E0: mark linked modules matching (kind, id) that no slot uses as idle; returns how many. */
int effect_module_mark_idle(int kind, int id);
/* 0x800A9498: bring idle modules matching (kind, id) back to linked; returns how many. */
int effect_module_revive(int kind, int id);
/* 0x800A9504: the linked module (kind, id), reviving an idle one; NULL when not loaded. */
EffectModule* effect_module_find(int kind, int id);
/* 0x800A95EC: free the slots and unlink and free every linked or idle module matching (kind, id); 1 when any was. */
int effect_module_unload(int kind, int id);
/* 0x800A9700: the module entry matching kind, id and state (a negative value is a wildcard) with the lowest priority,
   NULL when none. */
EffectModule* effect_module_search(int kind, int id, int state);
/* 0x800A9830: set the loose-file directory (a trailing '/' is added), NULL for none. */
void effect_module_set_dir(const char* dir);
/* 0x800A98C4: boot-time init: free all entries and slots, directory "effect/org/". */
void effect_module_init(void);

#endif /* GAME_EFFECT_MODULE_H */
