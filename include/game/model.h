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

#include <dat_macros.h>
#include <dolphin/gx/GXStruct.h>
#include <dolphin/mtx.h>
#include <dolphin/types.h>
#include <game/card.h>
#include <sysdolphin/baselib/cobj.h>
#include <sysdolphin/baselib/wobj.h>
#include <sysdolphin/baselib/archive.h>
#include <sysdolphin/baselib/forward.h>
#include <sysdolphin/baselib/object.h>

struct HSD_JObj;
struct HSD_CObj;
struct HSD_AnimJoint;
struct HSD_MatAnimJoint;
struct HSD_ShapeAnimJoint;
struct HSD_JObjDesc;
struct _HSD_TObjDesc;
struct DvdRequest;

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
    /* 0x04 */ HSD_AnimJoint** anim DAT_TERMINATED(0);           /* NULL terminated, one per animation set */
    /* 0x08 */ HSD_MatAnimJoint** matanim DAT_TERMINATED(0);
    /* 0x0C */ HSD_ShapeAnimJoint** shapeanim DAT_TERMINATED(0);
} ModelSetDesc;

/* The camera set of a model archive: the camera description and its animation sets. */
typedef struct SceneCamera {
    /* 0x00 */ HSD_CObjDesc* cobj;      /* loaded by fn_8009AF34 */
    /* 0x04 */ HSD_CameraAnim** anim DAT_TERMINATED(0);   /* NULL terminated, one per animation set (fn_80098520) */
} SceneCamera;

/*
 * One light set of the archive: the light descriptions (a chain) and an animation list. Archive-resident (PC port
 * rule 4); nothing in the game reads it, the port's archive loader converts it for completeness. 83 of the 1,277
 * light sets on the disc have an animation list, whose type has not been worked out.
 */
typedef struct SceneLightSet {
    /* 0x00 */ HSD_LightDesc* light;
    /* 0x04 */ void* anim DAT_UNTYPED;
} SceneLightSet;

/* The archive's fog: the fog description and an animation list (10 of the 41 fogs on the disc have one, untyped). */
typedef struct SceneFogSet {
    /* 0x00 */ HSD_FogDesc* fog;
    /* 0x04 */ void* anim DAT_UNTYPED;
} SceneFogSet;

/*
 * The "scene_data" public symbol of a model archive (HSD_ArchiveGetPublicAddress(archive, "scene_data")): four root
 * pointers in all 601 archives on the disc. The game's code reads `models` and `camera` only; `lights` and `fog` are
 * declared so that the archive loader of the PC port can account for every relocation (docs/game-structs.md 4.16).
 * Archive-resident: the struct is 0x10 bytes in the file (PC port rule 3).
 */
