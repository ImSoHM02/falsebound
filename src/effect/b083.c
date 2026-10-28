/*
 * Effect module b083. Protocol and naming: effect/effect.h; the shared bodies are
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

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xA58 */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x1C68 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x22D0 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x2844 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x2EA8 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x3594 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x3DC0 */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x4338 */
#include "effect/lib/debris/fx_motes_step.inc" /* @text 0x4B34 */
#include "effect/lib/strip/fx_strips_step.inc" /* @text 0x5304 */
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
/* @text 0x30 _unresolved (size 0xA28) */

/*
 * The state of effect b083 (a burst, motes, a ribbon, discs, a beam, four tails and a
 * strip that follow the target model and light it), in the slot's work area. It is an
 * image of nothing on disc: the module lays it out itself (0x35F8 bytes, cleared when
 * the effect starts).
 */
typedef struct B083Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex0;
    /* 0x0014 */ GameTexBuf* tex1;
    /* 0x0018 */ GameTexBuf* tex2;
    /* 0x001C */ GameTexBuf* tex3;
    /* 0x0020 */ FxMote motes[140];
    /* 0x1C90 */ FxHist hist[20];
    /* 0x1DD0 */ FxRibbon2 ribbon[2];
    /* 0x1E60 */ FxDisc discs[3];
    /* 0x1F20 */ u8 pad1f20[0x2080 - 0x1F20];
    /* 0x2080 */ FxBeam beam;
    /* 0x20C4 */ FxStrip strip;
    /* 0x20FC */ FxTail tails[4];
    /* 0x21DC */ FxBurst burst;
    /* 0x34D4 */ FxLight light;
    /* 0x34F8 */ u8 noise[256];
} B083Work;

