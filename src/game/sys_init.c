#include <dolphin/ai.h>
#include <dolphin/card.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <game/sys_init.h>
#include <sysdolphin/baselib/initialize.h>
#include <sysdolphin/baselib/memory.h>
#include <sysdolphin/baselib/video.h>

/* Functions of units that are not matched yet; move to their headers later. */
void fn_800CC794(void);
void fn_800CAC0C(void);
void fn_800928E8(void);
void fn_80091B80(void);
void fn_800CAE14(void);
void fn_800A8428(void);
void fn_800A517C(void);
void fn_80092944(void);
void fn_80090B94(void);
void fn_8009301C(void);
void fn_800949A8(void);
void fn_800A4C1C(void);
void fn_800A4F40(void);
void fn_80094F40(void);
void fn_8009BFD0(void);
void fn_800A2BA8(void);
void fn_800A98C4(void);
void fn_8009EEB4(void);
void fn_80091B2C(void);
void fn_8009BE24(s32 index);
void fn_8009F728(s32 arg);
void fn_8009F5F4(void);
void fn_800CAD98(void);
void fn_8009005C(s32 a, s32 b, s32 c);
void fn_8009D51C(s32 a, s32 b);
void fn_80094EB4(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void fn_80094BD4(s32 a);
void fn_80094B88(s32 a, s32 b);

void fn_8008F5A8(void)
{
    fn_800CC794();
    fn_800CAC0C();
    fn_800928E8();
    GXDrawDone();
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AISetStreamPlayState(0);
    VISetBlack(1);
    VIFlush();
    VIWaitForRetrace();
}

void game_init(void)
{
    int i;

    game_arena_reserve();
    fn_80091B80();
    HSD_SetInitParameter(HSD_INIT_AUDIO_HEAP_SIZE, 0);
    HSD_InitComponent();
    CARDInit();
    GXSetMisc(GX_MT_XF_FLUSH, 8);
    fn_800CAE14();
    fn_800A8428();
    fn_800A517C();
    fn_80092944();
    fn_80090B94();
    fn_8009301C();
    fn_800949A8();
    fn_800A4C1C();
    fn_800A4F40();
    fn_80094F40();
    fn_8009BFD0();
    fn_800A2BA8();
    fn_800A98C4();
    fn_8009EEB4();
    fn_80091B2C();
    for (i = 0; i < 0x14; i++) {
        fn_8009BE24(i);
    }
    for (i = 0; i < 0x14; i++) {
        fn_8009BE24(i + 0x14);
    }
    fn_8009F728(4);
    fn_8009F5F4();
    fn_800CAD98();
    fn_8009005C(0, 0, 0);
    fn_8009005C(0, 1, 0);
    HSD_SetPixelFmt(1, 0);
    {
        GXColor clear = { 0, 0, 0, 0 };
        fn_8008F74C(&clear);
    }
    HSD_VISetBlack(0);
    fn_8009D51C(8, 0);
    fn_80094EB4(1, 0, 0, 0, 0x5A, 0);
    fn_80094BD4(1);
    fn_80094B88(1, 1);
}

void fn_8008F74C(GXColor* color)
{
    HSD_VIData.current.vi.clear_clr = *color;
}

void fn_8008F760(u8* cursor)
{
    BOOL enabled = OSDisableInterrupts();

    game_cmdbuf.cursor = cursor;
    OSRestoreInterrupts(enabled);
}

u8* fn_8008F79C(void)
{
    return game_cmdbuf.cursor;
}

void fn_8008F7AC(u8* base, u8* end)
{
    BOOL enabled = OSDisableInterrupts();

    game_cmdbuf.base = base;
    game_cmdbuf.end = end;
    game_cmdbuf.cursor = base;
    OSRestoreInterrupts(enabled);
}

void game_free(void* ptr)
{
    BOOL enabled = OSDisableInterrupts();

    HSD_Free(ptr);
    OSRestoreInterrupts(enabled);
}

void* game_alloc(s32 size)
{
    BOOL enabled = OSDisableInterrupts();
    void* ptr = HSD_MemAlloc(size);

    OSRestoreInterrupts(enabled);
    return ptr;
}

void game_arena_reserve(void)
{
    u8* base = (u8*) OSRoundUp32B(OSGetArenaLo());

    OSGetArenaHi();
    game_arena_base = base;
    OSSetArenaLo(base + 0xD38000);
}

u8* game_arena_base = NULL;
GameCmdBuf game_cmdbuf;
