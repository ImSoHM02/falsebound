/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * The texture asset registry (src/game/asset_path.c, 0x8008F8D4-0x80090BC4).
 * Every 2D image the game draws is a TPL image (the standard Nintendo texture
 * palette container, magic 0x0020AF30) that lives in one of nine "kinds"
 * (system, picture, minimap, event, effect, general, base, and two kinds that
 * are only ever registered from memory). A kind and a sub-index name a
 * registered asset; the asset is either a TPL loaded from the disc or a
 * table that code registered from memory. Callers fetch an image descriptor
 * with asset_get_image(kind, sub, index) and bind it with asset_bind_texture.
 */
#ifndef GAME_ASSET_PATH_H
#define GAME_ASSET_PATH_H

#include <dat_macros.h>
#include <dolphin/gx/GXStruct.h>
#include <dolphin/types.h>
#include <game/card.h> /* AssetSub */
#include <game/dvd_file.h>

/* TPL file magic (the "version number" word of a TPL palette). */
#define TPL_MAGIC 0x0020AF30

/* Number of asset kinds the registry accepts (0..8), and the "any" wildcard of asset_release. */
#define ASSET_KIND_COUNT 9
#define ASSET_ANY 0xFF
/* Number of texture-map slots the auto allocator hands out (GX_TEXMAP0..7). */
#define ASSET_TEXMAP_COUNT 8

/*
 * Asset kinds, the first argument of asset_get_image / asset_load / asset_register. A kind owns one directory
 * of loose files and one archive (see AssetTables); (kind, sub) is the registry key and `id` of
 * asset_load is the file number inside the kind.
 */
typedef enum AssetKind {
    ASSET_SYSTEM = 0,  /* Texture/0_system/<name>.tpl or SYSTEM.MRG: sub 0..6 = icon, loc_eff, worldmap, build, loading, title, demo */
    ASSET_PICTURE = 1, /* Texture/1_picture/m%03d.tpl or PICTURE.MRG: id 0..9998 (monster and card pictures, 0x1240 bytes each) */
    ASSET_MINIMAP = 2, /* Texture/2_minimap/map%03d.tpl or MINIMAP.MRG: id 0..22 (0x1240 bytes each) */
    ASSET_EVENT = 3,   /* Texture/3_event/p%03d.tpl or EVENT.MRG: ids 0x17, 0x19, 0x65, 0xCA..0xCE, 0x190 are its nine members */
    ASSET_EFFECT = 4,  /* Texture/4_battle/battle_effect.tpl or EFFECT.MRG: sub 0 only */
    ASSET_GENERAL = 5, /* Texture/5_general/c%03d.tpl or GENERAL.MRG: id 0..56 (0x1840 bytes each) */
    ASSET_BASE = 6,    /* Texture/6_base/b%03d.tpl (sub < 10, id 0..9) and s%03d.tpl (sub >= 10, id 0..7), or BASE.MRG (0x1840 bytes each) */
    ASSET_MEMORY7 = 7, /* no path of its own, only registered from memory */
    ASSET_MEMORY8 = 8  /* the text glyph pages (text.c registers a table at kind 8) */
} AssetKind;

/* One image of a TPL (Nintendo TPLHeader, 0x24 bytes); offsets in the file are relocated to pointers on load. */
typedef struct TplImage {
    /* 0x00 */ u16 height;
    /* 0x02 */ u16 width;
    /* 0x04 */ u32 format;     /* GXTexFmt */
    /* pixel data, relocated by tpl_unpack */
    /* 0x08 */ void* data DAT_BLOB DAT_COUNT(GXGetTexBufferSize(width, height, format, min_lod != max_lod, max_lod + 1));
    /* 0x0C */ u32 wrap_s;     /* GXTexWrapMode */
    /* 0x10 */ u32 wrap_t;
    /* 0x14 */ u32 min_filter; /* GXTexFilter */
    /* 0x18 */ u32 mag_filter;
    /* 0x1C */ f32 lod_bias;
    /* 0x20 */ u8 edge_lod;
    /* 0x21 */ u8 min_lod;     /* mipmapped when min_lod != max_lod */
    /* 0x22 */ u8 max_lod;
    /* 0x23 */ u8 unpacked;    /* set once the pointers are relocated */
} TplImage;

