/*
 * Effect module b086. Protocol and naming: effect/effect.h; the shared bodies are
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

#include "effect/lib/spline/fx_spline3.inc" /* @text 0x930 */
#include "effect/lib/ring/fx_rings_step.inc" /* not called: the linker strips it; its literals stay in the pool */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x1B40 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x236C */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x28E4 */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x2F00 */
#include "effect/lib/tail/fx_tails2_step.inc" /* @text 0x36FC */
#include "effect/lib/tail/fx_tailgen_step.inc" /* @text 0x3EBC */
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
/* @text 0x30 _unresolved (size 0x900) */

/*
 * The state of effect b086 (a tail generator, discs, a beam, eight tails and a cloud of debris
 * at the second target, with a light), in the slot's work area. It is an image of nothing on
 * disc: the module lays it out itself (0x1D88 bytes, cleared when the effect starts).
 */
typedef struct B086Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex0;
    /* 0x0014 */ GameTexBuf* tex1;
    /* 0x0018 */ GameTexBuf* tex2;
    /* 0x001C */ FxDebris debris[75];
    /* 0x0F58 */ FxHist hist[20];
    /* 0x1098 */ FxDisc discs[2];
    /* 0x1118 */ u8 pad1118[0x1278 - 0x1118];
    /* 0x1278 */ FxBeam beam;
    /* 0x12BC */ FxTail tails[8];
    /* 0x147C */ FxTail2 tails2[30];
    /* 0x1BFC */ FxTailGen gen;
    /* 0x1C64 */ FxLight light;
    /* 0x1C88 */ u8 noise[256];
} B086Work;

