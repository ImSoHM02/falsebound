/*
 * The texture asset registry: TPL images registered by (kind, sub), loaded
 * from loose files or from offsets inside the Texture/*.MRG archives, and the
 * texture-map allocator that binds them for drawing. Types are in
 * game/asset_path.h.
 */
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <game/asset_path.h>
#ifdef TARGET_PC
#include <game/card.h>
#endif
#include <game/dvd_file.h>
#include <game/sys_init.h>
#include <string.h>
#include <game/card_data.h>

/*
 * Status: 17 of 18 functions match. asset_load matches too (verified by a full link, `main.dol: OK`) once the
 * six objects below are NOT addressed through the .data pool: the compiler's `pool_data` pass puts a function
 * that references three or more objects already defined in this unit behind one `...data.0` base register, and
 * the original addresses every table by its own symbol (asset_system_offsets and the others). Putting the
 * definitions after the functions gives the symbol form (but moves the table strings and the .data objects
 * behind the code's .rodata and jump tables, which does not match the unit's layout), and so does marking the
 * six definitions `__declspec(weak)` (layout stays right, full link matches; rejected as a hack). What makes
 * the original compile leave them out of the pool is unknown (docs/matching-notes.md, "asset_path.c").
 */
AssetLoadMode asset_load_mode = { 2, 0 };

/* printf formats of the loose files, by kind. */
const char* asset_path_formats[9] = {
    "Texture/0_system/sys%03d.tpl",
    "Texture/1_picture/m%03d.tpl",
    "Texture/2_minimap/map%03d.tpl",
    "Texture/3_event/p%03d.tpl",
    "Texture/4_effect/eff%03d.tpl",
    "Texture/5_general/c%03d.tpl",
    "Texture/6_base/b%03d.tpl",
    NULL,
    NULL,
};

/* The archive each kind lives in. */
const char* asset_archive_names[9] = {
    "Texture/SYSTEM.MRG",
    "Texture/PICTURE.MRG",
    "Texture/MINIMAP.MRG",
    "Texture/EVENT.MRG",
    "Texture/EFFECT.MRG",
    "Texture/GENERAL.MRG",
    "Texture/BASE.MRG",
    NULL,
    NULL,
};

/* Byte offsets of the members of SYSTEM.MRG (the last entry is the file size). */
u32 asset_system_offsets[8] = {
    0x00000000, 0x00020BA0, 0x00025FA0, 0x00062A00, 0x00066240, 0x00080CE0, 0x000F3520, 0x000F6260,
};

/* Byte offsets of the members of EVENT.MRG. */
u32 asset_event_offsets[10] = {
    0x00000000, 0x00025840, 0x0004B080, 0x000708C0, 0x00096100,
    0x000BB940, 0x000E1180, 0x001069C0, 0x0012C200, 0x001D5140,
};

/* Byte offsets of the members of EFFECT.MRG. */
u32 asset_effect_offsets[2] = {
    0x00000000,
    0x00033F80,
};

AssetState asset_state;

/* Binds an image on a texture map (a free one when map < 0) with its palette and LOD settings; mode overrides its wrap
   and filter modes. Returns the map used, or -1 without an image. */
s32 asset_bind_texture(TplDescriptor* desc, s32 map, AssetTexMode* mode)
{
    GXTexObj tex_ci;
    GXTexObj tex;
    GXTlutObj tlut;
    AssetTexMode local[1];
    u8 mipmap = 1;

    if (desc == NULL) {
        return -1;
    }
    if (desc->image == NULL) {
        return -1;
    }
    if (map < 0) {
        map = asset_alloc_tex_map(desc);
    }
    if (desc->image->min_lod == desc->image->max_lod) {
        mipmap = 0;
    }
    if (mode == NULL) {
        mode = local;
        local[0].wrap_s = desc->image->wrap_s;
        local[0].wrap_t = desc->image->wrap_t;
        local[0].min_filter = desc->image->min_filter;
        local[0].mag_filter = desc->image->mag_filter;
    }
    if (desc->clut != NULL) {
        GXInitTlutObj(&tlut, desc->clut->data, desc->clut->format, desc->clut->entries);
        GXInitTexObjCI(&tex_ci, desc->image->data, desc->image->width, desc->image->height, desc->image->format,
                       mode->wrap_s, mode->wrap_t, mipmap, map);
        GXInitTexObjLOD(&tex_ci, mode->min_filter, mode->mag_filter, desc->image->min_lod, desc->image->max_lod,
                        desc->image->lod_bias, 0, desc->image->edge_lod, 0);
        GXLoadTlut(&tlut, map);
        GXLoadTexObj(&tex_ci, map);
    } else {
        GXInitTexObj(&tex, desc->image->data, desc->image->width, desc->image->height, desc->image->format,
                     mode->wrap_s, mode->wrap_t, mipmap);
        GXInitTexObjLOD(&tex, mode->min_filter, mode->mag_filter, desc->image->min_lod, desc->image->max_lod,
                        desc->image->lod_bias, 0, desc->image->edge_lod, 0);
        GXLoadTexObj(&tex, map);
    }
    return map;
}

