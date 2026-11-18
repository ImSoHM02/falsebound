#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <game/light.h>
#include <sysdolphin/baselib/cobj.h>
#include <sysdolphin/baselib/initialize.h>
#include <sysdolphin/baselib/jobj.h>
#include <sysdolphin/baselib/lobj.h>
#include <sysdolphin/baselib/shadow.h>
#include <game/asset_path.h>
#include <game/camera.h>
#include <game/gxstate.h>
#include <game/math.h>
#include <game/model.h>

#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#define MIN(a, b) (((a) < (b)) ? (a) : (b))

/* Projection types of the shadow camera (PROJ_FRUSTUM / PROJ_ORTHO in cobj.h). */
typedef enum ShadowProjection {
    SHADOW_PROJ_FRUSTUM = PROJ_FRUSTUM,
    SHADOW_PROJ_ORTHO = PROJ_ORTHO
} ShadowProjection;

/*
 * Texture descriptor and quad command of the 2D draw layer (GameTexImage and a
 * GfxPrim with its vertices, gxstate.h). light_shadow_prepass fills a Draw2DTex from the shadow map's
 * HSD_ImageDesc. Then it draws it back over itself as blurred quads.
 */
typedef struct Draw2DTex {
    /* 0x00 */ u16 height;
    /* 0x02 */ u16 width;
    /* 0x04 */ u32 format;
    /* 0x08 */ void* data;
    /* 0x0C */ u32 wrap_s;     /* GXTexWrapMode; the same 0x24-byte layout as TplImage (asset_path.h) */
    /* 0x10 */ u32 wrap_t;
    /* 0x14 */ u32 min_filter; /* GXTexFilter */
    /* 0x18 */ u32 mag_filter;
    /* 0x1C */ f32 lod_bias;
    /* 0x20 */ u8 edge_lod;
    /* 0x21 */ u8 min_lod;
    /* 0x22 */ u8 max_lod;
} Draw2DTex; /* size 0x24 */

typedef struct Draw2DQuad {
    /* 0x00 */ u32 kind : 8;
    /* 0x00 */ u32 vtx_a : 2;
    /* 0x00 */ u32 vtx_b : 2;
    /* 0x00 */ u32 flags : 20;
    /* 0x04 */ u32 next;              /* link of the ordering table, 0 when built (GfxPrim.next) */
#ifdef TARGET_PC
    /* PC: vtx_prog is a u64 read by the host, low word first (the console stores the high word at 0x08) */
    /* 0x08 */ u32 vtx_prog_lo;
    /* 0x0C */ u32 vtx_prog_hi;
#else
    /* 0x08 */ u32 vtx_prog_hi;
    /* 0x0C */ u32 vtx_prog_lo;
#endif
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
    /* 0x40 */ f64 unk40;
} Draw2DQuad; /* size 0x48 */

static f32 light_shadow_cull_dist = 0;
static s32 light_shadow_result = 0;
static GameLight g_lights[LIGHT_SLOT_COUNT];

static s32 light_shadow_blur_passes = 2;
static f32 light_shadow_blur = 0.5f;

/* Clears the light slots and sets the default lights: a white ambient light in slot 0 and a grey infinite light in slot
   1. Returns 1. */
int light_init(void)
{

    game_memset(g_lights, 0, sizeof(g_lights));
    {
        GXColor white = { 0xFF, 0xFF, 0xFF, 0xFF };

        light_set_ambient(0, 4, &white);
    }

    {
        Vec3 direction = { 1000.0f, 2000.0f, 0.0f };
        GXColor black = { 0x80, 0x80, 0x80, 0xFF };

        light_set_infinite(1, 0x800C, &black, &direction);
    }

    return 1;
}

/* Removes the light of a slot. */
int light_remove(int slot)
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
        light_lobj_remove_current(light->lobj);
        HSD_LObjRemoveAll(light->lobj);
    }
    light->type = GAMELIGHT_NONE;
    light->lobj = NULL;
    light->shadow = NULL;
    return 1;
}

