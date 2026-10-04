#include <game/camera.h>

#include <dolphin/gx.h>
#include <math.h>
#include <sysdolphin/baselib/aobj.h>
#include <sysdolphin/baselib/wobj.h>

/* Functions of units that are not matched yet; move to their headers later. */
void fn_800A2A90(Vec* dir, Mtx out);
void fn_800A2ACC(Vec* dir, Vec* out);
s32 fn_8009D914(void);
HSD_CObj* fn_80094FF8(s32 model);
s32 fn_80094F68(s32 model);
HSD_CObj* fn_80095060(s32 model, s32 anim_set, f32 start, f32 rate);
s32 fn_80096254(s32 model, f32* out);
void fn_800A27F8(Mtx out, Vec* scale, Vec* rot, Vec* rot2);
s32 fn_800A36B0(s32 light);
s32 fn_800A3740(s32 light);
s32 fn_800A3BB0(s32 light, CamLightSave* saved);
void* fn_800A3E1C(s32 light);
f32 fn_800A99F4(s32 angle);
void fn_80090918(void* ptr, u8 value, u32 size);

/* Default descriptors; the camera slots are built from copies of these (fn_800949A8 and the two slot builders). */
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

/* z for a layer: near (0.1) + 16383.899 * priority / 0xFFFFFFFF, so the farthest layer stays just inside far (16384). */
f32 fn_80093064(u32 priority)
{
    f64 t = (f64) priority / 4294967295.0;

    return 0.1f + (f32) (16383.899f * MIND(MAXD(t, 0.0), 1.0));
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
 * Only the effect modules (REL files, loaded with OSLink) call fn_800930D8, fn_8009312C, fn_800933BC and
 * fn_80093470, so nothing in main.dol references them and the linker would drop them.
 */
#pragma force_active on
int fn_800930D8(Mtx out)
{
    HSD_CObj* cobj = HSD_CObjGetCurrent();
    Vec eye;

    if (out == NULL) {
        return 0;
    }
    HSD_CObjGetEyeVector(cobj, &eye);
    fn_800A2A90(&eye, out);
    return 1;
}

int fn_8009312C(Vec* out)
{
    HSD_CObj* cobj = HSD_CObjGetCurrent();
    Vec eye;

    if (out == NULL) {
        return 0;
    }
    HSD_CObjGetEyeVector(cobj, &eye);
    fn_800A2ACC(&eye, out);
    return 1;
}

#pragma force_active reset

void fn_80093180(Mtx44 out)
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

MtxPtr fn_80093290(void)
{
    return HSD_CObjGetInvViewingMtxPtrDirect(HSD_CObjGetCurrent());
}

void fn_800932B4(Mtx out)
{
    fn_800932E8(HSD_CObjGetCurrent(), out);
}

void fn_800932E8(HSD_CObj* cobj, Mtx out)
{
    PSMTXCopy(HSD_CObjGetInvViewingMtxPtr(cobj), out);
}

MtxPtr fn_8009331C(void)
{
    return HSD_CObjGetViewingMtxPtrDirect(HSD_CObjGetCurrent());
}

void fn_80093340(Mtx out)
{
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), out);
}

int fn_80093374(s32 slot, Mtx out)
{
    HSD_CObj* cobj = fn_800944B4(slot);

    if (cobj == NULL) {
        return 0;
    }
    HSD_CObjGetViewingMtx(cobj, out);
    return 1;
}

