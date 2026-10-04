/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Konami's model/camera layer on top of HAL's sysdolphin (HSD): which HSD
 * objects the game's own structures embed or point to. HSD types are only
 * forward declared here; include the baselib headers where the members are
 * dereferenced.
 */
#ifndef GAME_MODEL_H
#define GAME_MODEL_H

#include <dolphin/gx/GXStruct.h>
#include <dolphin/mtx.h>
#include <dolphin/types.h>
#include <game/card.h>
#include <sysdolphin/baselib/archive.h>
#include <sysdolphin/baselib/forward.h>

/*
 * Number of model slots. Slots 0x00..0x13 are one category (category index 0 in
 * the table at 0x8018AF48), 0x14..0x27 the other (1). fn_8009C148 releases the
 * second group when a scene is left (fn_8009BC54(slot + 0x14, 0x270F)). The map
 * scene uses slots 0..0x1D for units, 0x1E.. for bases/nodes and 0x27 for the
 * cursor model.
 */
#define MODEL_SLOT_COUNT 0x28
#define MODEL_ID_NONE 0x270F /* "no model" id (also the invalid card number) */

/* One set of the "scene_data" public symbol of a model archive: joint tree plus its animation lists. */
typedef struct ModelSetDesc {
    /* 0x00 */ HSD_Joint* joint;
    /* 0x04 */ HSD_AnimJoint** anim;           /* NULL terminated, one per animation set */
    /* 0x08 */ HSD_MatAnimJoint** matanim;
    /* 0x0C */ HSD_ShapeAnimJoint** shapeanim;
} ModelSetDesc;

/* The "scene_data" public symbol of a model archive (HSD_ArchiveGetPublicAddress(archive, "scene_data")). */
typedef struct SceneData {
    /* 0x00 */ ModelSetDesc** models; /* NULL terminated, one entry per joint tree set */
    /* 0x04 */ ModelSetDesc* camera;  /* only `anim` is used (fn_80098520) */
} SceneData;

/* Playback state of one animation channel of a model (two per slot). */
typedef struct ModelAnimChan {
    /* 0x0 */ f32 speed;  /* frames per step, initialised to 0.5 (fn_80096C5C, fn_80096578) */
    /* 0x4 */ f32 frame;  /* current frame, clamped to 0..anim_length[set] by fn_800962FC */
    /* 0x8 */ f32 weight; /* blend weight: 1.0 for channel 0 after a switch, 1 - weight for channel 1 (fn_8009699C) */
} ModelAnimChan;

/*
 * Animation state of a model, 0x20 bytes at ModelSlot+0x88. Channel 0 is the
 * running animation, channel 1 the one being faded out (fn_80096804 swaps them,
 * fn_8009699C starts a cross fade).
 */
typedef struct ModelAnim {
    /* 0x00 */ ModelAnimChan chan[2];
    /* 0x18 */ s8 set[3];  /* animation set per channel (-1 = none); [2] is the default set (fn_80096B38) */
    /* 0x1B */ s8 dir;     /* 1 = forward (default), -1 = start at the last frame (fn_800966B8) */
    /* 0x1C */ u8 fade_len; /* cross fade length in frames, default 10 */
    /* 0x1D */ u8 fade_pos;
    /* 0x1E */ u8 unk1E;
    /* 0x1F */ u8 unk1F;
} ModelAnim;                /* size 0x20 */

/* Position, rotation (radians), an unknown vector and scale of a model, one block at ModelSlot+0xA8. */
typedef struct ModelXform {
    /* 0x00 */ Vec pos;   /* fn_80095C74 */
    /* 0x0C */ Vec rot;   /* fn_80095B90 */
    /* 0x18 */ Vec unkC0; /* fn_80095B0C */
    /* 0x24 */ Vec scale; /* fn_80095A88, default 1.0 */
} ModelXform;             /* size 0x30, read as a whole by fn_80096254 */

