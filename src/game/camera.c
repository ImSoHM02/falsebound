#include <game/camera.h>

#include <dolphin/gx.h>
#include <math.h>
#include <sysdolphin/baselib/aobj.h>
#include <sysdolphin/baselib/wobj.h>
#include <game/asset_path.h>
#include <game/light.h>
#include <game/math.h>
#include <game/model.h>
#include <game/sin.h>
#include <game/scene.h>

/* Default descriptors; the camera slots are built from copies of these (cam_init and the two slot builders). */
static const HSD_WObjDesc cam_eye_3d = { NULL, { 150.0f, 15.0f, 0.0f }, NULL };
static const HSD_WObjDesc cam_interest_3d = { NULL, { 0.0f, 15.0f, 0.0f }, NULL };
static const HSD_WObjDesc cam_eye_hud = { NULL, { 0.0f, 0.0f, 0.1f }, NULL };
static const HSD_WObjDesc cam_interest_hud = { NULL, { 0.0f, 0.0f, 16384.0f }, NULL };
static const HSD_CameraDescFrustum cam_desc_3d = { NULL, 0, PROJ_FRUSTUM, { 0, 640, 0, 480 }, { 0, 640, 0, 480 },
                                                   NULL, NULL, 0.0f, NULL, 0.1f, 16384.0f, 0.0f, 0.0f, 0.0f, 0.0f };
static const HSD_CameraDescFrustum cam_desc_hud = { NULL, 0, PROJ_ORTHO, { 0, 640, 0, 480 }, { 0, 640, 0, 480 },
                                                    NULL, NULL, 0.0f, NULL, 0.1f, 16384.0f, 240.0f, -240.0f, -320.0f, 320.0f };

/*
 * Three more "up" vectors that nothing in the retail binary reads; their users were dropped by the linker.
 * The compiler keeps unreferenced static const objects, which the original .rodata layout needs.
 */
static const Vec cam_up_a = { 0.0f, 1.0f, 0.0f };
static const Vec cam_up_b = { 0.0f, 1.0f, 0.0f };
static const Vec cam_up_c = { 0.0f, 1.0f, 0.0f };

#define FABS(x) ((x) >= 0.0f ? (x) : -(x))
#define MAXD(a, b) ((a) > (b) ? (a) : (b))
#define MIND(a, b) ((a) < (b) ? (a) : (b))

/* z for a layer: near (0.1) + 16383.899 * priority / 0xFFFFFFFF, so the farthest layer stays just inside far
   (16384). */
f32 cam_hud_depth(u32 priority)
{
    f64 frac = (f64) priority / 4294967295.0;

    return 0.1f + (f32) (16383.899f * MIND(MAXD(frac, 0.0), 1.0));
}

/*
 * Not referenced by the retail binary (the linker dropped it). The float literal pool of the original
 * object contains 16383.899f as a float, which only an unreferenced function can have created here.
 */
f32 cam_dead_depth_unit(f32 z)
{
    return (z - 0.1f) / 16383.899f;
}

/*
 * Only the effect modules (REL files, loaded with OSLink) call cam_get_billboard_mtx, cam_get_eye_angles,
 * cam_get_aspect and cam_get_focal_length, so nothing in main.dol references them. They are kept alive by the
 * force_active list in config/GYFEA4/config.yml (the original link kept them for the RELs' imports).
 */
int cam_get_billboard_mtx(Mtx out)
{
    HSD_CObj* cobj = HSD_CObjGetCurrent();
    Vec eye;

    if (out == NULL) {
        return 0;
    }
    HSD_CObjGetEyeVector(cobj, &eye);
    math_mtx_look_dir(&eye, out);
    return 1;
}

/* Pitch and yaw of the current camera's eye vector (z is 0). Returns 0 when out is NULL. */
int cam_get_eye_angles(Vec* out)
{
    HSD_CObj* cobj = HSD_CObjGetCurrent();
    Vec eye;

    if (out == NULL) {
        return 0;
    }
    HSD_CObjGetEyeVector(cobj, &eye);
    math_dir_to_euler(&eye, out);
    return 1;
}

