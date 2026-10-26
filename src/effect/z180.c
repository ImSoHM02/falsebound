/*
 * Effect module z180. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#ifdef __MWERKS__
#pragma section data_type ".rodata" ".rodata"
#endif

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/prim/fx_flash_step.inc" /* @text 0xC08 */
#include "effect/lib/prim/fx_screenglow_step.inc" /* @text 0xE88 */
#include "effect/lib/prim/fx_blur_step_n1.inc" /* @text 0x14E4 */
#include "effect/lib/beam/fx_beams2_step.inc" /* @text 0x1BD4 */
#include "effect/lib/bolt/fx_streaks_step_n1.inc" /* @text 0x21F4 */
#include "effect/lib/debris/fx_tumble_step.inc" /* @text 0x2780 */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3_cam.inc" /* @text 0x4 */

/*
 * The state of effect z180 (a screen flash, a glow and two zoom blurs round the model, a beam, two six-ray streaks,
 * 200 tumbling sprites, a camera shake and a camera pan from one pose to another), in the slot's work area. It is an
 * image of nothing on disc: the module lays it out itself (0x21F0 bytes, cleared when the effect starts).
 */
typedef struct Z180Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target; /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source; /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex[4];
    /* 0x0020 */ FxFlash flash;
    /* 0x0030 */ FxScreenGlow glow;
    /* 0x0050 */ FxBlur2 blur[2];
    /* 0x0090 */ FxBeam beam;
    /* 0x00D4 */ FxStreak2 streak[2];
    /* 0x0144 */ FxTumble tumble[200];
    /* 0x2084 */ FxCamShake shake;
    /* 0x20A8 */ Vec int0;     /* interest point of the camera pan, now */
    /* 0x20B4 */ Vec eye0;     /* eye of the pan, now */
    /* 0x20C0 */ Vec int1;     /* interest point at the end of the pan */
    /* 0x20CC */ Vec eye1;     /* eye at the end of the pan */
    /* 0x20D8 */ Vec int_step; /* per-frame steps (the pan lasts 98 frames) */
    /* 0x20E4 */ Vec eye_step;
    /* 0x20F0 */ u8 noise[256];
} Z180Work; /* size 0x21F0 */

