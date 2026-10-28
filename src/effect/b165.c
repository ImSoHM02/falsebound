/*
 * Effect module b165. Protocol and naming: effect/effect.h; the shared bodies are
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

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xE28 */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x2038 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x26A0 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x2C14 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x3300 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x3B2C */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x40A4 */
#include "effect/lib/strip/fx_strips_step.inc" /* @text 0x46C0 */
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
#include "effect/lib/common/light_step.inc"
#include "effect/lib/common/shake_step.inc"
/* @text 0x30 _unresolved (size 0xDF8) */

/*
 * The state of effect b165 (a ribbon and, between frames 0x10 and 0x32, a fountain of sprites
 * and rings at the first target, then a burst of debris, a beam, discs and a strip at the second
 * target, a camera shake and a light), in the slot's work area. It is an image of nothing on
 * disc: the module lays it out itself (0x2648 bytes, cleared when the effect starts).
 */
typedef struct B165Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ s32 mode;    /* dbg_var_get(3): 2 = the ring variant */
    /* 0x0014 */ GameTexBuf* tex0;
    /* 0x0018 */ GameTexBuf* tex1;
    /* 0x001C */ GameTexBuf* tex2;
    /* 0x0020 */ GameTexBuf* tex3;
    /* 0x0024 */ FxDebris debris[100];
    /* 0x1474 */ FxHist hist[20];
    /* 0x15B4 */ FxRibbon2 ribbon[2];
    /* 0x1644 */ FxDisc discs[3];
    /* 0x1704 */ FxBeam beam;
    /* 0x1748 */ FxSprite sprites[60];
    /* 0x20A8 */ FxRing rings[12];
    /* 0x24C8 */ FxStrip strip;
    /* 0x2500 */ FxCamShake shake;
    /* 0x2524 */ FxLight light;
    /* 0x2548 */ u8 noise[256];
} B165Work;

