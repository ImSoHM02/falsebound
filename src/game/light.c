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

/*
 * Texture descriptor and quad command of the 2D draw layer (game/gxstate.c,
 * not matched yet). fn_800A2C40 fills a Draw2DTex from the shadow map's
 * HSD_ImageDesc and draws it back over itself as blurred quads.
 */
typedef struct Draw2DTex {
    /* 0x00 */ u16 height;
    /* 0x02 */ u16 width;
    /* 0x04 */ u32 format;
    /* 0x08 */ void* data;
    /* 0x0C */ u32 unkC;
    /* 0x10 */ u32 unk10;
    /* 0x14 */ u32 unk14;
    /* 0x18 */ u32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ u8 unk20;
    /* 0x21 */ u8 unk21;
    /* 0x22 */ u8 unk22;
} Draw2DTex; /* size 0x24 */

typedef struct Draw2DQuad {
    /* 0x00 */ u32 kind : 8;
    /* 0x00 */ u32 vtx_a : 2;
    /* 0x00 */ u32 vtx_b : 2;
    /* 0x00 */ u32 flags : 20;
    /* 0x04 */ u32 unk4;
    /* 0x08 */ u32 unk8;
    /* 0x0C */ u32 unkC;
    /* 0x10 */ GXColor color;
    /* 0x14 */ f32 u0;
    /* 0x18 */ f32 v0;
    /* 0x1C */ f32 x0;
    /* 0x20 */ f32 y0;
    /* 0x24 */ f32 z0;
    /* 0x28 */ f32 u1;
    /* 0x2C */ f32 v1;
    /* 0x30 */ f32 x1;
    /* 0x34 */ f32 y1;
    /* 0x38 */ f32 z1;
} Draw2DQuad; /* size 0x3C */

