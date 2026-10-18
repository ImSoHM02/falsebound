/*
 * The asynchronous file loader (types and the request/queue API are in
 * game/dvd_file.h). The loader thread only starts reads; the DVD read callback
 * (dvd_read_callback) finishes the request, which runs the request's callback.
 */
#include <dolphin/dvd.h>
#include <dolphin/os.h>
#include <game/dvd_file.h>
#include <game/sys_init.h>
#include <string.h>

/* From game/asset_path.c; move to its header when that unit is matched. */
void game_memset(void* ptr, u8 value, u32 size); /* memset */

int dvd_file_exists(const char* path)
{
    char buf[DVD_PATH_MAX];

    if (path == NULL) {
        return 0;
    }
    strcpy(buf, path);
    dvd_path_normalize(buf);
    if (strncmp(buf, "DVD:", 4) == 0 || strncmp(buf, "USB:", 4) == 0) {
        dvd_memmove((u8*)buf, (u8*)buf + 4, strlen(buf) - 3);
    }
    if (DVDConvertPathToEntrynum(buf) < 0) {
        return 0;
    }
    return 1;
}

void dvd_memmove(u8* dst, u8* src, u32 n)
{
    if (dst < src) {
        while (n--) {
            *dst++ = *src++;
        }
    } else {
        dst += n;
        src += n;
        while (n--) {
            *--dst = *--src;
        }
    }
}

DvdGroup* dvd_group_find(s32 key, int by_category)
{
    BOOL level;
    int i;
    int shift;
    DvdGroup* g;

    level = OSDisableInterrupts();
    g = game_dvd.groups;
    shift = by_category ? 28 : 0;
    /* The counting-down index (31 to 0) with the pointer bumped first is the loop shape the
       original compiled from: the dead index update (subi r5,r5,3) survives in the unrolled body. */
    for (i = DVD_GROUP_COUNT - 1; i >= 0; g++, i--) {
        if (g->id >= 0 && (key < 0 || key == (g->id >> shift))) {
            OSRestoreInterrupts(level);
            return g;
        }
    }
    OSRestoreInterrupts(level);
    return NULL;
}

DvdGroup* dvd_group_find_id(s32 id)
{
    return dvd_group_find(id, 0);
}

void dvd_read_callback(s32 result, DVDFileInfo* info)
{
    if (game_dvd.busy) {
        if (result >= 0) {
            dvd_request_finish(game_dvd.current, 1);
        } else {
            dvd_request_finish(game_dvd.current, 0);
        }
    }
    dvd_loader_wake();
}

void dvd_request_finish(DvdRequest* req, int ok)
{
    DvdLoader* g = &game_dvd;
    DvdGroup* group;

    if (req == NULL) {
        return;
    }
    if (req->callback != NULL) {
        req->callback(req, ok);
    }
    if (req->entry >= 0) {
        DVDClose(&g->file);
        req->entry = -1;
    }
    /* A buffer the loader allocated is released on failure only when it came from the heap, which
       starts where the reserved game arena (game_arena_base, 0xD38000 bytes) ends. On success the
       callback owns it. */
    if (ok == 0 && req->owns_dest) {
        if ((u8*)req->dest >= game_arena_base + 0xD38000) {
            game_free(req->dest);
        }
    }
    if (dvd_request_find_id(req->id) == NULL) {
        group = dvd_group_find_id(req->id);
        if (group != NULL) {
            if (group->callback != NULL) {
                group->callback(group);
            }
            group->id = -1;
        }
    }
    dvd_request_free(req);
    g->busy = 0;
}

DvdRequest* dvd_request_pick(void)
{
    s32 best_priority = 0x80000000; /* INT_MIN */
    DvdRequest* best = NULL;
    DvdRequest* r;

    for (r = game_dvd.head; r != NULL; r = r->next) {
        if (best == NULL || r->priority > best_priority) {
            best_priority = r->priority;
            best = r;
        }
    }
    return best;
}

/* Starts req unless a read is in flight. Returns 1 when the loader can sleep, 0 when the request
   failed at once (its callback has run) and the next one should be tried. The order of the locals
   decides which callee-saved registers they get. */