/* The texture map that already holds desc, else a free one, else one evicted round-robin. */
s32 asset_alloc_tex_map(TplDescriptor* desc)
{
    AssetState* st = &asset_state;
    int i;

    for (i = 0; i < ASSET_TEXMAP_COUNT; i++) {
        if (st->texmap[i] == desc) {
            return i;
        }
    }
    for (i = 0; i < ASSET_TEXMAP_COUNT; i++) {
        if (st->texmap[i] == NULL) {
            st->texmap[i] = desc;
            return i;
        }
    }
    st->next_victim = (st->next_victim + 1) % ASSET_TEXMAP_COUNT;
    st->texmap[st->next_victim] = desc;
    return st->next_victim;
}

/* Forgets every texture map binding and invalidates the texture cache. */
void asset_reset_tex_maps(void)
{
    AssetState* st = &asset_state;
    int i;

    for (i = 0; i < ASSET_TEXMAP_COUNT; i++) {
        st->texmap[i] = NULL;
    }
    st->next_victim = 0;
    GXInvalidateTexAll();
}

/* Image `index` of a loaded asset; NULL when the asset is missing or still loading or the index is out of range. */
TplDescriptor* asset_get_image(u8 kind, AssetSub sub, int index)
{
    AssetEntry* entry;

    if (kind >= ASSET_KIND_COUNT) {
        return NULL;
    }
    if (ASSET_SUB_BAD(sub)) {
        return NULL;
    }
    entry = asset_find_loaded(kind, sub);
    if (entry == NULL) {
        return NULL;
    }
    if (index < 0 || (u32)index >= entry->palette->count) {
        return NULL;
    }
    return &entry->palette->descriptors[index];
}

/* Releases every loaded asset whose kind and sub match (0xFF matches any). Returns 1 when one was released. */
int asset_release(u8 kind, AssetSub sub)
{
    BOOL enabled;
    int removed;
    AssetEntry* entry;
    AssetEntry* next;

    enabled = OSDisableInterrupts();
    removed = 0;
    for (entry = asset_state.head; entry != NULL; entry = next) {
        next = entry->next;
        if ((kind == ASSET_ANY || entry->kind == kind) && (sub == ASSET_ANY || entry->sub == sub)) {
            if (asset_free(entry) != 0) {
                removed = 1;
            }
        }
    }
    OSRestoreInterrupts(enabled);
    return removed;
}

/* Relocates a freshly loaded TPL, turning its offsets into pointers. Returns 0 when the magic is wrong. */
int tpl_unpack(TplPalette* tpl)
{
    u32 i;

    if (tpl == NULL) {
        return 0;
    }
    if (tpl->magic != TPL_MAGIC) {
        return 0;
    }
    tpl->descriptors = (TplDescriptor*)((uintptr_t)tpl->descriptors + (uintptr_t)tpl);
    for (i = 0; i < tpl->count; i++) {
        TplDescriptor* d = &tpl->descriptors[i];

        if (d->image != NULL) {
            d->image = (TplImage*)((uintptr_t)d->image + (uintptr_t)tpl);
            if (d->image->unpacked == 0) {
                d->image->data = (void*)((uintptr_t)d->image->data + (uintptr_t)tpl);
                d->image->unpacked = 1;
            }
        }
        if (d->clut != NULL) {
            d->clut = (TplClut*)((uintptr_t)d->clut + (uintptr_t)tpl);
            if (d->clut->unpacked == 0) {
                d->clut->data = (void*)((uintptr_t)d->clut->data + (uintptr_t)tpl);
                d->clut->unpacked = 1;
            }
        }
    }
    return 1;
}