/* The current GX projection as a Mtx44. */
void cam_get_projection_mtx44(Mtx44 out)
{
    f32* p = (f32*) out;
    f32 proj[7];
    int i = 16;

    while (i--) {
        *p++ = 0.0f;
    }
    GXGetProjectionv(proj);
    switch ((int) proj[0]) {
    case 0:
        out[0][0] = proj[1];
        out[0][2] = proj[2];
        out[1][1] = proj[3];
        out[1][2] = proj[4];
        out[2][2] = proj[5];
        out[2][3] = proj[6];
        out[3][2] = -1.0f;
        break;
    case 1:
        out[0][0] = proj[1];
        out[0][3] = proj[2];
        out[1][1] = proj[3];
        out[1][3] = proj[4];
        out[2][2] = proj[5];
        out[2][3] = proj[6];
        out[3][3] = 1.0f;
        break;
    }
}

/* Inverse view matrix of the current HSD camera. */
MtxPtr cam_get_inv_view_mtx_ptr(void)
{
    return HSD_CObjGetInvViewingMtxPtrDirect(HSD_CObjGetCurrent());
}

/* Copies the current camera's inverse view matrix. */
void cam_copy_inv_view_mtx(Mtx out)
{
    cam_cobj_copy_inv_view_mtx(HSD_CObjGetCurrent(), out);
}

/* Copies a camera's inverse view matrix. */
void cam_cobj_copy_inv_view_mtx(HSD_CObj* cobj, Mtx out)
{
    PSMTXCopy(HSD_CObjGetInvViewingMtxPtr(cobj), out);
}

/* View matrix of the current HSD camera. */
MtxPtr cam_get_view_mtx_ptr(void)
{
    return HSD_CObjGetViewingMtxPtrDirect(HSD_CObjGetCurrent());
}

/* Copies the current camera's view matrix. */
void cam_copy_view_mtx(Mtx out)
{
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), out);
}

/* Copies a slot camera's view matrix. Returns 0 when the slot has no camera. */
int cam_copy_slot_view_mtx(s32 slot, Mtx out)
{
    HSD_CObj* cobj = cam_get_cobj(slot);

    if (cobj == NULL) {
        return 0;
    }
    HSD_CObjGetViewingMtx(cobj, out);
    return 1;
}

/* Aspect ratio of a camera's projection; 4/3 when unknown. */
f32 cam_get_aspect(s32 slot)
{
    HSD_CObj* cobj = cam_get_cobj(slot);
    f32 aspect = 1.3333334f;

    if (cobj == NULL) {
        return aspect;
    }
    switch (cobj->projection_type) {
    case PROJ_FRUSTUM: {
        f32 height = cobj->projection_param.frustum.top - cobj->projection_param.frustum.bottom;
        f32 width = cobj->projection_param.frustum.right - cobj->projection_param.frustum.left;

        aspect = FABS(width) / FABS(height);
        break;
    }
    case PROJ_PERSPECTIVE:
        aspect = cobj->projection_param.perspective.aspect;
        break;
    }
    return aspect;
}

/* Focal length in pixels for a 640 by 480 screen; 633 when unknown. */
f32 cam_get_focal_length(s32 slot)
{
    HSD_CObj* cobj = cam_get_cobj(slot);
    f32 focal = 633.0f;

    if (cobj == NULL) {
        return focal;
    }
    switch (cobj->projection_type) {
    case PROJ_FRUSTUM:
        focal = 0.1f / ((cobj->projection_param.frustum.right - cobj->projection_param.frustum.left) / 640.0f);
        break;
    case PROJ_PERSPECTIVE: {
        f32 half = (3.1415927f * (cobj->projection_param.perspective.fov / 2.0f)) / 180.0f;

        focal = (240.0f * cosf(half)) / sinf(half);
        break;
    }
    }
    return focal;
}

