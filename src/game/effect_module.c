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

/* The letter of each module kind in the archive's file name (effect/<letter>_MODULE.MRG). */
static const char effect_kind_char[] = "bze";

typedef struct ArenaSlot {
    u8 bytes[0x8000];
} ArenaSlot;

EffectModuleState g_effect_modules;

/* The current effect's third argument, read by the modules. */
s32 effect_get_arg_c(void)
{
    return g_effect_modules.cur_arg_c;
}

/* Sets the current effect's third argument. */
void effect_set_arg_c(s32 value)
{
    g_effect_modules.cur_arg_c = value;
}

/* The current effect's second argument, read by the modules. */
s32 effect_get_arg_b(void)
{
    return g_effect_modules.cur_arg_b;
}

/* Sets the current effect's second argument. */
void effect_set_arg_b(s32 value)
{
    g_effect_modules.cur_arg_b = value;
}

/* Sets the delay (0 to 255 frames) of a running slot. Returns 0 for an invalid or free slot. */
int effect_set_delay(int slot, int delay)
{
    BOOL level;
    EffectSlot* s = &g_effect_modules.slots[slot];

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

/* How many times a slot's entry function was called; -1 for an invalid or free slot. */
int effect_slot_age(int slot)
{
    EffectSlot* s = &g_effect_modules.slots[slot];

    if (slot < 0 || slot >= EFFECT_SLOT_COUNT) {
        return -1;
    }
    if (s->state == EFFECT_SLOT_FREE) {
        return -1;
    }
    return s->count;
}

/* The last result of a slot's entry function; -1 for an invalid or free slot. */
int effect_slot_result(int slot)
{
    EffectSlot* s = &g_effect_modules.slots[slot];

    if (slot < 0 || slot >= EFFECT_SLOT_COUNT) {
        return -1;
    }
    if (s->state == EFFECT_SLOT_FREE) {
        return -1;
    }
    return s->result;
}

/* Summary of the slots of (kind, id), negative matching any: bit 0 running, 1 waiting, 2 pause requested, 3 stop requested. */
int effect_slots_status(int kind, int id)
{
    EffectSlot* s = g_effect_modules.slots;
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

/* The same summary for one slot. */
int effect_slot_status(int slot)
{
    EffectSlot* s = &g_effect_modules.slots[slot];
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

/* Wakes a waiting slot or sets its pause request. Returns 0 when the slot cannot take it. */
int effect_slot_set_pause(int slot, int pause)
{
    EffectSlot* s = &g_effect_modules.slots[slot];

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

/* Frees every slot of (kind, id). */
int effect_free_slots(int kind, int id)
{
    EffectSlot* s = g_effect_modules.slots;
    int freed = 0;
    int i = 0;

    for (; i < EFFECT_SLOT_COUNT; i++, s++) {
        if (kind >= 0 && s->kind != kind) {
            continue;
        }
        if (id >= 0 && s->id != id) {
            continue;
        }
        freed |= effect_slot_free(i);
    }
    return freed;
}

/* Frees one slot: runs its end callback, and the module's epilog when it was the last user. Returns 1 when it was in use. */
int effect_slot_free(int slot)
{
    BOOL level;
    EffectModule* m;
    EffectModuleState* g = &g_effect_modules;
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
    m = effect_module_search(s->kind, s->id, EFFECT_MODULE_LINKED);
    if (m != NULL && effect_slots_status(s->kind, s->id) == 0) {
        u8* base = game_arena_base + 0xD0000;
        OSModuleHeader* image = (OSModuleHeader*)(base + ((m - g->modules) << 15));

        image = (OSModuleHeader*)((u8*)image - 0x8000);
        ((void (*)(void))(uintptr_t)image->epilog)();
        m->state = EFFECT_MODULE_IDLE;
    }
    OSRestoreInterrupts(level);
    return 1;
}

/* Starts an effect of a loaded module in the last free slot. Returns the slot, or -1 when there is no module or free slot or the entry function finished at once. */
int effect_start(int kind, int id, int arg, s32 arg_b, s32 arg_c, EffectCallback on_end, void* user)
{
    EffectModuleState* g = &g_effect_modules;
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
    m = effect_module_find(kind, id);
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
        if (effect_slots_status(s->kind, s->id) == 0) {
            ((void (*)(void))(uintptr_t)image->prolog)();
        }
        effect_set_arg_b(arg_b);
        effect_set_arg_c(arg_c);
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
            effect_slot_free(j);
            j = -1;
        }
        return j;
    }
    return -1;
}

/* effect_start without an end callback. */
int effect_start_simple(int kind, int id, int arg, s32 arg_b, s32 arg_c)
{
    return effect_start(kind, id, arg, arg_b, arg_c, NULL, NULL);
}

/* Per-frame update of the running slots of (kind, id), negative matching any. */
void effect_update(int kind, int id)
{
    EffectModuleState* g = &g_effect_modules;
    EffectSlot* s = g->slots;
    int j;

    for (j = 0; j < EFFECT_SLOT_COUNT; j++, s++) {
        u8* work = (u8*)((intptr_t)game_arena_base + 0x150000 + (j << 15) - 0x8000);
        int cmd = -1;

        if (s->state == EFFECT_SLOT_RUNNING && (kind < 0 || s->kind == kind) && (id < 0 || s->id == id)) {
            EffectModule* m = effect_module_search(s->kind, s->id, EFFECT_MODULE_LINKED);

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
                    effect_set_arg_b(s->arg_b);
                    effect_set_arg_c(s->arg_c);
                    s->result = ((int (*)(void*, int))(uintptr_t)image->unresolved)(work, cmd);
                    s->count++;
                    if (cmd == EFFECT_CMD_PAUSE) {
                        if (s->result == EFFECT_RESULT_DONE) {
                            s->state = EFFECT_SLOT_WAITING;
                        }
                    } else if (s->result == EFFECT_RESULT_DONE) {
                        effect_slot_free(j);
                    }
                }
            }
        }
    }
}

