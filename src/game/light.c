#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <game/light.h>
#include <sysdolphin/baselib/cobj.h>
#include <sysdolphin/baselib/initialize.h>
#include <sysdolphin/baselib/jobj.h>
#include <sysdolphin/baselib/lobj.h>
#include <sysdolphin/baselib/shadow.h>

#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#define MIN(a, b) (((a) < (b)) ? (a) : (b))

/* Projection types of the shadow camera (PROJ_FRUSTUM / PROJ_ORTHO in cobj.h). */
typedef enum ShadowProjection {
    SHADOW_PROJ_FRUSTUM = PROJ_FRUSTUM,
    SHADOW_PROJ_ORTHO = PROJ_ORTHO
} ShadowProjection;

/* Functions of units that are not matched yet; move to their headers later. */
HSD_CObj* fn_800944B4(int slot);
void fn_80090918(void* ptr, int value, int size);

static void fn_800A3FB0(HSD_Shadow* shadow, u8 intensity);

static f32 lbl_801BC6B8 = 0;
static s32 lbl_801BC6BC = 0;
static GameLight g_lights[LIGHT_SLOT_COUNT];

static s32 lbl_8018C340 = 2;
static f32 lbl_8018C344 = 0.5f;

int fn_800A4C1C(void)
{

    fn_80090918(g_lights, 0, sizeof(g_lights));
    {
        GXColor white = { 0xFF, 0xFF, 0xFF, 0xFF };

        fn_800A4A68(0, 4, &white);
    }

    {
        Vec3 direction = { 1000.0f, 2000.0f, 0.0f };
        GXColor black = { 0x80, 0x80, 0x80, 0xFF };

        fn_800A48BC(1, 0x800C, &black, &direction);
    }

    return 1;
}

int fn_800A4B94(int slot)
{
    GameLight* light;

    if (slot < 0 || slot >= LIGHT_SLOT_COUNT) {
        return 0;
    }
    light = &g_lights[slot];
    if (light->shadow != NULL) {
        HSD_ShadowRemove(light->shadow);
    }
    if (light->lobj != NULL) {
        fn_800A367C(light->lobj);
        HSD_LObjRemoveAll(light->lobj);
    }
    light->type = GAMELIGHT_NONE;
    light->lobj = NULL;
    light->shadow = NULL;
    return 1;
}

int fn_800A4A68(int slot, int flags, GXColor* color)
{
    GameLight* light;

    if (slot < 0 || slot >= LIGHT_SLOT_COUNT) {
        return 0;
    }
    if (color == NULL) {
        return 0;
    }
    light = &g_lights[slot];
    if (light->shadow != NULL) {
        HSD_ShadowRemove(light->shadow);
    }
    if (light->lobj != NULL) {
        fn_800A367C(light->lobj);
        HSD_LObjRemoveAll(light->lobj);
    }
    {
        HSD_LightDesc ldesc = { 0 };

        ldesc.flags = flags & ~LOBJ_SPECULAR;
        ldesc.color = *color;
        light->desc = ldesc;
    }
    light->type = GAMELIGHT_AMBIENT;
    light->lobj = HSD_LObjLoadDesc(&light->desc);
    light->shadow = NULL;
    return 1;
}

int fn_800A48BC(int slot, int flags, GXColor* color, Vec3* position)
{
    int has_shadow = (flags >> 15) & 1;
    GameLight* light;

    if (slot < 0 || slot >= LIGHT_SLOT_COUNT) {
        return 0;
    }
    if (color == NULL || position == NULL) {
        return 0;
    }
    light = &g_lights[slot];
    if (light->shadow != NULL) {
        HSD_ShadowRemove(light->shadow);
    }
    if (light->lobj != NULL) {
        fn_800A367C(light->lobj);
        HSD_LObjRemoveAll(light->lobj);
    }
    {
        HSD_WObjDesc pdesc = { 0 };

        pdesc.pos = *position;
        light->position = pdesc;
        {
            HSD_LightDesc ldesc = { 0 };

            ldesc.flags = flags | LOBJ_INFINITE;
            ldesc.color = *color;
            ldesc.position = &light->position;
            light->desc = ldesc;
        }
    }
    light->type = GAMELIGHT_INFINITE;
    light->lobj = HSD_LObjLoadDesc(&light->desc);
    light->shadow = has_shadow ? fn_800A4004(1, 0, (u8*) color) : NULL;
    return 1;
}

