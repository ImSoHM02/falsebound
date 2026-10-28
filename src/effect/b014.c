/*
 * Effect module b014. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#ifdef __MWERKS__
#pragma section data_type ".rodata" ".rodata"
#endif
#define FX_BURST_COLOR_QUAL

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xECC */
#include "effect/lib/common/light_step.inc"
#include "effect/lib/common/shake_step.inc"
#include "effect/lib/prim/fx_blur_step.inc" /* @text 0x20DC */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x27D0 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x2FFC */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x3574 */
/* The ring library body at its pool place: not called (stripped by the linker), its literals stay. */
#include "effect/lib/ring/fx_rings_step.inc"
#include "effect/lib/ring/fx_coils_step.inc" /* @text 0x3B90 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x4140 */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xE9C) */

/*
 * The state of effect b014 (four ribbons on the first target's attachment points, then at frame 0x4B a
 * beam, discs, forty coils and two kinds of debris at the second target, with a zoom blur, a camera
 * shake and a light), in the slot's work area. It is an image of nothing on disc: the module lays it
 * out itself (0x3308 bytes, cleared when the effect starts).
 */
typedef struct B014Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex[5];
    /* 0x0024 */ FxDisc discs[3];
    /* 0x00E4 */ FxBeam beam;
    /* 0x0128 */ FxHist hist[64];
    /* 0x0528 */ FxRibbon2 ribbon[4];
    /* 0x0648 */ FxBlur blur[2];
    /* 0x0670 */ u8 pad0670[0xBF0 - 0x670];
    /* 0x0BF0 */ FxCoil coils[40];
    /* 0x1550 */ FxDebris debris[140];
    /* 0x31C0 */ FxCamShake shake;
    /* 0x31E4 */ FxLight light;
    /* 0x3208 */ u8 noise[256];
} B014Work;