/* Load callback: binds the loaded TPL to its entry, or drops the entry on failure. */
void asset_on_loaded(DvdRequest* req, int ok)
{
    AssetEntry* entry = (AssetEntry*)req->user;

    if (ok != 0) {
        entry->palette = (TplPalette*)req->dest;
        if (tpl_unpack(entry->palette) == 0) {
            ok = 0;
        }
    } else {
        entry->palette = NULL;
    }
    if (ok == 0) {
        asset_free(entry);
    }
}

/* Queues loading a TPL file, or a byte range of an archive, as asset (kind, sub); a NULL dest lets the loader allocate.
   Returns 0 when the asset exists already or the request failed. */
int asset_load_file(u8 kind, AssetSub sub, char* path, void* dest, s32 size, u32 offset)
{
    BOOL enabled;
    int paused;
    AssetEntry* entry;

    if (kind >= ASSET_KIND_COUNT) {
        return 0;
    }
    if (ASSET_SUB_BAD(sub)) {
        return 0;
    }
    enabled = OSDisableInterrupts();
    if (asset_find(kind, sub) != NULL) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    entry = asset_new_entry();
    if (entry == NULL) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    paused = dvd_loader_pause(1);
    if (dvd_request_queue(kind | DVD_ID_ASSET, 0, path, dest, size, offset, asset_on_loaded, entry) == NULL) {
        asset_free(entry);
        dvd_loader_pause(paused);
        OSRestoreInterrupts(enabled);
        return 0;
    }
    strcpy(entry->name, path);
    entry->palette = ASSET_LOADING;
    entry->kind = kind;
    entry->sub = sub;
    entry->owns_buffer = !dest;
    dvd_loader_pause(paused);
    OSRestoreInterrupts(enabled);
    return 1;
}

/* Loads asset (kind, sub): from the kind's .MRG archive member in archive mode (asset_load_mode.mode), else from the
   loose file. `id` picks the file or member. Returns 0 for an unknown kind, sub or id. */