typedef struct SceneData {
    /* 0x00 */ ModelSetDesc** models DAT_TERMINATED(0); /* NULL terminated, one entry per joint tree set */
    /* 0x04 */ SceneCamera* camera;   /* NULL when the archive has no camera */
    /* 0x08 */ SceneLightSet** lights DAT_TERMINATED(0); /* NULL terminated array of light sets */
    /* 0x0C */ SceneFogSet* fog;      /* NULL when the archive has no fog */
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
    /* 0x050 */ HSD_LObj* lobj;          /* lights of the archive, removed with HSD_LObjRemoveAll by fn_8009A2DC */
    /* 0x054 */ HSD_JObj* jobj;          /* root joint tree built by fn_8009AE68 */
    /* 0x058 */ u32 anim_length[9];      /* longest frame count of animation set i (fn_8009AF68) */
    /* 0x07C */ s32 joint_count;         /* number of joints; bound of the joint index (fn_80095694), -1 after fn_8009BD44 */
    /* 0x080 */ s32 pobj_count;          /* pobjs counted in the joint tree by fn_8009AF68 (it also copies their culling flags), -1 after fn_8009BD44 */
    /* 0x084 */ s8 cur_set;              /* animation set the joint tree currently has attached (fn_80098618), -1 = none */
    /* 0x085 */ u8 pad85[3];
    /* 0x088 */ ModelAnim anim;          /* initialised by fn_80096C5C */
    /* 0x0A8 */ ModelXform xform;
    /* 0x0D8 */ u8 mask[0x20];           /* culling mask of the pobjs (bit per pobj, 0x100 of them), valid when has_mask (fn_80095478/fn_80095584) */
    /* 0x0F8 */ u16 attach_joint[16];    /* attachment point i: joint index in the low 15 bits (0x7FFF = none, set by fn_80095844), bit 0x8000 = the joint exists (fn_80099DB4) */
    /* 0x118 */ Vec attach_pos[16];      /* world position of the joint of attachment point i, refreshed by fn_80099DB4 (fn_8009575C) */
    /* 0x1D8 */ Vec center;              /* world position of joint 1 (the model's centre), valid when bounds_valid (fn_80095CF8) */
    /* 0x1E4 */ Vec bounds[2];           /* min and max corner of all joint positions, recorded when track_bounds (fn_800961AC) */
    /* 0x1FC */ GXColor color_a;         /* default 0x80808080 (fn_80095A0C), alpha at +0x1FF (fn_80095988) */
    /* 0x200 */ GXColor color_b;         /* default 0 (fn_8009590C) */
    /* 0x204 */ GXColor color_b_cur;     /* color_b last pushed to the MObjs (compared and copied by fn_8009927C) */
    /* 0x208 */ s16 state;               /* the slot's own index in g_model_slots (passed on by fn_8009927C), < 0 = slot unused / model not loaded */
    /* 0x20A */ s16 category;            /* 0 or 1, from the table at 0x8018AF48 */
    /* 0x20C */ s16 model_id;            /* MODEL_ID_NONE when empty */
    /* 0x20E */ s16 model_index;         /* index of model_id in the card-number table (fn_800A55C0) */
    /*
     * Flag bits 0x210..0x213 (roles recovered from the functions that set and test them; names of bits
     * never used keep their byte and mask). The first declared member takes the most significant bits (MWCC). The
     * halfword at 0x210 is one u16 bit field group: MWCC narrows the access of a
     * field that sits inside one byte to lbz/stb (blend_a, loading, ...) and uses
     * lhz/sth only for blend_b_cur, which straddles the two bytes. u8 fields after a
     * u16 field would start a new storage unit at 0x212, which is what the byte
     * group below relies on.
     */
    /* 0x210 */ u16 blend_a : 3;        /* mode set by fn_80095A0C (0..3) */
                u16 blend_b : 3;        /* mode set by fn_8009590C (0..4) */
                u16 blend_b_cur : 3;    /* spans both bytes: blend_b last pushed to the MObjs, 4 after fn_8009BD44 (accessed as a halfword) */
                u16 owns_file : 1;        /* 0x40: the archive buffer was allocated by the loader (fn_8009B2C8), freed by fn_8009A2DC */
                u16 released : 1;       /* 0x20: slot emptied by fn_8009BC54 (model id recorded, nothing loaded), cleared when a load starts */
                u16 loading : 1;        /* 0x10: archive not ready yet */
                u16 visible : 1;        /* 0x08 (fn_80096FB8) */
                u16 track_bounds : 1;   /* 0x04: fn_80099DB4 records the bounds corners (bounds) every update */
                u16 cull : 1;           /* 0x02: model takes part in the visibility test (fn_80097118) */
                u16 blob_shadow : 1;    /* 0x01: draws the ground blob shadow (fn_800979D0) */
    /* 0x212 */ u8 user_flag : 1;         /* 0x80: plain flag with a getter and setter, unused in this unit */
                u8 shadow_pass : 1;     /* 0x40: marks the mobjs RENDER_SHADOW while the shadow pass is active (fn_8009927C) */
                u8 fog : 1;             /* 0x20: the draw runs between fn_800A4CD8 and fn_800A4CB0 (fog) */
                u8 paused : 1;          /* 0x10: fn_80099DB4 does not step the animation */
                u8 has_mask : 1;        /* 0x08: mask holds a pobj culling mask */
                u8 no_anim : 1;         /* 0x04: the archive has no animation (fn_8009AF68 clears it when set 0 exists) */
                u8 pose_overridden : 1; /* 0x02: a draw request posed the model with its own animation, restored by fn_80099DB4 */
                u8 stepping : 1;        /* 0x01: passed as `advance` to fn_800986C0; clear after a reset, set once a forward step ran */
    /* 0x213 */ u8 bounds_dirty : 1;          /* 0x80: pose changed, bounds and attachment points must be recomputed (fn_80099DB4) */
                u8 bounds_valid : 1;     /* 0x40: center is valid (cleared by fn_8009BD44 and when the model has no scale) */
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
GAME_STATIC_ASSERT(assert_ModelSlot_attach_joint, GAME_OFFSETOF(ModelSlot, attach_joint) == 0xF8);
GAME_STATIC_ASSERT(assert_ModelSlot_attach_pos, GAME_OFFSETOF(ModelSlot, attach_pos) == 0x118);
GAME_STATIC_ASSERT(assert_ModelSlot_center, GAME_OFFSETOF(ModelSlot, center) == 0x1D8);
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
    /* 0x70 */ Vec center;           /* ModelSlot.center when the bounds are valid, else the position */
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

/*
 * A queued draw request (fn_80099958 builds one on its stack, fn_800997A4 copies
 * it into a game_alloc block and queues it as a type-8 GfxCmd, fn_800996B8
 * replays it through fn_8009927C and frees it). It holds everything
 * fn_8009927C takes; the has_* bits say which optional argument was given.
 */
typedef struct ModelDrawReq {
    /* 0x00 */ ModelAnim anim;     /* valid when has_anim */
    /* 0x20 */ ModelXform xform;
    /* 0x50 */ u8 mask[0x20];      /* valid when has_mask */
    /* 0x70 */ GXColor color_a;    /* valid when has_color_a */
    /* 0x74 */ GXColor color_b;    /* valid when has_color_b */
    /* 0x78 */ void (*cb)(void);   /* called after the draw (passed to fn_80098F84) */
    /* 0x7C */ void (*cb2)(void);  /* called before the draw (passed to fn_80098D90) */
    /* 0x80 */ ModelSlot* slot;
    /* 0x84 */ u8 blend_a : 3;
               u8 blend_b : 3;
               u8 has_anim : 1;
               u8 has_color_a : 1;
    /* 0x85 */ u8 has_color_b : 1;
               u8 has_mask : 1;
               u8 pad85 : 6;
    /* 0x86 */ u8 pad86[2];
} ModelDrawReq;                    /* size 0x88 */
GAME_STATIC_ASSERT(assert_sizeof_ModelDrawReq, sizeof(ModelDrawReq) == 0x88);
GAME_STATIC_ASSERT(assert_ModelDrawReq_slot, GAME_OFFSETOF(ModelDrawReq, slot) == 0x80);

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
    /* 0x230 */ u8 env[0x570];          /* lights (fn_800A402C..fn_800A4B94), fog (fn_800A4D38), shadow, camera paths */
    /* 0x7A0 */ Vec cam_pos_a[10][3];   /* battle camera eye positions per cursor 0 position (0..9) and row (0..2), fn_800B9698 */
    /* 0x908 */ Vec cam_pos_b[5];       /* eye positions of cursor 1 */
    /* 0x944 */ Vec cam_pos_c[5];       /* eye positions of cursor 2 */
    /* 0x980 */ u16 cursor_mask[3];     /* battle camera: bit n set = position n (0..9) is allowed for the cursor row (fn_800B9024, row 0..2 of BattleState.unk416[]) */
    /* 0x986 */ u16 cursor_mask_b;      /* allowed positions 0..4 of the second cursor */
    /* 0x988 */ u16 cursor_mask_c;      /* allowed positions 0..4 of the third cursor */
    /* 0x98A */ u16 pad98A;
    /* 0x98C */ f32 cam_max;            /* upper limit of the camera offsets of BattleState.cam (fn_800B8DD8) */
} ArenaDef;                             /* size 0x990 */
GAME_STATIC_ASSERT(assert_sizeof_ArenaDef, sizeof(ArenaDef) == 0x990);

