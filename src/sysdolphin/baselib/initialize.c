// Adapted from doldecomp/melee src/sysdolphin/baselib/initialize.c @ 3a2a8c0
#include "initialize.h"

#include <stdarg.h>

#include "aobj.h"
#include "class.h"
#include "debug.h"
#include "displayfunc.h"
#include "fobj.h"
#include "id.h"
#include "list.h"
#include "lobj.h"
#include "mtx.h"
#include "objalloc.h"
#include "random.h"
#include "robj.h"
#include "shadow.h"
#include "state.h"
#include "synth.h"
#include "tev.h"
#include "video.h"
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>

static void HSD_DVDInit(void);
static void HSD_GXInit(void);
static void HSD_OSInit(void);
static void HSD_ObjInit(void);

static HSD_MemReport memReport;
static void* FrameBuffer[HSD_VI_XFB_MAX];
static HSD_RenderPass current_render_pass;
int invalidate_flags;
s32 shown;
int iparam_heap_size;
s32 init_done;
int current_pix_fmt;
GXFifoObj* DefaultFifoObj;
void* preset_heap_hi;
void* preset_heap_lo;
static void* hsd_heap_next_arena_hi;
static void* hsd_heap_next_arena_lo;

static OSHeapHandle current_heap = -1;
GXRenderModeObj* rmode = &GXNtsc480IntDf;
int current_z_fmt = GX_ZC_MID;
u32 iparam_fifo_size = HSD_DEFAULT_FIFO_SIZE;
int iparam_xfb_max_num = HSD_DEFAULT_XFB_MAX_NUM;
int iparam_heap_max_num = 4;
u32 iparam_audio_heap_size = HSD_DEFAULT_AUDIO_SIZE;
static GXColor HSD_Init_804D5E1C = { 0 };

/* Not present in the DOL (dead-stripped). It is the first reference to
 * FrameBuffer in the unit, which puts FrameBuffer ahead of memReport in .bss. */
void** HSD_GetFrameBuffers(void)
{
    return FrameBuffer;
}

void HSD_InitComponent(void)
{
    GXFifoObj* fifo;

    OSInit();
    DVDInit();
    HSD_AllocateXFB(iparam_xfb_max_num, rmode);
    fifo = HSD_AllocateFifo(iparam_fifo_size);
    DefaultFifoObj = GXInit(fifo, iparam_fifo_size);
    memReport.gxfifo = iparam_fifo_size;
    HSD_OSInit();
    {
        HSD_VIStatus vi_status;
        GXColor black = { 0, 0, 0, 0 };

        vi_status.rmode = *rmode;
        vi_status.black = GX_TRUE;
        vi_status.vf = GX_TRUE;
        vi_status.gamma = GX_GM_1_0;
        vi_status.clear_clr = black;
        vi_status.clear_z = GX_MAX_Z24;
        vi_status.update_clr = GX_ENABLE;
        vi_status.update_alpha = GX_ENABLE;
        vi_status.update_z = GX_ENABLE;

        HSD_VIInit(&vi_status, FrameBuffer[0], FrameBuffer[1], FrameBuffer[2]);
    }

    HSD_GXInit();
    HSD_DVDInit();
    HSD_IDSetup();
    VIWaitForRetrace();
    HSD_ObjInit();
    init_done = true;
}

void HSD_GXSetFifoObj(GXFifoObj* fifo)
{
    memReport.gxfifo = iparam_fifo_size;
    DefaultFifoObj = fifo;
}

void HSD_DVDInit(void) {}

void** HSD_AllocateXFB(s32 nbuffer, GXRenderModeObj* rm)
{
    u32 fb_size;
    uintptr_t arena_lo;
    uintptr_t arena_hi;
    s32 i;

    if (rm == NULL) {
        return NULL;
    }
    fb_size = ((rm->fbWidth + 0xF) & 0xFFF0) * rm->xfbHeight * 2;
    arena_lo = OSRoundUp32B(OSGetArenaLo());
    arena_hi = OSRoundDown32B(OSGetArenaHi());
    memReport.xfb = fb_size * nbuffer;
    if (arena_lo == arena_hi) {
        for (i = 0; i < nbuffer; i++) {
            FrameBuffer[i] = OSAllocFromHeap(__OSCurrHeap, fb_size);
        }
    } else {
        for (i = 0; i < nbuffer; i++) {
            FrameBuffer[i] = (void*) arena_lo;
            arena_lo = OSRoundUp32B(arena_lo + fb_size);
        }
        if (arena_lo > arena_hi) {
            HSD_Panic(__FILE__, 244, "No memory space remains for XFB.\n");
        }
        OSSetArenaLo((void*) arena_lo);
    }
    for (i = nbuffer; i < HSD_VI_XFB_MAX; i++) {
        FrameBuffer[i] = NULL;
    }
    return FrameBuffer;
}