/* Palette header of a color-indexed image (Nintendo TPLClutHeader). */
typedef struct TplClut {
    /* 0x00 */ u16 entries;
    /* 0x02 */ u8 unpacked;
    /* 0x03 */ u8 pad;
    /* 0x04 */ u32 format; /* GXTlutFmt */
    /* 0x08 */ void* data DAT_BLOB DAT_COUNT(entries * 2);
} TplClut;

/*
 * An image plus its optional palette: the descriptor asset_get_image returns and
 * asset_bind_texture binds. (gxstate.h's GameTexBuf starts with the same two words.)
 */
typedef struct TplDescriptor {
    /* 0x0 */ TplImage* image;
    /* 0x4 */ TplClut* clut; /* NULL for direct-color formats */
} TplDescriptor;

/* A whole TPL file once tpl_unpack has relocated it (Nintendo TPLPalette). */
typedef struct TplPalette {
    /* 0x0 */ u32 magic; /* TPL_MAGIC */
    /* 0x4 */ u32 count;
    /* 0x8 */ TplDescriptor* descriptors DAT_COUNT(count);
} TplPalette;

/* Marker in AssetEntry.palette while the file is still being read (not a pointer). */
#define ASSET_LOADING ((TplPalette*)0x80000000)

/*
 * A registered asset, 0x8C bytes, allocated with game_alloc and linked in
 * registration order. The name is the path of the TPL file (or "UNKNOWN" for
 * assets registered from memory).
 */
typedef struct AssetEntry {
    /* 0x00 */ char name[DVD_PATH_MAX];
    /* 0x80 */ struct AssetEntry* next;
    /* 0x84 */ TplPalette* palette; /* NULL, ASSET_LOADING, or the relocated TPL */
    /* 0x88 */ u8 kind;
    /* 0x89 */ AssetSub sub;
    /* 0x8A */ u8 owns_buffer : 1;  /* palette was allocated by the loader (freed with the entry) */
    /* 0x8B */ u8 pad_8B;
} AssetEntry;                       /* size 0x8C */

/* The registry, one instance at 0x801B7478 (.bss, 0x28 bytes). */
typedef struct AssetState {
    /* 0x00 */ TplDescriptor* texmap[ASSET_TEXMAP_COUNT]; /* descriptor currently bound to each texture map, NULL =
                                                             free */
    /* 0x20 */ AssetEntry* head;                           /* first registered asset */
    /* 0x24 */ u8 next_victim;                             /* round-robin replacement cursor of texmap */
} AssetState;                                              /* size 0x28 */

extern AssetState asset_state;

/*
 * The loader mode at 0x8018AD90 (.data, 8 bytes, initial value {2, 0}). mode nonzero:
 * the assets are read out of the big archive files (Texture/*.MRG, Model/MONSTER.MRG) at
 * fixed offsets, which is how the retail disc is laid out. mode zero: every asset is a
 * loose file (Texture/<dir>/<name>.tpl, m%03d.dat), which is how the original
 * development build worked. model.c and the effect code read it too (as a plain int at
 * this address). Nothing reads the second word; it only keeps the next table 8-aligned.
 */
typedef struct AssetLoadMode {
    /* 0x0 */ int mode;
    /* 0x4 */ int reserved;
} AssetLoadMode;

extern AssetLoadMode asset_load_mode;

/* Wrap and filter modes of a texture packed as four nibbles (two bytes), the optional override of
   asset_bind_texture. */
typedef struct AssetTexMode {
    /* 0x0 */ u8 wrap_s : 4;     /* GXTexWrapMode */
    /* 0x0 */ u8 wrap_t : 4;
    /* 0x1 */ u8 min_filter : 4; /* GXTexFilter */
    /* 0x1 */ u8 mag_filter : 4;
} AssetTexMode;                  /* size 2 */

/*
 * 0x8008F8D4: binds an image on a texture map: GXInitTexObj (or the CI variant
 * plus GXLoadTlut when the descriptor has a palette), GXInitTexObjLOD from the
 * image's LOD fields, then GXLoadTexObj. map < 0 picks a free map with
 * asset_alloc_tex_map. mode overrides the image's own wrap and filter modes; NULL
 * uses the image's. Returns the map used, or -1 when desc or its image is NULL.
 */