/* Distance from the eye to the interest, and the normalised eye vector when eye_vector is given. */
f32 cam_get_eye_distance(s32 slot, Vec* eye_vector)
{
    HSD_CObj* cobj = cam_get_cobj(slot);

    if (cobj == NULL) {
        return 0.0f;
    }
    if (eye_vector != NULL) {
        HSD_CObjGetEyeVector(cobj, eye_vector);
    }
    return HSD_CObjGetEyeDistance(cobj);
}

/* Stops the model camera. Returns 0 when none was playing. */
int cam_stop_model_cam(void)
{
    if (g_cur_model_cam < 0) {
        return 0;
    }
    model_stop_cam_anim(g_cur_model_cam);
    g_cur_model_cam = -1;
    return 1;
}

/* Whether a model camera is playing. */
int cam_is_model_cam_playing(void)
{
    return g_cur_model_cam >= 0;
}

static inline void cobj_set_viewing_mtx(HSD_CObj* cobj, Mtx mtx)
{
    if (cobj == NULL) {
        __assert("cobj.h", 0x1AA, "cobj");
    }
    cobj->flags |= 0x80000002;
    PSMTXCopy(mtx, cobj->view_mtx);
}

/* Per-frame update of the model camera: steps its animation, follows the model's transform and makes the camera
   current. */
int cam_update_model_cam(void)
{
    HSD_CObj* cobj;
    HSD_AObj* aobj;
    struct {
        Vec pos;
        Vec rot;
        Vec unk;
        Vec scale;
    } xform;
    Mtx model_mtx;
    Mtx view_mtx;
    Vec eye;
    Vec interest;
    Vec up;

    if (g_cur_model_cam < 0) {
        return 0;
    }
    cobj = model_get_cobj(g_cur_model_cam);
    if (cobj != NULL) {
        aobj = cobj->aobj;
        if (aobj == NULL && cobj->eyepos != NULL) {
            aobj = cobj->eyepos->aobj;
        }
        if (aobj == NULL && cobj->interest != NULL) {
            aobj = cobj->interest->aobj;
        }
        if (aobj != NULL) {
            f32 rate = 0.5f * sys_frame_retraces_get();

            if (aobj->curr_frame >= aobj->end_frame) {
                cam_stop_model_cam();
                return 1;
            }
            HSD_ForeachAnim(cobj, COBJ_TYPE, 0xFFFF, HSD_AObjSetRate, 1, rate);
            HSD_CObjAnim(cobj);
        }
        if (HSD_CObjMtxIsDirty(cobj) && model_get_xform(g_cur_model_cam, (ModelXform*) &xform)) {
            math_build_srt(model_mtx, &xform.scale, &xform.rot, NULL);
            HSD_CObjGetEyePosition(cobj, &eye);
            HSD_CObjGetInterest(cobj, &interest);
            HSD_CObjGetUpVector(cobj, &up);
            PSMTXMultVec(model_mtx, &eye, &eye);
            PSMTXMultVec(model_mtx, &interest, &interest);
            PSMTXMultVec(model_mtx, &up, &up);
            PSVECAdd(&eye, &xform.pos, &eye);
            PSVECAdd(&interest, &xform.pos, &interest);
            MTXLookAt(view_mtx, &eye, &up, &interest);
            cobj_set_viewing_mtx(cobj, view_mtx);
        }
        return HSD_CObjSetCurrent(cobj);
    }
    cam_stop_model_cam();
    return 1;
}

/* Starts the camera animation of a model slot. */
int cam_start_model_cam(s32 model, s32 anim_set, f32 start, f32 rate)
{
    if (g_cur_model_cam >= 0) {
        cam_stop_model_cam();
    }
    if (model_start_cam_anim(model, anim_set, start, rate) == NULL) {
        return 0;
    }
    g_cur_model_cam = model;
    return 1;
}