int fn_800A46E4(int slot, int flags, GXColor* color, Vec3* position, HSD_LightPointDesc* point)
{
    int has_shadow = (flags >> 15) & 1;
    GameLight* light;

    if (slot < 0 || slot >= LIGHT_SLOT_COUNT) {
        return 0;
    }
    if (color == NULL || position == NULL || point == NULL) {
        return 0;
    }
    light = &g_lights[slot];
    if (light->shadow != NULL) {
        HSD_ShadowRemove(light->shadow);
    }
    if (light->lobj != NULL) {
        fn_800A367C(light->lobj);
        HSD_LObjRemoveAll(light->lobj);
    }
    {
        HSD_WObjDesc pdesc = { 0 };

        pdesc.pos = *position;
        light->position = pdesc;
        light->u.point = *point;
        {
            HSD_LightDesc ldesc = { 0 };

            ldesc.flags = flags | LOBJ_POINT;
            ldesc.color = *color;
            ldesc.position = &light->position;
            ldesc.u.point = &light->u.point;
            light->desc = ldesc;
        }
    }
    light->type = GAMELIGHT_POINT;
    light->lobj = HSD_LObjLoadDesc(&light->desc);
    light->shadow = has_shadow ? fn_800A4004(1, 1, (u8*) color) : NULL;
    return 1;
}

int fn_800A44F4(int slot, int flags, GXColor* color, Vec3* position, HSD_LightAttn* attn)
{
    int has_shadow = (flags >> 15) & 1;
    GameLight* light;

    if (slot < 0 || slot >= LIGHT_SLOT_COUNT) {
        return 0;
    }
    if (color == NULL || position == NULL || attn == NULL) {
        return 0;
    }
    light = &g_lights[slot];
    if (light->shadow != NULL) {
        HSD_ShadowRemove(light->shadow);
    }
    if (light->lobj != NULL) {
        fn_800A367C(light->lobj);
        HSD_LObjRemoveAll(light->lobj);
    }
    {
        HSD_WObjDesc pdesc = { 0 };

        pdesc.pos = *position;
        light->position = pdesc;
        light->u.attn = *attn;
        {
            HSD_LightDesc ldesc = { 0, 0, 0, LOBJ_LIGHT_ATTN };

            ldesc.flags = flags | LOBJ_POINT;
            ldesc.color = *color;
            ldesc.position = &light->position;
            ldesc.u.attn = &light->u.attn;
            light->desc = ldesc;
        }
    }
    light->type = GAMELIGHT_POINT_ATTN;
    light->lobj = HSD_LObjLoadDesc(&light->desc);
    light->shadow = has_shadow ? fn_800A4004(1, 1, (u8*) color) : NULL;
    return 1;
}

int fn_800A4294(int slot, int flags, GXColor* color, Vec3* position, Vec3* interest, HSD_LightSpotDesc* spot)
{
    int has_shadow = (flags >> 15) & 1;
    GameLight* light;

    if (slot < 0 || slot >= LIGHT_SLOT_COUNT) {
        return 0;
    }
    if (color == NULL || position == NULL || interest == NULL || spot == NULL) {
        return 0;
    }
    light = &g_lights[slot];
    if (light->shadow != NULL) {
        HSD_ShadowRemove(light->shadow);
    }
    if (light->lobj != NULL) {
        fn_800A367C(light->lobj);
        HSD_LObjRemoveAll(light->lobj);
    }
    {
        HSD_WObjDesc pdesc = { 0 };

        pdesc.pos = *position;
        light->position = pdesc;
        {
            HSD_WObjDesc idesc = { 0 };

            idesc.pos = *interest;
            light->interest = idesc;
            light->u.spot = *spot;
            {
                HSD_LightDesc ldesc = { 0 };

                ldesc.flags = flags | LOBJ_SPOT;
                ldesc.color = *color;
                ldesc.position = &light->position;
                ldesc.interest = &light->interest;
                ldesc.u.spot = &light->u.spot;
                light->desc = ldesc;
            }
        }
    }
    light->type = GAMELIGHT_SPOT;
    light->lobj = HSD_LObjLoadDesc(&light->desc);
    light->shadow = has_shadow ? fn_800A4004(1, 1, (u8*) color) : NULL;
    return 1;
}