/*
 * One model instance, 0x214 bytes, allocated by fn_8009BE24 (HSD_MemAlloc) and
 * stored in the pointer table at 0x801BBBC8 (40 entries, NULL = free).
 * Model files come from Model/MONSTER.MRG, Model/BATTLE%02d.MRG, Model/LOCAL%02d.MRG
 * and Model/SCENE.MRG, loaded asynchronously. Confidence: high for the HSD
 * members, the transform vectors and the flag bytes used by the accessors
 * (fn_80095A88..fn_80097118), unknown elsewhere.
 */
typedef struct ModelSlot {
    /* 0x000 */ u32* file;               /* loaded archive buffer, word 0 = size */
    /* 0x004 */ HSD_Archive archive;     /* filled by HSD_ArchiveParse */
    /* 0x048 */ SceneData* scene_data;       /* HSD_ArchiveGetPublicAddress(archive, "scene_data") */
    /* 0x04C */ HSD_CObj* cobj;          /* camera of the archive, if any (fn_80094FF8) */
    /* 0x050 */ u32 unk50;
    /* 0x054 */ HSD_JObj* jobj;          /* root joint tree built by fn_8009AE68 */
    /* 0x058 */ u32 anim_length[9];      /* longest frame count of animation set i (fn_8009AF68) */
    /* 0x07C */ s32 joint_count;         /* number of joints; bound of the joint index (fn_80095694) */
    /* 0x080 */ s32 unk80;               /* -1 when empty (fn_8009BD44) */
    /* 0x084 */ s8 cur_set;              /* animation set the joint tree currently has attached (fn_80098618), -1 = none */
    /* 0x085 */ u8 pad85[3];
    /* 0x088 */ ModelAnim anim;          /* initialised by fn_80096C5C */
    /* 0x0A8 */ ModelXform xform;
    /* 0x0D8 */ u8 unkD8[0x20];          /* copied by fn_80095478/fn_80095584 (bit mask of 0x100 pobjs) */
    /* 0x0F8 */ u16 unkF8[16];           /* bit 0x8000 = entry valid (fn_8009575C) */
    /* 0x118 */ Vec unk118[16];
    /* 0x1D8 */ Vec unk1D8;              /* read by fn_80095CF8 when flags bit says valid */
    /* 0x1E4 */ Vec unk1E4[2];           /* corners relative to unk1D8 (fn_80095ED0) */
    /* 0x1FC */ GXColor color_a;         /* default 0x80808080 (fn_80095A0C), alpha at +0x1FF (fn_80095988) */
    /* 0x200 */ GXColor color_b;         /* default 0 (fn_8009590C) */
    /* 0x204 */ u8 unk204[4];
    /* 0x208 */ s16 state;               /* < 0 = slot unused / model not loaded */
    /* 0x20A */ s16 category;            /* 0 or 1, from the table at 0x8018AF48 */
    /* 0x20C */ s16 model_id;            /* MODEL_ID_NONE when empty */
    /* 0x20E */ s16 model_index;         /* index of model_id in the card-number table (fn_800A55C0) */
    /*
     * Flag bits 0x210..0x213, named after their byte and mask until their role is
     * known. The first declared member takes the most significant bits (MWCC).
     */
    /* 0x210 */ u8 blend_a : 3;          /* mode set by fn_80095A0C (0..3) */
                u8 blend_b : 3;          /* mode set by fn_8009590C (0..4) */
                u8 f210_02 : 1;
                u8 f210_01 : 1;
    /* 0x211 */ u8 f211_80 : 1;
                u8 f211_40 : 1;
                u8 load_requested : 1;   /* 0x20 */
                u8 loading : 1;          /* 0x10: archive not ready yet */
                u8 visible : 1;          /* 0x08 (fn_80096FB8) */
                u8 f211_04 : 1;
                u8 f211_02 : 1;
                u8 f211_01 : 1;
    /* 0x212 */ u8 f212_80 : 1;
                u8 f212_40 : 1;
                u8 f212_20 : 1;
                u8 f212_10 : 1;
                u8 f212_08 : 1;
                u8 f212_04 : 1;
                u8 f212_02 : 1;
                u8 f212_01 : 1;
    /* 0x213 */ u8 f213_80 : 1;          /* set at init */
                u8 bounds_valid : 1;     /* 0x40: unk1D8/unk1E4 valid */
                u8 f213_20 : 1;
                u8 f213_10 : 1;
                u8 f213_08 : 1;
                u8 f213_04 : 1;
                u8 f213_02 : 1;
                u8 f213_01 : 1;
} ModelSlot;                             /* size 0x214 */
GAME_STATIC_ASSERT(assert_sizeof_ModelSlot, sizeof(ModelSlot) == 0x214);
GAME_STATIC_ASSERT(assert_ModelSlot_anim, GAME_OFFSETOF(ModelSlot, anim) == 0x88);
GAME_STATIC_ASSERT(assert_ModelAnim_set, GAME_OFFSETOF(ModelAnim, set) == 0x18);
GAME_STATIC_ASSERT(assert_sizeof_ModelAnim, sizeof(ModelAnim) == 0x20);
GAME_STATIC_ASSERT(assert_ModelSlot_xform, GAME_OFFSETOF(ModelSlot, xform) == 0xA8);
GAME_STATIC_ASSERT(assert_ModelSlot_unkF8, GAME_OFFSETOF(ModelSlot, unkF8) == 0xF8);
GAME_STATIC_ASSERT(assert_ModelSlot_unk118, GAME_OFFSETOF(ModelSlot, unk118) == 0x118);
GAME_STATIC_ASSERT(assert_ModelSlot_unk1D8, GAME_OFFSETOF(ModelSlot, unk1D8) == 0x1D8);
GAME_STATIC_ASSERT(assert_ModelSlot_color_a, GAME_OFFSETOF(ModelSlot, color_a) == 0x1FC);
GAME_STATIC_ASSERT(assert_ModelSlot_state, GAME_OFFSETOF(ModelSlot, state) == 0x208);

