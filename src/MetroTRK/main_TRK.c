// Adapted from doldecomp/melee src/MetroTRK/main_TRK.c @ 3a2a8c0
#include "main_TRK.h"

#include "mainloop.h"
#include "nubinit.h"

static int TRK_mainError;

// The functions are defined in descending address order (docs/matching-notes.md, "Descending address order").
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
