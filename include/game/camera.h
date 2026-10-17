/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Camera layer (src/game/camera.c): two camera slots wrapping HSD CObjs (slot 0
 * the 3D scene camera, slot 1 the orthographic HUD camera), a stack that saves
 * and restores the current camera and lights, timed camera moves ("effects")
 * and the model-archive camera animation. Slot arguments are 0 or 1; a
 * negative slot means "the camera in use": the HSD current camera while a
 * camera was pushed, else the model camera while one plays, else the slot
 * chosen by cam_select.
 */
#ifndef GAME_CAMERA_H
#define GAME_CAMERA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <game/model.h>
#include <sysdolphin/baselib/cobj.h>

#define CAM_SLOT_COUNT 2
#define CAM_SLOT_3D 0  /* frustum projection, eye (150, 15, 0), looks at (0, 15, 0) at start-up */
#define CAM_SLOT_HUD 1 /* orthographic 640 x 480 */
#define CAM_STACK_DEPTH 4
#define CAM_EFFECT_COUNT 8
#define CAM_LIGHT_COUNT 8

/* What a timed camera move (CamEffect) drives. */
typedef enum CamEffectMode {
    CAM_FX_EYE = 0,          /* eye position: start .. end */
    CAM_FX_INTEREST = 1,     /* interest (look-at) point: start .. end */
    CAM_FX_EYE_REL = 2,      /* eye = interest - offset, offset: start .. end */
    CAM_FX_INTEREST_REL = 3  /* interest = eye + offset, offset: start .. end */
} CamEffectMode;

/*
 * One timed camera move, 0x20 bytes, eight of them at 0x801B9AF4
 * (g_cam_effects). cam_fx_start starts one, cam_fx_update advances all of them
 * once per frame by the number of retraces the previous frame took
 * (sys_frame_retraces_get), eased with the sine table of fn_800A99F4 (sine ease-out from
 * start to end).
 */
typedef struct CamEffect {
    /* 0x00 */ u8 active : 1;
    /* 0x00 */ u8 paused : 1;   /* skipped by cam_fx_update while set */
    /* 0x00 */ u8 mode : 3;     /* CamEffectMode */
    /* 0x00 */ u8 slot : 3;     /* camera slot 0..1 */
    /* 0x01 */ u8 tag;          /* caller id, matched by cam_fx_cancel / cam_fx_update */
    /* 0x02 */ u16 duration;    /* in retraces, at least 1 */
    /* 0x04 */ u16 elapsed;     /* retraces since the start, clamped to duration */
    /* 0x06 */ u16 pad;
    /* 0x08 */ Vec start;       /* value at elapsed == 0 (sampled when the move starts) */
    /* 0x14 */ Vec end;         /* value at elapsed == duration */
} CamEffect;                    /* size 0x20 */
GAME_STATIC_ASSERT(assert_sizeof_CamEffect, sizeof(CamEffect) == 0x20);
GAME_STATIC_ASSERT(assert_CamEffect_start, GAME_OFFSETOF(CamEffect, start) == 0x08);

/* Saved copy of one light (fn_800A3E1C returns the live one, 0x68 bytes; only the first 0x60 are kept). */
#ifdef TARGET_PC
/*
 * PC: cam_push copies a GameLight (game/light.h) into this record and cam_pop hands the record
 * back to fn_800A3BB0 as a GameLight*, so it must have GameLight's host layout up to `type`. GameLight
 * holds pointers (HSD_LightDesc, HSD_WObjDesc) and is 0xA0 bytes on 64-bit, `type` at 0x88: a 0x5C byte
 * blob read back through GameLight's offsets took `type` from the next record (the low byte of a pointer
 * into the light table, so its value depended on the link layout) and dropped or rebuilt the map's lights.
 * The record keeps the same fields as on the console (everything before `shadow`); port_selftest_lights.c
 * checks the offsets against GameLight and runs a push and pop.
 */
#include <sysdolphin/baselib/lobj.h>
#include <sysdolphin/baselib/wobj.h>
typedef struct CamLightSave {
    HSD_LightDesc desc;
    HSD_WObjDesc position;
    HSD_WObjDesc interest;
    union {
        HSD_LightPointDesc point;
        HSD_LightSpotDesc spot;
        HSD_LightAttn attn;
    } u;
    u8 type; /* 0 = slot unused */
} CamLightSave;
#else
typedef struct CamLightSave {
    /* 0x00 */ u8 data[0x5C];
    /* 0x5C */ u8 type; /* 0 = slot unused */
    /* 0x5D */ u8 pad[3];
} CamLightSave;         /* size 0x60 */
#endif

/* One level of the camera stack (cam_push pushes, cam_pop pops), 0x330 bytes. */
typedef struct CamSave {
    /* 0x00 */ Vec eye;
    /* 0x0C */ Vec interest;
    /* 0x18 */ Scissor scissor;
    /* 0x20 */ HSD_RectF32 viewport;
    /* 0x30 */ CamLightSave lights[CAM_LIGHT_COUNT];
} CamSave;                    /* size 0x330 */
GAME_STATIC_ASSERT(assert_sizeof_CamSave, sizeof(CamSave) == 0x330);

