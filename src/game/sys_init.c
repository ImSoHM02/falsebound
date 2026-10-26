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
void movie_shutdown(void);
void snd_shutdown(void);
void dvd_loader_shutdown(void);
void text_init(void);
void snd_reset_state(void);
void game_data_init(void);
void rank_clear(void);
void dvd_loader_init(void);
void asset_init(void);
void game_pad_init(void);
void cam_init(void);
void light_init(void);
void fog_init(void);
void model_init_all(void);
void particle_init(void);
void effect_module_init(void);
void sys_core_init(void);
void text_register_font(void);
void model_create(s32 index);
void tex_slot_main_init(s32 arg);
void tex_slots_init_scratch(void);
void snd_init(void);
s32 asset_load(u8 kind, u8 sub, int id);
void scene_switch(s32 a, s32 b);

void game_shutdown(void)
{
    movie_shutdown();
    snd_shutdown();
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
    text_init();
    HSD_SetInitParameter(HSD_INIT_AUDIO_HEAP_SIZE, 0);
    HSD_InitComponent();
    CARDInit();
    GXSetMisc(GX_MT_XF_FLUSH, 8);
    snd_reset_state();
    game_data_init();
    rank_clear();
    dvd_loader_init();
    asset_init();
    game_pad_init();
    cam_init();
    light_init();
    fog_init();
    fade_init();
    model_init_all();
    particle_init();
    effect_module_init();
    sys_core_init();
    text_register_font();
    for (i = 0; i < 0x14; i++) {
        model_create(i);
    }
    for (i = 0; i < 0x14; i++) {
        model_create(i + 0x14);
    }
    tex_slot_main_init(4);
    tex_slots_init_scratch();
    snd_init();
    asset_load(0, 0, 0);
    asset_load(0, 1, 0);
    HSD_SetPixelFmt(1, 0);
    {
        GXColor clear = { 0, 0, 0, 0 };
        game_set_clear_color(&clear);
    }
    HSD_VISetBlack(0);
    scene_switch(8, 0);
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
