// Adapted from doldecomp/melee libs/dolphin/src/dolphin/pad/pad.c @ 3a2a8c0
// (this SDK revision keeps PADSetSamplingRate and its tables in SI as
// SISetSamplingRate; Melee has no SISamplingRate.c)
#include <dolphin.h>
#include <dolphin/hw_regs.h>

typedef struct XY {
    /* 0x00 */ u16 line;
    /* 0x02 */ u8 count;
    /* 0x03 */ u8 pad;
} XY;

static XY XYNTSC[12] = { { 0xF6, 0x02 }, { 0x0F, 0x12 }, { 0x1E, 0x09 },
                         { 0x2C, 0x06 }, { 0x34, 0x05 }, { 0x41, 0x04 },
                         { 0x57, 0x03 }, { 0x57, 0x03 }, { 0x57, 0x03 },
                         { 0x83, 0x02 }, { 0x83, 0x02 }, { 0x83, 0x02 } };

static XY XYPAL[12] = { { 0x128, 0x02 }, { 0x0F, 0x15 }, { 0x1D, 0x0B },
                        { 0x2D, 0x07 },  { 0x34, 0x06 }, { 0x3F, 0x05 },
                        { 0x4E, 0x04 },  { 0x68, 0x03 }, { 0x68, 0x03 },
                        { 0x68, 0x03 },  { 0x68, 0x03 }, { 0x9C, 0x02 } };

static u32 SamplingRate;

void SISetSamplingRate(u32 msec)
{
    XY* xy;
    BOOL enabled;
    u32 tv;

    ASSERTMSGLINE(0x0, (msec <= 11),
                  "SISetSamplingRate(): out of rage (0 <= msec <= 11)");

    if (msec > 11) {
        msec = 11;
    }
    enabled = OSDisableInterrupts();
    SamplingRate = msec;

    tv = VIGetTvFormat();
    switch (tv) {
    case VI_NTSC:
    case VI_MPAL:
    case VI_EURGB60:
        xy = XYNTSC;
        break;
    case VI_PAL:
        xy = XYPAL;
        break;
    default:
        OSReport("SISetSamplingRate: unknown TV format. Use default.");
        msec = 0;
        xy = XYNTSC;
        break;
    }

    SISetXY(((__VIRegs[54] & 1) ? 2 : 1) * xy[msec].line, xy[msec].count);
    OSRestoreInterrupts(enabled);
}

void SIRefreshSamplingRate(void)
{
    SISetSamplingRate(SamplingRate);
}