/*
 * Model slot API (src/game/model.c, the whole unit, 0x80094F68-0x8009C110). Every function
 * takes the slot index first and returns 0 (or -1 / NULL for getters) when the
 * slot is out of range or empty; the setters also fail while the model is not
 * loaded yet (state < 0).
 */

/* Camera of the archive */
s32 fn_80094F68(s32 slot);                                     /* remove its camera animation, 1 = ok */
HSD_CObj* fn_80094FF8(s32 slot);                               /* the archive's camera or NULL */
HSD_CObj* fn_80095060(s32 slot, s32 set, f32 frame, f32 rate); /* load the camera if needed, start camera animation `set` (0..8) */

/* Pobj culling flags: up to 0x100 pobjs of the tree in traversal order, selected by a 32 byte mask */
s32 fn_8009514C(HSD_JObj* jobj, u8* mask, s32* index, void (*cb)(s32, HSD_PObj*)); /* calls cb(index, pobj) for each selected pobj */
void fn_800952CC(s32 index, HSD_PObj* pobj); /* copy flag bits 0..1 to 14..15 */
void fn_80095318(s32 index, HSD_PObj* pobj); /* copy flag bits 14..15 back to 0..1 */
void fn_80095364(s32 index, HSD_PObj* pobj); /* HSD_PObjSetFlags(pobj, 0xC000) */
s32 fn_80095398(s32 slot, u8* mask, s32 set_flags); /* run fn_800952CC (or fn_80095364 when set_flags) over the model */
s32 fn_80095478(s32 slot, u8* out);                 /* copy the mask to out (32 bytes), returns whether a mask is set */
void fn_80095500(void* dst, void* src, u32 size);   /* byte copy */
s32 fn_80095584(s32 slot, u8* mask);                /* store the mask (NULL clears it) */