GXFifoObj* HSD_AllocateFifo(u32 size)
{
    GXFifoObj* fifo;
    uintptr_t arena_lo;
    uintptr_t arena_hi;

    arena_lo = OSRoundUp32B(OSGetArenaLo());
    arena_hi = OSRoundDown32B(OSGetArenaHi());
    if (arena_lo == 0 && arena_hi == 0) {
        fifo = OSAllocFromHeap(__OSCurrHeap, size);
        if (fifo == NULL) {
            HSD_Panic(__FILE__, 274, "cannot allocate memory for gx fifo.\n");
        }
    } else {
        fifo = (void*) arena_lo;
        arena_lo += size;
        if (arena_lo > (uintptr_t) OSGetArenaHi()) {
            HSD_Panic(__FILE__, 281, "no space remains for gx fifo.\n");
        }
        OSSetArenaLo((void*) arena_lo);
    }
    return fifo;
}

void HSD_GXInit(void)
{
    GXLightObj lightobj;
    int i;

    GXInitLightPos(&lightobj, 1, 0, 0);
    GXInitLightDir(&lightobj, 1, 0, 0);
    GXInitLightAttn(&lightobj, 1, 0, 0, 1, 0, 0);
    GXInitLightColor(&lightobj, HSD_Init_804D5E1C);

    for (i = 0; i < 8; i++) {
        GXLoadLightObjImm(&lightobj, HSD_Index2LightID(i));
    }
    HSD_StateInvalidate(-1);
}

void HSD_OSInit(void)
{
    uintptr_t arena_lo;
    uintptr_t arena_hi;
    uintptr_t audio_hi;
    uintptr_t audio_end;
    u32 audio_size;
    uintptr_t heap_lo;
    uintptr_t heap_hi;
    void* old_arena_lo = OSGetArenaLo();
    void* old_arena_hi = OSGetArenaHi();

    memReport.total = OSGetPhysicalMemSize();
    memReport.system = (u32) (memReport.total - (uintptr_t) OSGetArenaHi() +
                              (uintptr_t) OSGetArenaLo() - memReport.xfb -
                              memReport.gxfifo);
    if (iparam_heap_max_num > 0) {
        old_arena_lo = OSGetArenaLo();
        OSSetArenaLo(OSInitAlloc(old_arena_lo, OSGetArenaHi(),
                                 iparam_heap_max_num));
    }

    audio_size = iparam_audio_heap_size;
    arena_lo = OSRoundUp32B(OSGetArenaLo());
    arena_hi = (uintptr_t) OSGetArenaHi();
    audio_hi = arena_lo + audio_size;
    if (audio_hi < arena_hi) {
        arena_hi = audio_hi;
    }
    audio_end = OSRoundDown32B(arena_hi);
    HSD_Synth_804D6018 = OSCreateHeap((void*) arena_lo, (void*) audio_end);
    OSSetArenaLo((void*) audio_end);

    if (preset_heap_lo != NULL && preset_heap_hi != NULL) {
        hsd_heap_next_arena_lo = preset_heap_lo;
        hsd_heap_next_arena_hi = preset_heap_hi;
        preset_heap_lo = NULL;
        preset_heap_hi = NULL;
        current_heap =
            OSCreateHeap(hsd_heap_next_arena_lo, hsd_heap_next_arena_hi);
        OSSetCurrentHeap(current_heap);
        memReport.heap = (u32) ((uintptr_t) hsd_heap_next_arena_hi -
                                (uintptr_t) hsd_heap_next_arena_lo);
        HSD_ObjSetHeap(memReport.heap, NULL);
        return;
    }

    heap_lo = OSRoundUp32B(OSGetArenaLo());
    heap_hi = (uintptr_t) OSGetArenaHi();
    hsd_heap_next_arena_lo = (void*) heap_lo;
    if (iparam_heap_size > 0) {
        hsd_heap_next_arena_hi = (void*) (heap_lo + iparam_heap_size);
        if ((uintptr_t) hsd_heap_next_arena_hi > heap_hi) {
            hsd_heap_next_arena_hi = (void*) heap_hi;
        }
        hsd_heap_next_arena_hi =
            (void*) OSRoundDown32B((uintptr_t) hsd_heap_next_arena_hi);
    } else {
        hsd_heap_next_arena_hi = (void*) OSRoundDown32B(heap_hi);
    }
    current_heap =
        OSCreateHeap(hsd_heap_next_arena_lo, hsd_heap_next_arena_hi);
    OSSetCurrentHeap(current_heap);
    memReport.heap = (u32) ((uintptr_t) hsd_heap_next_arena_hi -
                            (uintptr_t) hsd_heap_next_arena_lo);
    HSD_ObjSetHeap(memReport.heap, NULL);
    OSSetArenaLo(hsd_heap_next_arena_hi);
}

