#include <dolphin/ai.h>
#include <dolphin/card.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <game/sys_init.h>
#include <game/unit_80094AD8.h>
#include <sysdolphin/baselib/initialize.h>
#include <sysdolphin/baselib/memory.h>
#include <sysdolphin/baselib/video.h>

/* Functions of units that are not matched yet; move to their headers later. */
void fn_800CC794(void);
void fn_800CAC0C(void);
void dvd_loader_shutdown(void);
void fn_80091B80(void);
void fn_800CAE14(void);
void fn_800A8428(void);
void fn_800A517C(void);
void dvd_loader_init(void);
void fn_80090B94(void);
void game_pad_init(void);
void cam_init(void);
void fn_800A4C1C(void);
void fog_init(void);
void model_init_all(void);
void particle_init(void);
void fn_800A98C4(void);
void fn_8009EEB4(void);
void fn_80091B2C(void);
void model_create(s32 index);
void tex_slot_main_init(s32 arg);
void tex_slots_init_scratch(void);
void fn_800CAD98(void);
s32 fn_8009005C(u8 kind, u8 sub, int id);
void fn_8009D51C(s32 a, s32 b);

void game_shutdown(void)
{
    fn_800CC794();
    fn_800CAC0C();
    dvd_loader_shutdown();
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
    dvd_loader_init();
    fn_80090B94();
    game_pad_init();
    cam_init();
    fn_800A4C1C();
    fog_init();
    fade_init();
    model_init_all();
    particle_init();
    fn_800A98C4();
    fn_8009EEB4();
    fn_80091B2C();
    for (i = 0; i < 0x14; i++) {
        model_create(i);
    }
    for (i = 0; i < 0x14; i++) {
        model_create(i + 0x14);
    }
    tex_slot_main_init(4);
    tex_slots_init_scratch();
    fn_800CAD98();
    fn_8009005C(0, 0, 0);
    fn_8009005C(0, 1, 0);
    HSD_SetPixelFmt(1, 0);
    {
        GXColor clear = { 0, 0, 0, 0 };
        game_set_clear_color(&clear);
    }
    HSD_VISetBlack(0);
    fn_8009D51C(8, 0);
    fade_start(1, 0, 0, 0, 0x5A, 0);
    fade_set_auto_idle(1);
    fade_set_paused(1, 1);
}

void game_set_clear_color(GXColor* color)
{
    HSD_VIData.current.vi.clear_clr = *color;
}

void game_cmdbuf_set_cursor(u8* cursor)
{
    BOOL enabled = OSDisableInterrupts();

    game_cmdbuf.cursor = cursor;
    OSRestoreInterrupts(enabled);
}

u8* game_cmdbuf_get_cursor(void)
{
    return game_cmdbuf.cursor;
}

void game_cmdbuf_init(u8* base, u8* end)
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
