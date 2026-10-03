// Adapted from doldecomp/melee src/sysdolphin/baselib/object.c @ 3a2a8c0
#include "object.h"

HSD_ClassInfo hsdObj = { ObjInfoInit };

void ObjInfoInit(void)
{
    hsdInitClassInfo(&hsdObj, &hsdClass, "sysdolphin_base_library", "hsd_obj",
                     sizeof(HSD_ObjInfo), sizeof(HSD_Obj));
}
