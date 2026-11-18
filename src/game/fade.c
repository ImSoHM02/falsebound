/*
 * Screen fade overlay: two layers of a full-screen translucent rectangle that
 * the scene switcher arms (fade_start) and the HUD pass draws and advances
 * once per frame (fade_draw). See fade.h.
 */
#include <game/fade.h>

#include <game/camera.h>
#include <game/gdiv.h>
#include <game/gxstate.h>
#include <game/text.h>
#include <game/scene.h>

/* The whole HUD screen (HUD camera: 640 x 480, origin in the middle): x0, y0, x1, y1. */
static const f32 fade_rect[4] = { -320.0f, -240.0f, 320.0f, 240.0f };

FadeSlot g_fade[FADE_SLOT_COUNT];

/* Whether a fade slot runs; with `unfinished` set, only one that still has frames left counts. */
int fade_is_active(int unfinished)
{
    int want = unfinished != 0;
    int i;

    for (i = 0; i < FADE_SLOT_COUNT; i++) {
        if (fade_frames_left(i) >= want) {
            return 1;
        }
    }
    return 0;
}

/* Frames left (max - cur) of a slot; -1 for an idle or invalid slot. */
int fade_frames_left(int slot)
{
    FadeSlot* f;

    if (slot < 0 || slot >= FADE_SLOT_COUNT) {
        return -1;
    }
    f = &g_fade[slot];
    if (f->idle) {
        return -1;
    }
    return f->max - f->cur;
}

/* Freezes (pause != 0) or resumes a slot. Returns 0 for an idle or invalid slot. */
int fade_set_paused(int slot, int pause)
{
    FadeSlot* f;

    if (slot < 0 || slot >= FADE_SLOT_COUNT) {
        return 0;
    }
    f = &g_fade[slot];
    if (f->idle) {
        return 0;
    }
    f->paused = pause;
    return 1;
}

/* Makes the slot go idle once it reaches its end. Returns 0 for an idle or invalid slot. */
int fade_set_auto_idle(int slot)
{
    FadeSlot* f;

    if (slot < 0 || slot >= FADE_SLOT_COUNT) {
        return 0;
    }
    f = &g_fade[slot];
    if (f->idle) {
        return 0;
    }
    f->auto_idle = 1;
    return 1;
}

/* Draws one full-screen rectangle in a colour and blend mode at the HUD depth of layer `priority`. */
void fade_draw_rect(int blend, GXColor* color, u32 priority)
{
    const f32* rect = (const f32*) fade_rect; /* the cast keeps the address in a register across the calls, as the
                                                 original does */
    DrawRect r;
    f32 depth = cam_hud_depth(priority);

    r.flags = GFX_PRIM_RECT;
    r.tag = GFX_PRIM_SIZE_ONE_COLOR_POS_X2;
    r.layers = 1;
    r.extra = 0;
    r.vtx_prog_lo = GFX_VTX_PROG_ONE_COLOR_POS_X2;
    r.vtx_prog_hi = 0;
    r.next = 0;
    prim_set_blend_mode((GfxPrim*) &r, blend);
    prim_set_mtx((GfxPrim*) &r, 2);
    r.color = *color;
    r.x0 = rect[0];
    r.y0 = rect[1];
    r.z0 = depth;
    r.x1 = rect[2];
    r.y1 = rect[3];
    r.z1 = depth;
    gfx_draw_prim((GfxPrim*) &r);
}

/* Draws one slot and advances it by one tick. Returns 0 for an idle or invalid slot. */
int fade_update_slot(int slot)
{
    FadeSlot* f;
    GXColor c;
    u8 t;

    if (slot < 0 || slot >= FADE_SLOT_COUNT) {
        return 0;
    }
    f = &g_fade[slot];
    if (f->idle) {
        return 0;
    }
    t = f->cur;
    if (f->mode == 0) {
        t = f->max - t;
    }
    c.r = f->color.r;
    c.g = f->color.g;
    c.b = f->color.b;
    c.a = GAME_DIV((f->color.a * t), f->max);
    fade_draw_rect(0, &c, 0);
    if (f->cur >= f->max) {
        if (f->auto_idle) {
            f->idle = 1;
        }
    } else if (!f->paused) {
        u8 step = f->speed;
        if (step == 0) {
            step = sys_frame_retraces_get();
        }
        if (f->cur + step > f->max) {
            f->cur = f->max;
        } else {
            f->cur += step;
        }
    }
    return 1;
}

/* Draws and advances both fade slots; the last thing of the HUD pass. */
void fade_draw(void)
{
    int i = 0;

    do {
        fade_update_slot(i);
        i++;
    } while (i < FADE_SLOT_COUNT);
}

/* Makes a slot idle, without a range check. Returns 1. */
int fade_clear(int slot)
{
    g_fade[slot].idle = 1;
    return 1;
}

/* Starts a fade on an idle slot: mode 0 fades the alpha down, else up; speed 0 steps by the frame's retraces. A NULL
   colour is opaque black. Returns 0 when the slot is busy. */
int fade_start(int slot, int mode, int speed, int cur, int max, GXColor* color)
{
    FadeSlot* f = &g_fade[slot];

    if (!f->idle) {
        return 0;
    }
    f->mode = mode;
    f->speed = speed;
    f->cur = cur;
    f->max = max;
    f->idle = 0;
    f->auto_idle = 0;
    f->paused = 0;
    if (color != NULL) {
        f->color = *color;
    } else {
        f->color.r = 0;
        f->color.g = 0;
        f->color.b = 0;
        f->color.a = 0xFF;
    }
    return 1;
}

/* Makes both slots idle. */
void fade_init(void)
{
    FadeSlot* f = g_fade;
    int i;

    for (i = 0; i < FADE_SLOT_COUNT; i++, f++) {
        f->idle = 1;
    }
}