s32 _unresolved(void* arg, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static GXColor c_rb_a = { 0x50, 0x50, 0x80, 0x60 };
    static GXColor c_rb_b = { 0x80, 0x00, 0x40, 0x40 };
    static GXColor c_beam0 = { 0x40, 0x00, 0x80, 0x00 };
    static GXColor c_beam1 = { 0x80, 0x80, 0x80, 0xC0 };
    static GXColor c_disc0a = { 0x40, 0x00, 0x80, 0x00 };
    static GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_disc1a = { 0x00, 0x00, 0x00, 0x00 };
    static GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_tail_a = { 0x80, 0x80, 0x80, 0x80 };
    static GXColor c_tail_b = { 0x80, 0x00, 0x00, 0x60 };
    static GXColor c_mote = { 0xC0, 0x40, 0x20, 0x80 };
    static GXColor c_strip = { 0x80, 0x80, 0x80, 0x80 };
    static GXColor c_light = { 0xFF, 0x80, 0x60, 0xFF };
    B083Work* w;
    GfxOT* ot;
    Vec rv;
    Vec v;
    Mtx m;
    GXColor col;
    s32 i;
    s32 k;
    s32 tick;
    s32 slot;
    u8* np;

    w = arg;
    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(arg, 0, sizeof(B083Work));
        w->target = effect_get_arg_c();
        w->source = effect_get_arg_b();
        battle_model_center(w->target, &rv);
        if (rv.z >= 0.0f) {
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
        w->tex3 = (GameTexBuf*)asset_get_image(4, 0, 0x36);
        battle_model_set_attach_joint(w->target, 0, 0x18);
        battle_model_set_attach_joint(w->target, 1, 0x1B);
        w->burst.mode = dbg_var_get(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0xE;
        w->burst.trigger[1] = 0x20;
        w->burst.kind[0] = 1;
        w->burst.kind[1] = 0;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x14: {
        w->ribbon[0].life_max = 0x16;
        w->ribbon[0].life = 0x16;
        w->ribbon[0].delay = 0;
        w->ribbon[0].flags = 1;
        w->ribbon[0].tex = w->tex0;
        w->ribbon[0].hist = w->hist;
        w->ribbon[0].hist_count = 0x14;
        w->ribbon[0].n = 8;
        w->ribbon[0].attach[0] = 1;
        w->ribbon[0].attach[1] = 0;
        w->ribbon[0].handle = w->target;
        w->ribbon[0].width = 1.29999995f;
        w->ribbon[0].color_a = c_rb_a;
        w->ribbon[0].color_b = c_rb_b;
        for (k = 0; k < w->ribbon[0].n + 1; k++) {
            w->ribbon[0].ring[1][k] = -1;
            w->ribbon[0].ring[0][k] = -1;
        }
        break;
    }
    case 0x1E: {
        battle_model_front_point(w->source, &v);
        v.y = 15.0f;
        w->beam.life_max = 0x18;
        w->beam.life = 0x18;
        w->beam.delay = 0;
        w->beam.flags = 0;
        w->beam.c0 = c_beam0;
        w->beam.c1 = c_beam1;
        w->beam.nseg = 0x32;
        w->beam.seed = (rand() >> 4) & 0xFF;
        w->beam.table = w->noise;
        w->beam.scale = 1.5f;
        w->beam.half = 0.5f;
        w->beam.zscale = 1.39999998f;
        w->beam.pos = v;
        w->beam.drot.y = 0.0331612565f;
        w->discs[0].life_max = 0x18;
        w->discs[0].life = 0x18;
        w->discs[0].delay = 0;
        w->discs[0].flags = 0x80;
        w->discs[0].nseg = 9;
        w->discs[0].c1 = c_disc0a;
        w->discs[0].c2 = c_disc0b;
        w->discs[0].radius = 1.5f;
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
        for (k = 0; k < 4; k++) {
            slot = fx_find_free_tail(w->tails, 4);
            if (slot >= 0) {
                s8 lf;

                lf = ((rand() >> 4) & 7) + 0x10;
                w->tails[slot].life_max = lf;
                w->tails[slot].life = lf;
                w->tails[slot].delay = 0;
                w->tails[slot].flags = 2;
                w->tails[slot].tex = w->tex2;
                w->tails[slot].variant = 2;
                w->tails[slot].nseg = 0x19;
                w->tails[slot].seed = (rand() >> 4) & 0xFF;
                w->tails[slot].table = w->noise;
                w->tails[slot].scale = 1.79999995f;
                w->tails[slot].length = 0.600000024f;
                w->tails[slot].dlength = 0.0199999996f;
                w->tails[slot].fade = 0xC;
                w->tails[slot].color_a = c_tail_a;
                w->tails[slot].color_a.r += (rand() >> 4) & 0x1F;
                w->tails[slot].color_a.g += (rand() >> 4) & 0x1F;
                w->tails[slot].color_b = c_tail_b;
                w->tails[slot].pos = v;
            }
        }
        rv.y = 0.0f;
        rv.x = 0.0f;
        rv.z = 0.785398185f * w->scale;
        math_mtx_euler(m, &rv);
        for (k = 0; k < 120; k++) {
            slot = fx_find_free_mote(w->motes, 140);
            if (slot >= 0) {
                s8 dly;

                dly = ((rand() >> 4) & 0xF) + 8;
                w->motes[slot].life = w->motes[slot].life_max = 0x18;
                w->motes[slot].delay = dly;
                w->motes[slot].flags = rand() & 0x30;
                w->motes[slot].tex = w->tex1;
                w->motes[slot].variant = 0;
                w->motes[slot].blend = 1;
                w->motes[slot].color = c_mote;
                w->motes[slot].size = 1.20000005f;
                w->motes[slot].dsize = -0.0500000007f;
                w->motes[slot].pos = v;
                w->motes[slot].pos.x = w->motes[slot].pos.x + (f32)((rand() >> 4) % 210 - 0x69) / 100.0f;
                w->motes[slot].pos.z = w->motes[slot].pos.z + (f32)((rand() >> 4) % 210 - 0x69) / 100.0f;
                w->motes[slot].vel.z = 0.0f;
                w->motes[slot].vel.x = 0.0f;
                if (k < 60) {
                    w->motes[slot].vel.y = 1.39999998f + (f32)((rand() >> 4) % 240 - 0x78) / 100.0f;
                } else {
                    w->motes[slot].vel.y = -1.39999998f + (f32)((rand() >> 4) % 240 - 0x78) / 100.0f;
                }
                PSMTXMultVec(m, &w->motes[slot].vel, &w->motes[slot].vel);
            }
        }
        w->strip.life_max = 0x1C;
        w->strip.life = 0x1C;
        w->strip.delay = 0;
        w->strip.flags = 0;
        w->strip.tex = w->tex2;
        w->strip.variant = 0xC;
        w->strip.nseg = 0x2D;
        w->strip.seed = (rand() >> 4) & 0xFF;
        w->strip.table = w->noise;
        w->strip.color = c_strip;
        w->strip.scale_b = 2.70000005f;
        w->strip.half = 0.400000006f;
        w->strip.scale_a = 2.20000005f;
        w->strip.pos = v;
        w->strip.rot.z = 0.785398185f * w->scale;
        w->light.life_max = 0x1E;
        w->light.life = 0x1E;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = v;
        break;
    }
    case 0x4E:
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
    fx_burst_step(&w->burst, ot, w->frame);
    fx_tails_step(w->tails, ot, 4);
    fx_motes_step(w->motes, ot, 140);
    fx_splines_step(w->ribbon, ot, 1);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(&w->beam, ot, 1);
    fx_strips_step(&w->strip, ot, 1);
    return w->frame == 0x1E;
}