/* DVD callback: links the module that was read. */
void effect_module_read_done(DvdRequest* req, int ok)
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

/* Loads module (kind, id) at a priority (negative or above 255 keeps the old one); force reloads it. Returns 1 when it is loaded or queued. */
int effect_module_load(int kind, int id, int priority, int force)
{
    EffectModuleState* g = &g_effect_modules;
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
        while (effect_module_search(kind, id, EFFECT_MODULE_LOADING) != NULL) {
        }
    } else {
        if (effect_module_search(kind, id, EFFECT_MODULE_LOADING) != NULL) {
            OSRestoreInterrupts(level);
            return 0;
        }
    }
    m = effect_module_find(kind, id);
    if (m != NULL) {
        if (priority < 0 || priority > 0xFF) {
            priority = m->priority;
        }
        if (!force) {
            m->priority = priority;
            OSRestoreInterrupts(level);
            return 1;
        }
        effect_module_unload(kind, id);
    }
    m = effect_module_search(-1, -1, EFFECT_MODULE_FREE);
    if (m == NULL) {
        m = effect_module_search(-1, -1, EFFECT_MODULE_IDLE);
        if (m == NULL) {
            OSRestoreInterrupts(level);
            return 0;
        }
        effect_module_unload(m->kind, m->id);
    }
    prio = MIN(MAX(priority, 0), 0xFF);
    dest = (u8*)((uintptr_t)game_arena_base + 0xD0000 + (uintptr_t)((m - g->modules) << 15) - 0x8000);
    switch (asset_load_mode.mode) {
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
    paused = dvd_loader_pause(1);
    if (dvd_request_queue(DVD_ID_EFFECT, 0, path, dest, size, offset, effect_module_read_done, m) == NULL) {
        dvd_loader_pause(paused);
        OSRestoreInterrupts(level);
        return 0;
    }
    m->kind = kind;
    m->id = id;
    m->priority = prio;
    m->state = EFFECT_MODULE_LOADING;
    dvd_loader_pause(paused);
    OSRestoreInterrupts(level);
    return 1;
}

