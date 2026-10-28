/*
 * Effect module b111. Protocol and naming: effect/effect.h; the shared bodies are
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
#define FX_BURST_COLOR_QUAL /* fx_burst_step's ring colours are writable here too */

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0xC44 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x12AC */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x1820 */
#include "effect/lib/common/light_step.inc"
#include "effect/lib/prim/fx_blur_step.inc" /* @text 0x1E84 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x2578 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x2DA4 */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x331C */
#include "effect/lib/debris/fx_motes_step.inc" /* @text 0x3938 */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x4108 */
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
/* @text 0x30 _unresolved (size 0xC14) */

/*
 * The state of effect b111 (a burst, a zoom blur, debris, discs, a beam, tails and motes at the
 * second target, a camera shake and a light), in the slot's work area. It is an image of nothing
 * on disc: the module lays it out itself (0x30EC bytes, cleared when the effect starts).
 */
typedef struct B111Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex0;
    /* 0x0014 */ GameTexBuf* tex1;
    /* 0x0018 */ GameTexBuf* tex2;
    /* 0x001C */ GameTexBuf* tex3;
    /* 0x0020 */ FxDebris debris[100];
    /* 0x1470 */ FxDisc discs[3];
    /* 0x1530 */ FxBeam beam;
    /* 0x1574 */ FxTail tails[4];
    /* 0x1654 */ FxMote motes[30];
    /* 0x1C6C */ FxBlur blur[2];
    /* 0x1C94 */ u8 pad1c94[0x1CAC - 0x1C94];
    /* 0x1CAC */ FxCamShake shake;
    /* 0x1CD0 */ FxBurst burst;
    /* 0x2FC8 */ FxLight light;
    /* 0x2FEC */ u8 noise[256];
} B111Work;

