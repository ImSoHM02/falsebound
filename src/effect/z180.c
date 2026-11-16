/* Effect module z180: see effect/effect.h and docs/effect-lib.md. Each @text line is the function at that .text offset. */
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
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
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
    Vec tgt_centre;
    Vec pos_tmp;
    Vec eye_a;
    Vec int_a;
    Vec eye_b;
    Vec int_b;
    Vec shake_v;
    f32 shake_dy;
    s32 j;
    s32 tick;
    s32 slot;
    s32 start_delay;
    s32 i;
    s32 life_frames;
    u8* noise_p;

    w = arg;
    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return EFFECT_RESULT_DONE;
    }
    if (cmd >= 0) {
        memset(arg, 0, sizeof(Z180Work));
        w->target = effect_get_arg_c();
        w->source = effect_get_arg_b();
        battle_model_center(w->target, &tgt_centre);
        if (tgt_centre.z >= 0.0f) {
            w->scale = -1.0f;
        } else {
            w->scale = 1.0f;
        }
        noise_p = w->noise;
        for (i = 0; i < 256; i++) {
            *noise_p = (rand() >> 4) & 0xFF;
            noise_p++;
        }
        w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 7);
        w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x26);
        w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
        w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x36);
        battle_model_set_attach_joint(w->target, 0, 0x16);
        cam_get_eye(-1, &w->shake.eye);
        cam_get_interest(-1, &w->shake.interest);
        eye_a = c0;
        eye_a.x = 116.2f * w->scale;
        eye_a.z = 49.7f * w->scale;
        w->eye0 = eye_a;
        int_a = c1;
        int_a.x = -6.5f * w->scale;
        int_a.z = -244.5f * w->scale;
        w->int0 = int_a;
        eye_b = c2;
        eye_b.x = 81.3f * w->scale;
        eye_b.z = 127.1f * w->scale;
        w->eye1 = eye_b;
        int_b = c3;
        int_b.x = -6.7f * w->scale;
        int_b.z = -244.6f * w->scale;
        w->int1 = int_b;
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
        battle_model_center(w->target, &pos_tmp);
        w->blur[1].life_max = 0x4B;
        w->blur[1].life = 0x4B;
        w->blur[1].delay = 0;
        w->blur[1].flags = 0x80;
        w->blur[1].color = c_blur0;
        w->blur[1].step = 0.01f;
        w->blur[1].count = 0;
        w->blur[1].blend = 1;
        w->blur[1].handle = w->target;
        w->blur[1].pos = pos_tmp;
        break;
    case 0x63:
        battle_model_attach_pos(w->target, 0, &pos_tmp);
        pos_tmp.x = 0.0f;
        pos_tmp.z = 150.0f * w->scale;
        w->glow.life_max = 0x24;
        w->glow.life = 0x24;
        w->glow.delay = 0;
        w->glow.flags = 1;
        w->glow.color1 = c_glow1;
        w->glow.color2 = c_glow2;
        w->glow.inset = 0.01f;
        w->glow.blend = 1;
        w->glow.pos = pos_tmp;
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
        w->blur[1].pos = pos_tmp;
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
        w->beam.pos = pos_tmp;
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
            w->streak[i].pos = pos_tmp;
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
                start_delay = (rand() >> 4) & 3;
                life_frames = ((rand() >> 4) & 7) + 0x12;
                w->tumble[slot].life = w->tumble[slot].life_max = life_frames;
                w->tumble[slot].delay = start_delay;
                w->tumble[slot].flags = 0xC3;
                w->tumble[slot].flags |= rand() & 0x30;
                w->tumble[slot].color = c_tumble;
                w->tumble[slot].color.g += (rand() >> 4) & 0x1F;
                w->tumble[slot].size = 8.0f + (f32)((rand() >> 4) % 6 * 100 - 300) / 100.0f;
                w->tumble[slot].dsize = -(w->tumble[slot].size / (f32)w->tumble[slot].life_max);
                w->tumble[slot].pos = pos_tmp;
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
        return EFFECT_RESULT_DONE;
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
                shake_dy = -w->shake.amp;
            } else {
                shake_dy = w->shake.amp;
            }
            shake_v = w->shake.eye;
            shake_v.y += shake_dy;
            cam_set_eye(-1, &shake_v);
            shake_v = w->shake.interest;
            shake_v.y += shake_dy;
            cam_set_interest(-1, &shake_v);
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