/* Cancels the timed camera moves of a slot and tag (-1: any). Returns 1 when one was active. */
int cam_fx_cancel(s32 slot, s32 tag)
{
    CamEffect* e = g_cam_effects;
    int found = 0;
    int i;

    for (i = 0; i < CAM_EFFECT_COUNT; i++, e++) {
        if (e->active && (slot < 0 || e->slot == slot) && (tag < 0 || e->tag == tag)) {
            found = 1;
            e->active = 0;
        }
    }
    return found;
}

/* Advances the timed camera moves of a slot and tag and applies them. Returns 1 while any is active. */
int cam_fx_update(s32 slot, s32 tag)
{
    CamEffect* e = g_cam_effects;
    int active = 0;
    int i;

    for (i = 0; i < CAM_EFFECT_COUNT; i++, e++) {
        if (e->active && !e->paused && (slot < 0 || e->slot == slot) && (tag < 0 || e->tag == tag)) {
            if (e->elapsed < e->duration) {
                s32 next = e->elapsed + sys_frame_retraces_get();
                s32 value = e->duration;
                f32 ease;

                if (next < value) {
                    value = next;
                }
                e->elapsed = value;
                ease = math_sin((s32) (16384.0f * ((f32) e->elapsed / (f32) e->duration)));
                switch (e->mode) {
                case CAM_FX_EYE:
                case CAM_FX_INTEREST: {
                    Vec point;
                    Vec* s = &e->start;
                    Vec* en = &e->end;

                    point.x = s->x + ease * (en->x - s->x);
                    point.y = s->y + ease * (en->y - s->y);
                    point.z = s->z + ease * (en->z - s->z);
                    if (e->mode == CAM_FX_EYE) {
                        cam_set_eye(0, &point);
                    } else {
                        cam_set_interest(0, &point);
                    }
                    break;
                }
                case CAM_FX_EYE_REL:
                case CAM_FX_INTEREST_REL: {
                    Vec point;
                    Vec* s = &e->start;
                    Vec* en = &e->end;

                    point.x = s->x + ease * (en->x - s->x);
                    point.y = s->y + ease * (en->y - s->y);
                    point.z = s->z + ease * (en->z - s->z);
                    if (e->mode == CAM_FX_EYE_REL) {
                        cam_set_eye_rel(0, &point);
                    } else {
                        cam_set_interest_rel(0, &point);
                    }
                    break;
                }
                }
                active = 1;
            } else {
                e->active = 0;
            }
        }
    }
    return active;
}

/*
 * Not referenced by the retail binary (the linker dropped it); stands in for the original code that
 * created these float literals between cam_fx_update and cam_init_3d_slot.
 */
f32 cam_dead_consts(f32 a)
{
    f32 val = a * 10.0f;

    val = val + 2.0f;
    val = val * 3.0f;
    val = val + 72.0f;
    val = val - 59.0f;
    val = val / 179.0f;
    return val * 0.017453292f;
}

/* First free timed camera move; NULL when all eight run. */
CamEffect* cam_fx_find_free(void)
{
    CamEffect* e = g_cam_effects;
    int i;

    for (i = 0; i < CAM_EFFECT_COUNT; i++, e++) {
        if (!e->active) {
            return e;
        }
    }
    return NULL;
}

/* Starts a timed move of the eye, the interest or their offset towards target over `frames` retraces. The start value
   is always read from camera slot 0. Returns 0 when no move is free. */
int cam_fx_start(s32 slot, s8 tag, s32 mode, u16 frames, Vec* target)
{
    CamEffect* e = cam_fx_find_free();

    if (slot < 0 || slot >= CAM_SLOT_COUNT) {
        return 0;
    }
    if (e == NULL) {
        return 0;
    }
    switch (mode) {
    case CAM_FX_EYE:
        cam_get_eye(0, &e->start);
        e->end = *target;
        break;
    case CAM_FX_INTEREST:
        cam_get_interest(0, &e->start);
        e->end = *target;
        break;
    case CAM_FX_EYE_REL:
    case CAM_FX_INTEREST_REL: {
        Vec eye;
        Vec interest;

        cam_get_eye(0, &eye);
        cam_get_interest(0, &interest);
        PSVECSubtract(&interest, &eye, &e->start);
        e->end = *target;
        break;
    }
    default:
        return 0;
    }
    e->active = 1;
    e->paused = 0;
    e->mode = mode;
    e->slot = slot;
    e->tag = tag;
    e->duration = frames > 1 ? frames : 1;
    e->elapsed = 0;
    return 1;
}