OSHeapHandle HSD_GetHeap(void)
{
    return current_heap;
}

void HSD_SetHeap(OSHeapHandle handle)
{
    current_heap = handle;
}

void HSD_GetNextArena(void** lo, void** hi)
{
    if (lo != NULL) {
        *lo = hsd_heap_next_arena_lo;
    }
    if (hi != NULL) {
        *hi = hsd_heap_next_arena_hi;
    }
}

// Not in the DOL (the linker strips it) but its string is.
void HSD_CheckHeapArgs(void* lo, void* hi)
{
    if (lo == NULL || hi == NULL) {
        HSD_Panic(__FILE__, 0x1F5, "missing argument.\n");
    }
}

OSHeapHandle HSD_CreateMainHeap(void* lo, void* hi)
{
    int i;
    void (*cb_table[])(void* lo, void* hi) = {
        _HSD_AObjForgetMemory,
        _HSD_DispForgetMemory,
        _HSD_IDForgetMemory,
        _HSD_ObjAllocForgetMemory,
        _HSD_RandForgetMemory,
        _HSD_RObjForgetMemory,
        NULL,
    };
    hsdForgetClassLibrary("sysdolphin_base_library");
    HSD_ObjInit();
    for (i = 0; cb_table[i] != NULL; i++) {
        cb_table[i](hsd_heap_next_arena_lo, hsd_heap_next_arena_hi);
    }
    if (lo != NULL) {
        hsd_heap_next_arena_lo = lo;
    }
    if (hi != NULL) {
        hsd_heap_next_arena_hi = hi;
    }
    OSDestroyHeap(current_heap);
    current_heap =
        OSCreateHeap(hsd_heap_next_arena_lo, hsd_heap_next_arena_hi);
    OSSetCurrentHeap(current_heap);
    HSD_ObjSetHeap((u32) ((uintptr_t) hsd_heap_next_arena_hi -
                          (uintptr_t) hsd_heap_next_arena_lo),
                   NULL);
    return current_heap;
}

HSD_RenderPass HSD_GetCurrentRenderPass(void)
{
    return current_render_pass;
}

void HSD_StartRender(HSD_RenderPass pass)
{
    GXRenderModeObj* rm = HSD_VIGetRenderMode();
    current_render_pass = pass;
    if (rm->aa) {
        GXSetPixelFmt(GX_PF_RGB565_Z16, current_z_fmt);
    } else {
        GXSetPixelFmt(current_pix_fmt, GX_ZC_LINEAR);
    }
    GXSetFieldMode(rm->field_rendering, rm->xfbHeight < rm->viHeight);
    if (invalidate_flags != 0) {
        if (invalidate_flags & 1) {
            GXInvalidateVtxCache();
        }
        if (invalidate_flags & 2) {
            GXInvalidateTexAll();
        }
        invalidate_flags = 0;
    }
}

void HSD_Init_803755A8(void)
{
    if (current_render_pass == HSD_RP_OFFSCREEN) {
        return;
    }
}

