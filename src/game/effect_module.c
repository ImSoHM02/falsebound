/*
 * Loader and slot manager for the effect modules (types and the API are in
 * game/effect_module.h): reads a relocatable module out of effect/*_MODULE.MRG
 * with the DVD loader, OSLinks it, and runs effects out of it.
 */
#include <dolphin/os.h>
#include <game/asset_path.h>
#include <game/dvd_file.h>
#include <game/effect_module.h>
#include <game/sys_init.h>
#include <string.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

int snprintf(char* s, size_t n, const char* format, ...);

/* The letter of each module kind in the archive's file name (effect/<letter>_MODULE.MRG). */
static const char effect_kind_char[] = "bze";

typedef struct ArenaSlot {
    u8 bytes[0x8000];
} ArenaSlot;

EffectModuleState lbl_801BF220;

s32 fn_800A8684(void)
{
    return lbl_801BF220.cur_arg_c;
}

void fn_800A8694(s32 value)
{
    lbl_801BF220.cur_arg_c = value;
}

s32 fn_800A86A4(void)
{
    return lbl_801BF220.cur_arg_b;
}

void fn_800A86B4(s32 value)
{
    lbl_801BF220.cur_arg_b = value;
}

int fn_800A86C4(int slot, int delay)
{
    BOOL level;
    EffectSlot* s = &lbl_801BF220.slots[slot];

    if (slot < 0 || slot >= EFFECT_SLOT_COUNT) {
        return 0;
    }
    level = OSDisableInterrupts();
    if (s->state == EFFECT_SLOT_FREE) {
        OSRestoreInterrupts(level);
        return 0;
    }
    s->delay = delay;
    OSRestoreInterrupts(level);
    return 1;
}

int fn_800A8750(int slot)
{
    EffectSlot* s = &lbl_801BF220.slots[slot];

    if (slot < 0 || slot >= EFFECT_SLOT_COUNT) {
        return -1;
    }
    if (s->state == EFFECT_SLOT_FREE) {
        return -1;
    }
    return s->count;
}

int fn_800A879C(int slot)
{
    EffectSlot* s = &lbl_801BF220.slots[slot];

    if (slot < 0 || slot >= EFFECT_SLOT_COUNT) {
        return -1;
    }
    if (s->state == EFFECT_SLOT_FREE) {
        return -1;
    }
    return s->result;
}

int fn_800A87E4(int kind, int id)
{
    EffectSlot* s = lbl_801BF220.slots;
    int flags = 0;
    int i;

    for (i = 0; i < EFFECT_SLOT_COUNT; i++, s++) {
        if (kind >= 0 && s->kind != kind) {
            continue;
        }
        if (id >= 0 && s->id != id) {
            continue;
        }
        if (s->state == EFFECT_SLOT_FREE) {
            continue;
        }
        if (s->state == EFFECT_SLOT_RUNNING) {
            flags |= 1;
        }
        if (s->state == EFFECT_SLOT_WAITING) {
            flags |= 2;
        }
        if (s->pause_req) {
            flags |= 4;
        }
        if (s->stop_req) {
            flags |= 8;
        }
    }
    return flags;
}

int fn_800A88F0(int slot)
{
    EffectSlot* s = &lbl_801BF220.slots[slot];
    int flags = 0;

    if (slot < 0 || slot >= EFFECT_SLOT_COUNT) {
        return 0;
    }
    if (s->state == EFFECT_SLOT_FREE) {
        return 0;
    }
    if (s->state == EFFECT_SLOT_RUNNING) {
        flags |= 1;
    }
    if (s->state == EFFECT_SLOT_WAITING) {
        flags |= 2;
    }
    if (s->pause_req) {
        flags |= 4;
    }
    if (s->stop_req) {
        flags |= 8;
    }
    return flags;
}

int fn_800A8974(int slot, int pause)
{
    EffectSlot* s = &lbl_801BF220.slots[slot];

    if (slot < 0 || slot >= EFFECT_SLOT_COUNT) {
        return 0;
    }
    if (s->state == EFFECT_SLOT_FREE) {
        return 0;
    }
    if (pause != 0) {
        if (s->state != EFFECT_SLOT_RUNNING) {
            return 0;
        }
    } else {
        if (s->state == EFFECT_SLOT_WAITING) {
            s->state = EFFECT_SLOT_RUNNING;
        }
    }
    s->pause_req = pause;
    return 1;
}

int fn_800A89F4(int kind, int id)
{
    EffectSlot* s = lbl_801BF220.slots;
    int freed = 0;
    int i = 0;

    for (; i < EFFECT_SLOT_COUNT; i++, s++) {
        if (kind >= 0 && s->kind != kind) {
            continue;
        }
        if (id >= 0 && s->id != id) {
            continue;
        }
        freed |= fn_800A8A7C(i);
    }
    return freed;
}

