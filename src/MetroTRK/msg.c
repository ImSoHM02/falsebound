// Adapted from doldecomp/melee src/MetroTRK/msg.c @ 3a2a8c0
#include "msg.h"

#include "dolphin_trk_glue.h"

DSError TRKMessageSend(MessageBuffer* msg)
{
    u8 sum = 0;
    u8 checksum;
    unsigned int i;
    unsigned int j;
    int len;
    int err;
    u8 c;
    u8 c2;

    len = msg->fLength;
    for (i = 0; i < len; i++) {
        sum = sum + msg->fData[i];
    }
    checksum = sum ^ 0xFF;

    err = TRK_WriteUART1(0x7E);
    if (err == 0) {
        for (j = 0; j < msg->fLength; j++) {
            c = msg->fData[j];
            if (c == 0x7E || c == 0x7D) {
                err = TRK_WriteUART1(0x7D);
                c ^= 0x20;
                if (err != 0) {
                    break;
                }
            }
            err = TRK_WriteUART1(c);
            if (err != 0) {
                break;
            }
        }
    }
    if (err == 0) {
        for (j = 0; j < 1; j++) {
            c2 = (u8) checksum;
            if (c2 == 0x7E || c2 == 0x7D) {
                err = TRK_WriteUART1(0x7D);
                c2 ^= 0x20;
                if (err != 0) {
                    break;
                }
            }
            err = TRK_WriteUART1(c2);
            if (err != 0) {
                break;
            }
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
