/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * The asynchronous file loader (src/game/dvd_file.c, 0x80091BF4-0x80092A08).
 * Callers queue a read request (fn_80092740 / fn_80092884). A detached loader
 * thread (priority 8) picks the request with the highest priority value,
 * opens the file with DVDFastOpen, allocates a destination buffer when the
 * caller gave none and reads it with DVDReadAsyncPrio. The request's callback
 * runs from the DVD read callback (the thread's own context is not used for
 * the completion). Main resumes the thread once per frame (fn_800923C0).
 */
#ifndef GAME_DVD_FILE_H
#define GAME_DVD_FILE_H

#include <dolphin/dvd.h>
#include <dolphin/os.h>
#include <dolphin/types.h>

/*
 * Request ids: the top nibble is a category (fn_80092554 polls categories 0 to
 * 5; category 5 is the movie stream and gets DVD priority 0 instead of 2), the
 * rest identifies the user. Seen in callers: 0 model.c (the id is the model
 * slot index, 0 to 0x27), 1 effect REL modules (effect_module.c), 2 sound
 * files (sound_if.c), 3 asset_path.c, 4 save.c, 5 THP (thp.c). A negative key
 * is a wildcard in fn_80091DAC and fn_80092488.
 *
 * model.c also drains the queue synchronously: with the loader paused
 * (fn_80092404(1)) and interrupts enabled it calls fn_80092264 in a loop until
 * the model's loading flag clears, relying on the DVD read callback
 * (fn_80091EF8) to run from the DVD interrupt in the meantime.
 */
#define DVD_ID_CATEGORY(id) ((s32)(id) >> 28)
#define DVD_ID_CATEGORY_STREAM 5

/* Number of completion groups the loader can track. */
#define DVD_GROUP_COUNT 32
/* Size of one queued request (allocated with game_alloc). */
#define DVD_PATH_MAX 0x80

struct DvdRequest;
typedef struct DvdRequest DvdRequest;
struct DvdGroup;
typedef struct DvdGroup DvdGroup;

/* Called when a request finishes (ok != 0) or fails (ok == 0); the request is released right afterwards. */
typedef void (*DvdRequestCallback)(DvdRequest* req, int ok);
/* Called once the last request of a group finished. */
typedef void (*DvdGroupCallback)(DvdGroup* group);

/*
 * A queued file read, 0xA8 bytes, a singly linked list in submission order.
 * The path has any "DVD:" or "USB:" prefix stripped and its slashes
 * normalised (fn_800926BC).
 */
struct DvdRequest {
    /* 0x00 */ char path[DVD_PATH_MAX];
    /* 0x80 */ DvdRequest* next;
    /* 0x84 */ s32 entry;    /* DVD entry number; 0 = not looked up yet, -1 = closed again */
    /* 0x88 */ s32 id;       /* group / category id (see DVD_ID_CATEGORY) */
    /* 0x8C */ s32 priority; /* larger is served first (fn_80092058) */
    /* 0x90 */ s32 size;     /* bytes to read, -1 = rest of the file */
    /* 0x94 */ s32 offset;   /* byte offset in the file, multiple of 4 */
    /* 0x98 */ void* dest;   /* destination, NULL = loader allocates (and frees on failure) */
    /* 0x9C */ DvdRequestCallback callback;
    /* 0xA0 */ void* user;
    /* 0xA4 */ u8 owns_dest : 1; /* dest was allocated by the loader */
    /* 0xA5 */ u8 pad_A5[3];
};                               /* size 0xA8 */

/*
 * Completion group: a table entry that is armed by id and fires its callback
 * (then frees the slot) when no request of that id is left. Nothing in main.dol
 * fills the table (fn_80092944 marks every slot free).
 */
struct DvdGroup {
    /* 0x0 */ s32 id; /* -1 = free */
    /* 0x4 */ DvdGroupCallback callback;
    /* 0x8 */ s32 reserved;
};                    /* size 0xC */