int fn_800A402C(int slot, int flags, GXColor* color, Vec3* position, Vec3* interest, HSD_LightAttn* attn)
{
    int has_shadow = (flags >> 15) & 1;
    GameLight* light;

    if (slot < 0 || slot >= LIGHT_SLOT_COUNT) {
        return 0;
    }
    if (color == NULL || position == NULL || interest == NULL || attn == NULL) {
        return 0;
    }
    light = &g_lights[slot];
    if (light->shadow != NULL) {
        HSD_ShadowRemove(light->shadow);
    }
    if (light->lobj != NULL) {
        fn_800A367C(light->lobj);
        HSD_LObjRemoveAll(light->lobj);
    }
    {
        HSD_WObjDesc pdesc = { 0 };

        pdesc.pos = *position;
        light->position = pdesc;
        {
            HSD_WObjDesc idesc = { 0 };

            idesc.pos = *interest;
            light->interest = idesc;
            light->u.attn = *attn;
            {
                HSD_LightDesc ldesc = { 0, 0, 0, LOBJ_LIGHT_ATTN };

                ldesc.flags = flags | LOBJ_SPOT;
                ldesc.color = *color;
                ldesc.position = &light->position;
                ldesc.interest = &light->interest;
                ldesc.u.attn = &light->u.attn;
                light->desc = ldesc;
            }
        }
    }
    light->type = GAMELIGHT_SPOT_ATTN;
    light->lobj = HSD_LObjLoadDesc(&light->desc);
    light->shadow = has_shadow ? fn_800A4004(1, 1, (u8*) color) : NULL;
    return 1;
}

HSD_Shadow* fn_800A4004(int active, int ortho, u8* rgb)
{
    return fn_800A3E58(active, ortho, rgb, 0x200, 0x200);
}

HSD_Shadow* fn_800A3E58(int active, int ortho, u8* rgb, u16 width, u16 height)
{
    HSD_Shadow* shadow;
    f32 luma;

    shadow = HSD_ShadowAlloc();
    if (shadow != NULL) {
        luma = 1.0f;
        if (rgb != NULL) {
            luma = (0.114f * rgb[2] + (0.299f * rgb[0] + 0.587f * rgb[1])) / 255.0f;
            if (luma > 1.0f) {
                luma = 1.0f;
            }
        }
        HSD_CObjSetProjectionType(shadow->camera, ortho ? SHADOW_PROJ_FRUSTUM : SHADOW_PROJ_ORTHO);
        HSD_CObjSetNear(shadow->camera, 0.1f);
        HSD_CObjSetFar(shadow->camera, 16384.0f);
        HSD_ShadowSetSize(shadow, width, height);
        fn_800A3FB0(shadow, 255.0f * (1.0f - luma));
        if (active) {
            HSD_ShadowSetActive(shadow, 1);
        }
    }
    return shadow;
}

static void fn_800A3FB0(HSD_Shadow* shadow, u8 intensity)
{
    if (shadow == NULL) {
        __assert("shadow.h", 99, "shadow");
    }
    shadow->intensity = intensity;
}

GameLight* fn_800A3E1C(int slot)
{
    GameLight* light;

    if (slot < 0 || slot >= LIGHT_SLOT_COUNT) {
        return NULL;
    }
    light = &g_lights[slot];
    if (light->type == GAMELIGHT_NONE) {
        return NULL;
    }
    return light;
}