/* Stops every timed camera move. */
void cam_fx_clear_all(void)
{
    CamEffect* e = g_cam_effects;
    int i;

    for (i = 0; i < CAM_EFFECT_COUNT; i++, e++) {
        e->active = 0;
    }
}

/* Pops the camera stack, restoring eye, interest, scissor, viewport and lights. */
int cam_pop(void)
{
    HSD_CObj* cobj = HSD_CObjGetCurrent();
    CamSave* save;
    int i;
    int ok;

    if (cobj == NULL) {
        return 0;
    }
    if (g_cam_stack_depth == 0) {
        return 0;
    }
    g_cam_stack_depth--;
    save = &g_cam_stack[g_cam_stack_depth];
    HSD_CObjSetEyePosition(cobj, &save->eye);
    HSD_CObjSetInterest(cobj, &save->interest);
    HSD_CObjSetScissor(cobj, &save->scissor);
    HSD_CObjSetViewportf(cobj, &save->viewport);
    light_end(-1);
    for (i = 0; i < CAM_LIGHT_COUNT; i++) {
        light_restore(i, (GameLight*) &save->lights[i]);
    }
    light_begin(-1);
    ok = 0;
    if (HSD_CObjSetCurrent(cobj) && light_begin(-1)) {
        ok = 1;
    }
    return ok;
}

/* Pushes the camera stack, then applies the overrides that are not NULL. */
int cam_push(Vec* eye, Vec* interest, Scissor* scissor, HSD_RectS16* viewport)
{
    HSD_CObj* cobj = HSD_CObjGetCurrent();
    CamSave* save;
    int i;
    int ok;

    if (cobj == NULL) {
        return 0;
    }
    if (g_cam_stack_depth >= CAM_STACK_DEPTH) {
        return 0;
    }
    save = &g_cam_stack[g_cam_stack_depth++];
    save->eye = cobj->eyepos->pos;
    save->interest = cobj->interest->pos;
    save->scissor = cobj->scissor;
    save->viewport = cobj->viewport;
    for (i = 0; i < CAM_LIGHT_COUNT; i++) {
        void* light = light_get(i);

        if (light != NULL) {
            save->lights[i] = *(CamLightSave*) light;
        } else {
            save->lights[i].type = 0;
        }
    }
    if (eye != NULL) {
        HSD_CObjSetEyePosition(cobj, eye);
    }
    if (interest != NULL) {
        HSD_CObjSetInterest(cobj, interest);
    }
    if (scissor != NULL) {
        HSD_CObjSetScissor(cobj, scissor);
    }
    if (viewport != NULL) {
        HSD_CObjSetViewport(cobj, viewport);
    }
    ok = 0;
    if (HSD_CObjSetCurrent(cobj) && light_begin(-1)) {
        ok = 1;
    }
    return ok;
}

/* Sets eye and interest; NULL takes the slot's start-up value. */
int cam_set_eye_interest(s32 slot, Vec* eye, Vec* interest)
{
    HSD_CObj* cobj = cam_get_cobj(slot);
    CamSlot* cam = cam_get_slot(slot);

    if (cobj == NULL || cam == NULL) {
        return 0;
    }
    if (eye == NULL) {
        eye = &cam->eye_wobj_desc.pos;
    }
    if (interest == NULL) {
        interest = &cam->interest_wobj_desc.pos;
    }
    HSD_CObjSetEyePosition(cobj, eye);
    HSD_CObjSetInterest(cobj, interest);
    return 1;
}

