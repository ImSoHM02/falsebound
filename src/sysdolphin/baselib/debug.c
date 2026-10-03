// Adapted from doldecomp/melee src/sysdolphin/baselib/debug.c @ 3a2a8c0
#include "debug.h"

#include <stdio.h>

#include <dolphin/os.h>

OSContext HSD_Debug_804C2608;

static ReportCallback reportCallback;
static PanicCallback panicCallback;
static __io_proc logFunc;

// Hand-written assembly in the original: a copy of OSSaveContext's debug
// variant that always saves into the debug context.
asm void HSD_DebugSaveContext(void)
{
    // clang-format off
  nofralloc
  mtspr   SPRG0, r3
  lis     r3, HSD_Debug_804C2608@ha
  addi    r3, r3, HSD_Debug_804C2608@l
  stmw    r0, 0(r3)
  mfspr   r4, SPRG0
  stw     r4, 12(r3)
  mfspr   r4, GQR0
  stw     r4, 0x1a4(r3)
  mfspr   r4, GQR1
  stw     r4, 0x1a8(r3)
  mfspr   r4, GQR2
  stw     r4, 0x1ac(r3)
  mfspr   r4, GQR3
  stw     r4, 0x1b0(r3)
  mfspr   r4, GQR4
  stw     r4, 0x1b4(r3)
  mfspr   r4, GQR5
  stw     r4, 0x1b8(r3)
  mfspr   r4, GQR6
  stw     r4, 0x1bc(r3)
  mfspr   r4, GQR7
  stw     r4, 0x1c0(r3)
  mfcr    r4
  stw     r4, 0x80(r3)
  mflr    r4
  stw     r4, 0x84(r3)
  mfctr   r4
  stw     r4, 0x88(r3)
  mfxer   r4
  stw     r4, 0x8c(r3)
  mfspr   r4, SRR0
  stw     r4, 0x198(r3)
  mfspr   r4, SRR1
  stw     r4, 0x19c(r3)
  lhz     r4, 0x1a2(r3)
  ori     r4, r4, 1
  sth     r4, 0x1a2(r3)
  b       OSFillFPUContext
    // clang-format on
}

static int report_func(__file_handle arg0, unsigned char* arg1, size_t* arg2,
                       __idle_proc arg3)
{
    if (reportCallback != NULL) {
        reportCallback(arg1, *arg2);
    }
    logFunc(arg0, arg1, arg2, arg3);
    return 0;
}

void HSD_LogInit(void)
{
    if (logFunc == NULL) {
        logFunc = stdout->write_proc;
    }
    stdout->write_proc = report_func;
    stdout->state.error = 0;
}

void __assert(const char* str, u32 arg1, const char* arg2)
{
    OSReport("assertion \"%s\" failed", arg2);
    HSD_Panic(str, arg1, "");
}

void HSD_Panic(const char* arg0, u32 line, const char* arg2)
{
    if (panicCallback != NULL) {
        HSD_DebugSaveContext();
        OSReport("%s in %s on line %d.\n", arg2, arg0, line);
        panicCallback(&HSD_Debug_804C2608);
    }
    OSPanic(arg0, line, arg2);
}

void HSD_SetReportCallback(ReportCallback cb)
{
    reportCallback = cb;
}

void HSD_SetPanicCallback(PanicCallback cb)
{
    panicCallback = cb;
}
