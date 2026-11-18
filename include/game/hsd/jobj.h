/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * The game's view of HSD's JObj API (sysdolphin/baselib/jobj.h). Konami's code
 * calls the header's `static inline` accessors, which the game's code does not
 * inline: they are emitted as out-of-line functions inside the calling
 * unit (HSD_JObjSetTranslate, HSD_JObjSetRotation and
 * HSD_JObjSetScale in game/model.c). Two
 * things differ from the copy of jobj.h that the HSD units use:
 *
 *  - The assert line numbers of this game's HSD revision are two lower than
 *    Melee's for the accessors below (HSD_ASSERT stores the line explicitly
 *    under MUST_MATCH). So the three used so far are redefined here.
 *  - HSD_JObjSetupMatrix and HSD_JObjMtxIsDirty are ordinary functions of the HSD
 *    library; jobj.h only defines inline copies of them for the HSD units, which
 *    would be emitted into the game unit. They are renamed and declared extern.
 *
 * This file must keep the name jobj.h: __FILE__ ("jobj.h") ends up in the
 * assert strings.
 */
#ifndef GAME_HSD_JOBJ_H
#define GAME_HSD_JOBJ_H

#include <sysdolphin/baselib/debug.h>

#define HSD_JObjSetupMatrix HSD_JObjSetupMatrix_inline
#define HSD_JObjMtxIsDirty HSD_JObjMtxIsDirty_inline
#define HSD_JObjSetRotation HSD_JObjSetRotation_melee
#define HSD_JObjSetScale HSD_JObjSetScale_melee
#define HSD_JObjSetTranslate HSD_JObjSetTranslate_melee
#include <sysdolphin/baselib/jobj.h>
#undef HSD_JObjSetupMatrix
#undef HSD_JObjMtxIsDirty
#undef HSD_JObjSetRotation
#undef HSD_JObjSetScale
#undef HSD_JObjSetTranslate

void HSD_JObjSetupMatrix(HSD_JObj* jobj);

static inline void HSD_JObjSetRotation(HSD_JObj* jobj, Quaternion* rotate)
{
    HSD_ASSERT(616, jobj);
    HSD_ASSERT(617, rotate);
    jobj->rotate = *rotate;
    if (!(jobj->flags & JOBJ_MTX_INDEP_SRT)) {
        (HSD_JObjSetMtxDirty)(jobj);
    }
}

static inline void HSD_JObjSetScale(HSD_JObj* jobj, Vec3* scale)
{
    HSD_ASSERT(758, jobj);
    HSD_ASSERT(759, scale);
    jobj->scale = *scale;
    if (!(jobj->flags & JOBJ_MTX_INDEP_SRT)) {
        (HSD_JObjSetMtxDirty)(jobj);
    }
}

static inline void HSD_JObjSetTranslate(HSD_JObj* jobj, Vec3* translate)
{
    HSD_ASSERT(914, jobj);
    HSD_ASSERT(915, translate);
    jobj->translate = *translate;
    if (!(jobj->flags & JOBJ_MTX_INDEP_SRT)) {
        (HSD_JObjSetMtxDirty)(jobj);
    }
}

#endif /* GAME_HSD_JOBJ_H */