/*
 * Placeholder for a function the linker stripped: the original unit's .rodata has the string "%sduel2.str" between the strings of effect_module_load and effect_module_set_dir.
 * Nothing in main.dol uses it and the file is not on the disc (a development-time loose file name
 * built like the loose-file path above), so the string needs a first user here to be placed.
 * Written this way to match the original build; see docs/hard-functions.md, effect_module_dead_str.
 */
int effect_module_dead_str(char* buf)
{
    return snprintf(buf, DVD_PATH_MAX, "%sduel2.str", g_effect_modules.dir);
}

/* Marks linked modules of (kind, id) that no slot uses as idle. Returns how many. */
int effect_module_mark_idle(int kind, int id)
{
    BOOL level;
    EffectModule* m;
    int count;
    int i;

    level = OSDisableInterrupts();
    count = 0;
    i = 0;
    m = g_effect_modules.modules;
    for (; i < EFFECT_MODULE_COUNT; i++, m++) {
        if (kind >= 0 && m->kind != kind) {
            continue;
        }
        if (id >= 0 && m->id != id) {
            continue;
        }
        if (m->state == EFFECT_MODULE_LINKED && effect_slots_status(m->kind, m->id) == 0) {
            m->state = EFFECT_MODULE_IDLE;
            count++;
        }
    }
    OSRestoreInterrupts(level);
    return count;
}

/* Brings idle modules of (kind, id) back to linked. Returns how many. */
int effect_module_revive(int kind, int id)
{
    BOOL level;
    EffectModule* m;
    int count;

    level = OSDisableInterrupts();
    count = 0;
    for (;;) {
        m = effect_module_search(kind, id, EFFECT_MODULE_IDLE);
        if (m == NULL) {
            break;
        }
        m->state = EFFECT_MODULE_LINKED;
        count++;
    }
    OSRestoreInterrupts(level);
    return count;
}

/* The linked module (kind, id), reviving an idle one; NULL when it is not loaded. */
EffectModule* effect_module_find(int kind, int id)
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
    m = effect_module_search(kind, id, EFFECT_MODULE_LINKED);
    if (m != NULL) {
        OSRestoreInterrupts(level);
        return m;
    }
    m = effect_module_search(kind, id, EFFECT_MODULE_IDLE);
    if (m != NULL) {
        m->state = EFFECT_MODULE_LINKED;
        OSRestoreInterrupts(level);
        return m;
    }
    OSRestoreInterrupts(level);
    return NULL;
}

/* Frees the slots and unlinks every module of (kind, id). Returns 1 when one was. */
int effect_module_unload(int kind, int id)
{
    BOOL level;
    EffectModule* m;
    int ret;
    int i;
    OSModuleInfo* image;

    level = OSDisableInterrupts();
    ret = 0;
    i = 0;
    m = g_effect_modules.modules;
    for (; i < EFFECT_MODULE_COUNT; i++, m++) {
        if (m->state != EFFECT_MODULE_FREE && m->state != EFFECT_MODULE_LOADING) {
            if (kind >= 0 && m->kind != kind) {
                continue;
            }
            if (id >= 0 && m->id != id) {
                continue;
            }
            image = (OSModuleInfo*)((uintptr_t)game_arena_base + 0xD0000 + (i << 15) - 0x8000);
            effect_free_slots(m->kind, m->id);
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

/* The module entry of kind, id and state (negative matching any) with the lowest priority. */
EffectModule* effect_module_search(int kind, int id, int state)
{
    BOOL level;
    EffectModule* best;
    EffectModule* m;
    int best_prio;
    int i;

    level = OSDisableInterrupts();
    best = NULL;
    best_prio = 0x100;
    m = g_effect_modules.modules;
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

/* Sets the directory of loose module files; NULL for none. */
void effect_module_set_dir(const char* dir)
{
    EffectModuleState* g = &g_effect_modules;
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

/* Boot-time init: frees every entry and slot and sets the directory "effect/org/". */
void effect_module_init(void)
{
    EffectModuleState* g = &g_effect_modules;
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
    effect_module_set_dir("effect/org");
}
