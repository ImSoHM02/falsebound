#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <game/model.h>
#include <sysdolphin/baselib/cobj.h>
#include <sysdolphin/baselib/dobj.h>
#include <sysdolphin/baselib/jobj.h>
#include <sysdolphin/baselib/mtx.h>
#include <sysdolphin/baselib/pobj.h>

/* Functions of units that are not matched yet; move to their headers later. */
void fn_80090918(void* dst, u8 value, u32 size);
s32 fn_800A5828(s32 model_index, Vec* out);

/* Functions of this unit that are called before their definition. */
HSD_CObj* fn_8009AF34(ModelSetDesc** scene_data);
void fn_80098520(HSD_CObj* cobj, ModelSetDesc** scene_data, s32 set, f32 frame, f32 rate);
s32 fn_800970D0(s32 slot);
void fn_80095500(void* dst, void* src, u32 size);
HSD_JObj* fn_80095694(s32 slot, s32 index);
s32 fn_80095CF8(s32 slot, Vec* out);
s32 fn_80097C08(ModelSlot* m);
s32 fn_800962FC(s32 slot, s32 channel, f32 frame);
f32 fn_8009643C(s32 slot, s32 channel);

s32 fn_80094F68(s32 slot)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (m->state < 0) {
        return 0;
    }
    if (m->loading) {
        return 0;
    }
    if (m->cobj != NULL) {
        HSD_CObjRemoveAnim(m->cobj);
    }
    return 1;
}

HSD_CObj* fn_80094FF8(s32 slot)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return NULL;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return NULL;
    }
    if (m->state < 0) {
        return NULL;
    }
    if (m->loading) {
        return NULL;
    }
    return m->cobj;
}

HSD_CObj* fn_80095060(s32 slot, s32 set, f32 frame, f32 rate)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return NULL;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return NULL;
    }
    if (m->state < 0) {
        return NULL;
    }
    if (m->loading) {
        return NULL;
    }
    if (m->cobj == NULL) {
        m->cobj = fn_8009AF34(m->scene_data);
    }
    if (set >= 0 && set < 9) {
        fn_80098520(m->cobj, m->scene_data, set, frame, rate);
    }
    return m->cobj;
}

/* Calls cb(index, pobj) for every pobj of the joint tree under jobj; mask (if given) selects pobjs by index. */
s32 fn_8009514C(HSD_JObj* jobj, u8* mask, s32* index, void (*cb)(s32, HSD_PObj*))
{
    if (jobj == NULL) {
        return 0;
    }
    if (*index >= 0x100) {
        return 0;
    }
    if (union_type_dobj(jobj)) {
        HSD_DObj* dobj;
        for (dobj = jobj->u.dobj; dobj != NULL; dobj = dobj != NULL ? dobj->next : NULL) {
            HSD_PObj* pobj;
            for (pobj = dobj->pobj; pobj != NULL; pobj = pobj != NULL ? pobj->next : NULL) {
                s32 i = *index;
                s32 byte = i / 8;
                s32 bit = i % 8;
                if ((mask == NULL || (mask[byte] & (1 << bit))) && cb != NULL) {
                    cb(i, pobj);
                }
                if (*index >= 0x100) {
                    return 0;
                }
                (*index)++;
            }
        }
    }
    if (jobj->flags & JOBJ_INSTANCE) {
        return 0;
    }
    for (jobj = jobj != NULL ? jobj->child : NULL; jobj != NULL; jobj = jobj != NULL ? jobj->next : NULL) {
        fn_8009514C(jobj, mask, index, cb);
    }
    return 0;
}

/* Copies the two culling flag bits 0..1 to bits 14..15. */
void fn_800952CC(s32 index, HSD_PObj* pobj)
{
    if (pobj == NULL) {
        return;
    }
    if (pobj->flags & 1) {
        pobj->flags |= 0x4000;
    } else {
        pobj->flags &= ~0x4000;
    }
    if (pobj->flags & 2) {
        pobj->flags |= 0x8000;
    } else {
        pobj->flags &= ~0x8000;
    }
}

/* Copies the culling flag bits 14..15 back to bits 0..1. */
void fn_80095318(s32 index, HSD_PObj* pobj)
{
    if (pobj == NULL) {
        return;
    }
    if (pobj->flags & 0x4000) {
        pobj->flags |= 1;
    } else {
        pobj->flags &= ~1;
    }
    if (pobj->flags & 0x8000) {
        pobj->flags |= 2;
    } else {
        pobj->flags &= ~2;
    }
}

void fn_80095364(s32 index, HSD_PObj* pobj)
{
    if (pobj != NULL) {
        HSD_PObjSetFlags(pobj, 0xC000);
    }
}

s32 fn_80095398(s32 slot, u8* mask, s32 set_flags)
{
    ModelSlot* m;
    void (*cb)(s32, HSD_PObj*) = fn_800952CC;
    s32 index = 0;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (fn_800970D0(slot) == 0) {
        return 0;
    }
    if (set_flags != 0) {
        cb = fn_80095364;
    }
    return fn_8009514C(m->jobj != NULL ? m->jobj->child : NULL, mask, &index, cb);
}

s32 fn_80095478(s32 slot, u8* out)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (out != NULL) {
        fn_80095500(out, m->unkD8, 0x20);
    }
    return m->f212_08 != 0;
}

void fn_80095500(void* dst, void* src, u32 size)
{
    u8* d = dst;
    u8* s = src;

    while (size != 0) {
        *d++ = *s++;
        size--;
    }
}

s32 fn_80095584(s32 slot, u8* mask)
{
    ModelSlot* m;

    if (slot < 0 || slot >= MODEL_SLOT_COUNT) {
        return 0;
    }
    m = g_model_slots[slot];
    if (m == NULL) {
        return 0;
    }
    if (mask != NULL) {
        fn_80095500(m->unkD8, mask, 0x20);
        m->f212_08 = 1;
    } else {
        fn_80090918(m->unkD8, 0, 0x20);
        m->f212_08 = 0;
    }
    return 1;
}

s32 fn_8009562C(s32 slot, s32 index, Vec* out)
{
    HSD_JObj* jobj;

    jobj = fn_80095694(slot, index);
    if (jobj == NULL) {
        return 0;
    }
    if (out == NULL) {
        return 0;
    }
    HSD_JObjSetupMatrix(jobj);
    HSD_MtxGetTranslate(jobj->mtx, out);
    return 1;
}

ModelSlot* g_model_slots[MODEL_SLOT_COUNT];
