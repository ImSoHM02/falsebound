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
#include <game/scene_def.h>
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
 * the table at 0x8018AF48), 0x14..0x27 the other (1). scene_exit releases the
 * second group when a scene is left (model_empty(slot + 0x14, 0x270F)). The map
 * scene uses slots 0..0x1D for units, 0x1E.. for bases/nodes and 0x27 for the
 * cursor model.
 */
#define MODEL_SLOT_COUNT 0x28
/* Slots with a known job: the scene's 20 scenery models (placement i in slot MODEL_SLOT_SCENERY + i) and, among them,
   the map's sky / clock model (placement 9), its 8 base models (placements 10-17) and the pointer, the glove piece of
   placement 19 (the map's pointer and the battle's pointing hand). */
#define MODEL_SLOT_SCENERY 0x14
#define MODEL_SLOT_MAP_SKY 0x1D
#define MODEL_SLOT_MAP_BASES 0x1E
#define MODEL_SLOT_POINTER 0x27

/* One set of the "scene_data" public symbol of a model archive: joint tree plus its animation lists. */
typedef struct ModelSetDesc {
    /* 0x00 */ HSD_Joint* joint;
    /* 0x04 */ HSD_AnimJoint** anim DAT_TERMINATED(0);           /* NULL terminated, one per animation set */
    /* 0x08 */ HSD_MatAnimJoint** matanim DAT_TERMINATED(0);
    /* 0x0C */ HSD_ShapeAnimJoint** shapeanim DAT_TERMINATED(0);
} ModelSetDesc;

/* The camera set of a model archive: the camera description and its animation sets. */
typedef struct SceneCamera {
    /* 0x00 */ HSD_CObjDesc* cobj;      /* loaded by model_load_camera */
    /* 0x04 */ HSD_CameraAnim** anim DAT_TERMINATED(0);   /* NULL terminated, one per animation set
                                                             (model_attach_cam_anim) */
} SceneCamera;

/*
 * One light set of the archive: the light descriptions (a chain) and an animation list. Archive-resident (DAT_*
 * annotations). Nothing in the game reads it; the PC build's archive loader converts it for completeness. 83 of the
 * 1,277 light sets on the disc have an animation list, whose type has not been worked out. No code reads the light sets
 * at all (every light is built in RAM; handbook 2.5).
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
 * declared so that the archive loader of the PC build can account for every relocation (docs/game-structs.md 4.16).
 * Archive-resident: the struct is 0x10 bytes in the file (a file image).
 */
typedef struct SceneData {
    /* 0x00 */ ModelSetDesc** models DAT_TERMINATED(0); /* NULL terminated, one entry per joint tree set */
    /* 0x04 */ SceneCamera* camera;   /* NULL when the archive has no camera */
    /* 0x08 */ SceneLightSet** lights DAT_TERMINATED(0); /* NULL terminated array of light sets */
    /* 0x0C */ SceneFogSet* fog;      /* NULL when the archive has no fog */
} SceneData;

/* Playback state of one animation channel of a model (two per slot). */
typedef struct ModelAnimChan {
    /* 0x0 */ f32 speed;  /* frames per step, initialised to 0.5 (model_anim_init, model_set_speed) */
    /* 0x4 */ f32 frame;  /* current frame, clamped to 0..anim_length[set] by model_set_frame */
    /* 0x8 */ f32 weight; /* blend weight: 1.0 for channel 0 after a switch, 1 - weight for channel 1
                             (model_cross_fade) */
} ModelAnimChan;

/*
 * Animation state of a model, 0x20 bytes at ModelSlot+0x88. Channel 0 is the
 * running animation, channel 1 the one being faded out (model_swap_anim swaps them,
 * model_cross_fade starts a cross fade).
 */