int dvd_request_start(int busy, DvdRequest* req)
{
    u32 alloc_size;
    DvdLoader* g = &game_dvd;
    int prio = 2;
    s32 length;
    s32 size;
    s32 entry;
    void* buf;

    if (req == NULL) {
        return 1;
    }
    if (busy) {
        return 1;
    }
    if (req->entry <= 0) {
        entry = DVDConvertPathToEntrynum(req->path);
        req->entry = entry;
        if (entry < 0) {
            dvd_request_finish(req, 0);
            return 0;
        }
    }
    if (!DVDFastOpen(req->entry, &g->file)) {
        req->entry = -1;
        dvd_request_finish(req, 0);
        return 0;
    }
    length = g->file.length;
    if (req->size < 0) {
        req->size = length - req->offset;
    }
    size = req->size;
    if (size + req->offset > length) {
        size = length - req->offset;
    }
    alloc_size = (size + 31) & ~31; /* DVD reads are 32 byte granular: dest needs this much room */
    if (alloc_size != 0 && req->dest == NULL) {
        buf = game_alloc(alloc_size);
        req->dest = buf;
        if (buf == NULL) {
            dvd_request_finish(req, 0);
            return 0;
        }
        req->owns_dest = 1;
    }
    if (req->size == 0) {
        dvd_request_finish(req, 1);
        return 1;
    }
    if (DVD_ID_CATEGORY(req->id) == DVD_ID_CATEGORY_STREAM) {
        prio = 0;
    }
    if (!DVDReadAsyncPrio(&g->file, req->dest, alloc_size, req->offset, dvd_read_callback, prio)) {
        dvd_request_finish(req, 0);
        return 0;
    }
    return 1;
}

int dvd_loader_step(void)
{
    DvdLoader* g = &game_dvd;
    BOOL level;
    int busy;

    if (!g->running) {
        return 1;
    }
    level = OSDisableInterrupts();
    busy = g->busy;
    if (!busy) {
        g->current = dvd_request_pick();
        if (g->current == NULL) {
            OSRestoreInterrupts(level);
            return 1;
        }
        g->busy = 1;
    }
    OSRestoreInterrupts(level);
    return dvd_request_start(busy, g->current);
}

void* dvd_loader_thread(void* arg)
{
    DvdLoader* g = &game_dvd;

    for (;;) {
        if (dvd_loader_step()) {
            OSSuspendThread(&g->thread);
        }
    }
}

int dvd_loader_wake(void)
{
    DvdLoader* g = &game_dvd;

    if (!g->running) {
        return 0;
    }
    if (g->paused) {
        return 0;
    }
    if (g->busy) {
        return 0;
    }
    if (OSGetCurrentThread() == &g->thread) {
        return 0;
    }
    OSResumeThread(&g->thread);
    return 1;
}

int dvd_loader_tick(void)
{
    DvdLoader* g = &game_dvd;

    if (!g->running) {
        return 0;
    }
    OSResumeThread(&g->thread);
    return 1;
}

int dvd_loader_pause(int pause)
{
    DvdLoader* g = &game_dvd;
    BOOL level;
    int prev;

    level = OSDisableInterrupts();
    prev = game_dvd.paused;
    if (!game_dvd.running) {
        OSRestoreInterrupts(level);
        return 0;
    }
    g->paused = pause != 0;
    OSRestoreInterrupts(level);
    return prev;
}

DvdRequest* dvd_request_find(s32 key, int by_category)
{
    DvdLoader* g = &game_dvd;
    BOOL level;
    int shift;
    DvdRequest* r;

    level = OSDisableInterrupts();
    shift = by_category ? 28 : 0;
    for (r = g->head; r != NULL; r = r->next) {
        if (r->entry >= 0 && (key < 0 || key == (r->id >> shift))) {
            OSRestoreInterrupts(level);
            return r;
        }
    }
    OSRestoreInterrupts(level);
    return NULL;
}

DvdRequest* dvd_request_find_id(s32 id)
{
    return dvd_request_find(id, 0);
}