#pragma force_active on
f32 fn_800933BC(s32 slot)
{
    HSD_CObj* cobj = fn_800944B4(slot);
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

f32 fn_80093470(s32 slot)
{
    HSD_CObj* cobj = fn_800944B4(slot);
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

#pragma force_active reset

f32 fn_80093548(s32 slot, Vec* eye_vector)
{
    HSD_CObj* cobj = fn_800944B4(slot);

    if (cobj == NULL) {
        return 0.0f;
    }
    if (eye_vector != NULL) {
        HSD_CObjGetEyeVector(cobj, eye_vector);
    }
    return HSD_CObjGetEyeDistance(cobj);
}

int fn_800935A8(void)
{
    if (g_cur_model_cam < 0) {
        return 0;
    }
    fn_80094F68(g_cur_model_cam);
    g_cur_model_cam = -1;
    return 1;
}

int fn_800935F8(void)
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

int fn_8009360C(void)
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
    cobj = fn_80094FF8(g_cur_model_cam);
    if (cobj != NULL) {
        aobj = cobj->aobj;
        if (aobj == NULL && cobj->eyepos != NULL) {
            aobj = cobj->eyepos->aobj;
        }
        if (aobj == NULL && cobj->interest != NULL) {
            aobj = cobj->interest->aobj;
        }
        if (aobj != NULL) {
            f32 rate = 0.5f * fn_8009D914();

            if (aobj->curr_frame >= aobj->end_frame) {
                fn_800935A8();
                return 1;
            }
            HSD_ForeachAnim(cobj, COBJ_TYPE, 0xFFFF, HSD_AObjSetRate, 1, rate);
            HSD_CObjAnim(cobj);
        }
        if (HSD_CObjMtxIsDirty(cobj) && fn_80096254(g_cur_model_cam, (f32*) &xform)) {
            fn_800A27F8(model_mtx, &xform.scale, &xform.rot, NULL);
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
    fn_800935A8();
    return 1;
}

int fn_8009386C(s32 model, s32 anim_set, f32 start, f32 rate)
{
    if (g_cur_model_cam >= 0) {
        fn_800935A8();
    }
    if (fn_80095060(model, anim_set, start, rate) == NULL) {
        return 0;
    }
    g_cur_model_cam = model;
    return 1;
}

int fn_800938FC(s32 slot, s32 tag)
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

int fn_800939B8(s32 slot, s32 tag)
{
    CamEffect* e = g_cam_effects;
    int active = 0;
    int i;

    for (i = 0; i < CAM_EFFECT_COUNT; i++, e++) {
        if (e->active && !e->paused && (slot < 0 || e->slot == slot) && (tag < 0 || e->tag == tag)) {
            if (e->elapsed < e->duration) {
                s32 next = e->elapsed + fn_8009D914();
                s32 value = e->duration;
                f32 t;

                if (next < value) {
                    value = next;
                }
                e->elapsed = value;
                t = fn_800A99F4((s32) (16384.0f * ((f32) e->elapsed / (f32) e->duration)));
                switch (e->mode) {
                case CAM_FX_EYE:
                case CAM_FX_INTEREST: {
                    Vec v;
                    Vec* s = &e->start;
                    Vec* en = &e->end;

                    v.x = s->x + t * (en->x - s->x);
                    v.y = s->y + t * (en->y - s->y);
                    v.z = s->z + t * (en->z - s->z);
                    if (e->mode == CAM_FX_EYE) {
                        fn_8009436C(0, &v);
                    } else {
                        fn_8009421C(0, &v);
                    }
                    break;
                }
                case CAM_FX_EYE_REL:
                case CAM_FX_INTEREST_REL: {
                    Vec v;
                    Vec* s = &e->start;
                    Vec* en = &e->end;

                    v.x = s->x + t * (en->x - s->x);
                    v.y = s->y + t * (en->y - s->y);
                    v.z = s->z + t * (en->z - s->z);
                    if (e->mode == CAM_FX_EYE_REL) {
                        fn_800942F0(0, &v);
                    } else {
                        fn_800941A0(0, &v);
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
 * created these float literals between fn_800939B8 and fn_800947E4.
 */
f32 cam_dead_consts(f32 a)
{
    f32 r = a * 10.0f;

    r = r + 2.0f;
    r = r * 3.0f;
    r = r + 72.0f;
    r = r - 59.0f;
    r = r / 179.0f;
    return r * 0.017453292f;
}

CamEffect* fn_80093BE4(void)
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

int fn_80093C50(s32 slot, s8 tag, s32 mode, u16 frames, Vec* target)
{
    CamEffect* e = fn_80093BE4();

    if (slot < 0 || slot >= CAM_SLOT_COUNT) {
        return 0;
    }
    if (e == NULL) {
        return 0;
    }
    switch (mode) {
    case CAM_FX_EYE:
        fn_800943E8(0, &e->start);
        e->end = *target;
        break;
    case CAM_FX_INTEREST:
        fn_80094298(0, &e->start);
        e->end = *target;
        break;
    case CAM_FX_EYE_REL:
    case CAM_FX_INTEREST_REL: {
        Vec eye;
        Vec interest;

        fn_800943E8(0, &eye);
        fn_80094298(0, &interest);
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

void fn_80093DD4(void)
{
    CamEffect* e = g_cam_effects;
    int i;

    for (i = 0; i < CAM_EFFECT_COUNT; i++, e++) {
        e->active = 0;
    }
}

int fn_80093E40(void)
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
    fn_800A36B0(-1);
    for (i = 0; i < CAM_LIGHT_COUNT; i++) {
        fn_800A3BB0(i, &save->lights[i]);
    }
    fn_800A3740(-1);
    ok = 0;
    if (HSD_CObjSetCurrent(cobj) && fn_800A3740(-1)) {
        ok = 1;
    }
    return ok;
}

int fn_80093F48(Vec* eye, Vec* interest, Scissor* scissor, HSD_RectS16* viewport)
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
        void* light = fn_800A3E1C(i);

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
    if (HSD_CObjSetCurrent(cobj) && fn_800A3740(-1)) {
        ok = 1;
    }
    return ok;
}

int fn_80094100(s32 slot, Vec* eye, Vec* interest)
{
    HSD_CObj* cobj = fn_800944B4(slot);
    CamSlot* cam = fn_80094544(slot);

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

int fn_800941A0(s32 slot, Vec* offset)
{
    HSD_CObj* cobj = fn_800944B4(slot);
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

int fn_8009421C(s32 slot, Vec* interest)
{
    HSD_CObj* cobj = fn_800944B4(slot);
    CamSlot* cam = fn_80094544(slot);

    if (cobj == NULL || cam == NULL) {
        return 0;
    }
    if (interest == NULL) {
        interest = &cam->interest_wobj_desc.pos;
    }
    HSD_CObjSetInterest(cobj, interest);
    return 1;
}

int fn_80094298(s32 slot, Vec* out)
{
    HSD_CObj* cobj = fn_800944B4(slot);

    if (cobj == NULL) {
        return 0;
    }
    if (out == NULL) {
        return 0;
    }
    HSD_CObjGetInterest(cobj, out);
    return 1;
}

int fn_800942F0(s32 slot, Vec* offset)
{
    HSD_CObj* cobj = fn_800944B4(slot);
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

int fn_8009436C(s32 slot, Vec* eye)
{
    HSD_CObj* cobj = fn_800944B4(slot);
    CamSlot* cam = fn_80094544(slot);

    if (cobj == NULL || cam == NULL) {
        return 0;
    }
    if (eye == NULL) {
        eye = &cam->eye_wobj_desc.pos;
    }
    HSD_CObjSetEyePosition(cobj, eye);
    return 1;
}

int fn_800943E8(s32 slot, Vec* out)
{
    HSD_CObj* cobj = fn_800944B4(slot);

    if (cobj == NULL) {
        return 0;
    }
    if (out == NULL) {
        return 0;
    }
    HSD_CObjGetEyePosition(cobj, out);
    return 1;
}

void fn_80094440(void)
{
    HSD_CObjEndCurrent();
}

int fn_80094460(s32 slot)
{
    CamSlot* cam;

    if (slot < 0 || slot >= CAM_SLOT_COUNT) {
        return 0;
    }
    cam = &g_cam_slots[slot];
    g_cur_cam_slot = slot;
    return HSD_CObjSetCurrent(cam->cobj);
}

HSD_CObj* fn_800944B4(s32 slot)
{
    CamSlot* cam;

    if (slot < 0) {
        if (g_cam_stack_depth != 0) {
            return HSD_CObjGetCurrent();
        }
        if (g_cur_model_cam >= 0) {
            return fn_80094FF8(g_cur_model_cam);
        }
        slot = g_cur_cam_slot;
    }
    if (slot < 0 || slot >= CAM_SLOT_COUNT) {
        return NULL;
    }
    cam = &g_cam_slots[slot];
    return cam->cobj;
}

CamSlot* fn_80094544(s32 slot)
{
    if (slot < 0) {
        slot = g_cur_cam_slot;
    }
    if (slot < 0 || slot >= CAM_SLOT_COUNT) {
        return NULL;
    }
    return &g_cam_slots[slot];
}

int fn_80094584(HSD_WObjDesc* eye, HSD_WObjDesc* interest)
{
    CamSlot* cam = &g_cam_slots[CAM_SLOT_HUD];

    if (eye == NULL || interest == NULL) {
        return 0;
    }
    if (cam->cobj != NULL) {
        fn_80094718(cam->cobj);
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

void fn_80094718(void* obj)
{
    if (obj != NULL) {
        if (fn_800947A8(obj)) {
            fn_80094758(obj);
        }
    }
}

void fn_80094758(void* obj)
{
    if (obj != NULL) {
        HSD_CLASS_METHOD(obj)->release((HSD_Class*) obj);
        HSD_CLASS_METHOD(obj)->destroy((HSD_Class*) obj);
    }
}

bool fn_800947A8(void* obj)
{
    bool ret;

    if ((ret = (HSD_OBJ(obj)->ref_count == HSD_OBJ_NOREF))) {
        return ret;
    }
    return HSD_OBJ(obj)->ref_count-- == 0;
}

int fn_800947E4(HSD_WObjDesc* eye, HSD_WObjDesc* interest)
{
    CamSlot* cam = &g_cam_slots[CAM_SLOT_3D];

    if (eye == NULL || interest == NULL) {
        return 0;
    }
    if (cam->cobj != NULL) {
        fn_80094718(cam->cobj);
    }
    cam->eye_wobj_desc = *eye;
    cam->interest_wobj_desc = *interest;
    {
        f32 a = 0.037914693f;
        f32 b = 0.050552927f;
        HSD_CameraDescFrustum desc = cam_desc_3d;
        desc.top = a;
        desc.bottom = -a;
        desc.left = -b;
        desc.right = b;
        desc.eyepos = &cam->eye_wobj_desc;
        desc.interest = &cam->interest_wobj_desc;
        cam->cobj_desc.frustum = desc;
    }
    cam->cobj = HSD_CObjLoadDesc(&cam->cobj_desc);
    return 1;
}

int fn_800949A8(void)
{
    fn_80090918(g_cam_slots, 0, sizeof(g_cam_slots));
    {
        HSD_WObjDesc eye = cam_eye_3d;
        HSD_WObjDesc interest = cam_interest_3d;

        fn_800947E4(&eye, &interest);
    }
    {
        HSD_WObjDesc eye = cam_eye_hud;
        HSD_WObjDesc interest = cam_interest_hud;

        fn_80094584(&eye, &interest);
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