/*
 * Temporary "afterimage" of a model (fn_80097550 starts one, fn_80097338 draws
 * and ages all of them), 0x90 bytes, 32 of them at 0x801BA9C8 (.bss, 0x1200
 * bytes). It holds a snapshot of the slot's animation state, transform and
 * bounds centre plus two colours that are blended over its lifetime.
 */
typedef struct ModelAux {
    /* 0x00 */ ModelAnim anim;       /* copy of ModelSlot.anim */
    /* 0x20 */ ModelXform xform;     /* copy of ModelSlot.xform */
    /* 0x50 */ u8 mask[0x20];        /* copy of the pobj mask (fn_80095500), valid when has_mask */
    /* 0x70 */ Vec center;           /* ModelSlot.unk1D8 when the bounds are valid, else the position */
    /* 0x7C */ GXColor color_from;   /* colour at age 0; default is color_a of the slot with alpha 0x80 */
    /* 0x80 */ GXColor color_to;     /* colour at the end of the life; default is color_a with alpha 0 */
    /* 0x84 */ u16 life;             /* length in frames (at least 1) */
    /* 0x86 */ u16 age;
    /* 0x88 */ s32 slot;             /* model slot, -1 = entry free */
    /* 0x8C */ u8 blend : 3;         /* 0xE0 */
               u8 flag10 : 1;        /* 0x10: selects the fn_80099958 draw path in fn_80097338 */
               u8 has_mask : 1;      /* 0x08 */
               u8 unk8C_07 : 3;
    /* 0x8D */ u8 pad8D[3];
} ModelAux;                          /* size 0x90 */
GAME_STATIC_ASSERT(assert_sizeof_ModelAux, sizeof(ModelAux) == 0x90);
GAME_STATIC_ASSERT(assert_ModelAux_mask, GAME_OFFSETOF(ModelAux, mask) == 0x50);
GAME_STATIC_ASSERT(assert_ModelAux_center, GAME_OFFSETOF(ModelAux, center) == 0x70);
GAME_STATIC_ASSERT(assert_ModelAux_slot, GAME_OFFSETOF(ModelAux, slot) == 0x88);

#define MODEL_AUX_COUNT 32

/*
 * The 32 model afterimages at 0x801BA9C8 (.bss, 0x1200 bytes), in the original
 * still lbl_801BA9C8; g_model_aux is the proposed name.
 */
