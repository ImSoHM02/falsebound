// Adapted from doldecomp/melee libs/dolphin/src/dolphin/ax/AX.c @ 3a2a8c0
#include <dolphin.h>

#include "__ax.h"
#include <dolphin/ax.h>

void AXInit(void)
{
#ifdef DEBUG
    OSReport("Initializing AX\n");
#endif
    __AXAllocInit();
    __AXVPBInit();
    __AXSPBInit();
    __AXAuxInit();
    __AXClInit();
    __AXOutInit();
}

void AXQuit(void)
{
#ifdef DEBUG
    OSReport("Shutting down AX\n");
#endif
    __AXAllocQuit();
    __AXVPBQuit();
    __AXSPBQuit();
    __AXAuxQuit();
    __AXClQuit();
    __AXOutQuit();
}