s32 _unresolved(void* arg, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static GXColor c_proto_a = { 0x80, 0x20, 0x30, 0x80 };
    static GXColor c_proto_b = { 0x80, 0x20, 0x30, 0x10 };
    static GXColor c_beam0 = { 0x00, 0x00, 0xC0, 0x00 };
    static GXColor c_beam1 = { 0x80, 0x80, 0x80, 0xC0 };
    static GXColor c_disc0a = { 0x00, 0x00, 0x00, 0x00 };
    static GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_disc1a = { 0x40, 0x00, 0x80, 0x40 };
    static GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_tail_a = { 0x80, 0x20, 0x30, 0x80 };
    static GXColor c_tail_b = { 0x80, 0x20, 0x30, 0x10 };
    static GXColor c_debris = { 0xC0, 0x20, 0x40, 0x80 };
    static GXColor c_light = { 0xFF, 0x80, 0x60, 0xFF };
    B086Work* w;
    GfxOT* ot;
    Vec tv;
    Vec v;
    GXColor col;
    s32 i;
    s32 j;
    s32 k;
    s32 tick;
    s32 slot;
    u8 dly;
    u8* np;

    w = arg;
    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(arg, 0, sizeof(B086Work));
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
        battle_model_set_attach_joint(w->target, 0, 0x17);
        battle_model_set_attach_joint(w->target, 1, 0x19);
        battle_model_set_attach_joint(w->target, 2, 0x1A);
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x27:
        w->gen.pad2[0] = 7;
        w->gen.life = 7;
        w->gen.delay = 0;
        w->gen.pad2[1] = 0;
        w->gen.hist = w->hist;
        w->gen.tails = w->tails2;
        w->gen.hist_count = 0x14;
        w->gen.tail_count = 0x1E;
        w->gen.n = 3;
        w->gen.attach = 2;
        w->gen.m = 5;
        w->gen.handle = w->target;
        for (k = 0; k < w->gen.n + 1; k++) {
            w->gen.ring[k] = -1;
            w->gen.ring[k] = -1;
        }
        w->gen.proto.life_max = 0x1C;
        w->gen.proto.life = 0x1C;
        w->gen.proto.delay = 4;
        w->gen.proto.flags = 2;
        w->gen.proto.tex = w->tex2;
        w->gen.proto.variant = 0xB;
        w->gen.proto.nseg = 0x14;
        w->gen.proto.table = w->noise;
        w->gen.proto.scale = 0.349999994f;
        w->gen.proto.zscale = 7.0f;
        w->gen.proto.length = 1.79999995f;
        w->gen.proto.dlength = -0.0199999996f;
        w->gen.proto.fade = 6;
        w->gen.proto.color_a = c_proto_a;
        w->gen.proto.color_b = c_proto_b;
        break;
    case 0x29:
        battle_model_front_point(w->source, &v);
        v.y = 17.0f;
        w->beam.life_max = 0x19;
        w->beam.life = 0x19;
        w->beam.delay = 0;
        w->beam.flags = 0;
        w->beam.c0 = c_beam0;
        w->beam.c1 = c_beam1;
        w->beam.nseg = 0x50;
        w->beam.seed = (rand() >> 4) & 0xFF;
        w->beam.table = w->noise;
        w->beam.scale = 2.79999995f;
        w->beam.half = 1.0f;
        w->beam.pos = v;
        w->beam.drot.y = 0.0314159244f;
        slot = fx_find_free_disc(w->discs, 2);
        if (slot >= 0) {
            w->discs[slot].life_max = 7;
            w->discs[slot].life = 7;
            w->discs[slot].delay = 2;
            w->discs[slot].flags = 0x80;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc0a;
            w->discs[slot].c2 = c_disc0b;
            w->discs[slot].radius = 40.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.0f;
            w->discs[slot].pos = v;
        }
        slot = fx_find_free_disc(w->discs, 2);
        if (slot >= 0) {
            w->discs[slot].life_max = 0x1B;
            w->discs[slot].life = 0x1B;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0x80;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc1a;
            w->discs[slot].c2 = c_disc1b;
            w->discs[slot].radius = 2.0f;
            w->discs[slot].width = 2.0f;
            w->discs[slot].dradius = 1.20000005f;
            w->discs[slot].pos = v;
        }
        for (j = 0; j < 4; j++) {
            slot = fx_find_free_tail(w->tails, 8);
            if (slot >= 0) {
                w->tails[slot].life_max = 0x16;
                w->tails[slot].life = 0x16;
                w->tails[slot].delay = j * 2;
                w->tails[slot].flags = 2;
                w->tails[slot].tex = w->tex2;
                w->tails[slot].variant = 0xB;
                w->tails[slot].nseg = 0x3C;
                w->tails[slot].seed = (rand() >> 4) & 0xFF;
                w->tails[slot].table = w->noise;
                w->tails[slot].scale = 1.79999995f;
                w->tails[slot].length = 1.5f;
                w->tails[slot].dlength = 0.0199999996f;
                w->tails[slot].fade = 0xC;
                w->tails[slot].color_a = c_tail_a;
                w->tails[slot].color_b = c_tail_b;
                w->tails[slot].pos = v;
            }
        }
        for (i = 0; i < 75; i++) {
            slot = fx_find_free_debris(w->debris, 75);
            if (slot >= 0) {
                u8 ddly;

                ddly = (rand() >> 4) & 0xF;
                w->debris[slot].life_max = 0x20;
                w->debris[slot].life = 0x20;
                w->debris[slot].delay = ddly;
                w->debris[slot].flags = 1;
                w->debris[slot].tex = w->tex1;
                w->debris[slot].variant = 0;
                w->debris[slot].blend = 1;
                w->debris[slot].color = c_debris;
                w->debris[slot].size = 1.79999995f;
                w->debris[slot].dsize = -0.0199999996f;
                w->debris[slot].accel = -0.0599999987f;
                w->debris[slot].pos = v;
                w->debris[slot].vel.x = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
                w->debris[slot].vel.y = 0.5f + (f32)((rand() >> 4) % 220 - 0x6E) / 100.0f;
                w->debris[slot].vel.z = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
            }
        }
        w->light.life_max = 0x1E;
        w->light.life = 0x1E;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = v;
        break;
    case 0x5C:
        return 5;
    }
    if (w->light.life == 0) {
        tick = 0;
    } else if (w->light.delay != 0) {
        w->light.delay--;
        tick = 0;
    } else {
        w->light.life--;
        tick = 1;
    }
    if (tick != 0) {
        if (((w->light.flags & 1) && (w->light.life & 1)) || w->light.life == 1) {
            light_remove(3);
            light_end(3);
        } else {
            if (w->light.flags & 2) {
                battle_model_attach_pos(w->light.handle, w->light.attach, &w->light.pos);
            }
            if (w->light.life < 8) {
                col.r = (w->light.color.r >> 3) * w->light.life;
                col.g = (w->light.color.g >> 3) * w->light.life;
                col.b = (w->light.color.b >> 3) * w->light.life;
            } else {
                col = w->light.color;
            }
            {
                HSD_LightPointDesc desc = desc_tpl;
                HSD_LightPointDesc desc2;

                desc.ref_br = w->light.ref_br;
                desc.ref_dist = w->light.ref_dist;
                desc2 = desc;
                light_set_point(3, 4, &col, &w->light.pos, &desc2);
            }
            light_begin(3);
        }
    }
    fx_debris_step(w->debris, ot, 75);
    fx_tailgen_step(&w->gen, 1);
    fx_tails_step(w->tails, ot, 8);
    fx_tails2_step(w->tails2, ot, 30);
    fx_discs_step(w->discs, ot, 2);
    fx_beams_step(&w->beam, ot, 1);
    return w->frame == 0x29;
}
