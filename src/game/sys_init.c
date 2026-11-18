#include <dolphin/ai.h>
#include <dolphin/card.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <game/sys_init.h>
#include <game/fade.h>
#include <sysdolphin/baselib/initialize.h>
#include <sysdolphin/baselib/memory.h>
#include <sysdolphin/baselib/video.h>
#include <game/asset_path.h>
#include <game/camera.h>
#include <game/card_data.h>
#include <game/dvd_file.h>
#include <game/effect_module.h>
#include <game/fog.h>
#include <game/gxstate.h>
#include <game/light.h>
#include <game/model.h>
#include <game/pad.h>
#include <game/sound_if.h>
#include <game/text.h>
#include <game/thp.h>
#include <game/scene.h>
#include <game/particle_init.h>

/* Quiets audio and video before a reset: stream volume 0, GX drawn out, a black screen, one retrace. */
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

/* One-time game and HSD start-up; builds the first scene. */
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
    for (i = 0; i < MODEL_SLOT_SCENERY; i++) {
        model_create(i);
    }
    for (i = 0; i < MODEL_PLACEMENTS; i++) {
        model_create(i + MODEL_SLOT_SCENERY);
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

/* Sets the clear colour of the frame. */
void game_set_clear_color(GXColor* color)
{
    HSD_VIData.current.vi.clear_clr = *color;
}

/* Sets the write position of the 2D command buffer, with interrupts off. */
void game_cmdbuf_set_cursor(u8* cursor)
{
    BOOL enabled = OSDisableInterrupts();

    game_cmdbuf.cursor = cursor;
    OSRestoreInterrupts(enabled);
}

/* Write position of the 2D command buffer. */
u8* game_cmdbuf_get_cursor(void)
{
    return game_cmdbuf.cursor;
}

/* Sets up the 2D command buffer between base and end, with interrupts off. */
void game_cmdbuf_init(u8* base, u8* end)
{
    BOOL enabled = OSDisableInterrupts();

    game_cmdbuf.base = base;
    game_cmdbuf.end = end;
    game_cmdbuf.cursor = base;
    OSRestoreInterrupts(enabled);
}

/* Frees heap memory with interrupts off. */
void game_free(void* ptr)
{
    BOOL enabled = OSDisableInterrupts();

    HSD_Free(ptr);
    OSRestoreInterrupts(enabled);
}

/* Allocates heap memory with interrupts off. */
void* game_alloc(s32 size)
{
    BOOL enabled = OSDisableInterrupts();
    void* ptr = HSD_MemAlloc(size);

    OSRestoreInterrupts(enabled);
    return ptr;
}

/* Reserves the game's fixed 0xD38000-byte region at the start of the arena (game_arena_base) and moves the arena past
   it. */
void game_arena_reserve(void)
{
    u8* base = (u8*) OSRoundUp32B(OSGetArenaLo());

    OSGetArenaHi();
    game_arena_base = base;
    OSSetArenaLo(base + 0xD38000);
}

u8* game_arena_base = NULL;
GameCmdBuf game_cmdbuf;
