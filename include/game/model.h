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

#include <dolphin/types.h>
#include <game/card.h>
#include <sysdolphin/baselib/cobj.h>
#include <sysdolphin/baselib/wobj.h>

struct HSD_JObj;
struct HSD_CObj;
struct HSD_AnimJoint;
struct HSD_MatAnimJoint;
struct HSD_ShapeAnimJoint;
struct HSD_JObjDesc;

/*
 * Number of model slots. Slots 0x00..0x13 are one category (category index 0 in
 * the table at 0x8018AF48), 0x14..0x27 the other (1). fn_8009C148 releases the
 * second group when a scene is left (fn_8009BC54(slot + 0x14, 0x270F)). The map
 * scene uses slots 0..0x1D for units, 0x1E.. for bases/nodes and 0x27 for the
 * cursor model.
 */
#define MODEL_SLOT_COUNT 0x28
#define MODEL_ID_NONE 0x270F /* "no model" id (also the invalid card number) */

/* An entry of the "scene_data" public symbol of a model archive (NULL terminated list). */
typedef struct ModelSetDesc {
    /* 0x00 */ struct HSD_JObjDesc* joint;
    /* 0x04 */ struct HSD_AnimJoint** anim;           /* NULL terminated, one per animation set */
    /* 0x08 */ struct HSD_MatAnimJoint** matanim;
    /* 0x0C */ struct HSD_ShapeAnimJoint** shapeanim;
} ModelSetDesc;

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
    /* 0x004 */ u8 archive[0x44];        /* HSD_Archive, filled by HSD_ArchiveParse */
    /* 0x048 */ ModelSetDesc** scene_data; /* HSD_ArchiveGetPublicAddress(archive, "scene_data") */
    /* 0x04C */ struct HSD_CObj* cobj;   /* camera of the archive, if any (fn_80094FF8) */
    /* 0x050 */ u32 unk50;
    /* 0x054 */ struct HSD_JObj* jobj;   /* root joint tree built by fn_8009AE68 */
    /* 0x058 */ u32 anim_length[9];      /* longest frame count of animation set i (fn_8009AF68) */
    /* 0x07C */ void* jobj_table;        /* array of joints, -1 sentinel handling in fn_8009BD44 */
    /* 0x080 */ void* dobj_table;
    /* 0x084 */ s32 unk84;
    /* 0x088 */ u32 anim_state[6];       /* cleared by fn_80096C5C */
    /* 0x0A0 */ s8 anim_set;             /* default animation set (first non-empty anim_length) */
    /* 0x0A1 */ u8 unkA1[7];
    /* 0x0A8 */ f32 pos[3];              /* fn_80095C74 */
    /* 0x0B4 */ f32 rot[3];              /* fn_80095B90 */
    /* 0x0C0 */ f32 unkC0[3];            /* fn_80095B0C */
    /* 0x0CC */ f32 scale[3];            /* fn_80095A88, default 1.0 */
    /* 0x0D8 */ u8 unkD8[0x20];
    /* 0x0F8 */ u16 unkF8[16];           /* 0x7FFF = unset */
    /* 0x118 */ u32 unk118[3];           /* each word also accessed as two u16 (0x7FFF = unset) */
    /* 0x124 */ u8 unk124[0xB4];
    /* 0x1D8 */ f32 unk1D8[3];           /* read by fn_80095CF8 when flags bit says valid */
    /* 0x1E4 */ f32 unk1E4[6];
    /* 0x1FC */ u8 color_a[4];           /* GXColor RGBA, default 0x80808080 (fn_80095A0C), also accessed as one word */
    /* 0x200 */ u8 color_b[4];           /* default 0 (fn_8009590C) */
    /* 0x204 */ u8 unk204[4];
    /* 0x208 */ s16 state;               /* < 0 = slot unused / model not loaded */
    /* 0x20A */ s16 category;            /* 0 or 1, from the table at 0x8018AF48 */
    /* 0x20C */ s16 model_id;            /* MODEL_ID_NONE when empty */
    /* 0x20E */ s16 model_index;         /* index of model_id in the card-number table (fn_800A55C0) */
    /* 0x210 */ u8 flags210;             /* bits 5..7 and 2..4 hold the two blend modes set by fn_80095A0C/fn_8009590C;
                                          * fn_8009BD44 also sets a 3 bit field that is bits 0x380 of the halfword 0x210..0x211 */
    /* 0x211 */ u8 flags211;             /* 0x08 visible (fn_80096FB8), 0x10 loading, 0x20 load requested */
    /* 0x212 */ u8 flags212;
    /* 0x213 */ u8 flags213;             /* 0x40: unk1D8 valid, 0x80 set at init */
} ModelSlot;                             /* size 0x214 */
GAME_STATIC_ASSERT(assert_sizeof_ModelSlot, sizeof(ModelSlot) == 0x214);
GAME_STATIC_ASSERT(assert_ModelSlot_pos, GAME_OFFSETOF(ModelSlot, pos) == 0xA8);
GAME_STATIC_ASSERT(assert_ModelSlot_scale, GAME_OFFSETOF(ModelSlot, scale) == 0xCC);
GAME_STATIC_ASSERT(assert_ModelSlot_color_a, GAME_OFFSETOF(ModelSlot, color_a) == 0x1FC);
GAME_STATIC_ASSERT(assert_ModelSlot_unk118, GAME_OFFSETOF(ModelSlot, unk118) == 0x118);
GAME_STATIC_ASSERT(assert_ModelSlot_state, GAME_OFFSETOF(ModelSlot, state) == 0x208);

/*
 * Camera slot, 0x6C bytes, two of them at 0x801BA8B4: [0] the 3D scene camera
 * (frustum projection), [1] the orthographic HUD camera. The first 0x40 bytes
 * are a private copy of an HSD_CObjDesc (built from a const template in
 * .rodata by fn_800947E4 for [0] and fn_80094584 for [1]), followed by the eye
 * and interest WObj descriptors that the copy points to (+0x18 and +0x1C).
 * fn_80094460(n) selects slot n and makes its camera current (returns 0 if none).
 */
typedef struct CamSlot {
    /* 0x00 */ HSD_CObjDesc cobj_desc;
    /* 0x40 */ HSD_WObjDesc eye_wobj_desc;      /* class name, x, y, z, robj */
    /* 0x54 */ HSD_WObjDesc interest_wobj_desc;
    /* 0x68 */ struct HSD_CObj* cobj;
} CamSlot;                                      /* size 0x6C */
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