/* Joints and per-model values */
s32 fn_8009562C(s32 slot, s32 index, Vec* out);       /* world translation of joint `index` */
HSD_JObj* fn_80095694(s32 slot, s32 index);           /* joint number `index` in traversal order */
s32 fn_8009575C(s32 slot, s32 index, Vec* out);       /* attachment point 0..15 (valid when bit 0x8000 of attach_joint[i] is set) */
s32 fn_80095844(s32 slot, s32 index, s32 value);      /* ModelSlot.attach_joint[index] = value (0..0x7FFE) */
s32 fn_8009590C(s32 slot, s32 blend, GXColor* color); /* blend_b (0..4) and color_b, NULL = black */
s32 fn_80095988(s32 slot, u8 alpha);                  /* color_a.a */
s32 fn_800959CC(s32 slot);                            /* color_a.a, -1 on error */
s32 fn_80095A0C(s32 slot, s32 blend, GXColor* color); /* blend_a (0..3) and color_a, NULL = 0x80808080 */
s32 fn_80095A88(s32 slot, Vec* scale);                /* xform.scale, NULL = 1.0 */
s32 fn_80095B0C(s32 slot, Vec* v);                    /* xform.unkC0, NULL = 0 */
s32 fn_80095B90(s32 slot, Vec* rot);                  /* xform.rot (radians), NULL = 0 */
s32 fn_80095C14(s32 slot, Vec* out);                  /* xform.rot */
s32 fn_80095C74(s32 slot, Vec* pos);                  /* xform.pos, NULL = 0 */
s32 fn_80095CF8(s32 slot, Vec* out);                  /* bounds centre (center), fails unless bounds_valid */
s32 fn_80095D6C(s32 slot, Vec* out);                  /* xform.pos */
f32 fn_80095DCC(s32 slot);                            /* radius from the static model size and scale (>= 1.0), -1.0 on error */
f32 fn_80095ED0(s32 slot);                            /* radius from the recorded bounds when valid, else fn_80095DCC */
s32 fn_80096068(s32 slot, Vec* out);                  /* out[0] = min, out[1] = max corner from centre and static size */
s32 fn_800961AC(s32 slot, Vec* out);                  /* recorded corners (bounds) when valid, else fn_80096068 */
s32 fn_80096254(s32 slot, ModelXform* out);           /* copy of xform */