s32 _unresolved(void* arg, s32 cmd)
{
    static GXColor c_blur = { 0x80, 0x20, 0x10, 0x28 };
    static GXColor c_rb1a = { 0x80, 0x20, 0x10, 0x60 };
    static GXColor c_rb1b = { 0x80, 0x20, 0x10, 0x20 };
    static GXColor c_rb2a = { 0x80, 0x20, 0x10, 0x60 };
    static GXColor c_rb2b = { 0x80, 0x20, 0x10, 0x20 };
    static GXColor c_beam0 = { 0xC0, 0x00, 0x00, 0x00 };
    static GXColor c_beam1 = { 0x80, 0x80, 0x80, 0xC0 };
    static GXColor c_disc0a = { 0xC0, 0x00, 0x00, 0x30 };
    static GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_disc1a = { 0x00, 0x00, 0x00, 0x00 };
    static GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_coil_a = { 0x80, 0x80, 0x80, 0x20 };
    static GXColor c_coil_b = { 0x80, 0x80, 0x80, 0x40 };
    static GXColor c_debris_a = { 0xC0, 0x60, 0x10, 0xC0 };
    static GXColor c_debris_b = { 0xC0, 0x40, 0x10, 0x80 };
    static GXColor c_light = { 0xFF, 0x70, 0x30, 0xFF };
    Vec tv;
    Vec v;
    Vec pt[3];
    s32 a0;
    s32 a1;
    s32 a2;
    s32 idx;
    s32 i;
    s32 j;
    s32 k;
    s32 tick;
    s32 slot;
    u8* np;
    B014Work* w;
    GfxOT* ot;

    w = arg;
    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(arg, 0, sizeof(B014Work));
        w->target = effect_get_arg_c();
        w->source = effect_get_arg_b();
        battle_model_center(w->target, &tv);
        if (tv.z >= 0.0f) {
            w->scale = -1.0f;
        } else {
            w->scale = 1.0f;
        }
        np = w->noise;
        for (j = 0; j < 256; j++) {
            *np = (rand() >> 4) & 0xFF;
            np++;
        }
        w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2B);
        w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x26);
        w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
        w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x3B);
        w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
        battle_model_set_attach_joint(w->target, 0, 0x1D);
        battle_model_set_attach_joint(w->target, 1, 0x20);
        battle_model_set_attach_joint(w->target, 2, 0x22);
        battle_model_set_attach_joint(w->target, 3, 0x34);
        battle_model_set_attach_joint(w->target, 4, 0x3A);
        battle_model_set_attach_joint(w->target, 5, 0x3C);
        cam_get_eye(-1, &w->shake.eye);
        cam_get_interest(-1, &w->shake.interest);
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 1:
        w->blur[0].life_max = 0x5F;
        w->blur[0].life = 0x5F;
        w->blur[0].delay = 0;
        w->blur[0].flags = 0;
        w->blur[0].count = 0;
        w->blur[0].blend = 1;
        w->blur[0].handle = w->target;
        w->blur[0].step = 0.00999999978f;
        w->blur[0].color = c_blur;
        break;
    case 0x37:
        for (k = 0; k < 2; k++) {
            a0 = k * 3;
            a1 = k * 3 + 1;
            a2 = k * 3 + 2;
            idx = k * 2;
            battle_model_attach_pos(w->target, a0, &pt[0]);
            battle_model_attach_pos(w->target, a1, &pt[1]);
            battle_model_attach_pos(w->target, a2, &pt[2]);
            w->ribbon[idx].life = w->ribbon[idx].life_max = 0x28;
            w->ribbon[idx].delay = 0;
            w->ribbon[idx].flags = 0;
            w->ribbon[idx].tex = w->tex[0];
            w->ribbon[idx].hist = w->hist;
            w->ribbon[idx].hist_count = 0x40;
            w->ribbon[idx].n = 8;
            w->ribbon[idx].attach[0] = a0;
            w->ribbon[idx].attach[1] = a1;
            w->ribbon[idx].handle = w->target;
            w->ribbon[idx].width = 1.0f;
            w->ribbon[idx].color_a = c_rb1a;
            w->ribbon[idx].color_b = c_rb1b;
            for (i = 0; i < w->ribbon[idx].n + 1; i++) {
                w->ribbon[idx].ring[1][i] = -1;
                w->ribbon[idx].ring[0][i] = -1;
            }
            j = idx + 1;
            w->ribbon[j].life = w->ribbon[j].life_max = 0x28;
            w->ribbon[j].delay = 0;
            w->ribbon[j].flags = 0;
            w->ribbon[j].tex = w->tex[0];
            w->ribbon[j].hist = w->hist;
            w->ribbon[j].hist_count = 0x40;
            w->ribbon[j].n = 8;
            w->ribbon[j].attach[0] = a2;
            w->ribbon[j].attach[1] = a1;
            w->ribbon[j].handle = w->target;
            w->ribbon[j].width = 1.0f;
            w->ribbon[j].color_a = c_rb2a;
            w->ribbon[j].color_b = c_rb2b;
            for (i = 0; i < w->ribbon[j].n + 1; i++) {
                w->ribbon[j].ring[1][i] = -1;
                w->ribbon[j].ring[0][i] = -1;
            }
        }
        break;
    case 0x4B:
        battle_model_front_point(w->source, &v);
        v.y = 18.0f;
        w->beam.life_max = 0x1C;
        w->beam.life = 0x1C;
        w->beam.delay = 0;
        w->beam.flags = 2;
        w->beam.c0 = c_beam0;
        w->beam.c1 = c_beam1;
        w->beam.nseg = 0x3C;
        w->beam.seed = (rand() >> 4) & 0xFF;
        w->beam.table = w->noise;
        w->beam.scale = 2.79999995f;
        w->beam.half = 1.0f;
        w->beam.pos = v;
        w->beam.drot.y = 0.0349065848f;
        w->discs[0].life_max = 0x20;
        w->discs[0].life = 0x20;
        w->discs[0].delay = 0;
        w->discs[0].flags = 0x84;
        w->discs[0].nseg = 9;
        w->discs[0].c1 = c_disc0a;
        w->discs[0].c2 = c_disc0b;
        w->discs[0].radius = 2.20000005f;
        w->discs[0].width = 2.0f;
        w->discs[0].dradius = 1.20000005f;
        w->discs[0].pos = v;
        slot = fx_find_free_disc(w->discs, 3);
        if (slot >= 0) {
            w->discs[slot].life_max = 8;
            w->discs[slot].life = 8;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0x80;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc1a;
            w->discs[slot].c2 = c_disc1b;
            w->discs[slot].radius = 60.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.0f;
            w->discs[slot].pos = v;
        }
        for (k = 0; k < 40; k++) {
            u8 dly;
            u8 lf;

            dly = (rand() >> 4) & 3;
            lf = ((rand() >> 4) & 3) + 0x1A;
            w->coils[k].life_max = lf;
            w->coils[k].life = lf;
            w->coils[k].delay = dly;
            w->coils[k].flags = 1;
            w->coils[k].tex = w->tex[3];
            w->coils[k].color_a = c_coil_a;
            w->coils[k].color_b = c_coil_b;
            w->coils[k].nseg = 4;
            w->coils[k].flat = w->coils[k].life_max;
            w->coils[k].pos = v;
            w->coils[k].radius = 2.0f;
            w->coils[k].rise = 4.0f;
            w->coils[k].len = 2.0f;
            w->coils[k].vrate = 0.0f;
            w->coils[k].rot.x = 3.14159274f * ((f32)(((rand() >> 4) % 180) * 200 - 0x4650) / 100.0f) / 180.0f;
            w->coils[k].rot.y = 3.14159274f * ((f32)(((rand() >> 4) % 180) * 200 - 0x4650) / 100.0f) / 180.0f;
            w->coils[k].rot.z = 3.14159274f * ((f32)(((rand() >> 4) % 180) * 200 - 0x4650) / 100.0f) / 180.0f;
        }
        for (j = 0; j < 6; j++) {
            slot = fx_find_free_debris(w->debris, 140);
            if (slot >= 0) {
                u8 dly;

                dly = (rand() >> 4) & 3;
                w->debris[slot].life = w->debris[slot].life_max = 0x20;
                w->debris[slot].delay = dly;
                w->debris[slot].flags = rand() & 0x30;
                w->debris[slot].tex = w->tex[4];
                w->debris[slot].variant = 0;
                w->debris[slot].blend = 1;
                w->debris[slot].color = c_debris_a;
                w->debris[slot].size = 4.0f;
                w->debris[slot].dsize = 0.800000012f;
                w->debris[slot].accel = 0.0f;
                w->debris[slot].pos = v;
                w->debris[j].pos.x = w->debris[j].pos.x + (f32)((rand() >> 4) % 8 * 200 - 0x320) / 100.0f;
                w->debris[j].pos.y = w->debris[j].pos.y + (f32)((rand() >> 4) % 8 * 200 - 0x320) / 100.0f;
                w->debris[j].pos.z = w->debris[j].pos.z + (f32)((rand() >> 4) % 8 * 200 - 0x320) / 100.0f;
            }
        }
        for (k = 0; k < 120; k++) {
            slot = fx_find_free_debris(w->debris, 140);
            if (slot >= 0) {
                u8 lf;

                lf = ((rand() >> 4) & 0xF) + 0x16;
                w->debris[slot].life_max = lf;
                w->debris[slot].life = lf;
                w->debris[slot].delay = 4;
                w->debris[slot].flags = 0x41;
                w->debris[slot].tex = w->tex[1];
                w->debris[slot].variant = 0;
                w->debris[slot].blend = 1;
                w->debris[slot].color = c_debris_b;
                w->debris[slot].size = 1.60000002f;
                w->debris[slot].dsize = -0.0199999996f;
                w->debris[slot].accel = -0.0299999993f;
                w->debris[slot].pos = v;
                w->debris[slot].vel.x = (f32)((rand() >> 4) % 300 - 0x96) / 100.0f;
                w->debris[slot].vel.y = 0.800000012f + (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
                w->debris[slot].vel.z = (f32)((rand() >> 4) % 210 - 0x69) / 100.0f;
            }
        }
        w->shake.life_max = 0xC;
        w->shake.life = 0xC;
        w->shake.delay = 1;
        w->shake.amp = 14.0f;
        w->shake.factor = 0.800000012f;
        w->light.life_max = 0x26;
        w->light.life = 0x26;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = v;
        break;
    case 0x78:
        return 5;
    }
    if (w->frame >= 1 && w->frame < 0x10 && (w->frame & 1)) {
        w->blur[0].count++;
    }
    if (w->frame >= 0x51 && w->frame < 0x60 && (w->frame & 1)) {
        w->blur[0].count--;
    }
    fx_light_step(&w->light);
    fx_cam_shake_step(&w->shake);
    fx_splines_step(w->ribbon, ot, 4);
    fx_debris_step(w->debris, ot, 140);
    fx_blur_step(w->blur, ot, 2);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(&w->beam, ot, 1);
    fx_coils_step(w->coils, ot, 40);
    return w->frame == 0x4B;
}