s32 _unresolved(void* arg, s32 cmd)
{
    static Vec c0 = { 0.0f, -24.8f, 0.0f };
    static Vec c1 = { 0.0f, 192.7f, 0.0f };
    static Vec c2 = { 0.0f, 128.3f, 0.0f };
    static Vec c3 = { 0.0f, 192.7f, 0.0f };
    static GXColor c_flash = { 0x80, 0x80, 0x80, 0x80 };
    static GXColor c_blur0 = { 0x80, 0x80, 0x80, 0x20 };
    static GXColor c_glow1 = { 0x80, 0x80, 0x80, 0x70 };
    static GXColor c_glow2 = { 0x80, 0x80, 0x80, 0x50 };
    static GXColor c_blur1 = { 0x80, 0x80, 0x80, 0x20 };
    static GXColor c_blur2 = { 0x80, 0x80, 0x80, 0x20 };
    static GXColor c_beam0 = { 0x10, 0x10, 0x10, 0x10 };
    static GXColor c_beam1 = { 0x00, 0x00, 0x00, 0x00 };
    static GXColor c_streak0 = { 0x60, 0x60, 0x60, 0x60 };
    static GXColor c_streak1 = { 0x00, 0x00, 0x00, 0x00 };
    static GXColor c_tumble = { 0x10, 0x10, 0x10, 0x80 };
    Z180Work* w;
    GfxOT* ot;
    Vec tv;
    Vec v;
    Vec e0;
    Vec i0;
    Vec e1;
    Vec i1;
    Vec sv;
    f32 d;
    s32 j;
    s32 tick;
    s32 slot;
    s32 dl;
    s32 i;
    s32 lm;
    u8* np;

    w = arg;
    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(arg, 0, sizeof(Z180Work));
        w->target = effect_get_arg_c();
        w->source = effect_get_arg_b();
        battle_model_center(w->target, &tv);
        if (tv.z >= 0.0f) {
            w->scale = -1.0f;
        } else {
            w->scale = 1.0f;
        }
        np = w->noise;
        for (i = 0; i < 256; i++) {
            *np = (rand() >> 4) & 0xFF;
            np++;
        }
        w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 7);
        w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x26);
        w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
        w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x36);
        battle_model_set_attach_joint(w->target, 0, 0x16);
        cam_get_eye(-1, &w->shake.eye);
        cam_get_interest(-1, &w->shake.interest);
        e0 = c0;
        e0.x = 116.2f * w->scale;
        e0.z = 49.7f * w->scale;
        w->eye0 = e0;
        i0 = c1;
        i0.x = -6.5f * w->scale;
        i0.z = -244.5f * w->scale;
        w->int0 = i0;
        e1 = c2;
        e1.x = 81.3f * w->scale;
        e1.z = 127.1f * w->scale;
        w->eye1 = e1;
        i1 = c3;
        i1.x = -6.7f * w->scale;
        i1.z = -244.6f * w->scale;
        w->int1 = i1;
        w->eye_step.x = (w->eye1.x - w->eye0.x) / 98.0f;
        w->eye_step.y = (w->eye1.y - w->eye0.y) / 98.0f;
        w->eye_step.z = (w->eye1.z - w->eye0.z) / 98.0f;
        w->int_step.x = (w->int1.x - w->int0.x) / 98.0f;
        w->int_step.y = (w->int1.y - w->int0.y) / 98.0f;
        w->int_step.z = (w->int1.z - w->int0.z) / 98.0f;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 1:
        w->flash.life_max = 0x11;
        w->flash.life = 0x11;
        w->flash.delay = 0;
        w->flash.flags = 1;
        w->flash.blend = 0;
        w->flash.grow = 0.0f;
        w->flash.color = c_flash;
        break;
    case 0x28:
        battle_model_center(w->target, &v);
        w->blur[1].life_max = 0x4B;
        w->blur[1].life = 0x4B;
        w->blur[1].delay = 0;
        w->blur[1].flags = 0x80;
        w->blur[1].color = c_blur0;
        w->blur[1].step = 0.01f;
        w->blur[1].count = 0;
        w->blur[1].blend = 1;
        w->blur[1].handle = w->target;
        w->blur[1].pos = v;
        break;
    case 0x63:
        battle_model_attach_pos(w->target, 0, &v);
        v.x = 0.0f;
        v.z = 150.0f * w->scale;
        w->glow.life_max = 0x24;
        w->glow.life = 0x24;
        w->glow.delay = 0;
        w->glow.flags = 1;
        w->glow.color1 = c_glow1;
        w->glow.color2 = c_glow2;
        w->glow.inset = 0.01f;
        w->glow.blend = 1;
        w->glow.pos = v;
        w->blur[0].life_max = 0x24;
        w->blur[0].life = 0x24;
        w->blur[0].delay = 0;
        w->blur[0].flags = 0x80;
        w->blur[0].color = c_blur1;
        w->blur[0].step = 0.01f;
        w->blur[0].count = 4;
        w->blur[0].blend = 1;
        w->blur[0].handle = w->target;
        w->blur[1].life_max = 0x24;
        w->blur[1].life = 0x24;
        w->blur[1].delay = 0;
        w->blur[1].flags = 0x80;
        w->blur[1].color = c_blur2;
        w->blur[1].step = 0.01f;
        w->blur[1].count = 4;
        w->blur[1].blend = 1;
        w->blur[1].handle = w->source;
        w->blur[1].pos = v;
        w->beam.life_max = 0x20;
        w->beam.life = 0x20;
        w->beam.delay = 0;
        w->beam.flags = 2;
        w->beam.c0 = c_beam0;
        w->beam.c1 = c_beam1;
        w->beam.nseg = 0xC8;
        w->beam.seed = (rand() >> 4) & 0xFF;
        w->beam.table = w->noise;
        w->beam.scale = 70.0f;
        w->beam.half = 3.0f;
        w->beam.pos = v;
        for (i = 0; i < 2; i++) {
            w->streak[i].life_max = 0x20;
            w->streak[i].life = 0x20;
            w->streak[i].delay = 0;
            w->streak[i].flags = 0;
            w->streak[i].tex = w->tex[0];
            w->streak[i].c0 = c_streak0;
            w->streak[i].c1 = c_streak1;
            w->streak[i].blend = 2;
            w->streak[i].bias = 4;
            w->streak[i].speed = 60.0f;
            w->streak[i].half = 40.0f;
            w->streak[i].vmax = 1.0f;
            w->streak[i].pos = v;
            if (i != 0) {
                w->streak[i].rot.x = 0.34906587f;
                w->streak[i].rot.y = 0.34906587f;
                w->streak[i].rot.z = 0.34906587f;
            } else {
                w->streak[i].rot.x = -0.34906587f;
                w->streak[i].rot.y = -0.34906587f;
                w->streak[i].rot.z = -0.34906587f;
            }
        }
        for (j = 0; j < 200; j++) {
            slot = fx_find_free_tumble(w->tumble, 200);
            if (slot >= 0) {
                dl = (rand() >> 4) & 3;
                lm = ((rand() >> 4) & 7) + 0x12;
                w->tumble[slot].life = w->tumble[slot].life_max = lm;
                w->tumble[slot].delay = dl;
                w->tumble[slot].flags = 0xC3;
                w->tumble[slot].flags |= rand() & 0x30;
                w->tumble[slot].color = c_tumble;
                w->tumble[slot].color.g += (rand() >> 4) & 0x1F;
                w->tumble[slot].size = 8.0f + (f32)((rand() >> 4) % 6 * 100 - 300) / 100.0f;
                w->tumble[slot].dsize = -(w->tumble[slot].size / (f32)w->tumble[slot].life_max);
                w->tumble[slot].pos = v;
                w->tumble[slot].pos.x += (f32)((rand() >> 4) % 30 * 200 - 3000) / 100.0f;
                w->tumble[slot].pos.y += (f32)((rand() >> 4) % 30 * 200 - 3000) / 100.0f;
                w->tumble[slot].pos.z += (f32)((rand() >> 4) % 30 * 200 - 3000) / 100.0f;
                w->tumble[slot].vel.x = (f32)((rand() >> 4) % 20 * 200 - 2000) / 100.0f;
                w->tumble[slot].vel.y = (f32)((rand() >> 4) % 20 * 200 - 2000) / 100.0f;
                w->tumble[slot].vel.z = (f32)((rand() >> 4) % 20 * 200 - 2000) / 100.0f;
            }
        }
        w->shake.life_max = 0xE;
        w->shake.life = 0xE;
        w->shake.delay = 0;
        w->shake.amp = 100.0f;
        w->shake.factor = 0.7f;
        break;
    case 0xB4:
        return 5;
    }
    if (w->frame < 0x64 && (w->frame & 1) && w->blur[1].count < 8) {
        w->blur[1].count++;
    }
    if (w->frame >= 1 && w->frame < 0x63) {
        cam_set_eye(-1, &w->eye0);
        cam_set_interest(-1, &w->int0);
        w->eye0.x = w->eye0.x + w->eye_step.x;
        w->eye0.y = w->eye0.y + w->eye_step.y;
        w->eye0.z = w->eye0.z + w->eye_step.z;
        w->int0.x = w->int0.x + w->int_step.x;
        w->int0.y = w->int0.y + w->int_step.y;
        w->int0.z = w->int0.z + w->int_step.z;
    }
    if (w->shake.life == 0) {
        tick = 0;
    } else if (w->shake.delay != 0) {
        w->shake.delay--;
        tick = 0;
    } else {
        w->shake.life--;
        tick = 1;
    }
    if (tick != 0) {
        if (w->shake.life == 0) {
            cam_set_eye(-1, &w->shake.eye);
            cam_set_interest(-1, &w->shake.interest);
        } else {
            if (((w->shake.life_max - w->shake.life) & 1) != 0) {
                if (w->shake.factor != 0.0f) {
                    w->shake.amp = w->shake.amp * w->shake.factor;
                }
                d = -w->shake.amp;
            } else {
                d = w->shake.amp;
            }
            sv = w->shake.eye;
            sv.y += d;
            cam_set_eye(-1, &sv);
            sv = w->shake.interest;
            sv.y += d;
            cam_set_interest(-1, &sv);
        }
    }
    fx_tumble_step(w->tumble, ot, 200);
    fx_beams2_step(&w->beam, ot, 1);
    fx_streaks_step_n1(w->streak, ot, 2);
    fx_blur_step_n1(w->blur, ot, 2);
    fx_screenglow_step(&w->glow, ot, 1);
    fx_flash_step(&w->flash, ot, 1);
    return w->frame == 0x63;
}