int fn_800A8A7C(int slot)
{
    BOOL level;
    EffectModule* m;
    EffectModuleState* g = &lbl_801BF220;
    EffectSlot* s = &g->slots[slot];

    if (slot < 0 || slot >= EFFECT_SLOT_COUNT) {
        return 0;
    }
    level = OSDisableInterrupts();
    if (s->state == EFFECT_SLOT_FREE) {
        OSRestoreInterrupts(level);
        return 0;
    }
    if (s->on_end != NULL) {
        s->on_end(s->user);
    }
    s->state = EFFECT_SLOT_FREE;
    m = fn_800A9700(s->kind, s->id, EFFECT_MODULE_LINKED);
    if (m != NULL && fn_800A87E4(s->kind, s->id) == 0) {
        u8* base = game_arena_base + 0xD0000;
        OSModuleHeader* image = (OSModuleHeader*)(base + ((m - g->modules) << 15));

        image = (OSModuleHeader*)((u8*)image - 0x8000);
        ((void (*)(void))(uintptr_t)image->epilog)();
        m->state = EFFECT_MODULE_IDLE;
    }
    OSRestoreInterrupts(level);
    return 1;
}

int fn_800A8BA8(int kind, int id, int arg, s32 arg_b, s32 arg_c, EffectCallback on_end, void* user)
{
    EffectModuleState* g = &lbl_801BF220;
    EffectSlot* s = &g->slots[EFFECT_SLOT_COUNT - 1];
    EffectModule* m;
    OSModuleHeader* image;
    u8* base;
    int j;
    int result;
    uintptr_t base2;

    if (kind < 0 || kind >= EFFECT_KIND_COUNT) {
        return -1;
    }
    if (id < 0 || id >= 0xFFFF) {
        return -1;
    }
    m = fn_800A9504(kind, id);
    if (m == NULL) {
        return -1;
    }
    base = game_arena_base + 0xD0000;
    image = (OSModuleHeader*)(base + ((m - g->modules) << 15));
    image = (OSModuleHeader*)((u8*)image - 0x8000);
    base2 = (uintptr_t)game_arena_base + 0x148000;
    for (j = EFFECT_SLOT_COUNT - 1; j >= 0; j--, s--) {
        u8* work = (u8*)(base2 + (j << 15));

        if (s->state != EFFECT_SLOT_FREE) {
            continue;
        }
        if (fn_800A87E4(s->kind, s->id) == 0) {
            ((void (*)(void))(uintptr_t)image->prolog)();
        }
        fn_800A86B4(arg_b);
        fn_800A8694(arg_c);
        result = ((int (*)(void*, int))(uintptr_t)image->unresolved)(work, arg);
        s->state = EFFECT_SLOT_RUNNING;
        s->kind = kind;
        s->id = id;
        s->arg = arg;
        s->arg_b = arg_b;
        s->arg_c = arg_c;
        s->pause_req = 0;
        s->stop_req = 0;
        s->count = 0;
        s->delay = 0;
        s->result = 0;
        s->on_end = on_end;
        s->user = user;
        if (result == EFFECT_RESULT_DONE) {
            fn_800A8A7C(j);
            j = -1;
        }
        return j;
    }
    return -1;
}

int fn_800A8D74(int kind, int id, int arg, s32 arg_b, s32 arg_c)
{
    return fn_800A8BA8(kind, id, arg, arg_b, arg_c, NULL, NULL);
}

void fn_800A8D9C(int kind, int id)
{
    EffectModuleState* g = &lbl_801BF220;
    EffectSlot* s = g->slots;
    int j;

    for (j = 0; j < EFFECT_SLOT_COUNT; j++, s++) {
        u8* work = (u8*)((intptr_t)game_arena_base + 0x150000 + (j << 15) - 0x8000);
        int cmd = -1;

        if (s->state == EFFECT_SLOT_RUNNING && (kind < 0 || s->kind == kind) && (id < 0 || s->id == id)) {
            EffectModule* m = fn_800A9700(s->kind, s->id, EFFECT_MODULE_LINKED);

            if (m != NULL) {
                u8* base = game_arena_base + 0xD0000;
                OSModuleHeader* image = (OSModuleHeader*)(base + ((m - g->modules) << 15));

                if (s->delay != 0) {
                    s->delay--;
                } else {
                    image = (OSModuleHeader*)((u8*)image - 0x8000);
                    if (s->pause_req) {
                        cmd = EFFECT_CMD_PAUSE;
                    }
                    if (s->stop_req) {
                        cmd = EFFECT_CMD_STOP;
                    }
                    fn_800A86B4(s->arg_b);
                    fn_800A8694(s->arg_c);
                    s->result = ((int (*)(void*, int))(uintptr_t)image->unresolved)(work, cmd);
                    s->count++;
                    if (cmd == EFFECT_CMD_PAUSE) {
                        if (s->result == EFFECT_RESULT_DONE) {
                            s->state = EFFECT_SLOT_WAITING;
                        }
                    } else if (s->result == EFFECT_RESULT_DONE) {
                        fn_800A8A7C(j);
                    }
                }
            }
        }
    }
}