/* Makes the slot an ambient light (type 1). */
int light_set_ambient(int slot, int flags, GXColor* color)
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
        light_lobj_remove_current(light->lobj);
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

/* Makes the slot an infinite light at `position` (type 2). */
int light_set_infinite(int slot, int flags, GXColor* color, Vec3* position)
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
        light_lobj_remove_current(light->lobj);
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
    light->shadow = has_shadow ? light_shadow_create_default(1, 0, (u8*) color) : NULL;
    return 1;
}

/* Makes the slot a point light (type 3). */
int light_set_point(int slot, int flags, GXColor* color, Vec3* position, HSD_LightPointDesc* point)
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
        light_lobj_remove_current(light->lobj);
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
    light->shadow = has_shadow ? light_shadow_create_default(1, 1, (u8*) color) : NULL;
    return 1;
}

/* Makes the slot a point light with explicit attenuation (type 4). */
int light_set_point_attn(int slot, int flags, GXColor* color, Vec3* position, HSD_LightAttn* attn)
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
        light_lobj_remove_current(light->lobj);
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
    light->shadow = has_shadow ? light_shadow_create_default(1, 1, (u8*) color) : NULL;
    return 1;
}

/* Makes the slot a spot light aimed at `interest` (type 5). */
int light_set_spot(int slot, int flags, GXColor* color, Vec3* position, Vec3* interest, HSD_LightSpotDesc* spot)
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
        light_lobj_remove_current(light->lobj);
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
    light->shadow = has_shadow ? light_shadow_create_default(1, 1, (u8*) color) : NULL;
    return 1;
}

/* Makes the slot a spot light with explicit attenuation (type 6). */
int light_set_spot_attn(int slot, int flags, GXColor* color, Vec3* position, Vec3* interest, HSD_LightAttn* attn)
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
        light_lobj_remove_current(light->lobj);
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
    light->shadow = has_shadow ? light_shadow_create_default(1, 1, (u8*) color) : NULL;
    return 1;
}

/* Creates a 512 by 512 shadow map. */
HSD_Shadow* light_shadow_create_default(int active, int frustum, u8* rgb)
{
    return light_shadow_create(active, frustum, rgb, 0x200, 0x200);
}

static void light_shadow_set_intensity(HSD_Shadow* shadow, u8 intensity)
{
    if (shadow == NULL) {
        __assert("shadow.h", 99, "shadow");
    }
    shadow->intensity = intensity;
}

/* Creates a shadow map; its camera is a perspective frustum when frustum is non-zero (the point and spot lights) and
   orthographic otherwise (the infinite light). Its intensity is 255 times one minus the brightness of rgb (0 without
   rgb). */
HSD_Shadow* light_shadow_create(int active, int frustum, u8* rgb, u16 width, u16 height)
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
        HSD_CObjSetProjectionType(shadow->camera, frustum ? SHADOW_PROJ_FRUSTUM : SHADOW_PROJ_ORTHO);
        HSD_CObjSetNear(shadow->camera, 0.1f);
        HSD_CObjSetFar(shadow->camera, 16384.0f);
        HSD_ShadowSetSize(shadow, width, height);
        light_shadow_set_intensity(shadow, 255.0f * (1.0f - luma));
        if (active) {
            HSD_ShadowSetActive(shadow, 1);
        }
    }
    return shadow;
}

/* The live record of a slot; NULL when out of range. */
GameLight* light_get(int slot)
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