/* The model-archive camera in use (0..0x27, -1 = none) and the selected slot (-1 = none). */
extern s32 g_cur_model_cam;
extern s32 g_cur_cam_slot;
extern u8 g_cam_stack_depth;
extern CamEffect g_cam_effects[CAM_EFFECT_COUNT];
extern CamSave g_cam_stack[CAM_STACK_DEPTH];
extern CamSlot g_cam_slots[CAM_SLOT_COUNT];

f32 cam_hud_depth(u32 priority);                /* HUD depth for a layer: 0.1 + 16383.899 * clamp(priority / 0xFFFFFFFF, 0, 1) */
int cam_get_billboard_mtx(Mtx out);                     /* rotation matrix that faces the current camera's eye vector; 0 if out is NULL */
int cam_get_eye_angles(Vec* out);                    /* pitch/yaw/0 of the current camera's eye vector; 0 if out is NULL */
void cam_get_projection_mtx44(Mtx44 out);                  /* current GX projection as a Mtx44 */
MtxPtr cam_get_inv_view_mtx_ptr(void);                     /* inverse view matrix of the current HSD camera */
void cam_copy_inv_view_mtx(Mtx out);                    /* copy of the current camera's inverse view matrix */
void cam_cobj_copy_inv_view_mtx(HSD_CObj* cobj, Mtx out);    /* copy of cobj's inverse view matrix */
MtxPtr cam_get_view_mtx_ptr(void);                     /* view matrix of the current HSD camera */
void cam_copy_view_mtx(Mtx out);                    /* copy of the current camera's view matrix */
int cam_copy_slot_view_mtx(s32 slot, Mtx out);           /* copy of a slot camera's view matrix; 0 if no camera */
f32 cam_get_aspect(s32 slot);                    /* aspect ratio of the camera's projection (4/3 when unknown) */
f32 cam_get_focal_length(s32 slot);                    /* focal length in pixels for a 640 x 480 screen (633 when unknown) */
f32 cam_get_eye_distance(s32 slot, Vec* eye_vector);   /* eye distance, optionally also the normalised eye vector */
int cam_stop_model_cam(void);                        /* stop the model camera (g_cur_model_cam = -1); 0 if none */
int cam_is_model_cam_playing(void);                        /* 1 while a model camera is playing */
int cam_update_model_cam(void);                        /* per-frame update of the model camera; returns HSD_CObjSetCurrent's result */
int cam_start_model_cam(s32 model, s32 anim_set, f32 start, f32 rate); /* start the camera of a model slot */
int cam_fx_cancel(s32 slot, s32 tag);           /* cancel matching effects (-1 = any); 1 if one was active */
int cam_fx_update(s32 slot, s32 tag);           /* advance matching effects; 1 if any is active */
CamEffect* cam_fx_find_free(void);                 /* first free effect, NULL when all eight are active */
int cam_fx_start(s32 slot, s8 tag, s32 mode, u16 frames, Vec* target);
void cam_fx_clear_all(void);                       /* deactivate all effects */
int cam_pop(void);                        /* pop the camera stack (restores eye, interest, scissor, viewport, lights) */
int cam_push(Vec* eye, Vec* interest, Scissor* scissor, HSD_RectS16* viewport); /* push the camera stack, then apply the non-NULL overrides */
int cam_set_eye_interest(s32 slot, Vec* eye, Vec* interest); /* set eye and interest, NULL = the slot's start-up value */
int cam_set_interest_rel(s32 slot, Vec* offset);       /* interest = eye + offset */
int cam_set_interest(s32 slot, Vec* interest);     /* set interest, NULL = the slot's start-up value */
int cam_get_interest(s32 slot, Vec* out);          /* get interest */
int cam_set_eye_rel(s32 slot, Vec* offset);       /* eye = interest - offset */
int cam_set_eye(s32 slot, Vec* eye);          /* set eye, NULL = the slot's start-up value */
int cam_get_eye(s32 slot, Vec* out);          /* get eye position */
void cam_end_current(void);                       /* HSD_CObjEndCurrent */
int cam_select(s32 slot);                    /* select a slot and make its camera current */
HSD_CObj* cam_get_cobj(s32 slot);              /* camera for a slot (negative = the one in use) */
CamSlot* cam_get_slot(s32 slot);               /* slot record (negative = the selected one), NULL if out of range */
int cam_init_hud_slot(HSD_WObjDesc* eye, HSD_WObjDesc* interest); /* (re)build slot 1, the HUD camera */
void game_obj_unref(void* obj); /* drop a reference and destroy the HSD object when it was the last (shared with model.c and fog.c) */
void game_obj_destroy(void* obj); /* release and destroy an HSD object through its class methods */
int game_obj_ref_dec(void* obj);   /* drop a reference; returns 1 when it was the last one or the object is not reference counted */
int cam_init_3d_slot(HSD_WObjDesc* eye, HSD_WObjDesc* interest); /* (re)build slot 0, the 3D camera */
int cam_init(void);                        /* camera init: both slots, empty stack, no model camera */

#endif /* GAME_CAMERA_H */
