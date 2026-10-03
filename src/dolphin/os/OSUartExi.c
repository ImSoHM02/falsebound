// Adapted from doldecomp/melee libs/dolphin/src/dolphin/os/OSUartExi.c @ 3a2a8c0
#include <dolphin/exi.h>
#include <dolphin/os.h>

static unsigned long Chan;
static unsigned long Dev;
static unsigned long serEnabled;
static unsigned long BarnacleEnabled;

// None of the functions in this file were ever used or made public
int InitializeUART();
int ReadUARTN();
int WriteUARTN(void* buf, u32 len);

int InitializeUART()
{
    if ((BarnacleEnabled + 0x5A010000) == 0x5A) {
        return 0;
    }
    if (!(OSGetConsoleType() & 0x10000000)) {
        serEnabled = 0;
        return 2;
    }
    serEnabled = 0xA5FF005A;
    Chan = 0;
    Dev = 1;
    return 0;
}

int ReadUARTN()
{
    return 4;
}

static int QueueLength(void)
{
    unsigned long cmd;

    if (EXISelect(Chan, Dev, 3) == 0) {
        return -1;
    }
    cmd = 0x20010000;
    EXIImm(Chan, &cmd, 4, 1, 0);
    EXISync(Chan);
    EXIImm(Chan, &cmd, 1, 0, 0);
    EXISync(Chan);
    EXIDeselect(Chan);
    return 0x10 - (cmd >> 0x18);
}

int WriteUARTN(void* buf, u32 len)
{
    unsigned long cmd;
    long xLen;
    int qLen;
    char* ptr;
    int locked;
    int error;

    if ((serEnabled + 0x5A010000) != 0x5A) {
        return 2;
    }

    locked = EXILock(Chan, Dev, 0);
    if (locked == 0) {
        return 0;
    } else {
        ptr = (char*) buf;
    }

    while ((u32) ptr - (u32) buf < len) {
        if (*(s8*) ptr == 0xA) {
            *ptr = 0xD;
        }
        ptr++;
    }
    error = 0;
    cmd = 0xA0010000;

    while (len != 0) {
        qLen = QueueLength();
        if (qLen < 0) {
            error = 3;
            break;
        }

        if ((qLen >= 0xC) || (qLen >= len)) {
            if (EXISelect(Chan, Dev, 3) == 0) {
                error = 3;
                break;
            }

            EXIImm(Chan, &cmd, 4, 1, 0);
            EXISync(Chan);

            while ((qLen != 0) && (len != 0)) {
                if ((qLen < 4) && (qLen < len)) {
                    break;
                }

                xLen = len < 4 ? (long) len : 4;

                EXIImm(Chan, buf, xLen, 1, 0);
                (char*) buf += xLen;
                len -= xLen;
                qLen -= xLen;
                EXISync(Chan);
            }
            EXIDeselect(Chan);
        }
    }
    EXIUnlock(Chan);
    return error;
}