/* Sets a slot from a saved light description, rebuilding it when the type changes. */
int light_restore(int slot, GameLight* src)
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
            light_set_flags(slot, flags);
            light_set_color(slot, &src->desc.color);
            break;
        case GAMELIGHT_INFINITE:
            light_set_flags(slot, flags);
            light_set_color(slot, &src->desc.color);
            light_set_position(slot, &src->position.pos);
            break;
        case GAMELIGHT_POINT:
            light_set_flags(slot, flags);
            light_set_color(slot, &src->desc.color);
            light_set_position(slot, &src->position.pos);
            light_set_point_desc(slot, &src->u.point);
            break;
        case GAMELIGHT_POINT_ATTN:
            light_set_flags(slot, flags);
            light_set_color(slot, &src->desc.color);
            light_set_position(slot, &src->position.pos);
            light_set_attn(slot, (f32*) &src->u.attn);
            break;
        case GAMELIGHT_SPOT:
            light_set_flags(slot, flags);
            light_set_color(slot, &src->desc.color);
            light_set_position(slot, &src->position.pos);
            light_set_interest(slot, &src->interest.pos);
            light_set_spot_desc(slot, &src->u.spot);
            break;
        case GAMELIGHT_SPOT_ATTN:
            light_set_flags(slot, flags);
            light_set_color(slot, &src->desc.color);
            light_set_position(slot, &src->position.pos);
            light_set_interest(slot, &src->interest.pos);
            light_set_attn(slot, (f32*) &src->u.attn);
            break;
        default:
            return 0;
        }
        return 1;
    } else {
        switch (src->type) {
        case GAMELIGHT_NONE:
            light_remove(slot);
            break;
        case GAMELIGHT_AMBIENT:
            light_set_ambient(slot, flags, &src->desc.color);
            break;
        case GAMELIGHT_INFINITE:
            light_set_infinite(slot, flags, &src->desc.color, &src->position.pos);
            break;
        case GAMELIGHT_POINT:
            light_set_point(slot, flags, &src->desc.color, &src->position.pos, &src->u.point);
            break;
        case GAMELIGHT_POINT_ATTN:
            light_set_point_attn(slot, flags, &src->desc.color, &src->position.pos, &src->u.attn);
            break;
        case GAMELIGHT_SPOT:
            light_set_spot(slot, flags, &src->desc.color, &src->position.pos, &src->interest.pos, &src->u.spot);
            break;
        case GAMELIGHT_SPOT_ATTN:
            light_set_spot_attn(slot, flags, &src->desc.color, &src->position.pos, &src->interest.pos, &src->u.attn);
            break;
        default:
            return 0;
        }
        return 1;
    }
}

/* Sets the diffuse, specular and alpha flags of a slot's light. */
int light_set_flags(int slot, int flags)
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

/* Sets the colour of any used slot. */
int light_set_color(int slot, GXColor* color)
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

/* Sets the position of an infinite, point or spot light. */
int light_set_position(int slot, Vec3* position)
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

/* Sets the interest of a spot light. */
int light_set_interest(int slot, Vec3* interest)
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

/* Sets the point light description of a type 3 slot. */
int light_set_point_desc(int slot, HSD_LightPointDesc* point)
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

/* Sets the spot light description of a type 5 slot. */
int light_set_spot_desc(int slot, HSD_LightSpotDesc* spot)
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

/* Sets the attenuation of a type 4 or 6 slot from six floats. */
int light_set_attn(int slot, f32* attn)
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

/* Adds a slot's light to the current light set (an invalid slot adds every light) and rebuilds the set-up. */
int light_begin(int slot)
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
    return light_lobj_add_current(light->lobj);
}

/* Adds an HSD light to the current light set and rebuilds the set-up. */
int light_lobj_add_current(HSD_LObj* lobj)
{
    if (lobj != NULL) {
        HSD_LObjAddCurrent(lobj);
    }
    HSD_LObjSetupInit(HSD_CObjGetCurrent());
    return 1;
}

/* Removes a slot's light from the current light set (an invalid slot clears the whole set). */
int light_end(int slot)
{
    GameLight* light;

    if (slot < 0 || slot >= LIGHT_SLOT_COUNT) {
        HSD_LObjDeleteCurrentAll(NULL);
        HSD_LObjSetupInit(HSD_CObjGetCurrent());
        return 1;
    }
    light = &g_lights[slot];
    return light_lobj_remove_current(light->lobj);
}

/* Removes an HSD light from the current light set and rebuilds the set-up. */
int light_lobj_remove_current(HSD_LObj* lobj)
{
    if (lobj != NULL) {
        HSD_LObjDeleteCurrentAll(lobj);
    }
    HSD_LObjSetupInit(HSD_CObjGetCurrent());
    return 1;
}