s32 asset_load(u8 kind, AssetSub sub, int id)
{
    s32 size = -1;
    u32 offset = 0;
    char buf[0x80];
    char* path;

    switch (kind) {
    case 0:
        /* System images. */
        if (asset_load_mode.mode != 0) {
            if (sub >= 7) {
                return 0;
            }
            offset = asset_system_offsets[sub];
            size = asset_system_offsets[sub + 1] - offset;
            path = (char*)asset_archive_names[kind];
        } else {
            switch (sub) {
            case 0:
                path = "Texture/0_system/icon.tpl";
                break;
            case 1:
                path = "Texture/0_system/loc_eff.tpl";
                break;
            case 2:
                path = "Texture/0_system/worldmap.tpl";
                break;
            case 3:
                path = "Texture/0_system/build.tpl";
                break;
            case 4:
                path = "Texture/0_system/loading.tpl";
                break;
            case 5:
                path = "Texture/0_system/title.tpl";
                break;
            case 6:
                path = "Texture/0_system/demo.tpl";
                break;
            default:
                return 0;
            }
        }
        break;
    case 1:
        /* Monster and card pictures; ids 0x372..0x37C reuse pictures 0x360..0x362. */
        if (id < 0 || id >= 9999) {
            return 0;
        }
        switch (id) {
        case 0x372:
            id = 0x360;
            break;
        case 0x373:
            id = 0x361;
            break;
        case 0x374:
            id = 0x362;
            break;
        case 0x375:
            id = 0x360;
            break;
        case 0x376:
            id = 0x361;
            break;
        case 0x377:
            id = 0x362;
            break;
        case 0x379:
            id = 0x362;
            break;
        case 0x37A:
            id = 0x360;
            break;
        case 0x37B:
            id = 0x361;
            break;
        case 0x37C:
            id = 0x362;
            break;
        }
        if (asset_load_mode.mode != 0) {
            int index = monster_from_card_number(id);

#ifdef TARGET_PC
            /* PC: the record of the picture archive: MONSTER_NONE is the blank picture 0xBB, and a new monster borrows
             * its donor's record (card.h) */
            index = port_mon_picture(sub, index);
            if (index < 0) {
                return 0;
            }
#else
            if (index > 0xBB) {
                return 0;
            }
#endif
            size = 0x1240;
            offset = index * 0x1240;
            path = (char*)asset_archive_names[kind];
        } else {
            snprintf(buf, 0x80, asset_path_formats[kind], id);
            path = buf;
        }
        break;
    case 2:
        /* Minimaps. */
        if (id < 0 || id >= 0x17) {
            return 0;
        }
        if (asset_load_mode.mode != 0) {
            size = 0x1240;
            offset = id * 0x1240;
            path = (char*)asset_archive_names[kind];
        } else {
            snprintf(buf, 0x80, asset_path_formats[kind], id);
            path = buf;
        }
        break;
    case 3:
        /* Event images, nine members. */
        if (asset_load_mode.mode != 0) {
            int index;

            switch (id) {
            case 0x17:
                index = 0;
                break;
            case 0x19:
                index = 1;
                break;
            case 0x65:
                index = 2;
                break;
            case 0xCA:
                index = 3;
                break;
            case 0xCB:
                index = 4;
                break;
            case 0xCC:
                index = 5;
                break;
            case 0xCD:
                index = 6;
                break;
            case 0xCE:
                index = 7;
                break;
            case 0x190:
                index = 8;
                break;
            default:
                return 0;
            }
            offset = asset_event_offsets[index];
            size = asset_event_offsets[index + 1] - offset;
            path = (char*)asset_archive_names[kind];
        } else {
            snprintf(buf, 0x80, asset_path_formats[kind], id);
            path = buf;
        }
        break;
    case 4:
        /* Battle effect textures. */
        if (asset_load_mode.mode != 0) {
            if (sub >= 1) {
                return 0;
            }
            offset = asset_effect_offsets[sub];
            size = asset_effect_offsets[sub + 1] - offset;
            path = (char*)asset_archive_names[kind];
        } else {
            switch (sub) {
            case 0:
                path = "Texture/4_battle/battle_effect.tpl";
                break;
            default:
                return 0;
            }
        }
        break;
    case 5:
        /* Portraits (general). */
        if (id < 0 || id >= 0x39) {
            return 0;
        }
        if (asset_load_mode.mode != 0) {
            size = 0x1840;
            offset = id * 0x1840;
            path = (char*)asset_archive_names[kind];
        } else {
            snprintf(buf, 0x80, asset_path_formats[kind], id);
            path = buf;
        }
        break;
    case 6:
        /* Base images. */
        if (asset_load_mode.mode != 0) {
            size = 0x1840;
            if (sub >= 10) {
                if (id < 0 || id >= 8) {
                    return 0;
                }
                offset = (id + 10) * 0x1840;
            } else {
                if (id < 0 || id >= 10) {
                    return 0;
                }
                offset = id * 0x1840;
            }
            path = (char*)asset_archive_names[kind];
        } else {
            if (sub >= 10) {
                if (id < 0 || id >= 8) {
                    return 0;
                }
                snprintf(buf, 0x80, "Texture/6_base/s%03d.tpl", id);
            } else {
                if (id < 0 || id >= 10) {
                    return 0;
                }
                snprintf(buf, 0x80, asset_path_formats[kind], id);
            }
            path = buf;
        }
        break;
    default:
        /* Other kinds: a loose file from the kind's path format. */
        if (kind >= ASSET_KIND_COUNT) {
            return 0;
        }
        if (asset_path_formats[kind] == NULL) {
            return 0;
        }
        snprintf(buf, 0x80, asset_path_formats[kind], id);
        path = buf;
        break;
    }
    if (path != NULL) {
        return asset_load_file(kind, sub, path, NULL, size, offset);
    }
    return 0;
}

/* Load callback of PICTURE.MRG: registers its 178 images as picture assets 0..177. */
void asset_on_picture_archive_loaded(DvdRequest* req, int ok)
{
    u8 kind = (u8)(uintptr_t)req->user;
    int i;
    TplPalette* tpl;

    if (ok != 0) {
        switch (kind) {
        case 0:
            for (i = 0; i < 0xB1; i++) {
                tpl = (TplPalette*)((u8*)req->dest + i * 0x1240);
                if (tpl_unpack(tpl) != 0) {
                    asset_register(1, i, NULL, tpl);
                }
            }
            tpl = (TplPalette*)((u8*)req->dest + 0xD54C0);
            if (tpl_unpack(tpl) != 0) {
                asset_register(1, 0xB1, NULL, tpl);
            }
            break;
        }
    }
}