typedef struct ModelAnim {
    /* 0x00 */ ModelAnimChan chan[2];
    /* 0x18 */ s8 set[3];  /* animation set per channel (-1 = none); [2] is the default set (model_set_default_set) */
    /* 0x1B */ s8 dir;     /* 1 = forward (default), -1 = start at the last frame (model_play_anim) */
    /* 0x1C */ u8 fade_len; /* cross fade length in frames, default 10 */
    /* 0x1D */ u8 fade_pos;
    /* 0x1E */ u8 hold_frames; /* set 7: frames the animation has been held at frame 10 (held up to 15 frames,
                                  model_tick_anim), reset when a set starts */
    /* 0x1F */ u8 pad1F;
} ModelAnim;                /* size 0x20 */

/* Position, rotation (radians), an unknown vector and scale of a model, one block at ModelSlot+0xA8. */
typedef struct ModelXform {
    /* 0x00 */ Vec pos;   /* model_set_pos */
    /* 0x0C */ Vec rot;   /* model_set_rot */
    /* 0x18 */ Vec unkC0; /* model_set_unk_c0 */
    /* 0x24 */ Vec scale; /* model_set_scale, default 1.0 */
} ModelXform;             /* size 0x30, read as a whole by model_get_xform */

/*
 * One model instance, 0x214 bytes, allocated by model_create (HSD_MemAlloc) and
 * stored in the pointer table at 0x801BBBC8 (40 entries, NULL = free).
 * Model files come from Model/MONSTER.MRG, Model/BATTLE%02d.MRG, Model/LOCAL%02d.MRG
 * and Model/SCENE.MRG, loaded asynchronously. The meaning of the bytes not used by the
 * accessors (model_set_scale..model_is_in_view) is unknown.
 */