/* Animation: channel 0 is the running animation, channel 1 the one being faded out */
s32 fn_800962FC(s32 slot, s32 channel, f32 frame); /* set the frame, clamped to 0..length */
s32 fn_80096418(s32 slot, f32 frame);              /* channel 0 */
f32 fn_8009643C(s32 slot, s32 channel);            /* current frame, -1.0 when the channel is empty */
f32 fn_800964C4(s32 slot);                         /* channel 0 */
s32 fn_800964E8(s32 slot, s32 set);                /* frame count of animation set (set < 0: the current set), -1 on error */
s32 fn_80096578(s32 slot, s32 channel, f32 speed); /* per tick speed (negative = 0.5) */
s32 fn_8009660C(s32 slot, f32 speed);              /* channel 0 */
s32 fn_80096630(s32 slot, s32 dir);                /* ModelAnim.dir (1 forward, -1 backward, 0 stop at the ends) */
s32 fn_80096674(s32 slot);                         /* dir, -1 on error */
s32 fn_800966B8(s32 slot, s32 set);                /* play animation set at once (no fade) */
s32 fn_80096804(s32 slot, s32 duration);           /* swap channels, fade over `duration` frames */
s32 fn_80096978(s32 slot);                         /* fn_80096804 with 10 frames */
s32 fn_8009699C(s32 slot, s32 set, s32 duration);  /* cross fade to animation set */
s32 fn_80096B14(s32 slot, s32 set);                /* 10 frames */
s32 fn_80096B38(s32 slot, s32 set);                /* default set to return to when an animation ends */
s32 fn_80096BD8(s32 slot, s32 channel);            /* animation set of channel 0..2, -1 on error */
s32 fn_80096C38(s32 slot);                         /* channel 0 */
s32 fn_80096C5C(ModelAnim* anim);                  /* reset to the idle state (set 0, speed 0.5, fade 10) */

/* Flags, 1 = ok (setters take on != 0) */
s32 fn_80096CCC(s32 slot, s32 on); /* paused */
s32 fn_80096D20(s32 slot, s32 on); /* fog */
s32 fn_80096D74(s32 slot, s32 on); /* shadow_pass */
s32 fn_80096DC8(s32 slot);         /* user_flag */
s32 fn_80096E18(s32 slot, s32 on); /* user_flag */
s32 fn_80096E6C(s32 slot, s32 on); /* blob_shadow */
s32 fn_80096EC0(s32 slot, s32 on); /* cull: model takes part in the visibility test */
s32 fn_80096F14(s32 slot, s32 on); /* track_bounds */
s32 fn_80096F68(s32 slot);         /* visible */
s32 fn_80096FB8(s32 slot, s32 on); /* visible */
s32 fn_8009700C(s32 slot);         /* loaded, not loading and visible */
s32 fn_80097080(s32 slot);         /* loading */
s32 fn_800970D0(s32 slot);         /* loaded (state >= 0) */

/* Visibility and afterimages */
s32 fn_80097118(s32 slot, Vec* offset, Mtx view, f32 scale); /* sphere test of the model against the near/far planes and the 640x480 screen */
void fn_80097338(s32 slot); /* draw and age the afterimages of `slot` (< 0: all with flag10), then flush */
s32 fn_80097550(s32 slot, u16 life, s32 blend, GXColor* color_from, GXColor* color_to, u8* mask, s32 flag); /* start an afterimage */
void fn_8009784C(void);       /* fn_80098C0C */
void* fn_8009786C(s32 index); /* fn_8009F4EC */
void* fn_8009788C(s32 slot, ModelAnim* anim, ModelXform* xform, s32 blend_b, GXColor* color_b, u8* mask, void (*cb)(void),
                  void (*cb2)(void), s32 flag); /* draw one model now */