int fn_800A3BB0(int slot, GameLight* src)
{
    GameLight* light;
    int flags;

    if (slot < 0 || slot >= LIGHT_SLOT_COUNT) {
        return 0;
    }
    if (src == NULL) {
        return 0;
    }
    flags = 0;
    flags |= src->desc.flags & LOBJ_DIFFUSE;
    flags |= src->desc.flags & LOBJ_SPECULAR;
    flags |= src->desc.flags & LOBJ_ALPHA;
    flags |= src->desc.flags & 0x8000;
    light = &g_lights[slot];
    if (src->type == light->type) {
        switch (src->type) {
        case GAMELIGHT_NONE:
            break;
        case GAMELIGHT_AMBIENT:
            fn_800A3B1C(slot, flags);
            fn_800A3A9C(slot, &src->desc.color);
            break;
        case GAMELIGHT_INFINITE:
            fn_800A3B1C(slot, flags);
            fn_800A3A9C(slot, &src->desc.color);
            fn_800A3A20(slot, &src->position.pos);
            break;
        case GAMELIGHT_POINT:
            fn_800A3B1C(slot, flags);
            fn_800A3A9C(slot, &src->desc.color);
            fn_800A3A20(slot, &src->position.pos);
            fn_800A3924(slot, &src->u.point);
            break;
        case GAMELIGHT_POINT_ATTN:
            fn_800A3B1C(slot, flags);
            fn_800A3A9C(slot, &src->desc.color);
            fn_800A3A20(slot, &src->position.pos);
            fn_800A37EC(slot, (f32*) &src->u.attn);
            break;
        case GAMELIGHT_SPOT:
            fn_800A3B1C(slot, flags);
            fn_800A3A9C(slot, &src->desc.color);
            fn_800A3A20(slot, &src->position.pos);
            fn_800A39A4(slot, &src->interest.pos);
            fn_800A3880(slot, &src->u.spot);
            break;
        case GAMELIGHT_SPOT_ATTN:
            fn_800A3B1C(slot, flags);
            fn_800A3A9C(slot, &src->desc.color);
            fn_800A3A20(slot, &src->position.pos);
            fn_800A39A4(slot, &src->interest.pos);
            fn_800A37EC(slot, (f32*) &src->u.attn);
            break;
        default:
            return 0;
        }
        return 1;
    } else {
        switch (src->type) {
        case GAMELIGHT_NONE:
            fn_800A4B94(slot);
            break;
        case GAMELIGHT_AMBIENT:
            fn_800A4A68(slot, flags, &src->desc.color);
            break;
        case GAMELIGHT_INFINITE:
            fn_800A48BC(slot, flags, &src->desc.color, &src->position.pos);
            break;
        case GAMELIGHT_POINT:
            fn_800A46E4(slot, flags, &src->desc.color, &src->position.pos, &src->u.point);
            break;
        case GAMELIGHT_POINT_ATTN:
            fn_800A44F4(slot, flags, &src->desc.color, &src->position.pos, &src->u.attn);
            break;
        case GAMELIGHT_SPOT:
            fn_800A4294(slot, flags, &src->desc.color, &src->position.pos, &src->interest.pos, &src->u.spot);
            break;
        case GAMELIGHT_SPOT_ATTN:
            fn_800A402C(slot, flags, &src->desc.color, &src->position.pos, &src->interest.pos, &src->u.attn);
            break;
        default:
            return 0;
        }
        return 1;
    }
}

int fn_800A3B1C(int slot, int flags)
{
    GameLight* light;
    u32 value;

    if (slot < 0 || slot >= LIGHT_SLOT_COUNT) {
        return 0;
    }
    light = &g_lights[slot];
    if (light->type == GAMELIGHT_NONE) {
        return 0;
    }
    value = flags & (LOBJ_DIFFUSE | LOBJ_SPECULAR | LOBJ_ALPHA);
    if (light->type == GAMELIGHT_AMBIENT) {
        value &= ~LOBJ_SPECULAR;
    }
    HSD_LObjClearFlags(light->lobj, LOBJ_DIFFUSE | LOBJ_SPECULAR | LOBJ_ALPHA);
    HSD_LObjSetFlags(light->lobj, value);
    return 1;
}

int fn_800A3A9C(int slot, GXColor* color)
{
    if (slot < 0 || slot >= LIGHT_SLOT_COUNT) {
        return 0;
    }
    if (color == NULL) {
        return 0;
    }
    if (g_lights[slot].type == GAMELIGHT_NONE) {
        return 0;
    }
    HSD_LObjSetColor(g_lights[slot].lobj, *color);
    return 1;
}

int fn_800A3A20(int slot, Vec3* position)
{
    if (slot < 0 || slot >= LIGHT_SLOT_COUNT) {
        return 0;
    }
    if (position == NULL) {
        return 0;
    }
    if (g_lights[slot].type == GAMELIGHT_NONE || g_lights[slot].type == GAMELIGHT_AMBIENT) {
        return 0;
    }
    HSD_LObjSetPosition(g_lights[slot].lobj, position);
    return 1;
}