typedef struct ModelSlot {
    /* 0x000 */ u32* file;               /* loaded archive buffer, word 0 = size */
    /* 0x004 */ HSD_Archive archive;     /* filled by HSD_ArchiveParse */
    /* 0x048 */ SceneData* scene_data;       /* HSD_ArchiveGetPublicAddress(archive, "scene_data") */
    /* 0x04C */ HSD_CObj* cobj;          /* camera of the archive, if any (model_get_cobj) */
    /* 0x050 */ HSD_LObj* lobj;          /* lights of the archive, removed with HSD_LObjRemoveAll by
                                            model_release_resources */
    /* 0x054 */ HSD_JObj* jobj;          /* root joint tree built by model_build_joints */
    /* 0x058 */ u32 anim_length[9];      /* longest frame count of animation set i (model_parse_archive) */
    /* 0x07C */ s32 joint_count;         /* number of joints; bound of the joint index (model_get_joint), -1 after
                                            model_reset_state */
    /* 0x080 */ s32 pobj_count;          /* pobjs counted in the joint tree by model_parse_archive (it also copies their
                                            culling flags), -1 after model_reset_state */
    /* 0x084 */ s8 cur_set;              /* animation set the joint tree currently has attached (model_select_anim), -1
                                            = none */
    /* 0x085 */ u8 pad85[3];
    /* 0x088 */ ModelAnim anim;          /* initialised by model_anim_init */
    /* 0x0A8 */ ModelXform xform;
    /* 0x0D8 */ u8 mask[0x20];           /* culling mask of the pobjs (bit per pobj, 0x100 of them), valid when has_mask
                                            (model_get_pobj_mask/model_set_pobj_mask) */
    /* 0x0F8 */ u16 attach_joint[16];    /* attachment point i: joint index in the low 15 bits (0x7FFF = none, set by
                                            model_set_attach_joint), bit 0x8000 = the joint exists (model_update) */
    /* 0x118 */ Vec attach_pos[16];      /* world position of the joint of attachment point i, refreshed by model_update
                                            (model_get_attach_pos) */
    /* 0x1D8 */ Vec center;              /* world position of joint 1 (the model's centre), valid when bounds_valid
                                            (model_get_center) */
    /* 0x1E4 */ Vec bounds[2];           /* min and max corner of all joint positions, recorded when track_bounds
                                            (model_get_bounds_recorded) */
    /* 0x1FC */ GXColor color_a;         /* default 0x80808080 (model_set_color_a), alpha at +0x1FF (model_set_alpha) */
    /* 0x200 */ GXColor color_b;         /* default 0 (model_set_color_b) */
    /* 0x204 */ GXColor color_b_cur;     /* color_b last pushed to the MObjs (compared and copied by model_draw) */
    /* 0x208 */ s16 state;               /* the slot's own index in g_model_slots (passed on by model_draw), < 0 = slot
                                            unused / model not loaded */
    /* 0x20A */ s16 category;            /* 0 or 1, from the table at 0x8018AF48 */
    /* 0x20C */ s16 model_id;            /* MODEL_ID_NONE when empty */
    /* 0x20E */ s16 model_index;         /* index of model_id in the card-number table (monster_from_card_number) */
    /*
     * Flag bits 0x210..0x213 (roles recovered from the functions that set and test them; names of bits never used keep
     * their byte and mask). The first declared member takes the most significant bits (CodeWarrior). The halfword at
     * 0x210 is one u16 bit field group. CodeWarrior narrows the access of a field that sits inside one byte to a byte
     * access (blend_a, loading, ...). It uses a halfword access only for blend_b_cur, which straddles the two bytes. u8
     * fields after a u16 field would start a new storage unit at 0x212; the byte group below relies on that.
     */
    /* 0x210 */ u16 blend_a : 3;        /* mode set by model_set_color_a (0..3) */
                u16 blend_b : 3;        /* mode set by model_set_color_b (0..4) */
                u16 blend_b_cur : 3;    /* spans both bytes: blend_b last pushed to the MObjs, 4 after model_reset_state
                                           (accessed as a halfword) */
                u16 owns_file : 1;        /* 0x40: the archive buffer was allocated by the loader (model_request_load),
                                             freed by model_release_resources */
                u16 released : 1;       /* 0x20: slot emptied by model_empty (model id recorded, nothing loaded),
                                           cleared when a load starts */
                u16 loading : 1;        /* 0x10: archive not ready yet */
                u16 visible : 1;        /* 0x08 (model_set_visible) */
                u16 track_bounds : 1;   /* 0x04: model_update records the bounds corners (bounds) every update */
                u16 cull : 1;           /* 0x02: model takes part in the visibility test (model_is_in_view) */
                u16 blob_shadow : 1;    /* 0x01: draws the ground blob shadow (model_blob_shadow) */
    /* 0x212 */ u8 user_flag : 1;         /* 0x80: shadow caster, set by battle.c and read by light_shadow_prepass
                                             (light.c); this unit only clears and stores it */
                u8 shadow_pass : 1;     /* 0x40: marks the mobjs RENDER_SHADOW while the shadow pass is active
                                           (model_draw) */
                u8 fog : 1;             /* 0x20: the draw runs between fog_apply and fog_disable (fog) */
                u8 paused : 1;          /* 0x10: model_update does not step the animation */
                u8 has_mask : 1;        /* 0x08: mask holds a pobj culling mask */
                u8 no_anim : 1;         /* 0x04: the archive has no animation (model_parse_archive clears it when set 0
                                           exists) */
                u8 pose_overridden : 1; /* 0x02: a draw request posed the model with its own animation, restored by
                                           model_update */
                u8 stepping : 1;        /* 0x01: passed as `advance` to model_tick_anim; clear after a reset, set once a
                                           forward step ran */
    /* 0x213 */ u8 bounds_dirty : 1;          /* 0x80: pose changed, bounds and attachment points must be recomputed
                                                 (model_update) */
                u8 bounds_valid : 1;     /* 0x40: center is valid (cleared by model_reset_state and when the model has
                                            no scale) */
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
 * Temporary "afterimage" of a model (model_spawn_afterimage starts one, model_draw_afterimages draws
 * and ages all of them), 0x90 bytes, 32 of them at 0x801BA9C8 (.bss, 0x1200
 * bytes). It holds a snapshot of the slot's animation state, transform and
 * bounds centre plus two colours that are blended over its lifetime.
 */
typedef struct ModelAux {
    /* 0x00 */ ModelAnim anim;       /* copy of ModelSlot.anim */
    /* 0x20 */ ModelXform xform;     /* copy of ModelSlot.xform */
    /* 0x50 */ u8 mask[0x20];        /* copy of the pobj mask (mem_copy_bytes), valid when has_mask */
    /* 0x70 */ Vec center;           /* ModelSlot.center when the bounds are valid, else the position */
    /* 0x7C */ GXColor color_from;   /* colour at age 0; default is color_a of the slot with alpha 0x80 */
    /* 0x80 */ GXColor color_to;     /* colour at the end of the life; default is color_a with alpha 0 */
    /* 0x84 */ u16 life;             /* length in frames (at least 1) */
    /* 0x86 */ u16 age;
    /* 0x88 */ s32 slot;             /* model slot, -1 = entry free */
    /* 0x8C */ u8 blend : 3;         /* 0xE0 */
               u8 flag10 : 1;        /* 0x10: selects the model_draw_request draw path in model_draw_afterimages */
               u8 has_mask : 1;      /* 0x08 */
               u8 unk8C_07 : 3;
    /* 0x8D */ u8 pad8D[3];
} ModelAux;                          /* size 0x90 */
GAME_STATIC_ASSERT(assert_sizeof_ModelAux, sizeof(ModelAux) == 0x90);
GAME_STATIC_ASSERT(assert_ModelAux_mask, GAME_OFFSETOF(ModelAux, mask) == 0x50);
GAME_STATIC_ASSERT(assert_ModelAux_center, GAME_OFFSETOF(ModelAux, center) == 0x70);
GAME_STATIC_ASSERT(assert_ModelAux_slot, GAME_OFFSETOF(ModelAux, slot) == 0x88);

/*
 * A queued draw request. model_draw_request builds one on its stack. model_draw_queue copies
 * it into a game_alloc block and queues it as a type-8 GfxCmd. model_draw_queued_cb
 * replays it through model_draw and frees it. It holds everything
 * model_draw takes; the has_* bits say which optional argument was given.
 */
typedef struct ModelDrawReq {
    /* 0x00 */ ModelAnim anim;     /* valid when has_anim */
    /* 0x20 */ ModelXform xform;
    /* 0x50 */ u8 mask[0x20];      /* valid when has_mask */
    /* 0x70 */ GXColor color_a;    /* valid when has_color_a */
    /* 0x74 */ GXColor color_b;    /* valid when has_color_b */
    /* 0x78 */ void (*cb)(void);   /* called after the draw (passed to model_pass_capture) */
    /* 0x7C */ void (*cb2)(void);  /* called before the draw (passed to model_pass_composite) */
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
 * The 32 model afterimages at 0x801BA9C8 (.bss, 0x1200 bytes).
 */
extern ModelAux g_model_afterimages[MODEL_AUX_COUNT];

/*
 * The 40 model slots at 0x801BBBC8 (.bss, 0xA0 bytes), NULL = free.
 */
extern ModelSlot* g_model_slots[MODEL_SLOT_COUNT];

/*
 * Camera slot, 0x6C bytes, two of them at 0x801BA8B4: [0] the 3D scene camera
 * (frustum projection), [1] the orthographic HUD camera. The first 0x40 bytes
 * are a private copy of an HSD_CObjDesc. It is built from a const template in
 * .rodata by cam_init_3d_slot for [0] and cam_init_hud_slot for [1]. The eye
 * and interest WObj descriptors that the copy points to follow it (+0x18 and +0x1C).
 * cam_select(n) selects slot n and makes its camera current (returns 0 if none).
 */
typedef struct CamSlot {
    /* 0x00 */ HSD_CObjDesc cobj_desc;
    /* 0x40 */ HSD_WObjDesc eye_wobj_desc;      /* class name, x, y, z, robj */
    /* 0x54 */ HSD_WObjDesc interest_wobj_desc;
    /* 0x68 */ struct HSD_CObj* cobj;
} CamSlot;                                      /* size 0x6C */
GAME_STATIC_ASSERT(assert_sizeof_CamSlot, sizeof(CamSlot) == 0x6C);

/* ModelPlacement, StageDef and ArenaDef (the static stage and arena tables) are in game/scene_def.h. */

/*
 * Model slot API (src/game/model.c, the whole unit, 0x80094F68-0x8009C110). Every function
 * takes the slot index first and returns 0 (or -1 / NULL for getters) when the
 * slot is out of range or empty. The setters also fail while the model is not
 * loaded yet (state < 0).
 */

/* Camera of the archive */
s32 model_stop_cam_anim(s32 slot);                                     /* remove its camera animation, 1 = ok */
HSD_CObj* model_get_cobj(s32 slot);                               /* the archive's camera or NULL */
/* load the camera if needed, start camera animation `set` (0..8) */
HSD_CObj* model_start_cam_anim(s32 slot, s32 set, f32 frame, f32 rate);

/* Pobj culling flags: up to 0x100 pobjs of the tree in traversal order, selected by a 32 byte mask */
/* calls cb(index, pobj) for each selected pobj */
s32 model_for_each_pobj(HSD_JObj* jobj, u8* mask, s32* index, void (*cb)(s32, HSD_PObj*));
void model_pobj_save_cull(s32 index, HSD_PObj* pobj); /* copy flag bits 0..1 to 14..15 */
void model_pobj_restore_cull(s32 index, HSD_PObj* pobj); /* copy flag bits 14..15 back to 0..1 */
void model_pobj_set_saved_cull(s32 index, HSD_PObj* pobj); /* HSD_PObjSetFlags(pobj, 0xC000) */
/* run model_pobj_save_cull (or model_pobj_set_saved_cull when set_flags) over the model */
s32 model_set_cull_flags(s32 slot, u8* mask, s32 set_flags);
/* copy the mask to out (32 bytes), returns whether a mask is set */
s32 model_get_pobj_mask(s32 slot, u8* out);
void mem_copy_bytes(void* dst, void* src, u32 size);   /* byte copy */
s32 model_set_pobj_mask(s32 slot, u8* mask);                /* store the mask (NULL clears it) */

/* Joints and per-model values */
s32 model_get_joint_pos(s32 slot, s32 index, Vec* out);       /* world translation of joint `index` */
HSD_JObj* model_get_joint(s32 slot, s32 index);           /* joint number `index` in traversal order */
/* attachment point 0..15 (valid when bit 0x8000 of attach_joint[i] is set) */
s32 model_get_attach_pos(s32 slot, s32 index, Vec* out);
s32 model_set_attach_joint(s32 slot, s32 index, s32 value);      /* ModelSlot.attach_joint[index] = value (0..0x7FFE) */
s32 model_set_color_b(s32 slot, s32 blend, GXColor* color); /* blend_b (0..4) and color_b, NULL = black */
s32 model_set_alpha(s32 slot, u8 alpha);                  /* color_a.a */
s32 model_get_alpha(s32 slot);                            /* color_a.a, -1 on error */
s32 model_set_color_a(s32 slot, s32 blend, GXColor* color); /* blend_a (0..3) and color_a, NULL = 0x80808080 */
s32 model_set_scale(s32 slot, Vec* scale);                /* xform.scale, NULL = 1.0 */
s32 model_set_unk_c0(s32 slot, Vec* v);                    /* xform.unkC0, NULL = 0 */
s32 model_set_rot(s32 slot, Vec* rot);                  /* xform.rot (radians), NULL = 0 */
s32 model_get_rot(s32 slot, Vec* out);                  /* xform.rot */
s32 model_set_pos(s32 slot, Vec* pos);                  /* xform.pos, NULL = 0 */
s32 model_get_center(s32 slot, Vec* out);                  /* bounds centre (center), fails unless bounds_valid */
s32 model_get_pos(s32 slot, Vec* out);                  /* xform.pos */
/* radius from the static model size and scale (>= 1.0), -1.0 on error */
f32 model_get_radius(s32 slot);
/* radius from the recorded bounds when valid, else model_get_radius */
f32 model_get_radius_bounds(s32 slot);
/* out[0] = min, out[1] = max corner from centre and static size */
s32 model_get_bounds(s32 slot, Vec* out);
/* recorded corners (bounds) when valid, else model_get_bounds */
s32 model_get_bounds_recorded(s32 slot, Vec* out);
s32 model_get_xform(s32 slot, ModelXform* out);           /* copy of xform */

/* Animation: channel 0 is the running animation, channel 1 the one being faded out */
s32 model_set_frame(s32 slot, s32 channel, f32 frame); /* set the frame, clamped to 0..length */
s32 model_set_frame0(s32 slot, f32 frame);              /* channel 0 */
f32 model_get_frame(s32 slot, s32 channel);            /* current frame, -1.0 when the channel is empty */
f32 model_get_frame0(s32 slot);                         /* channel 0 */
/* frame count of animation set (set < 0: the current set), -1 on error */
s32 model_get_anim_length(s32 slot, s32 set);
s32 model_set_speed(s32 slot, s32 channel, f32 speed); /* per tick speed (negative = 0.5) */
s32 model_set_speed0(s32 slot, f32 speed);              /* channel 0 */
s32 model_set_dir(s32 slot, s32 dir);                /* ModelAnim.dir (1 forward, -1 backward, 0 stop at the ends) */
s32 model_get_dir(s32 slot);                         /* dir, -1 on error */
s32 model_play_anim(s32 slot, s32 set);                /* play animation set at once (no fade) */
s32 model_swap_anim(s32 slot, s32 duration);           /* swap channels, fade over `duration` frames */
s32 model_swap_anim_default(s32 slot);                         /* model_swap_anim with 10 frames */
s32 model_cross_fade(s32 slot, s32 set, s32 duration);  /* cross fade to animation set */
s32 model_play_set(s32 slot, s32 set);                /* 10 frames */
s32 model_set_default_set(s32 slot, s32 set);                /* default set to return to when an animation ends */
s32 model_get_set(s32 slot, s32 channel);            /* animation set of channel 0..2, -1 on error */
s32 model_get_set0(s32 slot);                         /* channel 0 */
s32 model_anim_init(ModelAnim* anim);                  /* reset to the idle state (set 0, speed 0.5, fade 10) */

/* Flags, 1 = ok (setters take on != 0) */
s32 model_set_paused(s32 slot, s32 on); /* paused */
s32 model_set_fog(s32 slot, s32 on); /* fog */
s32 model_set_shadow_pass(s32 slot, s32 on); /* shadow_pass */
s32 model_get_user_flag(s32 slot);         /* user_flag */
s32 model_set_user_flag(s32 slot, s32 on); /* user_flag */
s32 model_set_blob_shadow(s32 slot, s32 on); /* blob_shadow */
s32 model_set_cull(s32 slot, s32 on); /* cull: model takes part in the visibility test */
s32 model_set_track_bounds(s32 slot, s32 on); /* track_bounds */
s32 model_get_visible_flag(s32 slot);         /* visible */
s32 model_set_visible(s32 slot, s32 on); /* visible */
s32 model_is_visible(s32 slot);         /* loaded, not loading and visible */
s32 model_is_loading(s32 slot);         /* loading */
s32 model_is_loaded(s32 slot);         /* loaded (state >= 0) */

/* Visibility and afterimages */
/* sphere test of the model against the near/far planes and the 640x480 screen */
s32 model_is_in_view(s32 slot, Vec* offset, Mtx view, f32 scale);
void model_draw_afterimages(s32 slot); /* draw and age the afterimages of `slot` (< 0: all with flag10), then flush */
/* start an afterimage */
s32 model_spawn_afterimage(s32 slot, u16 life, s32 blend, GXColor* color_from, GXColor* color_to, u8* mask, s32 flag);
void model_capture_end(void);       /* model_pass_end */
void* fx_tex_slot_get(s32 index); /* tex_slot_get */
void* model_capture(s32 slot, ModelAnim* anim, ModelXform* xform, s32 blend_b, GXColor* color_b, u8* mask, void (*cb)(void),
                  void (*cb2)(void), s32 flag); /* draw one model now */
void* model_capture_simple(s32 slot, s32 flag);
s32 model_blob_shadow(s32 slot);     /* ground blob shadow under the model (32 step triangle fan in the XZ plane) */

/* Animation blending and playback */
s32 model_resolve_set(ModelSlot* m, s32 set);                   /* set 3/4 fall back to 1/0 when the model lacks them */
/* a = a * wa + b * wb over the whole joint tree */
void model_jobj_blend_tree(HSD_JObj* a, HSD_JObj* b, f32 wa, f32 wb);
/* the same for an angle in radians, taking the short way round */
f32 model_blend_angle(f32 a, f32 wa, f32 b, f32 wb);
f32 model_lerp2(f32 a, f32 wa, f32 b, f32 wb);             /* a * wa + b * wb */
s32 model_jobj_anim_all(ModelSlot* m);                             /* HSD_JObjAnimAll(m->jobj), returns 1 */
/* set rewind/end/current frame and rate of every AObj (args < 0 are skipped) */
void model_anim_set_frames(HSD_Type type, void* obj, f32 rewind, f32 end, f32 frame, f32 rate);
void model_set_anim_frames(ModelSlot* m, f32 rewind, f32 end, f32 frame, f32 rate); /* on the joint tree */
void model_aobj_set_frames_cb(HSD_AObj* aobj, f32* args);               /* per AObj callback of model_anim_set_frames */
void model_anim_set_rate(HSD_Type type, void* obj, f32 rate);      /* HSD_AObjSetRate on every AObj */
void model_set_anim_rate(ModelSlot* m, f32 rate);                  /* on the joint tree */
/* attach set `set` of every model set to the joint tree and start it */
s32 model_attach_anim(HSD_JObj* jobj, SceneData* scene_data, s32 set, f32 frame, f32 rate);
/* the same for the camera */
s32 model_attach_cam_anim(HSD_CObj* cobj, SceneData* scene_data, s32 set, f32 frame, f32 rate);
/* switch the model to animation set (restarts it unless it is current) */
s32 model_select_anim(ModelSlot* m, s32 set, f32 frame, f32 rate);
/* per tick animation update, step scaled by retraces per frame */
void model_tick_anim(ModelSlot* m, ModelAnim* a, s32 advance);
void model_pass_end(void);                                      /* clear g_model_pass_active */

/*
 * Draw path. g_model_pass_active is set while the colour/blend pass has
 * captured the frame (model_pass_begin starts it when EFB copy texture 1 exists,
 * model_pass_end ends it).
 */
/* full-screen quad with Z texture (clears the captured pass), restore = also restore the GX state around it */
void model_pass_clear_quad(s32 restore);
/* composite the pass over the frame */
void model_pass_composite(s32 blend_a, GXColor* color_a, s32 blend_b, GXColor* color_b, void (*cb2)(void), Vec* center);
/* copy the EFB to texture 1 (and 2 unless keep), then call cb */
void model_pass_capture(void (*cb)(void), s32 keep);
s32 model_pass_begin(void);                             /* 1 when the capture pass is (now) active */
/* grow the g_model_bounds_box bounds box by the joint's world position */
void model_bounds_joint_cb(s32 depth, HSD_JObj* jobj);
void model_set_shadow_flag(HSD_JObj* jobj, s32 on);          /* set or clear RENDER_SHADOW on every mobj of the tree */
/* joint number `index` of the tree (cb on each joint when index == -1) */
HSD_JObj* model_find_joint(HSD_JObj* jobj, s32 index, s32* counter, void (*cb)(s32, HSD_JObj*));
/* raise *max to the longest end frame of a shape animation tree */
void model_shapeanim_length(HSD_ShapeAnimJoint* joint, f32* max);
/* the same for a material animation tree (material, texture, render animations) */
void model_matanim_length(HSD_MatAnimJoint* joint, f32* max);
void model_anim_length(HSD_AnimJoint* joint, f32* max);      /* the same for a joint animation tree */
/* give every material of the (still unlinked) joint tree a pixel engine descriptor (default table
   g_pe_default_table) */
void model_joint_pe_defaults(HSD_Joint* joint);
/* add a TObj made from desc to every material of the tree (after recompiling its TEV) */
void model_retev_tree(HSD_JObj* jobj, struct _HSD_TObjDesc* desc);
/* class init of "custom_hsd_mobj1" (HSD_MObjInfo g_mobj1_info): make_texp = model_mobj1_make_texp */
void model_mobj1_init(void);
/* class init of "custom_hsd_mobj0" (g_mobj0_info): load = model_mobj0_load */
void model_mobj0_init(void);
/* build the joint tree of the archive (mobj1 class while a slot is being built) */
HSD_JObj* model_build_joints(SceneData* scene_data);
HSD_CObj* model_load_camera(SceneData* scene_data);            /* load the archive's camera, NULL if it has none */
/* parse the archive in file: scene data, animation lengths, joint tree */
s32 model_parse_archive(ModelSlot* m, u32* file, u32 size);
void model_reset_state(ModelSlot* m);                         /* reset a slot's state for a freshly parsed archive */
s32 model_create(s32 slot);                              /* create slot `slot` (0..0x27), 1 = created */
s32 model_init_all(void);                                  /* clear the slot table and mark all afterimages free */
s32 model_draw(ModelSlot* m, ModelAnim* anim, ModelXform* xform, s32 blend_a, GXColor* color_a, s32 blend_b, GXColor* color_b,
                /* draw one model now; 1 = drawn (or nothing to do), 0 = pass unavailable */
                u8* mask, void (*cb)(void), void (*cb2)(void), s32 center, s32 keep);
/* GfxCmd callback: replay the queued ModelDrawReq (as uintptr_t) and free it */
void model_draw_queued_cb(uintptr_t req);
/* queue a copy of req (sorted by the depth of pos), 0 on allocation failure */
s32 model_draw_queue(ModelDrawReq* req, s32 sorted, Vec* pos);
s32 model_draw_request(s32 slot, ModelAnim* anim, ModelXform* xform, s32 blend_a, GXColor* color_a, s32 blend_b, GXColor* color_b,
                /* queue a draw of the model for the ordering table */
                u8* mask, void (*cb)(void), void (*cb2)(void), s32 sorted, Vec* pos);

/* Slot management and loading */
/* drop everything the slot holds (archive buffer, camera, lights, joint tree), 1 = it had been loaded */
s32 model_release_resources(ModelSlot* m);
/* empty the slot and record model_id as the model it is meant to hold */
s32 model_empty(s32 slot, s32 model_id);
s32 model_draw_request_default(s32 slot, s32 sorted);                  /* model_draw_request with default arguments */
/* per frame update: pose, animation step, bounds, attachment points */
s32 model_update(s32 slot);
/* index of the slot's model id in the card-number table, -1 = none */
s32 model_get_index(s32 slot);
s32 model_get_id(int slot);                              /* the slot's model id, -1 = none */
/* read callback of model_request_load: parse the archive, mark the slot loaded */
void model_load_done(struct DvdRequest* req, int ok);
/* start loading an archive into the slot */
s32 model_request_load(s32 slot, char* path, void* dest, s32 size, s32 offset);
/* read callback of model_load_scene: split the scene archive into slots 0x14..0x27 */
void model_scene_load_done(struct DvdRequest* req, int ok);
s32 model_load(s32 slot, s32 model_id);                /* load model `model_id` (< 0: the slot's own) into the slot */
/* load the scenery of an arena (0) or stage (1) into slots 0x14..0x27 */
s32 model_load_scene(s32 category, s32 index, s32 force);

#endif /* GAME_MODEL_H */