/* Puts the interest at eye + offset. */
int cam_set_interest_rel(s32 slot, Vec* offset)
{
    HSD_CObj* cobj = cam_get_cobj(slot);
    Vec eye;
    Vec interest;

    if (cobj == NULL) {
        return 0;
    }
    if (offset == NULL) {
        return 0;
    }
    HSD_CObjGetEyePosition(cobj, &eye);
    PSVECAdd(&eye, offset, &interest);
    HSD_CObjSetInterest(cobj, &interest);
    return 1;
}

/* Sets the interest; NULL takes the slot's start-up value. */
int cam_set_interest(s32 slot, Vec* interest)
{
    HSD_CObj* cobj = cam_get_cobj(slot);
    CamSlot* cam = cam_get_slot(slot);

    if (cobj == NULL || cam == NULL) {
        return 0;
    }
    if (interest == NULL) {
        interest = &cam->interest_wobj_desc.pos;
    }
    HSD_CObjSetInterest(cobj, interest);
    return 1;
}

/* The interest point of a slot's camera. */
int cam_get_interest(s32 slot, Vec* out)
{
    HSD_CObj* cobj = cam_get_cobj(slot);

    if (cobj == NULL) {
        return 0;
    }
    if (out == NULL) {
        return 0;
    }
    HSD_CObjGetInterest(cobj, out);
    return 1;
}

/* Puts the eye at interest - offset. */
int cam_set_eye_rel(s32 slot, Vec* offset)
{
    HSD_CObj* cobj = cam_get_cobj(slot);
    Vec eye;
    Vec interest;

    if (cobj == NULL) {
        return 0;
    }
    if (offset == NULL) {
        return 0;
    }
    HSD_CObjGetInterest(cobj, &interest);
    PSVECSubtract(&interest, offset, &eye);
    HSD_CObjSetEyePosition(cobj, &eye);
    return 1;
}

/* Sets the eye; NULL takes the slot's start-up value. */
int cam_set_eye(s32 slot, Vec* eye)
{
    HSD_CObj* cobj = cam_get_cobj(slot);
    CamSlot* cam = cam_get_slot(slot);

    if (cobj == NULL || cam == NULL) {
        return 0;
    }
    if (eye == NULL) {
        eye = &cam->eye_wobj_desc.pos;
    }
    HSD_CObjSetEyePosition(cobj, eye);
    return 1;
}

/* The eye position of a slot's camera. */
int cam_get_eye(s32 slot, Vec* out)
{
    HSD_CObj* cobj = cam_get_cobj(slot);

    if (cobj == NULL) {
        return 0;
    }
    if (out == NULL) {
        return 0;
    }
    HSD_CObjGetEyePosition(cobj, out);
    return 1;
}

/* Ends the current HSD camera. */
void cam_end_current(void)
{
    HSD_CObjEndCurrent();
}

/* Selects a slot and makes its camera current. */
int cam_select(s32 slot)
{
    CamSlot* cam;

    if (slot < 0 || slot >= CAM_SLOT_COUNT) {
        return 0;
    }
    cam = &g_cam_slots[slot];
    g_cur_cam_slot = slot;
    return HSD_CObjSetCurrent(cam->cobj);
}

/* Camera of a slot; negative takes the one in use. */
HSD_CObj* cam_get_cobj(s32 slot)
{
    CamSlot* cam;

    if (slot < 0) {
        if (g_cam_stack_depth != 0) {
            return HSD_CObjGetCurrent();
        }
        if (g_cur_model_cam >= 0) {
            return model_get_cobj(g_cur_model_cam);
        }
        slot = g_cur_cam_slot;
    }
    if (slot < 0 || slot >= CAM_SLOT_COUNT) {
        return NULL;
    }
    cam = &g_cam_slots[slot];
    return cam->cobj;
}

/* Record of a slot; negative takes the selected one. NULL when out of range. */
CamSlot* cam_get_slot(s32 slot)
{
    if (slot < 0) {
        slot = g_cur_cam_slot;
    }
    if (slot < 0 || slot >= CAM_SLOT_COUNT) {
        return NULL;
    }
    return &g_cam_slots[slot];
}