/* Loader state, one instance at 0x801B7500 (.bss, 0x24E8 bytes). */
typedef struct DvdLoader {
    /* 0x0000 */ DVDFileInfo file; /* the file being read */
    /* 0x003C */ u8 pad_3C[4];
    /* 0x0040 */ OSThread thread;  /* 0x310 bytes with this SDK revision */
    /* 0x0350 */ u8 stack[0x2000];
    /* 0x2350 */ DvdGroup groups[DVD_GROUP_COUNT];
    /* 0x24D0 */ DvdRequest* head;    /* oldest request */
    /* 0x24D4 */ DvdRequest* current; /* request being read */
    /* 0x24D8 */ u32 reserved_24D8[2];
    /* 0x24E0 */ u8 busy : 1;    /* a read is in flight */
    /* 0x24E0 */ u8 paused : 1;  /* fn_80092404 holds the loader back */
    /* 0x24E0 */ u8 running : 1; /* the thread exists */
    /* 0x24E1 */ u8 pad_24E1[7];
} DvdLoader;                     /* size 0x24E8 */

extern DvdLoader game_dvd;

/* 0x80091BF4: does the path resolve to a file on the disc? */
int fn_80091BF4(const char* path);
/* 0x80091CA4: overlap-safe byte copy. */
void fn_80091CA4(u8* dst, u8* src, u32 n);
/* 0x80091DAC: first group slot in use whose id matches key (key < 0 matches any), compared on the category when by_category. */
DvdGroup* fn_80091DAC(s32 key, int by_category);
DvdGroup* fn_80091ED4(s32 id);
/* 0x80091EF8: DVDReadAsyncPrio callback. */
void fn_80091EF8(s32 result, DVDFileInfo* info);
/* 0x80091F50: finish a request: callbacks, close, free the buffer on failure, fire the group callback, unlink. */
void fn_80091F50(DvdRequest* req, int ok);
/* 0x80092058: pick the pending request with the largest priority. */
DvdRequest* fn_80092058(void);
/* 0x8009209C: start reading req (unless a read is in flight); returns 1 when the loader should go back to sleep. */
int fn_8009209C(int busy, DvdRequest* req);
/* 0x80092264: loader step. */
int fn_80092264(void);
/* 0x8009230C: loader thread body. */
void* fn_8009230C(void* arg);
/* 0x8009233C: wake the loader if it is idle, running and not paused. */
int fn_8009233C(void);
/* 0x800923C0: kicks the loader thread once per frame (OSResumeThread on the thread at 0x801B7540); returns whether it was runnable. */
int fn_800923C0(void);
/* 0x80092404: pause (1) or resume (0) the loader; returns the previous state. */
int fn_80092404(int pause);
/* 0x80092488: first request whose DVD entry is still valid and whose id (or category) matches. */
DvdRequest* fn_80092488(s32 key, int by_category);
DvdRequest* fn_80092530(s32 id);
/* 0x80092554: is any request of categories 0 to 5 pending? */
int fn_80092554(void);
/* 0x800925A8: unlink and free a request. */
int fn_800925A8(DvdRequest* req);
/* 0x8009262C: allocate a zeroed request at the tail of the list. */
DvdRequest* fn_8009262C(void);
/* 0x800926BC: normalise slashes (backslashes become '/', or the reverse when the path starts with a doubled separator). */
void fn_800926BC(char* path);
/* 0x80092740: queue a request; returns it, or NULL when the loader is down or the arguments are bad. */
DvdRequest* fn_80092740(s32 id, s32 priority, const char* path, void* dest, s32 size, s32 offset,
                        DvdRequestCallback callback, void* user);
/* 0x80092884: queue a request with priority 0 and offset 0. */
DvdRequest* fn_80092884(s32 id, const char* path, void* dest, s32 size, DvdRequestCallback callback, void* user);
/* 0x800928C8: DVDGetDriveStatus. */
s32 fn_800928C8(void);
/* 0x800928E8: shut the loader down (pause, cancel the thread, DVDCancelAll). */
void fn_800928E8(void);
/* 0x80092944: clear the loader state and create its thread; returns 0 when the thread cannot be created. */
int fn_80092944(void);

#endif /* GAME_DVD_FILE_H */
