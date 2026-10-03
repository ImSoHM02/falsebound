// Adapted from doldecomp/melee src/MetroTRK/msg.c @ 3a2a8c0
#include "msg.h"

#include "dolphin_trk_glue.h"

DSError TRKMessageSend(MessageBuffer* msg)
{
    u8 checksum = 0;
    u32 i;
    int err;
    u8 c;

    for (i = 0; i < msg->fLength; i++) {
        checksum += msg->fData[i];
    }
    checksum = ~checksum;

    err = TRK_WriteUART1(0x7E);
    for (i = 0; err == 0 && i < msg->fLength; i++) {
        c = msg->fData[i];
        if (c == 0x7E || c == 0x7D) {
            err = TRK_WriteUART1(0x7D);
            c ^= 0x20;
        }
        if (err != 0) {
            break;
        }
        err = TRK_WriteUART1(c);
        if (err != 0) {
            break;
        }
    }

    if (err == 0) {
        c = checksum;
        if (c == 0x7E || c == 0x7D) {
            err = TRK_WriteUART1(0x7D);
            c ^= 0x20;
        }
        if (err == 0) {
            err = TRK_WriteUART1(c);
        }
    }

    if (err == 0) {
        err = TRK_WriteUART1(0x7E);
    }
    if (err == 0) {
        err = TRK_WriteUARTFlush();
    }
    return err;
}