void* fn_80097990(s32 slot, s32 flag);
s32 fn_800979D0(s32 slot);     /* ground blob shadow under the model (32 step triangle fan in the XZ plane) */

/* Animation blending and playback */
s32 fn_80097C08(ModelSlot* m, s32 set);                   /* set 3/4 fall back to 1/0 when the model lacks them */
void fn_80097C80(HSD_JObj* a, HSD_JObj* b, f32 wa, f32 wb); /* a = a * wa + b * wb over the whole joint tree */
f32 fn_80098058(f32 a, f32 wa, f32 b, f32 wb);             /* the same for an angle in radians, taking the short way round */
f32 fn_80098124(f32 a, f32 wa, f32 b, f32 wb);             /* a * wa + b * wb */
s32 fn_80098130(ModelSlot* m);                             /* HSD_JObjAnimAll(m->jobj), returns 1 */
void fn_80098158(HSD_Type type, void* obj, f32 rewind, f32 end, f32 frame, f32 rate); /* set rewind/end/current frame and rate of every AObj (args < 0 are skipped) */
void fn_800981B0(ModelSlot* m, f32 rewind, f32 end, f32 frame, f32 rate); /* on the joint tree */
void fn_800981DC(HSD_AObj* aobj, f32* args);               /* per AObj callback of fn_80098158 */
void fn_80098298(HSD_Type type, void* obj, f32 rate);      /* HSD_AObjSetRate on every AObj */
void fn_800982DC(ModelSlot* m, f32 rate);                  /* on the joint tree */
s32 fn_80098308(HSD_JObj* jobj, SceneData* scene_data, s32 set, f32 frame, f32 rate); /* attach set `set` of every model set to the joint tree and start it */
s32 fn_80098520(HSD_CObj* cobj, SceneData* scene_data, s32 set, f32 frame, f32 rate); /* the same for the camera */
s32 fn_80098618(ModelSlot* m, s32 set, f32 frame, f32 rate); /* switch the model to animation set (restarts it unless it is current) */
void fn_800986C0(ModelSlot* m, ModelAnim* a, s32 advance);   /* per tick animation update, step scaled by retraces per frame */
void fn_80098C0C(void);                                      /* clear lbl_801BA9AC */

/*
 * Draw path. lbl_801BA9AC is set while the colour/blend pass has
 * captured the frame (fn_8009903C starts it when EFB copy texture 1 exists,
 * fn_80098C0C ends it).
 */