s32 _unresolved(void* arg, s32 cmd)
{
    static GXColor c_rb_a = { 0x50, 0x50, 0x80, 0x60 };
    static GXColor c_rb_b = { 0x80, 0x20, 0x00, 0x40 };
    static GXColor c_beam0 = { 0x00, 0x00, 0xC0, 0x00 };
    static GXColor c_beam1 = { 0x80, 0x80, 0x80, 0x80 };
    static GXColor c_disc0a = { 0x80, 0x00, 0x00, 0x30 };
    static GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_disc1a = { 0x00, 0x00, 0x00, 0x00 };
    static GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_debris = { 0xC0, 0x30, 0x10, 0x80 };
    static GXColor c_strip = { 0x80, 0x60, 0x30, 0x80 };
    static GXColor c_light = { 0xFF, 0xA0, 0x70, 0xFF };
    static GXColor c_ring_a = { 0x60, 0x60, 0x60, 0x40 };
    static GXColor c_ring_b = { 0x20, 0x20, 0x20, 0x00 };
    Vec tv;
    Vec v;
    f32 rad;
    f32 radial;
    s32 i;
    s32 j;
    s32 k;
    s32 ang;
    s32 tick;
    s32 slot;
    u8* np;
    B165Work* w;
    GfxOT* ot;

    w = arg;
    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(arg, 0, sizeof(B165Work));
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
        w->tex0 = (GameTexBuf*)asset_get_image(4, 0, 0x2B);
        w->tex1 = (GameTexBuf*)asset_get_image(4, 0, 0x26);
        w->tex2 = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
        w->tex3 = (GameTexBuf*)asset_get_image(4, 0, 0x34);
        battle_model_set_attach_joint(w->target, 0, 0x32);
        battle_model_set_attach_joint(w->target, 1, 0x33);
        w->mode = dbg_var_get(3);
        cam_get_eye(-1, &w->shake.eye);
        cam_get_interest(-1, &w->shake.interest);
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x12:
        w->ribbon[0].life_max = 0x26;
        w->ribbon[0].life = 0x26;
        w->ribbon[0].delay = 0;
        w->ribbon[0].flags = 1;
        w->ribbon[0].tex = w->tex0;
        w->ribbon[0].hist = w->hist;
        w->ribbon[0].hist_count = 0x14;
        w->ribbon[0].n = 8;
        w->ribbon[0].mode = 0;
        w->ribbon[0].attach[0] = 1;
        w->ribbon[0].attach[1] = 0;
        w->ribbon[0].handle = w->target;
        w->ribbon[0].width = 1.0f;
        w->ribbon[0].color_a = c_rb_a;
        w->ribbon[0].color_b = c_rb_b;
        for (j = 0; j < w->ribbon[0].n + 1; j++) {
            w->ribbon[0].ring[1][j] = -1;
            w->ribbon[0].ring[0][j] = -1;
        }
        break;
    case 0x2C:
        battle_model_front_point(w->source, &v);
        v.y = 16.0f;
        w->beam.life_max = 0x18;
        w->beam.life = 0x18;
        w->beam.delay = 0;
        w->beam.flags = 2;
        w->beam.c0 = c_beam0;
        w->beam.c1 = c_beam1;
        w->beam.nseg = 0x2D;
        w->beam.seed = (rand() >> 4) & 0xFF;
        w->beam.table = w->noise;
        w->beam.scale = 3.5f;
        w->beam.half = 0.800000012f;
        w->beam.zscale = 1.0f;
        w->beam.pos = v;
        w->beam.drot.y = 0.0349065848f;
        w->discs[0].life_max = 0x1A;
        w->discs[0].life = 0x1A;
        w->discs[0].delay = 0;
        w->discs[0].flags = 0x84;
        w->discs[0].nseg = 9;
        w->discs[0].c1 = c_disc0a;
        w->discs[0].c2 = c_disc0b;
        w->discs[0].radius = 2.0f;
        w->discs[0].width = 2.0f;
        w->discs[0].dradius = 1.29999995f;
        w->discs[0].pos = v;
        slot = fx_find_free_disc(w->discs, 4);
        if (slot >= 0) {
            w->discs[slot].life_max = 6;
            w->discs[slot].life = 6;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0xC0;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc1a;
            w->discs[slot].c2 = c_disc1b;
            w->discs[slot].radius = 70.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.0f;
            w->discs[slot].pos = v;
        }
        for (k = 0; k < 100; k++) {
            slot = fx_find_free_debris(w->debris, 100);
            if (slot >= 0) {
                u8 dly;
                s32 lf;

                dly = (rand() >> 4) & 7;
                lf = ((rand() >> 4) & 7) + 0x1C;
                w->debris[slot].life_max = lf;
                w->debris[slot].life = lf;
                w->debris[slot].delay = dly;
                w->debris[slot].flags = 0x41;
                w->debris[slot].tex = w->tex1;
                w->debris[slot].variant = 0;
                w->debris[slot].blend = 1;
                w->debris[slot].color = c_debris;
                w->debris[slot].size = 1.60000002f;
                w->debris[slot].dsize = -0.0299999993f;
                w->debris[slot].accel = -0.0500000007f;
                w->debris[slot].pos = v;
                w->debris[slot].vel.x = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
                w->debris[slot].vel.y = 0.300000012f + (f32)((rand() >> 4) % 220 - 0x6E) / 100.0f;
                w->debris[slot].vel.z = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
            }
        }
        w->strip.life_max = 0x16;
        w->strip.life = 0x16;
        w->strip.delay = 0;
        w->strip.flags = 0;
        w->strip.tex = w->tex2;
        w->strip.variant = 0xA;
        w->strip.nseg = 0x1E;
        w->strip.seed = (rand() >> 4) & 0xFF;
        w->strip.table = w->noise;
        w->strip.color = c_strip;
        w->strip.scale_b = 2.5f;
        w->strip.half = 0.300000012f;
        w->strip.scale_a = 4.0f;
        w->strip.pos = v;
        w->strip.rot.z = 1.04719758f * w->scale;
        w->shake.life_max = 0xA;
        w->shake.life = 0xA;
        w->shake.delay = 0;
        w->shake.amp = 14.0f;
        w->shake.factor = 0.600000024f;
        w->light.life_max = 0x1E;
        w->light.life = 0x1E;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = v;
        break;
    case 0x6F:
        return 5;
    }
    if (w->frame > 0x10 && w->frame < 0x32) {
        battle_model_center(w->target, &v);
        v.y = 0.0f;
        if (w->mode == 2) {
            if (!(w->frame & 1)) {
                for (j = 0; j < 3; j++) {
                    slot = fx_find_free_sprite(w->sprites, 60);
                    if (slot >= 0) {
                        u8 dly;

                        dly = (rand() >> 4) & 7;
                        w->sprites[slot].life = w->sprites[slot].life_max = 0x18;
                        w->sprites[slot].delay = dly;
                        w->sprites[slot].flags = rand() & 0x30;
                        w->sprites[slot].type = w->mode;
                        w->sprites[slot].spin = 0xF;
                        w->sprites[slot].tint = 0;
                        w->sprites[slot].alpha = (rand() >> 4) & 0xF;
                        w->sprites[slot].size = 2.0f;
                        w->sprites[slot].size_rate = 0.400000006f;
                        w->sprites[slot].pos = v;
                        w->sprites[slot].pos.y = 0.100000001f;
                        radial = 0.5f + (f32)((rand() >> 4) % 30 - 15) / 100.0f;
                        rad = 3.14159274f * (f32)(j * 0x78) / 180.0f;
                        w->sprites[slot].vel.x = radial * (f32)sin(rad);
                        w->sprites[slot].vel.y = 1.20000005f + (f32)((rand() >> 4) % 120 - 0x3C) / 100.0f;
                        w->sprites[slot].vel.z = radial * (f32)cos(rad);
                    }
                }
            }
            if (!(w->frame & 3)) {
                slot = fx_find_free_ring(w->rings, 12);
                if (slot >= 0) {
                    w->rings[slot].pad2 = 0x18;
                    w->rings[slot].life = 0x18;
                    w->rings[slot].delay = 0;
                    w->rings[slot].flags = 0;
                    w->rings[slot].tex = w->tex3;
                    w->rings[slot].segs = 9;
                    w->rings[slot].color_a = c_ring_a;
                    w->rings[slot].color_b = c_ring_b;
                    w->rings[slot].inner = 2.0f;
                    w->rings[slot].outer = 0.0f;
                    w->rings[slot].d_inner = 0.600000024f;
                    w->rings[slot].d_outer = 0.200000003f;
                    w->rings[slot].du = 0.5f;
                    w->rings[slot].pos = v;
                    w->rings[slot].pos.y = 0.5f;
                }
            }
        } else if (!(w->frame & 1)) {
            for (j = 0; j < 3; j++) {
                slot = fx_find_free_sprite(w->sprites, 60);
                if (slot >= 0) {
                    s8 lf;
                    s8 fl;

                    w->sprites[slot].type = w->mode;
                    w->sprites[slot].pos = v;
                    lf = ((rand() >> 4) & 7) + 0x1A;
                    w->sprites[slot].life_max = lf;
                    w->sprites[slot].life = lf;
                    w->sprites[slot].delay = 0;
                    fl = rand() & 0x30;
                    w->sprites[slot].flags = fl;
                    w->sprites[slot].spin = 0;
                    w->sprites[slot].size = 2.0f;
                    w->sprites[slot].size_rate = 0.219999999f;
                    w->sprites[slot].vel.x = (f32)((rand() >> 4) % 120 - 0x3C) / 100.0f;
                    w->sprites[slot].vel.y = 0.0399999991f;
                    w->sprites[slot].vel.z = (f32)((rand() >> 4) % 120 - 0x3C) / 100.0f;
                }
            }
        }
    }
    fx_light_step(&w->light);
    fx_cam_shake_step(&w->shake);
    fx_debris_step(w->debris, ot, 100);
    fx_sprites_step(w->sprites, ot, 60);
    fx_rings_step(w->rings, ot, 12);
    fx_splines_step(w->ribbon, ot, 1);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(&w->beam, ot, 1);
    fx_strips_step(&w->strip, ot, 1);
    if (w->frame == 0x2C) {
        return 1;
    }
    return 0;
}