/* Builds slot 1, the orthographic 640 by 480 HUD camera. */
int cam_init_hud_slot(HSD_WObjDesc* eye, HSD_WObjDesc* interest)
{
    CamSlot* cam = &g_cam_slots[CAM_SLOT_HUD];

    if (eye == NULL || interest == NULL) {
        return 0;
    }
    if (cam->cobj != NULL) {
        game_obj_unref(cam->cobj);
    }
    cam->eye_wobj_desc = *eye;
    cam->interest_wobj_desc = *interest;
    {
        HSD_CameraDescFrustum desc = cam_desc_hud;

        desc.eyepos = &cam->eye_wobj_desc;
        desc.interest = &cam->interest_wobj_desc;
        cam->cobj_desc.ortho = desc;
    }
    cam->cobj = HSD_CObjLoadDesc(&cam->cobj_desc);
    return 1;
}

/* Drops a reference to an HSD object and destroys it when it was the last. */
void game_obj_unref(void* obj)
{
    if (obj != NULL) {
        if (game_obj_ref_dec(obj)) {
            game_obj_destroy(obj);
        }
    }
}

/* Releases and destroys an HSD object through its class methods. */
void game_obj_destroy(void* obj)
{
    if (obj != NULL) {
        HSD_CLASS_METHOD(obj)->release((HSD_Class*) obj);
        HSD_CLASS_METHOD(obj)->destroy((HSD_Class*) obj);
    }
}

/* Drops a reference. Returns 1 when it was the last one or the object is not reference counted. */
int game_obj_ref_dec(void* obj)
{
    bool ret;

    if ((ret = (HSD_OBJ(obj)->ref_count == HSD_OBJ_NOREF))) {
        return ret;
    }
    return HSD_OBJ(obj)->ref_count-- == 0;
}

/* Builds slot 0, the 3D camera. */
int cam_init_3d_slot(HSD_WObjDesc* eye, HSD_WObjDesc* interest)
{
    CamSlot* cam = &g_cam_slots[CAM_SLOT_3D];

    if (eye == NULL || interest == NULL) {
        return 0;
    }
    if (cam->cobj != NULL) {
        game_obj_unref(cam->cobj);
    }
    cam->eye_wobj_desc = *eye;
    cam->interest_wobj_desc = *interest;
    {
        f32 half_h = 0.037914693f;
        f32 half_w = 0.050552927f;
        HSD_CameraDescFrustum desc = cam_desc_3d;
        desc.top = half_h;
        desc.bottom = -half_h;
        desc.left = -half_w;
        desc.right = half_w;
        desc.eyepos = &cam->eye_wobj_desc;
        desc.interest = &cam->interest_wobj_desc;
        cam->cobj_desc.frustum = desc;
    }
    cam->cobj = HSD_CObjLoadDesc(&cam->cobj_desc);
    return 1;
}

/* Camera init: both slots, an empty stack and no model camera. */
int cam_init(void)
{
    game_memset(g_cam_slots, 0, sizeof(g_cam_slots));
    {
        HSD_WObjDesc eye = cam_eye_3d;
        HSD_WObjDesc interest = cam_interest_3d;

        cam_init_3d_slot(&eye, &interest);
    }
    {
        HSD_WObjDesc eye = cam_eye_hud;
        HSD_WObjDesc interest = cam_interest_hud;

        cam_init_hud_slot(&eye, &interest);
    }
    g_cam_stack_depth = 0;
    g_cur_model_cam = -1;
    g_cur_cam_slot = -1;
    return 1;
}

s32 g_cur_model_cam = -1;
s32 g_cur_cam_slot = -1;
u8 g_cam_stack_depth = 0;
CamSlot g_cam_slots[CAM_SLOT_COUNT];
CamSave g_cam_stack[CAM_STACK_DEPTH];
CamEffect g_cam_effects[CAM_EFFECT_COUNT];