s32 _unresolved(B111Work* w, s32 cmd)
{
    static GXColor c_blur = { 0x80, 0x80, 0x80, 0x20 };
    static GXColor c_beam0 = { 0x00, 0x00, 0xC0, 0x00 };
    static GXColor c_beam1 = { 0x80, 0x80, 0x80, 0xC0 };
    static GXColor c_disc0a = { 0x10, 0x30, 0x80, 0x00 };
    static GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_disc1a = { 0x00, 0x00, 0x00, 0x00 };
    static GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_tail_a = { 0xC0, 0x70, 0x40, 0xA0 };
    static GXColor c_tail_b = { 0xC0, 0x70, 0x40, 0x60 };
    static GXColor c_debris = { 0xC0, 0x70, 0x40, 0x80 };
    static GXColor c_light = { 0xFF, 0xC0, 0x70, 0xFF };
    GfxOT* ot;
    Vec tv;
    Vec v;
    Vec sv;
    f32 d;
    s32 i;
    s32 k;
    s32 tick;
    s32 slot;
    u8* np;

    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B111Work));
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
        w->tex3 = (GameTexBuf*)asset_get_image(4, 0, 0x38);
        battle_model_set_attach_joint(w->target, 0, 0x1E);
        battle_model_set_attach_joint(w->target, 1, 0x12);
        battle_model_set_attach_joint(w->target, 2, 0x18);
        w->burst.mode = dbg_var_get(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0xF;
        w->burst.kind[0] = 1;
        w->burst.trigger[1] = 0x24;
        w->burst.kind[1] = 3;
        cam_get_eye(-1, &w->shake.eye);
        cam_get_interest(-1, &w->shake.interest);
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 1:
        w->blur[0].life_max = 0x18;
        w->blur[0].life = 0x18;
        w->blur[0].delay = 0;
        w->blur[0].count = 0;
        w->blur[0].blend = 1;
        w->blur[0].handle = w->target;
        w->blur[0].step = 0.00999999978f;
        w->blur[0].color = c_blur;
        break;
    case 0x17:
        w->blur[0].flags |= 0x80;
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
        w->beam.scale = 3.0f;
        w->beam.half = 1.20000005f;
        w->beam.pos = v;
        w->beam.drot.y = 0.0349065848f;
        w->discs[0].life_max = 0x1C;
        w->discs[0].life = 0x1C;
        w->discs[0].delay = 0;
        w->discs[0].flags = 0x80;
        w->discs[0].nseg = 9;
        w->discs[0].c1 = c_disc0a;
        w->discs[0].c2 = c_disc0b;
        w->discs[0].radius = 5.0f;
        w->discs[0].width = 2.0f;
        w->discs[0].dradius = 0.800000012f;
        w->discs[0].pos = v;
        slot = fx_find_free_disc(w->discs, 3);
        if (slot >= 0) {
            w->discs[slot].life_max = 9;
            w->discs[slot].life = 9;
            w->discs[slot].delay = 1;
            w->discs[slot].flags = 0x80;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc1a;
            w->discs[slot].c2 = c_disc1b;
            w->discs[slot].radius = 45.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.0f;
            w->discs[slot].pos = v;
        }
        for (k = 0; k < 4; k++) {
            slot = fx_find_free_tail(w->tails, 4);
            if (slot >= 0) {
                w->tails[slot].life_max = 0x1D;
                w->tails[slot].life = 0x1D;
                w->tails[slot].delay = k;
                w->tails[slot].flags = 2;
                w->tails[slot].tex = w->tex1;
                w->tails[slot].variant = 0;
                w->tails[slot].nseg = 0x23;
                w->tails[slot].seed = (rand() >> 4) & 0xFF;
                w->tails[slot].table = w->noise;
                w->tails[slot].scale = 1.70000005f;
                w->tails[slot].length = 1.20000005f;
                w->tails[slot].dlength = 0.0f;
                w->tails[slot].fade = 0x10;
                w->tails[slot].color_a = c_tail_a;
                w->tails[slot].color_b = c_tail_b;
                w->tails[slot].pos = v;
            }
        }
        for (k = 0; k < 100; k++) {
            slot = fx_find_free_debris(w->debris, 100);
            if (slot >= 0) {
                u8 ddly;

                ddly = (rand() >> 4) & 0xF;
                w->debris[slot].life_max = 0x24;
                w->debris[slot].life = 0x24;
                w->debris[slot].delay = ddly;
                w->debris[slot].flags = 0x41;
                w->debris[slot].tex = w->tex1;
                w->debris[slot].variant = 0;
                w->debris[slot].blend = 1;
                w->debris[slot].color = c_debris;
                w->debris[slot].size = 1.5f;
                w->debris[slot].dsize = -0.0299999993f;
                w->debris[slot].accel = -0.0299999993f;
                w->debris[slot].pos = v;
                w->debris[slot].vel.x = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
                w->debris[slot].vel.y = 0.300000012f + (f32)((rand() >> 4) % 220 - 0x6E) / 100.0f;
                w->debris[slot].vel.z = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
            }
        }
        for (k = 0; k < 30; k++) {
            slot = fx_find_free_mote(w->motes, 30);
            if (slot >= 0) {
                u8 mdly;
                u8 lf;

                mdly = (rand() >> 4) & 7;
                lf = ((rand() >> 4) & 7) + 0x1C;
                w->motes[slot].life_max = lf;
                w->motes[slot].life = lf;
                w->motes[slot].delay = mdly;
                w->motes[slot].flags = rand() & 0x30;
                w->motes[slot].tex = w->tex3;
                w->motes[slot].variant = 0;
                w->motes[slot].blend = 0;
                w->motes[slot].color.b = 0x80;
                w->motes[slot].color.g = 0x80;
                w->motes[slot].color.r = 0x80;
                w->motes[slot].color.a = ((rand() >> 4) & 0x3F) + 0x50;
                w->motes[slot].size = 0.200000003f;
                w->motes[slot].dsize = 0.5f + (f32)((rand() >> 4) % 50 - 0x19) / 100.0f;
                w->motes[slot].pos = v;
                w->motes[slot].vel.x = (f32)((rand() >> 4) % 240 - 0x78) / 100.0f;
                w->motes[slot].vel.y = (f32)((rand() >> 4) % 240 - 0x78) / 100.0f;
                w->motes[slot].vel.z = (f32)((rand() >> 4) % 240 - 0x78) / 100.0f;
            }
        }
        w->shake.life_max = 0xA;
        w->shake.life = 0xA;
        w->shake.delay = 0;
        w->shake.amp = 14.0f;
        w->shake.factor = 0.600000024f;
        w->light.life_max = 0x14;
        w->light.life = 0x14;
        w->light.delay = 3;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 4.0f;
        w->light.color = c_light;
        w->light.pos = v;
        break;
    case 0x4E:
        return 5;
    }
    if (w->frame >= 1 && w->frame < 0x11 && (w->frame & 1)) {
        w->blur[0].count++;
    }
    fx_burst_step(&w->burst, ot, w->frame);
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
    fx_light_step(&w->light);
    fx_debris_step(w->debris, ot, 100);
    fx_blur_step(w->blur, ot, 2);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(&w->beam, ot, 1);
    fx_tails_step(w->tails, ot, 4);
    fx_motes_step(w->motes, ot, 30);
    return w->frame == 0x17;
}
