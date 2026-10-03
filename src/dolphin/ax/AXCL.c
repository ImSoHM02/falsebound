// Adapted from doldecomp/melee libs/dolphin/src/dolphin/ax/AXCL.c @ 3a2a8c0
// Reworked for this game's AX revision: modes 0..2 (stereo, surround, Dolby
// Pro Logic II), an optional compressor and no HRTF history.
#include <dolphin.h>

#include "__ax.h"
#include <dolphin/ax.h>

static u16 __AXCommandList[2][384];

static u32 __AXCommandListPosition;
static u16* __AXClWrite;
static u32 __AXCommandListCycles;
static u32 __AXCompressor;
u32 __AXClMode;

static void __AXWriteToCommandList(u16 data);

u32 __AXGetCommandListCycles(void)
{
    return __AXCommandListCycles;
}

u32 __AXGetCommandListAddress(void)
{
    u32 address;

    address = (u32) &__AXCommandList[__AXCommandListPosition][0];
    __AXCommandListPosition += 1;
    __AXCommandListPosition &= 1;
    __AXClWrite = (void*) &__AXCommandList[__AXCommandListPosition][0];
    return address;
}

static void __AXWriteToCommandList(u16 data)
{
    *__AXClWrite = data;
    __AXClWrite++;
}

void __AXNextFrame(void* sbuffer, void* buffer)
{
    u32 data;
    u16* pCommandList;

    __AXCommandListCycles = 0x1A9;
    pCommandList = __AXClWrite;
    data = __AXGetStudio();
    __AXWriteToCommandList(0);
    __AXWriteToCommandList((u16) (data >> 0x10U));
    __AXWriteToCommandList((u16) (data));
    __AXCommandListCycles += 0x2E44;
    switch (__AXClMode) {
    case 0:
        __AXWriteToCommandList(7);
        __AXWriteToCommandList((u16) ((u32) sbuffer >> 0x10));
        __AXWriteToCommandList((u32) sbuffer);
        __AXCommandListCycles += 0x546;
        break;
    case 1:
        __AXWriteToCommandList(0x11);
        __AXWriteToCommandList((u16) ((u32) sbuffer >> 0x10));
        __AXWriteToCommandList((u32) sbuffer);
        __AXCommandListCycles += 0x5E6;
        break;
    case 2:
        break;
    default:
        ASSERTMSGLINE(193, 0, "Unknown AX mode!");
    }
    data = (u32) __AXGetPBs();
    __AXWriteToCommandList(2U);
    __AXWriteToCommandList((u16) (data >> 0x10U));
    __AXWriteToCommandList((u16) data);
    __AXWriteToCommandList(3U);
    if ((u32) __AXClMode == 2U) {
        __AXGetAuxAInput(&data);
        if (data != 0) {
            __AXWriteToCommandList(0x13U);
            __AXWriteToCommandList((u16) (data >> 0x10U));
            __AXWriteToCommandList((u16) data);
            __AXGetAuxAInputRs(&data);
            __AXWriteToCommandList((u16) (data >> 0x10U));
            __AXWriteToCommandList((u16) data);
            __AXGetAuxAOutput(&data);
            __AXWriteToCommandList((u16) (data >> 0x10U));
            __AXWriteToCommandList((u16) data);
            __AXGetAuxAOutputR(&data);
            __AXWriteToCommandList((u16) (data >> 0x10U));
            __AXWriteToCommandList((u16) data);
            __AXGetAuxAOutputLs(&data);
            __AXWriteToCommandList((u16) (data >> 0x10U));
            __AXWriteToCommandList((u16) data);
            __AXGetAuxAOutputRs(&data);
            __AXWriteToCommandList((u16) (data >> 0x10U));
            __AXWriteToCommandList((u16) data);
            __AXCommandListCycles += 0xDED;
        }
        __AXWriteToCommandList(0x10U);
        __AXGetAuxBInputDpl2(&data);
        __AXWriteToCommandList((u16) (data >> 0x10U));
        __AXWriteToCommandList((u16) data);
        __AXGetAuxBOutputDpl2(&data);
        __AXWriteToCommandList((u16) (data >> 0x10U));
        __AXWriteToCommandList((u16) data);
        __AXCommandListCycles += 0xDED;
    } else {
        __AXGetAuxAInput(&data);
        if (data != 0) {
            __AXWriteToCommandList(4U);
            __AXWriteToCommandList((u16) (data >> 0x10U));
            __AXWriteToCommandList((u16) data);
            __AXGetAuxAOutput(&data);
            __AXWriteToCommandList((u16) (data >> 0x10U));
            __AXWriteToCommandList((u16) data);
            __AXCommandListCycles += 0xDED;
        }
        __AXGetAuxBInput(&data);
        if (data != 0) {
            __AXWriteToCommandList(5U);
            __AXCommandListCycles += 0xDED;
            __AXWriteToCommandList((u16) (data >> 0x10U));
            __AXWriteToCommandList((u16) data);
            __AXGetAuxBOutput(&data);
            __AXWriteToCommandList((u16) (data >> 0x10U));
            __AXWriteToCommandList((u16) data);
        }
    }
    if (__AXCompressor != 0) {
        __AXWriteToCommandList(0x12);
        __AXWriteToCommandList(0x8000);
        __AXWriteToCommandList(0xA);
        __AXWriteToCommandList((u16) ((u32) __AXCompressorTable >> 0x10U));
        __AXWriteToCommandList((u16) (u32) __AXCompressorTable);
        __AXCommandListCycles += 0xBB8;
    }
    __AXWriteToCommandList(0xEU);
    __AXWriteToCommandList((u16) ((u32) sbuffer >> 0x10U));
    __AXWriteToCommandList((u32) sbuffer);
    __AXWriteToCommandList((u16) ((u32) buffer >> 0x10U));
    __AXWriteToCommandList((u32) buffer);
    __AXCommandListCycles += 0x2710;
    __AXWriteToCommandList(0xFU);
    __AXCommandListCycles += 2;
    DCFlushRange(pCommandList, 0x300);
}

void __AXClInit(void)
{
#ifdef DEBUG
    OSReport("Initializing AXCL code module\n");
#endif
    ASSERTLINE(0xF2, ((u32) &__AXCommandList[0][0] & 0x1F) == 0);
    ASSERTLINE(0xF3, ((u32) &__AXCommandList[1][0] & 0x1F) == 0);
    __AXClMode = 0;
    __AXCommandListPosition = 0;
    __AXClWrite = (void*) &__AXCommandList;
    __AXCompressor = 1;
}

void __AXClQuit(void)
{
#ifdef DEBUG
    OSReport("Shutting down AXCL code module\n");
#endif
}

void AXSetMode(u32 mode)
{
    if (__AXClMode != mode) {
        __AXClMode = mode;
    }
}

u32 AXGetMode(void)
{
    return __AXClMode;
}

void AXSetCompressor(u32 compressor)
{
    __AXCompressor = compressor;
}