void fn_800A8F48(DvdRequest* req, int ok)
{
    EffectModule* m = req->user;
    u8* image = req->dest;

    if (ok) {
        u8 any = 0;
        u8* p = (u8*)req->dest;
        int i;

        for (i = 0; i < sizeof(OSModuleHeader); i++) {
            any |= *p++;
        }
        if (any == 0) {
            ok = 0;
        }
    }
    if (ok) {
        ICInvalidateRange(image, req->size);
        m->bss = game_alloc(((OSModuleHeader*)image)->bssSize);
        OSLink((OSModuleInfo*)image, m->bss);
        m->state = EFFECT_MODULE_LINKED;
    } else {
        m->state = EFFECT_MODULE_FREE;
    }
}

int fn_800A90AC(int kind, int id, int priority, int force)
{
    EffectModuleState* g = &lbl_801BF220;
    char path[DVD_PATH_MAX];
    EffectModule* m;
    int prio;
    s32 size = -1;
    s32 offset = 0;
    BOOL level;
    u8* dest;
    int paused;

    if (kind < 0 || kind >= EFFECT_KIND_COUNT) {
        return 0;
    }
    if (id < 0 || id >= 0xFFFF) {
        return 0;
    }
    level = OSDisableInterrupts();
    if (force) {
        while (fn_800A9700(kind, id, EFFECT_MODULE_LOADING) != NULL) {
        }
    } else {
        if (fn_800A9700(kind, id, EFFECT_MODULE_LOADING) != NULL) {
            OSRestoreInterrupts(level);
            return 0;
        }
    }
    m = fn_800A9504(kind, id);
    if (m != NULL) {
        if (priority < 0 || priority > 0xFF) {
            priority = m->priority;
        }
        if (!force) {
            m->priority = priority;
            OSRestoreInterrupts(level);
            return 1;
        }
        fn_800A95EC(kind, id);
    }
    m = fn_800A9700(-1, -1, EFFECT_MODULE_FREE);
    if (m == NULL) {
        m = fn_800A9700(-1, -1, EFFECT_MODULE_IDLE);
        if (m == NULL) {
            OSRestoreInterrupts(level);
            return 0;
        }
        fn_800A95EC(m->kind, m->id);
    }
    prio = MIN(MAX(priority, 0), 0xFF);
    dest = (u8*)((uintptr_t)game_arena_base + 0xD0000 + (uintptr_t)((m - g->modules) << 15) - 0x8000);
    switch (lbl_8018AD90.mode) {
    case 0:
        snprintf(path, DVD_PATH_MAX, "%s%c%03d.rel", g->dir, effect_kind_char[kind], id);
        break;
    case 1:
        if (force) {
            snprintf(path, DVD_PATH_MAX, "%s%c%03d.rel", g->dir, effect_kind_char[kind], id);
        } else {
            size = 0x8000;
            offset = id << 15;
            snprintf(path, DVD_PATH_MAX, "effect/%c_MODULE.MRG", effect_kind_char[kind]);
        }
        break;
    case 2:
        size = 0x8000;
        offset = id << 15;
        snprintf(path, DVD_PATH_MAX, "effect/%c_MODULE.MRG", effect_kind_char[kind]);
        break;
    }
    paused = fn_80092404(1);
    if (fn_80092740(0x10000000, 0, path, dest, size, offset, fn_800A8F48, m) == NULL) {
        fn_80092404(paused);
        OSRestoreInterrupts(level);
        return 0;
    }
    m->kind = kind;
    m->id = id;
    m->priority = prio;
    m->state = EFFECT_MODULE_LOADING;
    fn_80092404(paused);
    OSRestoreInterrupts(level);
    return 1;
}

/*
 * Stand-in for a function the linker stripped (fakematch class, docs/hard-functions.md): the original
 * unit's .rodata has the string "%sduel2.str" between the strings of fn_800A90AC and fn_800A9830.
 * Nothing in main.dol uses it and the file is not on the disc (a development-time loose file name
 * built like the loose-file path above), so the compiler needs a first user here to place it.
 */
int effect_module_dead_str(char* buf)
{
    return snprintf(buf, DVD_PATH_MAX, "%sduel2.str", lbl_801BF220.dir);
}