s32 asset_bind_texture(TplDescriptor* desc, s32 map, AssetTexMode* mode);

/*
 * 0x8008FB24: finds the texture map that already holds desc, else the first
 * free one (remembering desc there), else evicts one round-robin. Returns the
 * map index 0..7.
 */
s32 asset_alloc_tex_map(TplDescriptor* desc);

/* 0x8008FC38: forgets every texture-map binding and calls GXInvalidateTexAll. */
void asset_reset_tex_maps(void);

/*
 * 0x8008FC84: the descriptor of image `index` in the loaded asset (kind, sub),
 * or NULL when kind >= 9, sub == 0xFF, the asset is not loaded (or still
 * loading) or the index is out of range.
 */
TplDescriptor* asset_get_image(u8 kind, AssetSub sub, int index);

/*
 * 0x8008FD14: releases every loaded asset whose kind and sub match (0xFF
 * matches any) with interrupts off. Returns 1 when at least one was released.
 */
int asset_release(u8 kind, AssetSub sub);

/* 0x8008FDBC: relocates a freshly loaded TPL (offsets become pointers). Returns 0 when the magic is wrong. */
int tpl_unpack(TplPalette* tpl);

/* 0x8008FE98: load callback (DvdRequestCallback): binds the loaded TPL to the entry in req->user, drops the entry on
   failure. */
void asset_on_loaded(DvdRequest* req, int ok);

/*
 * 0x8008FF08: starts loading the TPL file `path` as asset (kind, sub). dest is
 * the buffer to read into (NULL lets the loader allocate and the entry owns
 * it), size and offset select a byte range of the file (an archive member in
 * MRG mode). Returns 1 when queued, 0 when the asset exists already or the
 * request failed.
 */
int asset_load_file(u8 kind, AssetSub sub, char* path, void* dest, s32 size, u32 offset);

/*
 * 0x8009005C: resolves the file name or the archive range of asset (kind, sub) (see AssetKind
 * for what sub and id mean per kind) and calls asset_load_file with dest = NULL. With
 * asset_load_mode.mode set the file is the kind's .MRG archive and the range is the member's offset
 * and size (system, event and effect members come from the offset tables, the numbered kinds
 * from id * 0x1240 / 0x1840, picture ids go through monster_from_card_number); with mode clear it is a loose
 * file built with snprintf. Returns 0 for an unknown kind, sub or id, else asset_load_file's result.
 */
s32 asset_load(u8 kind, AssetSub sub, int id);

/* 0x80090654: load callback of the PICTURE archive (asset_load_picture_archive): registers its 178 images as
   ASSET_PICTURE subs 0..177. */
void asset_on_picture_archive_loaded(DvdRequest* req, int ok);

/*
 * 0x80090724: reads the whole PICTURE.MRG into dest; asset_on_picture_archive_loaded then registers its images. Only
 * kind == 0 does anything (the value travels to the callback as the request's user word). Returns 1
 * when queued.
 */
int asset_load_picture_archive(u8 kind, void* dest);

/* 0x80090790: unlinks and frees an asset entry (and its buffer when the entry owns it). Returns 1 on success. */
int asset_free(AssetEntry* entry);

/* 0x8009087C: allocates a zeroed entry (kind and sub 0xFF) at the end of the list. NULL when out of memory. */
AssetEntry* asset_new_entry(void);

/* 0x80090918: memset. */
void game_memset(void* dst, u8 value, u32 size);

/* 0x80090970: the entry (kind, sub) if it is loaded, i.e. registered and not still loading; else NULL. */
AssetEntry* asset_find_loaded(u8 kind, AssetSub sub);

/* 0x800909F0: the entry (kind, sub) whether loaded or not, or NULL. */
AssetEntry* asset_find(u8 kind, AssetSub sub);

/*
 * 0x80090AA8: registers a TPL that is already in memory (table) as asset (kind,
 * sub); name is only a label (NULL gives "UNKNOWN"). Returns 0 when the asset
 * exists, table is NULL or kind/sub are out of range.
 */
int asset_register(u8 kind, AssetSub sub, char* name, TplPalette* table);

/* 0x80090B94: zeroes the registry (boot). */
void asset_init(void);

#endif /* GAME_ASSET_PATH_H */
