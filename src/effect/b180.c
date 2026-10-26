/*
 * Effect module b180. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
/*
 * Initialised statics go to .rodata, as writable objects: the colour tables of _unresolved are not const (a const
 * static's load would be moved above the field stores before it; the retail spawn blocks keep it behind them), yet
 * they sit in .rodata with the literal pool (docs/effect-lib.md, "Writable colour statics"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section data_type ".rodata" ".rodata"
#endif

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/prim/fx_screenglow_step.inc" /* @text 0x8C4 */
#include "effect/lib/prim/fx_blur_step_n1.inc" /* @text 0xF20 */
#include "effect/lib/beam/fx_beams2_step.inc" /* @text 0x1610 */
#include "effect/lib/debris/fx_tumble_step.inc" /* @text 0x1C30 */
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
 * The state of effect b180 (a screen glow and two zoom blurs round the model, a beam, 200 tumbling sprites and a camera
 * shake: the effect z180 without its flash, streaks and camera pan), in the slot's work area. It is an image of nothing
 * on disc: the module lays it out itself (0x2128 bytes, cleared when the effect starts).
 */
typedef struct B180Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target; /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source; /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex[4];
    /* 0x0020 */ FxScreenGlow glow;
    /* 0x0040 */ FxBlur2 blur[2];
    /* 0x0080 */ FxBeam beam;
    /* 0x00C4 */ FxTumble tumble[200];
    /* 0x2004 */ FxCamShake shake;
    /* 0x2028 */ u8 noise[256];
} B180Work; /* size 0x2128 */

s32 _unresolved(B180Work* w, s32 cmd)
{
    static GXColor c_blur2a = { 0x80, 0x80, 0x80, 0x20 };
    static GXColor c_glow1 = { 0x80, 0x80, 0x80, 0x70 };
    static GXColor c_glow2 = { 0x80, 0x80, 0x80, 0x50 };
    static GXColor c_blur1 = { 0x80, 0x80, 0x80, 0x20 };
    static GXColor c_blur2 = { 0x80, 0x80, 0x80, 0x20 };
    static GXColor c_beam0 = { 0x10, 0x10, 0x10, 0x10 };
    static GXColor c_beam1 = { 0x00, 0x00, 0x00, 0x00 };
    static GXColor c_tumble = { 0x10, 0x10, 0x10, 0x80 };
    GfxOT* ot;
    Vec tv;
    Vec v;
    Vec sv;
    f32 d;
    s32 j;
    s32 tick;
    s32 slot;
    s32 dl;
    s32 lm;
    s32 i;
    u8* np;

    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B180Work));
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
        w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2B);
        w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x26);
        w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
        w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x36);
        battle_model_set_attach_joint(w->target, 0, 0x16);
        cam_get_eye(-1, &w->shake.eye);
        cam_get_interest(-1, &w->shake.interest);
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x28:
        battle_model_center(w->target, &v);
        w->blur[1].life_max = 0x4C;
        w->blur[1].life = 0x4C;
        w->blur[1].delay = 0;
        w->blur[1].flags = 0x80;
        w->blur[1].color = c_blur2a;
        w->blur[1].step = 0.01f;
        w->blur[1].count = 0;
        w->blur[1].blend = 1;
        w->blur[1].handle = w->target;
        w->blur[1].pos = v;
        break;
    case 0x64:
        battle_model_attach_pos(w->target, 0, &v);
        v.x = 0.0f;
        v.z = 120.0f * w->scale;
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
        for (j = 0; j < 200; j++) {
            slot = fx_find_free_tumble(w->tumble, 200);
            if (slot >= 0) {
                dl = (rand() >> 4) & 3; /* drawn first, stored after the life */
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
    fx_blur_step_n1(w->blur, ot, 2);
    fx_screenglow_step(&w->glow, ot, 1);
    return w->frame == 0x63;
}