int fn_800A39A4(int slot, Vec3* interest)
{
    GameLight* light;

    if (slot < 0 || slot >= LIGHT_SLOT_COUNT) {
        return 0;
    }
    if (interest == NULL) {
        return 0;
    }
    light = &g_lights[slot];
    if (light->type != GAMELIGHT_SPOT && light->type != GAMELIGHT_SPOT_ATTN) {
        return 0;
    }
    HSD_LObjSetInterest(light->lobj, interest);
    return 1;
}

int fn_800A3924(int slot, HSD_LightPointDesc* point)
{
    if (slot < 0 || slot >= LIGHT_SLOT_COUNT) {
        return 0;
    }
    if (point == NULL) {
        return 0;
    }
    if (g_lights[slot].type != GAMELIGHT_POINT) {
        return 0;
    }
    HSD_LObjSetDistAttn(g_lights[slot].lobj, point->ref_dist, point->ref_br, point->dist_func);
    return 1;
}

int fn_800A3880(int slot, HSD_LightSpotDesc* spot)
{
    GameLight* light;

    if (slot < 0 || slot >= LIGHT_SLOT_COUNT) {
        return 0;
    }
    if (spot == NULL) {
        return 0;
    }
    light = &g_lights[slot];
    if (light->type != GAMELIGHT_SPOT) {
        return 0;
    }
    HSD_LObjSetSpot(light->lobj, spot->cutoff, spot->spot_func);
    HSD_LObjSetDistAttn(light->lobj, spot->ref_dist, spot->ref_br, spot->dist_func);
    return 1;
}

int fn_800A37EC(int slot, f32* attn)
{
    GameLight* light;

    if (slot < 0 || slot >= LIGHT_SLOT_COUNT) {
        return 0;
    }
    if (attn == NULL) {
        return 0;
    }
    light = &g_lights[slot];
    if (light->type != GAMELIGHT_POINT_ATTN && light->type != GAMELIGHT_SPOT_ATTN) {
        return 0;
    }
    HSD_LObjSetAttn(light->lobj, attn[0], attn[1], attn[2], attn[3], attn[4], attn[5]);
    return 1;
}

int fn_800A3740(int slot)
{
    GameLight* light;
    int result;
    int i;

    if (slot < 0 || slot >= LIGHT_SLOT_COUNT) {
        result = 0;
        HSD_LObjDeleteCurrentAll(NULL);
        light = g_lights;
        for (i = 0; i < LIGHT_SLOT_COUNT; i++, light++) {
            if (light->lobj != NULL) {
                HSD_LObjAddCurrent(light->lobj);
                result = 1;
            }
        }
        HSD_LObjSetupInit(HSD_CObjGetCurrent());
        return result;
    }
    light = &g_lights[slot];
    return fn_800A370C(light->lobj);
}

int fn_800A370C(HSD_LObj* lobj)
{
    if (lobj != NULL) {
        HSD_LObjAddCurrent(lobj);
    }
    HSD_LObjSetupInit(HSD_CObjGetCurrent());
    return 1;
}

int fn_800A36B0(int slot)
{
    GameLight* light;

    if (slot < 0 || slot >= LIGHT_SLOT_COUNT) {
        HSD_LObjDeleteCurrentAll(NULL);
        HSD_LObjSetupInit(HSD_CObjGetCurrent());
        return 1;
    }
    light = &g_lights[slot];
    return fn_800A367C(light->lobj);
}

int fn_800A367C(HSD_LObj* lobj)
{
    if (lobj != NULL) {
        HSD_LObjDeleteCurrentAll(lobj);
    }
    HSD_LObjSetupInit(HSD_CObjGetCurrent());
    return 1;
}

void fn_800A3670(f32 distance)
{
    lbl_801BC6B8 = distance;
}

void fn_800A363C(int passes)
{
    lbl_8018C340 = MIN(MAX(passes, 0), 10);
}

void fn_800A35EC(f32 strength)
{
    lbl_8018C344 = MIN(MAX(strength, 0.0f), 10.0f);
}

int fn_800A2C40(void)
{
    return 0;
}

int fn_800A2C24(void)
{
    return lbl_801BC6BC != 0;
}
