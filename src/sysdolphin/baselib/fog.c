// Adapted from doldecomp/melee src/sysdolphin/baselib/fog.c @ 3a2a8c0
#include "fog.h"

#include "aobj.h"
#include "class.h"
#include "cobj.h"
#include "debug.h"
#include "object.h"
#include <string.h>
#include <dolphin/gx/GXPixel.h>
#include <dolphin/mtx.h>

static void FogInfoInit(void);
static void FogAdjInfoInit(void);

HSD_FogInfo hsdFog = { FogInfoInit };
HSD_ClassInfo hsdFogAdj = { FogAdjInfoInit };

static inline HSD_FogAdj* HSD_FogGetFogAdj(HSD_Fog* fog)
{
    return fog != NULL ? fog->fog_adj : NULL;
}

void HSD_FogSet(HSD_Fog* fog)
{
    Mtx44 mtx;
    GXFogAdjTable tbl;
    f32 vp[6];
    f32 proj[7];
    HSD_FogAdj* adj;
    HSD_CObj* cobj;
    u32 flags;
    int x;
    int w;
    Mtx44* mp;

    if (fog == NULL) {
        GXColor black = { 0, 0, 0, 0 };
        GXSetFog(0, 0.0F, 0.0F, 0.0F, 0.0F, black);
        return;
    }
    cobj = HSD_CObjGetCurrent();
    if (cobj == NULL) {
        HSD_Panic(__FILE__, 0x57, "You must specify CObj first.\n");
    }
    GXSetFog(fog->type, fog->start, fog->end, HSD_CObjGetNear(cobj),
             HSD_CObjGetFar(cobj), fog->color);

    adj = HSD_FogGetFogAdj(fog);
    flags = HSD_FogAdjGetFlags(adj);
    if (adj != NULL && (flags & 7) != 0) {
        GXGetViewportv(vp);
        if (flags & 1) {
            int center = adj != NULL ? adj->center : -1;
            x = vp[0] + vp[2] * (center + 320) / 640.0F;
        } else {
            x = vp[0] + vp[2] / 2;
        }
        if (flags & 2) {
            w = adj != NULL ? adj->width : -1;
        } else {
            w = vp[2];
        }
        if (flags & 4) {
            mp = adj != NULL ? &adj->mtx : NULL;
        } else {
            mp = &mtx;
            memset(mp, 0, sizeof(Mtx44));
            GXGetProjectionv(proj);
            switch ((s32) proj[0]) {
            case 0:
                mtx[0][0] = proj[1];
                mtx[0][2] = proj[2];
                mtx[1][1] = proj[3];
                mtx[1][2] = proj[4];
                mtx[2][2] = proj[5];
                mtx[2][3] = proj[6];
                mtx[3][2] = -1.0F;
                break;
            default:
                mtx[0][0] = proj[1];
                mtx[0][3] = proj[2];
                mtx[1][1] = proj[3];
                mtx[1][3] = proj[4];
                mtx[2][2] = proj[5];
                mtx[2][3] = proj[6];
                mtx[3][3] = 1.0F;
                break;
            }
        }
        GXInitFogAdjTable(&tbl, w, *mp);
        GXSetFogRangeAdj(1, x, &tbl);
    } else {
        GXSetFogRangeAdj(0, 0, NULL);
    }
}

HSD_Fog* HSD_FogAlloc(void)
{
    HSD_Fog* fog = hsdNew(HSD_OBJECT_INFO(&hsdFog));
    HSD_ASSERT(0xA0, fog);
    return fog;
}

HSD_Fog* HSD_FogLoadDesc(HSD_FogDesc* desc)
{
    HSD_Fog* fog = HSD_FogAlloc();
    HSD_ASSERT(0xAD, fog);
    HSD_FogInit(fog, desc);
    if (desc->fogadjdesc != NULL) {
        fog->fog_adj = HSD_FogAdjLoadDesc(desc->fogadjdesc);
    }
    return fog;
}

void HSD_FogInit(HSD_Fog* fog, HSD_FogDesc* desc)
{
    if (fog != NULL) {
        if (desc != NULL) {
            fog->type = desc->type;
            fog->start = desc->start;
            fog->end = desc->end;
            fog->color = desc->color;
        } else {
            f32 v[6];
            GXGetViewportv(v);
            fog->type = GX_FOG_LIN;
            fog->start = v[4];
            fog->end = v[5];
            fog->color.r = 0xFF;
            fog->color.g = 0xFF;
            fog->color.b = 0xFF;
            fog->color.a = 0xFF;
        }
    }
}

HSD_FogAdj* HSD_FogAdjAlloc(void)
{
    HSD_FogAdj* adj = hsdNew(&hsdFogAdj);
    HSD_ASSERT(0xEA, adj);
    return adj;
}