extern ModelAux lbl_801BA9C8[MODEL_AUX_COUNT];
#define g_model_aux lbl_801BA9C8

/*
 * The 40 model slots at 0x801BBBC8 (.bss, 0xA0 bytes), NULL = free. Still named
 * lbl_801BBBC8 in symbols.txt; g_model_slots is the proposed name.
 */
extern ModelSlot* lbl_801BBBC8[MODEL_SLOT_COUNT];
#define g_model_slots lbl_801BBBC8

/*
 * Camera slot, 0x6C bytes, two of them at 0x801BA8B4: [0] the 3D scene camera,
 * [1] the orthographic HUD camera. The first 0x40 bytes are a private copy of
 * an HSD_CObjDesc (static template at 0x800EC328 for [0], 0x800EC408 for [1]),
 * followed by the eye and interest WObj descriptors it points to.
 * fn_80094460(n) selects slot n and makes its camera current (returns 0 if none).
 */
typedef struct CamSlot {
    /* 0x00 */ u8 cobj_desc[0x40];       /* HSD_CObjDesc */
    /* 0x40 */ u8 eye_wobj_desc[0x14];   /* HSD_WObjDesc: class name, x, y, z, robj */
    /* 0x54 */ u8 interest_wobj_desc[0x14];
    /* 0x68 */ struct HSD_CObj* cobj;
} CamSlot;                               /* size 0x6C */
GAME_STATIC_ASSERT(assert_sizeof_CamSlot, sizeof(CamSlot) == 0x6C);

/*
 * Static scenery object of a stage or arena, 0x1C bytes. StageDef and ArenaDef
 * both start with 20 of these (0x230 bytes); entry i is loaded into model slot
 * 0x14 + i (fn_8009CB8C for stages, fn_8009B7FC / fn_800C159C for arenas).
 */
typedef struct ModelPlacement {
    /* 0x00 */ u16 model_id;       /* model id (loaded with fn_8009B414 into the slot), MODEL_ID_NONE = unused */
    /* 0x02 */ s16 pos[3];         /* converted to f32 and stored with fn_80095C74 */
    /* 0x08 */ s16 rot_deg[3];     /* degrees, radians = deg * PI / 180 (fn_80095B90) */
    /* 0x0E */ u8 flags_e;         /* bit 1: visible */
    /* 0x0F */ u8 flags_f;         /* bit 6 and bit 3: extra render flags (fn_80096D20 / fn_80096D74) */
    /* 0x10 */ u32 joint_mask;     /* bit per joint, handed to fn_80095584 */
    /* 0x14 */ u8 unk14[8];
} ModelPlacement;                  /* size 0x1C */
GAME_STATIC_ASSERT(assert_sizeof_ModelPlacement, sizeof(ModelPlacement) == 0x1C);
#define MODEL_PLACEMENTS 20

/* Static table of stages, 30 entries at 0x80167170 (.rodata, 0x7A0 bytes each); fn_800A5900(stage). */
typedef struct StageDef {
    /* 0x000 */ ModelPlacement place[MODEL_PLACEMENTS]; /* the stage index also selects Model/LOCAL%02d.MRG (fn_8009B7FC) */
    /* 0x230 */ u8 env[0x570];          /* time-of-day light presets (read by fn_8001B968), fog, shadow */
} StageDef;                             /* size 0x7A0 */
GAME_STATIC_ASSERT(assert_sizeof_StageDef, sizeof(StageDef) == 0x7A0);

/* Static table of battle arenas, 20 entries at 0x8015B230 (.rodata, 0x990 bytes each); fn_800A592C(arena). */
typedef struct ArenaDef {
    /* 0x000 */ ModelPlacement place[MODEL_PLACEMENTS]; /* the arena index also selects Model/BATTLE%02d.MRG (fn_8009B7FC) */
    /* 0x230 */ u8 env[0x760];          /* lights (fn_800A402C..fn_800A4B94), fog (fn_800A4D38), shadow, camera paths */
} ArenaDef;                             /* size 0x990 */
GAME_STATIC_ASSERT(assert_sizeof_ArenaDef, sizeof(ArenaDef) == 0x990);

#endif /* GAME_MODEL_H */
