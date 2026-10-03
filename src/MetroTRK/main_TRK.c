// Adapted from doldecomp/melee src/MetroTRK/main_TRK.c @ 3a2a8c0
#include "main_TRK.h"

#include "mainloop.h"
#include "nubinit.h"

static int TRK_mainError;

// -inline deferred emits functions in reverse source order, so the source
// order here is the reverse of the address order.
int TRK_main(void)
{
    TRK_mainError = TRKInitializeNub();

    if (!TRK_mainError) {
        TRKNubWelcome();
        TRKNubMainLoop();
    }

    return TRK_mainError = TRKTerminateNub();
}

u8 TRKTargetCPUMinorType(void)
{
    return 0x54;
}