/* Functions of units that are not matched yet; move to their headers later. */
HSD_CObj* fn_800944B4(int slot);
void fn_80090918(void* ptr, int value, int size);
int fn_80096DC8(int model);
int fn_80095CF8(int model, Vec3* position);
HSD_JObj* fn_80095694(int model, int index);
int fn_800959CC(int model);
f32 fn_80095ED0(int model);
int fn_80097118(int model, Vec3* offset, MtxPtr view, f32 scale);
void fn_800A1E80(int init);
void fn_800A1A44(int release);
int fn_8009FA6C(Draw2DQuad* quad, int mode);
int fn_8009F914(Draw2DQuad* quad, Draw2DTex** textures, int index);
int fn_8009FAD4(Draw2DQuad* quad, int count);
void fn_800A0C3C(Draw2DQuad* quad);
int fn_800A2768(Vec3* position, MtxPtr view, Vec3* out, f32* depth);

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
    Vec3 pos[40];
    f32 radius[40];
    HSD_ViewingRect rect;
    Draw2DQuad quad;
    u8 flags[40];
    Draw2DTex tex;
    Vec3 eye;
    Vec3 center;
    Vec3 lightpos;
    Vec3 dir;
    Vec3 shadow_vec;
    Vec3 candidate;
    Vec3 view;
    Draw2DTex* texlist[2];
    f32 depth;
    int i;
    int count;
    int result;
    int k;
    int j;
    int m;
    int n;
    int positional;
    GameLight* light;
    HSD_CObj* camera;
    MtxPtr camera_mtx;
    MtxPtr shadow_mtx;

    camera = fn_800944B4(0);
    camera_mtx = HSD_CObjGetViewingMtxPtr(camera);
    lbl_801BC6BC = 0;
    count = 0;
    result = 0;
    for (i = 0; i < LIGHT_SLOT_COUNT; i++) {
        if (g_lights[i].lobj != NULL && g_lights[i].shadow != NULL) {
            count++;
        }
    }
    if (count == 0) {
        return 0;
    }
    for (i = 0; i < 40; i++) {
        flags[i] = 0;
        if (fn_80096DC8(i) != 0 && fn_80095CF8(i, &pos[i]) != 0) {
            count++;
            flags[i] |= 1;
        }
    }
    if (count == 0) {
        return 0;
    }
    HSD_CObjGetEyePosition(camera, &eye);
    light = g_lights;
    for (k = 0; k < LIGHT_SLOT_COUNT; k++, light++) {
        if (light->lobj == NULL || light->shadow == NULL) {
            continue;
        }
        positional = (light->type != GAMELIGHT_INFINITE);
        center = (Vec3) { 0 };
        HSD_LObjGetPosition(light->lobj, &lightpos);
        PSVECNormalize(&lightpos, &dir);
        n = 0;
        for (j = 0; j < 40; j++) {
            f32 t;

            if (!(flags[j] & 1)) {
                continue;
            }
            t = 0.0f;
            if (positional) {
                PSVECSubtract(&lightpos, &pos[j], &dir);
                PSVECNormalize(&dir, &dir);
            }
            if (dir.y != 0.0f) {
                t = pos[j].y / dir.y;
            }
            shadow_vec.x = -(dir.x * t);
            shadow_vec.y = -pos[j].y;
            shadow_vec.z = -(dir.z * t);
            if (lbl_801BC6B8 > 0.0f) {
                f32 d1;
                f32 d2;

                d1 = PSVECDistance(&eye, &pos[j]);
                candidate.x = shadow_vec.x + pos[j].x;
                candidate.y = shadow_vec.y + pos[j].y;
                candidate.z = shadow_vec.z + pos[j].z;
                d2 = PSVECDistance(&eye, &candidate);
                if (d1 > lbl_801BC6B8 && d2 > lbl_801BC6B8) {
                    continue;
                }
            }
            if (fn_80097118(j, NULL, camera_mtx, 1.0f) == 0 && fn_80097118(j, &shadow_vec, camera_mtx, dir.y) == 0) {
                continue;
            }
            n++;
            flags[j] |= 2;
            center.x += pos[j].x;
            center.z += pos[j].z;
        }
        if (n == 0) {
            continue;
        }
        center.x /= n;
        center.z /= n;
        HSD_CObjSetInterest(light->shadow->camera, &center);
        HSD_ShadowSetLightPosition(light->shadow, light->lobj, 10000.0f);
        HSD_CObjGetEyePosition(light->shadow->camera, &lightpos);
        HSD_CObjGetUpVector(light->shadow->camera, &dir);
        HSD_ViewingRectInit(&rect, &lightpos, &center, &dir, positional);
        HSD_ViewingRectAddSphere(&rect, &center, 16.0f);
        HSD_ShadowDeleteObject(light->shadow, NULL);
        shadow_mtx = HSD_CObjGetViewingMtxPtr(light->shadow->camera);
        n = 0;
        for (m = 0; m < 40; m++) {
            HSD_JObj* jobj;
            f32 r;

            if (!(flags[m] & 2)) {
                continue;
            }
            jobj = fn_80095694(m, 0);
            if (jobj == NULL || fn_800959CC(m) <= 0) {
                continue;
            }
            r = fn_80095ED0(m);
            if (r > 0.0f) {
                if (!positional) {
                    r *= 1.2f;
                }
                HSD_ViewingRectAddSphere(&rect, &pos[m], r);
                HSD_ShadowAddObject(light->shadow, jobj);
                n++;
                radius[m] = r;
                flags[m] |= 4;
            }
        }
        if (n == 0) {
            continue;
        }
        if (HSD_ViewingRectCheck(&rect) == 0) {
            rect.top = 256.0f;
            rect.bottom = -256.0f;
            rect.left = -256.0f;
            rect.right = 256.0f;
        }
        HSD_ShadowSetViewingRect(light->shadow, rect.top, rect.bottom, rect.left, rect.right);
        HSD_StartRender(3);
        HSD_ShadowInit(light->shadow);
        HSD_ShadowStartRender(light->shadow);
        HSD_CObjSetCurrent(light->shadow->camera);
        if (light->shadow->objects != NULL) {
            HSD_SList* node;

            for (node = light->shadow->objects; node != NULL; node = node->next) {
                HSD_JObjDispAll(node->data, NULL, HSD_TRSP_XLU, 0x04000000);
            }
        }
        if (lbl_8018C340 > 0 && lbl_8018C344 > 0.0f) {
            HSD_ImageDesc* image = light->shadow->texture->imagedesc;
            f32 eye_dist = HSD_CObjGetEyeDistance(light->shadow->camera);
            f32 width = rect.right - rect.left;
            f32 height = rect.top - rect.bottom;

            GXCopyTex(image->image_ptr, 0);
            GXPixModeSync();
            GXInvalidateTexAll();
            tex.width = image->width;
            tex.height = image->height;
            tex.format = image->format;
            tex.data = image->image_ptr;
            tex.unkC = 0;
            tex.unk10 = 0;
            tex.unk14 = 1;
            tex.unk18 = 1;
            tex.unk1C = 0.0f;
            tex.unk20 = 0;
            tex.unk21 = 0;
            tex.unk22 = 0;
            texlist[0] = &tex;
            texlist[1] = NULL;
            fn_800A1E80(0);
            quad.flags = 0x807;
            quad.kind = 0x48;
            quad.vtx_a = 1;
            quad.vtx_b = 0;
            quad.unk4 = 0;
            quad.unk8 = 0;
            quad.unkC = 0x9D9DB;
            quad.flags |= 0x40000;
            fn_8009FA6C(&quad, 0);
            fn_8009F914(&quad, texlist, 0);
            fn_8009FAD4(&quad, 1);
            quad.color = (GXColor) { 0x80, 0x80, 0x80, 0x08 };
            for (m = 0; m < 40; m++) {
                f32 scale;
                f32 step;
                f32 half;
                f32 prev;
                f32 cx;
                f32 cy;

                if (!(flags[m] & 4)) {
                    continue;
                }
                if (fn_800A2768(&pos[m], shadow_mtx, &view, &depth) == 0) {
                    continue;
                }
                step = MAX(512.0f / width, 512.0f / height);
                if (step > 1.0f) {
                    step = 1.0f;
                }
                half = radius[m];
                scale = eye_dist / depth;
                view.x *= scale;
                view.y *= scale;
                half *= scale;
                depth = scale;
                quad.x0 = view.x - half;
                quad.y0 = view.y + half;
                quad.z0 = -eye_dist;
                quad.x1 = view.x + half;
                quad.y1 = view.y - half;
                quad.z1 = -eye_dist;
                quad.u0 = (quad.x0 - rect.left) / width;
                quad.v0 = 1.0f - (quad.y0 - rect.bottom) / height;
                quad.u1 = (quad.x1 - rect.left) / width;
                quad.v1 = 1.0f - (quad.y1 - rect.bottom) / height;
                step *= lbl_8018C344;
                for (j = 0; j < lbl_8018C340; j++) {
                    prev = half;
                    half -= step;
                    if (half <= 0.0f) {
                        break;
                    }
                    cx = view.x;
                    cy = view.y;
                    quad.x0 = cx - prev;
                    quad.y0 = cy + prev;
                    quad.x1 = cx + half;
                    quad.y1 = cy - half;
                    fn_800A0C3C(&quad);
                    quad.x0 = view.x - half;
                    quad.y0 = view.y + prev;
                    quad.x1 = view.x + prev;
                    quad.y1 = view.y - half;
                    fn_800A0C3C(&quad);
                    quad.x0 = view.x - half;
                    quad.y0 = view.y + half;
                    quad.x1 = view.x + prev;
                    quad.y1 = view.y - prev;
                    fn_800A0C3C(&quad);
                    quad.x0 = view.x - prev;
                    quad.y0 = view.y + half;
                    quad.x1 = view.x + half;
                    quad.y1 = view.y - prev;
                    fn_800A0C3C(&quad);
                }
            }
            fn_800A1A44(0);
        }
        HSD_CObjEndCurrent();
        HSD_ShadowEndRender(light->shadow);
        HSD_Init_803755A8();
        result = 1;
    }
    lbl_801BC6BC = result;
    return result;
}

int fn_800A2C24(void)
{
    return lbl_801BC6BC != 0;
}