int dvd_any_pending(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        if (dvd_request_find(i, 1) != NULL) {
            return 1;
        }
    }
    return 0;
}

int dvd_request_free(DvdRequest* req)
{
    DvdLoader* g = &game_dvd;
    DvdRequest* prev = NULL;
    DvdRequest* cur;
    DvdRequest* next;

    if (req == NULL) {
        return 0;
    }
    for (cur = g->head; cur != NULL; prev = cur, cur = next) {
        next = cur->next;
        if (cur == req) {
            if (prev != NULL) {
                prev->next = next;
            } else {
                g->head = next;
            }
            game_free(cur);
            return 1;
        }
    }
    return 0;
}

DvdRequest* dvd_request_alloc(void)
{
    DvdLoader* g = &game_dvd;
    DvdRequest* req;
    DvdRequest* last;
    DvdRequest* cur;

    req = game_alloc(sizeof(DvdRequest));
    last = NULL;
    if (req == NULL) {
        return NULL;
    }
    for (cur = g->head; cur != NULL; cur = cur->next) {
        last = cur;
    }
    if (last != NULL) {
        last->next = req;
    } else {
        g->head = req;
    }
    game_memset(req, 0, sizeof(DvdRequest));
    return req;
}

void dvd_path_normalize(char* path)
{
    int doubled = 0;

    if ((path[0] == '/' && path[1] == '/') || (path[0] == '\\' && path[1] == '\\')) {
        doubled = 1;
    }
    while (*path != '\0') {
        if (doubled) {
            if (*path == '/') {
                *path = '\\';
            }
        } else {
            if (*path == '\\') {
                *path = '/';
            }
        }
        path++;
    }
}

DvdRequest* dvd_request_queue(s32 id, s32 priority, const char* path, void* dest, s32 size, s32 offset,
                        DvdRequestCallback callback, void* user)
{
    DvdLoader* g = &game_dvd;
    BOOL level;
    DvdRequest* req;

    if (!g->running) {
        return NULL;
    }
    if (path == NULL) {
        return NULL;
    }
    if (offset % 4 != 0) {
        return NULL;
    }
    level = OSDisableInterrupts();
    req = dvd_request_alloc();
    if (req == NULL) {
        OSRestoreInterrupts(level);
        return NULL;
    }
    strcpy(req->path, path);
    dvd_path_normalize(req->path);
    if (strncmp(req->path, "DVD:", 4) == 0 || strncmp(req->path, "USB:", 4) == 0) {
        dvd_memmove((u8*)req->path, (u8*)req->path + 4, strlen(req->path) - 3);
    }
    req->id = id;
    req->priority = priority;
    req->size = size;
    req->offset = offset;
    req->dest = dest;
    req->callback = callback;
    req->user = user;
    OSRestoreInterrupts(level);
    dvd_loader_wake();
    return req;
}

DvdRequest* dvd_request_queue_simple(s32 id, const char* path, void* dest, s32 size, DvdRequestCallback callback, void* user)
{
    return dvd_request_queue(id, 0, path, dest, size, 0, callback, user);
}

s32 dvd_drive_status(void)
{
    return DVDGetDriveStatus();
}

void dvd_loader_shutdown(void)
{
    DvdLoader* g = &game_dvd;

    if (g->running) {
        dvd_loader_pause(1);
        OSCancelThread(&g->thread);
        DVDCancelAll();
        g->running = 0;
    }
}

int dvd_loader_init(void)
{
    DvdLoader* g = &game_dvd;
    DvdGroup* group = g->groups;
    int i;

    game_memset(g, 0, sizeof(DvdLoader));
    for (i = 0; i < DVD_GROUP_COUNT; i++, group++) {
        group->id = -1;
    }
    if (!OSCreateThread(&g->thread, dvd_loader_thread, NULL, g->stack + sizeof(g->stack), sizeof(g->stack), 8,
                        OS_THREAD_ATTR_DETACH)) {
        return 0;
    }
    g->running = 1;
    return 1;
}

DvdLoader game_dvd;