/* Reads the whole PICTURE.MRG into dest. Only kind 0 does anything. Returns 1 when queued. */
int asset_load_picture_archive(u8 kind, void* dest)
{
    switch (kind) {
    case 0:
        if (dvd_request_queue(kind | DVD_ID_ASSET | 0x8000, 0, (char*)asset_archive_names[1], dest, -1, 0, asset_on_picture_archive_loaded,
                        (void*)(uintptr_t)kind) != NULL) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Unlinks and frees an asset entry, and its buffer when the entry owns it. Returns 1 on success. */
int asset_free(AssetEntry* entry)
{
    AssetState* st = &asset_state;
    AssetEntry* prev = NULL;
    AssetEntry* cur;

    if (entry == NULL) {
        return 0;
    }
    for (cur = st->head; cur != NULL; prev = cur, cur = cur->next) {
        if (cur == entry) {
            if (cur->palette != NULL) {
                if (cur->palette == ASSET_LOADING) {
                    return 0;
                }
                if (cur->owns_buffer && (u8*)cur->palette >= game_arena_base + 0xD38000) {
                    game_free(cur->palette);
                }
            }
            if (prev != NULL) {
                prev->next = cur->next;
            } else {
                st->head = cur->next;
            }
            game_free(cur);
            return 1;
        }
    }
    return 0;
}

/* Allocates a zeroed entry at the end of the list. NULL when out of memory. */
AssetEntry* asset_new_entry(void)
{
    AssetState* st = &asset_state;
    AssetEntry* entry;
    AssetEntry* last;
    AssetEntry* cur;

    entry = game_alloc(sizeof(AssetEntry));
    last = NULL;
    if (entry == NULL) {
        return NULL;
    }
    for (cur = st->head; cur != NULL; cur = cur->next) {
        last = cur;
    }
    if (last != NULL) {
        last->next = entry;
    } else {
        st->head = entry;
    }
    game_memset(entry, 0, sizeof(AssetEntry));
    entry->kind = 0xFF;
    entry->sub = 0xFF;
    return entry;
}

/* memset. */
void game_memset(void* dst, u8 value, u32 size)
{
    u8* p = dst;

    while (size--) {
        *p++ = value;
    }
}

/* The entry (kind, sub) when it is loaded, not still loading; else NULL. */
AssetEntry* asset_find_loaded(u8 kind, AssetSub sub)
{
    BOOL enabled;
    AssetEntry* entry;

    enabled = OSDisableInterrupts();
    entry = asset_find(kind, sub);
    if (entry != NULL && entry->palette != ASSET_LOADING) {
        OSRestoreInterrupts(enabled);
        return entry;
    }
    OSRestoreInterrupts(enabled);
    return NULL;
}

/* The entry (kind, sub), loaded or not; else NULL. */
AssetEntry* asset_find(u8 kind, AssetSub sub)
{
    AssetState* st = &asset_state;
    BOOL enabled;
    AssetEntry* entry;

    if (kind >= ASSET_KIND_COUNT) {
        return NULL;
    }
    if (ASSET_SUB_BAD(sub)) {
        return NULL;
    }
    enabled = OSDisableInterrupts();
    for (entry = st->head; entry != NULL; entry = entry->next) {
        if (entry->kind == kind && entry->sub == sub) {
            OSRestoreInterrupts(enabled);
            return entry;
        }
    }
    OSRestoreInterrupts(enabled);
    return NULL;
}

/* Registers a TPL already in memory as asset (kind, sub); name is only a label. Returns 0 when the asset exists or the
   arguments are bad. */
int asset_register(u8 kind, AssetSub sub, char* name, TplPalette* table)
{
    BOOL enabled;
    AssetEntry* entry;

    if (kind >= ASSET_KIND_COUNT) {
        return 0;
    }
    if (ASSET_SUB_BAD(sub)) {
        return 0;
    }
    if (table == NULL) {
        return 0;
    }
    enabled = OSDisableInterrupts();
    if (asset_find(kind, sub) != NULL) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    entry = asset_new_entry();
    if (entry == NULL) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    strcpy(entry->name, name != NULL ? name : "UNKNOWN");
    entry->palette = table;
    entry->kind = kind;
    entry->sub = sub;
    OSRestoreInterrupts(enabled);
    return 1;
}

/* Zeroes the asset registry at boot. */
void asset_init(void)
{
    game_memset(&asset_state, 0, sizeof(AssetState));
}