void HSD_RequestGXInvalidate(int flags)
{
    invalidate_flags |= flags;
}

void HSD_SetPixelFmt(int pix_fmt, int z_fmt)
{
    HSD_ASSERT(0x2D7, pix_fmt != GX_PF_RGB565_Z16);
    current_pix_fmt = pix_fmt;
    current_z_fmt = z_fmt;
}

void HSD_ObjInit(void)
{
    HSD_ListInitAllocData();
    HSD_AObjInitAllocData();
    HSD_FObjInitAllocData();
    HSD_IDInitAllocData();
    HSD_VecInitAllocData();
    HSD_MtxInitAllocData();
    HSD_RObjInitAllocData();
    HSD_RenderInitAllocData();
    HSD_ShadowInitAllocData();
    HSD_ZListInitAllocData();
}

struct HSD_ObjDumpStat_types {
    HSD_ObjAllocData* (*func)(void);
    char* label;
};

void HSD_ObjDumpStat(void)
{
    struct HSD_ObjDumpStat_types types[] = {
        { HSD_AObjGetAllocData, "aobj" },
        { HSD_FObjGetAllocData, "fobj" },
        { HSD_IDGetAllocData, "id" },
        { HSD_SListGetAllocData, "slist" },
        { HSD_DListGetAllocData, "dlist" },
        { HSD_VecGetAllocData, "vec" },
        { HSD_MtxGetAllocData, "mtx" },
        { HSD_RObjGetAllocData, "robj" },
        { HSD_RvalueObjGetAllocData, "rval" },
        { HSD_ShadowGetAllocData, "shadow" },
        { HSD_RenderGetAllocData, "render" },
        { HSD_ChanGetAllocData, "chan" },
        { HSD_TevRegGetAllocData, "tevreg" },
        { NULL, NULL }
    };
    int i;

    for (i = 0; types[i].label; i++) {
        OSReport("objalloc: %s\tusing %d\tfreed %d\tpeak %d\n", types[i].label,
                 HSD_ObjAllocGetUsing(types[i].func()),
                 HSD_ObjAllocGetFreed(types[i].func()),
                 HSD_ObjAllocGetPeak(types[i].func()));
    }
}

bool HSD_SetInitParameter(HSD_InitParam param, ...)
{
    va_list ap;
    bool ok = false;

    if (init_done) {
        if (!shown) {
            OSReport(
                "init parameter should be set before invoking HSD_Init().\n");
            shown = true;
        }
        return false;
    }

    va_start(ap, param);
    switch (param) {
    case HSD_INIT_FIFO_SIZE: {
        u32 fifo_size = va_arg(ap, u32);
        if (fifo_size > 0) {
            iparam_fifo_size = fifo_size;
            ok = true;
        }
    } break;

    case HSD_INIT_XFB_MAX_NUM: {
        u32 xfb_max_num = va_arg(ap, u32);
        if (xfb_max_num > 0) {
            iparam_xfb_max_num = xfb_max_num;
            ok = true;
        }
    } break;

    case HSD_INIT_HEAP_MAX_NUM: {
        u32 heap_max_num = va_arg(ap, u32);
        iparam_heap_max_num = heap_max_num;
        ok = true;
    } break;

    case HSD_INIT_HEAP_SIZE: {
        u32 heap_size = va_arg(ap, u32);
        if (heap_size < OSGetPhysicalMemSize()) {
            iparam_heap_size = heap_size;
            ok = true;
        }
    } break;

    case HSD_INIT_HEAP_ADDR: {
        void* heap_lo = va_arg(ap, void*);
        void* heap_hi = va_arg(ap, void*);
        preset_heap_lo = heap_lo;
        preset_heap_hi = heap_hi;
        ok = true;
    } break;

    case HSD_INIT_AUDIO_HEAP_SIZE: {
        u32 heap_size = va_arg(ap, u32);
        if (heap_size > 0) {
            iparam_audio_heap_size = heap_size;
            ok = true;
        }
    } break;

    case HSD_INIT_RENDER_MODE_OBJ: {
        GXRenderModeObj* obj = va_arg(ap, GXRenderModeObj*);
        if (obj != NULL) {
            rmode = obj;
            ok = true;
        }
    } break;
    }
    va_end(ap);

    return ok;
}