/* Camera distance limit for shadow casters (0: none). */
void light_set_shadow_cull_dist(f32 distance)
{
    light_shadow_cull_dist = distance;
}

/* Number of shadow blur passes, clamped to 0..10. */
void light_set_shadow_blur_passes(int passes)
{
    light_shadow_blur_passes = MIN(MAX(passes, 0), 10);
}

/* Shadow blur strength, clamped to 0..10. */
void light_set_shadow_blur(f32 strength)
{
    light_shadow_blur = MIN(MAX(strength, 0.0f), 10.0f);
}

/* Render-to-texture pre-pass: renders the shadow map of every light that has one, from the models flagged as shadow
   casters (model_set_user_flag). Returns 1 when a map was rendered. */
int light_shadow_prepass(void)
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
    GameLight* light;
    int k;
    MtxPtr camera_mtx;
    int result;
    int j;
    int n;
    int q;
    f32 depth;
    GameLight* lp = g_lights;
    MtxPtr shadow_mtx;
    HSD_CObj* camera;

    camera = cam_get_cobj(0);
    camera_mtx = HSD_CObjGetViewingMtxPtr(camera);
    light_shadow_result = 0;
    j = 0;
    result = 0;
    /* Count the lights with a shadow map. */
    for (n = 0; n < LIGHT_SLOT_COUNT; n++, lp++) {
        if (lp->lobj != NULL && lp->shadow != NULL) {
            j++;
        }
    }
    if (j == 0) {
        return 0;
    }
    /* Collect the shadow casters whose centre is known. */
    for (q = 0; q < 40; q++) {
        flags[q] = 0;
        if (model_get_user_flag(q) != 0 && model_get_center(q, &pos[q]) != 0) {
            j++;
            flags[q] |= 1;
        }
    }
    if (j == 0) {
        return 0;
    }
    HSD_CObjGetEyePosition(camera, &eye);
    light = g_lights;
    /* For each light: aim its shadow camera at the casters' centre, fit the casters into its view, render and blur the
       map. */
    for (k = 0; k < LIGHT_SLOT_COUNT; k++, light++) {
        if (light->lobj == NULL || light->shadow == NULL) {
            continue;
        }
        j = light->type != GAMELIGHT_INFINITE ? 1 : 0;
        center = (Vec3) { 0 };
        HSD_LObjGetPosition(light->lobj, &lightpos);
        PSVECNormalize(&lightpos, &dir);
        n = 0;
        for (q = 0; q < 40; q++) {
            f32 ray_t;

            if (!(flags[q] & 1)) {
                continue;
            }
            ray_t = 0.0f;
            if (j) {
                PSVECSubtract(&lightpos, &pos[q], &dir);
                PSVECNormalize(&dir, &dir);
            }
            if (dir.y) {
                ray_t = pos[q].y / dir.y;
            }
            shadow_vec.x = -(dir.x * ray_t);
            shadow_vec.y = -pos[q].y;
            shadow_vec.z = -(dir.z * ray_t);
            if (light_shadow_cull_dist > 0.0f) {
                f32 d1;
                f32 d2;

                d1 = PSVECDistance(&eye, &pos[q]);
                candidate.x = shadow_vec.x + pos[q].x;
                candidate.y = shadow_vec.y + pos[q].y;
                candidate.z = shadow_vec.z + pos[q].z;
                d2 = PSVECDistance(&eye, &candidate);
                if (d1 > light_shadow_cull_dist && d2 > light_shadow_cull_dist) {
                    continue;
                }
            }
            if (model_is_in_view(q, NULL, camera_mtx, 1.0f) == 0 && model_is_in_view(q, &shadow_vec, camera_mtx, dir.y) == 0) {
                continue;
            }
            n++;
            flags[q] |= 2;
            center.x += pos[q].x;
            center.z += pos[q].z;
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
        HSD_ViewingRectInit(&rect, &lightpos, &center, &dir, j);
        HSD_ViewingRectAddSphere(&rect, &center, 16.0f);
        HSD_ShadowDeleteObject(light->shadow, NULL);
        shadow_mtx = HSD_CObjGetViewingMtxPtr(light->shadow->camera);
        n = 0;
        for (q = 0; q < 40; q++) {
            HSD_JObj* jobj;
            f32 radius_q;

            if (!(flags[q] & 2)) {
                continue;
            }
            jobj = model_get_joint(q, 0);
            if (jobj == NULL || model_get_alpha(q) <= 0) {
                continue;
            }
            radius_q = model_get_radius_bounds(q);
            if (radius_q > 0.0f) {
                if (!j) {
                    radius_q *= 1.2f;
                }
                HSD_ViewingRectAddSphere(&rect, &pos[q], radius_q);
                HSD_ShadowAddObject(light->shadow, jobj);
                n++;
                radius[q] = radius_q;
                flags[q] |= 4;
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
        if (light_shadow_blur_passes > 0 && light_shadow_blur > 0.0f) {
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
            tex.wrap_s = 0;
            tex.wrap_t = 0;
            tex.min_filter = 1;
            tex.mag_filter = 1;
            tex.lod_bias = 0.0f;
            tex.edge_lod = 0;
            tex.min_lod = 0;
            tex.max_lod = 0;
            texlist[0] = &tex;
            texlist[1] = NULL;
            gfx_begin_frame(0);
            quad.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
            quad.kind = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X2;
            quad.vtx_a = 1;
            quad.vtx_b = 0;
            quad.vtx_prog_lo = GFX_VTX_PROG_ONE_COLOR_UV_POS_X2;
            quad.vtx_prog_hi = 0;
            quad.next = 0;
            quad.flags |= GFX_PRIM_Z_ALWAYS;
            prim_set_blend_mode((GfxPrim*) &quad, 0);
            prim_set_tex_keep_mode((GfxPrim*) &quad, (GameTexBuf*) texlist, 0);
            prim_set_mtx((GfxPrim*) &quad, 1);
            quad.color = (GXColor) { 0x80, 0x80, 0x80, 0x08 };
            for (q = 0; q < 40; q++) {
                f32 half;
                f32 step;
                f32 prev;

                if (!(flags[q] & 4)) {
                    continue;
                }
                if (math_world_to_view(&pos[q], shadow_mtx, &view, &depth) == 0) {
                    continue;
                }
                half = radius[q];
                step = MAX(512.0f / width, 512.0f / height);
                if (step > 1.0f) {
                    step = 1.0f;
                }
                depth = eye_dist / depth;
                view.x *= depth;
                view.y *= depth;
                half *= depth;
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
                step *= light_shadow_blur;
                for (n = 0; n < light_shadow_blur_passes; n++) {
                    prev = half;
                    half -= step;
                    if (half <= 0.0f) {
                        break;
                    }
                    quad.x0 = view.x - prev;
                    quad.y0 = view.y + prev;
                    quad.x1 = view.x + half;
                    quad.y1 = view.y - half;
                    gfx_draw_prim((GfxPrim*) &quad);
                    quad.x0 = view.x - half;
                    quad.y0 = view.y + prev;
                    quad.x1 = view.x + prev;
                    quad.y1 = view.y - half;
                    gfx_draw_prim((GfxPrim*) &quad);
                    quad.x0 = view.x - half;
                    quad.y0 = view.y + half;
                    quad.x1 = view.x + prev;
                    quad.y1 = view.y - prev;
                    gfx_draw_prim((GfxPrim*) &quad);
                    quad.x0 = view.x - prev;
                    quad.y0 = view.y + half;
                    quad.x1 = view.x + half;
                    quad.y1 = view.y - prev;
                    gfx_draw_prim((GfxPrim*) &quad);
                }
            }
            gfx_end_frame(0);
        }
        HSD_CObjEndCurrent();
        HSD_ShadowEndRender(light->shadow);
        HSD_Init_803755A8();
        result = 1;
    }
    light_shadow_result = result;
    return result;
}

/* Whether the last pre-pass rendered a shadow map. */
int light_shadow_drawn(void)
{
    return light_shadow_result != 0;
}