void fn_80098C28(s32 restore);                     /* full-screen quad with Z texture (clears the captured pass), restore = also restore the GX state around it */
void fn_80098D90(s32 blend_a, GXColor* color_a, s32 blend_b, GXColor* color_b, void (*cb2)(void), Vec* center); /* composite the pass over the frame */
void fn_80098F84(void (*cb)(void), s32 keep);      /* copy the EFB to texture 1 (and 2 unless keep), then call cb */
s32 fn_8009903C(void);                             /* 1 when the capture pass is (now) active */
void fn_80099090(s32 depth, HSD_JObj* jobj);       /* grow the lbl_801BA9B0 bounds box by the joint's world position */
void fn_80099190(HSD_JObj* jobj, s32 on);          /* set or clear RENDER_SHADOW on every mobj of the tree */
HSD_JObj* fn_8009A39C(HSD_JObj* jobj, s32 index, s32* counter, void (*cb)(s32, HSD_JObj*)); /* joint number `index` of the tree (cb on each joint when index == -1) */
void fn_8009A4C4(HSD_ShapeAnimJoint* joint, f32* max); /* raise *max to the longest end frame of a shape animation tree */
void fn_8009A59C(HSD_MatAnimJoint* joint, f32* max);   /* the same for a material animation tree (material, texture, render animations) */
void fn_8009A758(HSD_AnimJoint* joint, f32* max);      /* the same for a joint animation tree */
void fn_8009A7E8(HSD_Joint* joint);                    /* give every material of the (still unlinked) joint tree a pixel engine descriptor (default table lbl_8018AF4C) */
void fn_8009A924(HSD_JObj* jobj, struct _HSD_TObjDesc* desc);  /* add a TObj made from desc to every material of the tree (after recompiling its TEV) */
void fn_8009AD58(void);                                /* class init of "custom_hsd_mobj1" (HSD_MObjInfo lbl_8018AEF4): make_texp = fn_8009AA04 */
void fn_8009AE0C(void);                                /* class init of "custom_hsd_mobj0" (lbl_8018AEA0): load = fn_8009ADB4 */
HSD_JObj* fn_8009AE68(SceneData* scene_data);            /* build the joint tree of the archive (mobj1 class while a slot is being built) */
HSD_CObj* fn_8009AF34(SceneData* scene_data);            /* load the archive's camera, NULL if it has none */
s32 fn_8009AF68(ModelSlot* m, u32* file, u32 size);      /* parse the archive in file: scene data, animation lengths, joint tree */
void fn_8009BD44(ModelSlot* m);                         /* reset a slot's state for a freshly parsed archive */
s32 fn_8009BE24(s32 slot);                              /* create slot `slot` (0..0x27), 1 = created */
s32 fn_8009BFD0(void);                                  /* clear the slot table and mark all afterimages free */
s32 fn_8009927C(ModelSlot* m, ModelAnim* anim, ModelXform* xform, s32 blend_a, GXColor* color_a, s32 blend_b, GXColor* color_b,
                u8* mask, void (*cb)(void), void (*cb2)(void), s32 center, s32 keep); /* draw one model now; 1 = drawn (or nothing to do), 0 = pass unavailable */
void fn_800996B8(uintptr_t req);                   /* GfxCmd callback: replay the queued ModelDrawReq (as uintptr_t) and free it */
s32 fn_800997A4(ModelDrawReq* req, s32 sorted, Vec* pos); /* queue a copy of req (sorted by the depth of pos), 0 on allocation failure */
s32 fn_80099958(s32 slot, ModelAnim* anim, ModelXform* xform, s32 blend_a, GXColor* color_a, s32 blend_b, GXColor* color_b,
                u8* mask, void (*cb)(void), void (*cb2)(void), s32 sorted, Vec* pos); /* queue a draw of the model for the ordering table */

/* Slot management and loading */
s32 fn_8009A2DC(ModelSlot* m);                          /* drop everything the slot holds (archive buffer, camera, lights, joint tree), 1 = it had been loaded */
s32 fn_8009BC54(s32 slot, s32 model_id);                /* empty the slot and record model_id as the model it is meant to hold */
s32 fn_80099D64(s32 slot, s32 sorted);                  /* fn_80099958 with default arguments */
s32 fn_80099DB4(s32 slot);                              /* per frame update: pose, animation step, bounds, attachment points */
s32 fn_8009A25C(s32 slot);                              /* index of the slot's model id in the card-number table, -1 = none */
s32 fn_8009A29C(s32 slot);                              /* the slot's model id, -1 = none */
void fn_8009B20C(struct DvdRequest* req, int ok);       /* read callback of fn_8009B2C8: parse the archive, mark the slot loaded */
s32 fn_8009B2C8(s32 slot, char* path, void* dest, s32 size, s32 offset); /* start loading an archive into the slot */
void fn_8009B610(struct DvdRequest* req, int ok);       /* read callback of fn_8009B7FC: split the scene archive into slots 0x14..0x27 */
s32 fn_8009B414(s32 slot, s32 model_id);                /* load model `model_id` (< 0: the slot's own) into the slot */
s32 fn_8009B7FC(s32 category, s32 index, s32 force);    /* load the scenery of an arena (0) or stage (1) into slots 0x14..0x27 */

#endif /* GAME_MODEL_H */