int fn_800A93E0(int kind, int id)
{
    BOOL level;
    EffectModule* m;
    int count;
    int i;

    level = OSDisableInterrupts();
    count = 0;
    i = 0;
    m = lbl_801BF220.modules;
    for (; i < EFFECT_MODULE_COUNT; i++, m++) {
        if (kind >= 0 && m->kind != kind) {
            continue;
        }
        if (id >= 0 && m->id != id) {
            continue;
        }
        if (m->state == EFFECT_MODULE_LINKED && fn_800A87E4(m->kind, m->id) == 0) {
            m->state = EFFECT_MODULE_IDLE;
            count++;
        }
    }
    OSRestoreInterrupts(level);
    return count;
}

int fn_800A9498(int kind, int id)
{
    BOOL level;
    EffectModule* m;
    int count;

    level = OSDisableInterrupts();
    count = 0;
    for (;;) {
        m = fn_800A9700(kind, id, EFFECT_MODULE_IDLE);
        if (m == NULL) {
            break;
        }
        m->state = EFFECT_MODULE_LINKED;
        count++;
    }
    OSRestoreInterrupts(level);
    return count;
}

EffectModule* fn_800A9504(int kind, int id)
{
    BOOL level;
    EffectModule* m;

    if (kind < 0 || kind >= EFFECT_KIND_COUNT) {
        return NULL;
    }
    if (id < 0 || id >= 0xFFFF) {
        return NULL;
    }
    level = OSDisableInterrupts();
    m = fn_800A9700(kind, id, EFFECT_MODULE_LINKED);
    if (m != NULL) {
        OSRestoreInterrupts(level);
        return m;
    }
    m = fn_800A9700(kind, id, EFFECT_MODULE_IDLE);
    if (m != NULL) {
        m->state = EFFECT_MODULE_LINKED;
        OSRestoreInterrupts(level);
        return m;
    }
    OSRestoreInterrupts(level);
    return NULL;
}

int fn_800A95EC(int kind, int id)
{
    BOOL level;
    EffectModule* m;
    int ret;
    int i;
    OSModuleInfo* image;

    level = OSDisableInterrupts();
    ret = 0;
    i = 0;
    m = lbl_801BF220.modules;
    for (; i < EFFECT_MODULE_COUNT; i++, m++) {
        if (m->state != EFFECT_MODULE_FREE && m->state != EFFECT_MODULE_LOADING) {
            if (kind >= 0 && m->kind != kind) {
                continue;
            }
            if (id >= 0 && m->id != id) {
                continue;
            }
            image = (OSModuleInfo*)((uintptr_t)game_arena_base + 0xD0000 + (i << 15) - 0x8000);
            fn_800A89F4(m->kind, m->id);
            OSUnlink(image);
            if (m->bss != NULL) {
                game_free(m->bss);
                m->bss = NULL;
            }
            m->kind = EFFECT_KIND_NONE;
            m->id = EFFECT_ID_NONE;
            m->priority = 0;
            m->state = EFFECT_MODULE_FREE;
            ret = 1;
        }
    }
    OSRestoreInterrupts(level);
    return ret;
}

EffectModule* fn_800A9700(int kind, int id, int state)
{
    BOOL level;
    EffectModule* best;
    EffectModule* m;
    int best_prio;
    int i;

    level = OSDisableInterrupts();
    best = NULL;
    best_prio = 0x100;
    m = lbl_801BF220.modules;
    for (i = 0; i < EFFECT_MODULE_COUNT; i++, m++) {
        if (kind >= 0 && m->kind != kind) {
            continue;
        }
        if (id >= 0 && m->id != id) {
            continue;
        }
        if (state >= 0 && m->state != state) {
            continue;
        }
        if (best == NULL || m->priority < best_prio) {
            best_prio = m->priority;
            best = m;
        }
    }
    OSRestoreInterrupts(level);
    return best;
}

void fn_800A9830(const char* dir)
{
    EffectModuleState* g = &lbl_801BF220;
    size_t len;

    if (dir != NULL) {
        len = strlen(dir);
        strcpy(g->dir, dir);
        if (len > 1 && g->dir[len - 1] != '/') {
            strcat(g->dir, "/");
        }
    } else {
        strcpy(g->dir, "");
    }
}

void fn_800A98C4(void)
{
    EffectModuleState* g = &lbl_801BF220;
    EffectModule* m = g->modules;
    EffectSlot* s;
    int i;

    for (i = 0; i < EFFECT_MODULE_COUNT; i++, m++) {
        m->kind = EFFECT_KIND_NONE;
        m->id = EFFECT_ID_NONE;
        m->priority = 0;
        m->state = EFFECT_MODULE_FREE;
        m->bss = NULL;
    }
    s = g->slots;
    for (i = 0; i < EFFECT_SLOT_COUNT; i++, s++) {
        s->state = EFFECT_SLOT_FREE;
    }
    g->cur_arg_b = 0;
    g->cur_arg_c = 0;
    fn_800A9830("effect/org");
}
