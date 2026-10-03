// Adapted from doldecomp/melee src/MetroTRK/notify.c @ 3a2a8c0
#include "notify.h"

#include "msgbuf.h"
#include "support.h"
#include "targimpl.h"

DSError TRKDoNotifyStopped(u8 cmdId)
{
    DSError result;
    int sp8;
    MessageBuffer* buffer;
    int spC;

    result = TRKGetFreeBuffer(&spC, &buffer);

    if (result == kNoError) {
        result = TRKAppendBuffer1_ui8(buffer, cmdId);

        if (result == kNoError) {
            if (cmdId == kDSNotifyStopped) {
                TRKTargetAddStopInfo(buffer);
            } else {
                TRKTargetAddExceptionInfo(buffer);
            }
        }

        result = TRKRequestSend(buffer, &sp8, 2, 3, 1);

        if (result == kNoError) {
            TRKReleaseBuffer(sp8);
        }

        TRKReleaseBuffer(spC);
    }

    return result;
}
