// Adapted from doldecomp/melee src/MetroTRK/nubinit.c @ 3a2a8c0
#include "nubinit.h"

#include "dispatch.h"
#include "dolphin_trk.h"
#include "dolphin_trk_glue.h"
#include "msgbuf.h"
#include "serpoll.h"
#include "targimpl.h"
#include "usr_put.h"

bool gTRKBigEndian;

static inline int TRKNubStepOk(int err, int ok)
{
    return err == ok;
}

DSError TRKInitializeNub(void)
{
    DSError result;
    DSError resultTemp;

    result = TRKInitializeEndian();

    if (TRKNubStepOk(result, kNoError)) {
        usr_put_initialize();
    }

    if (TRKNubStepOk(result, kNoError)) {
        result = TRKInitializeEventQueue();
    }

    if (result == kNoError) {
        result = TRKInitializeMessageBuffers();
    }

    // v0.1 only
    if (result == kNoError) {
        result = TRKInitializeDispatcher();
    }

    if (TRKNubStepOk(result, kNoError)) {
        // 0xE100 only on v0.1
        resultTemp =
            TRKInitializeIntDrivenUART(0xE100, 1, 0, &gTRKInputPendingPtr);
        TRKTargetSetInputPendingPtr(gTRKInputPendingPtr);
        if (resultTemp != kNoError) {
            result = resultTemp;
        }
    }

    if (TRKNubStepOk(result, kNoError)) {
        result = TRKInitializeSerialHandler();
    }

    if (TRKNubStepOk(result, kNoError)) {
        result = TRKInitializeTarget();
    }

    return result;
}

DSError TRKTerminateNub(void)
{
    TRKTerminateSerialHandler();
    return kNoError;
}

void TRKNubWelcome(void)
{
    TRK_board_display("MetroTRK for GAMECUBE v0.10");
}

DSError TRKInitializeEndian(void)
{
    u8 bendian[4];
    DSError result = kNoError;

    gTRKBigEndian = true;

    bendian[0] = 0x12;
    bendian[1] = 0x34;
    bendian[2] = 0x56;
    bendian[3] = 0x78;

    if (*(u32*) bendian == 0x12345678) {
        gTRKBigEndian = true;
    } else if (*(u32*) bendian == 0x78563412) {
        gTRKBigEndian = false;
    } else {
        result = kStepError;
    }

    return result;
}
