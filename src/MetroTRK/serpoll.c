// Adapted from doldecomp/melee src/MetroTRK/serpoll.c @ 3a2a8c0
#include "serpoll.h"

#include "dolphin_trk_glue.h"
#include "msgbuf.h"
#include "msghndlr.h"
#include "nubevent.h"

void* gTRKInputPendingPtr;
static FramingState gTRKFramingState;

MessageBufferID TRKTestForPacket(void)
{
    u8 inputByte;
    DSError err = kNoError;
    int ok;
    MessageBufferID id;
    int pollErr;

    pollErr = TRK_ReadUARTPoll(&inputByte);
    while (pollErr == 0 && err == kNoError) {
        if (gTRKFramingState.fReceiveState != kInFrame) {
            gTRKFramingState.fEscape = 0;
        }

        switch (gTRKFramingState.fReceiveState) {
        case kWaitFlag:
            if ((int) inputByte == 0x7E) {
                err = TRKGetFreeBuffer(&gTRKFramingState.fBufferID,
                                       &gTRKFramingState.fBuffer);
                gTRKFramingState.fFCS = 0;
                gTRKFramingState.fReceiveState = kFoundFlag;
            }
            break;
        case kFoundFlag:
            if ((int) inputByte == 0x7E) {
                break;
            }
            gTRKFramingState.fReceiveState = kInFrame;
        case kInFrame:
            if ((s8) inputByte == 0x7E) {
                if (gTRKFramingState.fEscape != 0) {
                    TRKStandardACK(gTRKFramingState.fBuffer, kDSReplyNAK,
                                   kDSReplyEscapeError);
                    if (gTRKFramingState.fBufferID != -1) {
                        TRKReleaseBuffer(gTRKFramingState.fBufferID);
                        gTRKFramingState.fBufferID = -1;
                    }
                    gTRKFramingState.fBuffer = NULL;
                    gTRKFramingState.fReceiveState = kWaitFlag;
                    break;
                }
                if (gTRKFramingState.fBuffer->fLength < 2) {
                    TRKStandardACK(gTRKFramingState.fBuffer, kDSReplyNAK,
                                   kDSReplyPacketSizeError);
                    if (gTRKFramingState.fBufferID != -1) {
                        TRKReleaseBuffer(gTRKFramingState.fBufferID);
                        gTRKFramingState.fBufferID = -1;
                    }
                    ok = 0;
                    gTRKFramingState.fBuffer = NULL;
                    gTRKFramingState.fReceiveState = kWaitFlag;
                } else {
                    ok = 1;
                    gTRKFramingState.fBuffer->fPosition = 0;
                    gTRKFramingState.fBuffer->fLength--;
                }
                if (ok) {
                    id = gTRKFramingState.fBufferID;
                    gTRKFramingState.fBuffer = NULL;
                    gTRKFramingState.fBufferID = -1;
                    gTRKFramingState.fReceiveState = kWaitFlag;
                    return id;
                }
                gTRKFramingState.fReceiveState = kWaitFlag;
                break;
            }
            if (gTRKFramingState.fEscape != 0) {
                inputByte ^= 0x20;
                gTRKFramingState.fEscape = 0;
            } else if ((s8) inputByte == 0x7D) {
                gTRKFramingState.fEscape = 1;
                break;
            }
            err = TRKAppendBuffer1_ui8(gTRKFramingState.fBuffer, inputByte);
            gTRKFramingState.fFCS += inputByte;
            break;
        case kFrameOverflow:
            if ((int) inputByte == 0x7E) {
                if (gTRKFramingState.fBufferID != -1) {
                    TRKReleaseBuffer(gTRKFramingState.fBufferID);
                    gTRKFramingState.fBufferID = -1;
                }
                gTRKFramingState.fBuffer = NULL;
                gTRKFramingState.fReceiveState = kWaitFlag;
            }
            break;
        }
        pollErr = TRK_ReadUARTPoll(&inputByte);
    }
    return -1;
}

void TRKGetInput(void)
{
    MessageBuffer* msgbuffer;
    MessageBufferID bufID;
    u8 command;

    bufID = TRKTestForPacket();

    if (bufID != -1) {
        msgbuffer = TRKGetBuffer(bufID);
        TRKSetBufferPosition(msgbuffer, 0);
        TRKReadBuffer1_ui8(msgbuffer, &command);
        if (command < 0x80) {
            TRKProcessInput(bufID);
        } else {
            TRKReleaseBuffer(bufID);
        }
    }
}

void TRKProcessInput(MessageBufferID bufID)
{
    NubEvent event;

    TRKConstructEvent(&event, 2);
    event.fMessageBufferID = bufID;
    gTRKFramingState.fBufferID = -1;
    TRKPostEvent(&event);
}

DSError TRKInitializeSerialHandler(void)
{
    gTRKFramingState.fBufferID = -1;
    gTRKFramingState.fReceiveState = 0;
    gTRKFramingState.fEscape = 0;
    return kNoError;
}

DSError TRKTerminateSerialHandler(void)
{
    return kNoError;
}