HSD_FogAdj* HSD_FogAdjLoadDesc(HSD_FogAdjDesc* desc)
{
    HSD_FogAdj* adj = HSD_FogAdjAlloc();
    HSD_ASSERT(0xFA, adj);
    HSD_FogAdjInit(adj, desc);
    return adj;
}

void HSD_FogAdjInit(HSD_FogAdj* adj, HSD_FogAdjDesc* desc)
{
    if (adj != NULL) {
        if (desc != NULL) {
            adj->flags = desc->flags;
            adj->width = desc->width;
            adj->center = desc->center;
            memcpy(adj->mtx, desc->mtx, sizeof(Mtx44));
        } else {
            adj->flags = 0;
            adj->width = 0;
            adj->center = 0;
            memset(adj->mtx, 0, sizeof(Mtx44));
        }
    }
}

u32 HSD_FogAdjGetFlags(HSD_FogAdj* adj)
{
    return adj != NULL ? adj->flags : 0;
}

/// HSD_FogAddAnim ?
void HSD_Fog_8037DE7C(HSD_Fog* fog, HSD_AObjDesc* desc)
{
    if (fog != NULL) {
        if (fog->aobj != NULL) {
            HSD_AObjRemove(fog->aobj);
        }
        fog->aobj = HSD_AObjLoadDesc(desc);
    }
}

void HSD_FogReqAnim(HSD_Fog* fog, f32 frame)
{
    HSD_FogReqAnimByFlags(fog, 0x7FF, frame);
}

void HSD_FogReqAnimByFlags(HSD_Fog* fog, u32 flags, f32 frame)
{
    if (fog == NULL || !(flags & 0x200)) {
        return;
    }
    HSD_AObjReqAnim(fog->aobj, frame);
}

void HSD_FogInterpretAnim(HSD_Fog* fog)
{
    if (fog != NULL) {
        HSD_AObjInterpretAnim(fog->aobj, fog, FogUpdateFunc);
    }
}

void FogUpdateFunc(void* obj, enum_t type, HSD_ObjData* val)
{
    HSD_Fog* fog = obj;
    if (fog != NULL) {
        switch (type) {
        case 1:
            fog->start = val->fv;
            break;
        case 2:
            fog->end = val->fv;
            break;
        case 5:
            fog->color.r = 255.0F * val->fv;
            break;
        case 6:
            fog->color.g = 255.0F * val->fv;
            break;
        case 7:
            fog->color.b = 255.0F * val->fv;
            break;
        case 8:
            fog->color.a = 255.0F * val->fv;
            break;
        case 20: {
            int n = val->fv;
            HSD_FogAdj* adj = HSD_FogGetFogAdj(fog);
            if (adj != NULL) {
                if (n <= -320) {
                    adj->center = -320;
                } else if (n >= 320) {
                    adj->center = 320;
                } else {
                    adj->center = n;
                }
            }
        } break;
        case 21: {
            int n = val->fv;
            HSD_FogAdj* adj = HSD_FogGetFogAdj(fog);
            if (adj != NULL) {
                if (n <= 0) {
                    adj->width = 0;
                } else if (n >= 640) {
                    adj->width = 640;
                } else {
                    adj->width = n;
                }
            }
        } break;
        }
    }
}

static void FogRelease(HSD_Fog* fog)
{
    if (fog->fog_adj != NULL) {
        HSD_FogAdj* adj = fog->fog_adj;
        if (ref_DEC(adj)) {
            if (adj != NULL) {
                HSD_OBJECT_METHOD(adj)->release((HSD_Class*) adj);
                HSD_OBJECT_METHOD(adj)->destroy((HSD_Class*) adj);
            }
        }
    }
    HSD_AObjRemove(fog->aobj);
    HSD_OBJECT_PARENT_INFO(&hsdFog)->release((HSD_Class*) fog);
}

static void FogInfoInit(void)
{
    hsdInitClassInfo(HSD_CLASS_INFO(&hsdFog), &hsdObj,
                     "sysdolphin_base_library", "hsd_fog", sizeof(HSD_FogInfo),
                     sizeof(HSD_Fog));
    HSD_CLASS_INFO(&hsdFog)->release = (void*) FogRelease;
    hsdFog.update = FogUpdateFunc;
}

static void FogAdjInfoInit(void)
{
    hsdInitClassInfo(HSD_CLASS_INFO(&hsdFogAdj), &hsdObj,
                     "sysdolphin_base_library", "hsd_fogadj",
                     sizeof(HSD_FogAdjInfo), sizeof(HSD_FogAdj));
}
