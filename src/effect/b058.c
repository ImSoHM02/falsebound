/*
 * Effect module b058. Protocol and naming: effect/effect.h; the shared bodies are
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

#include "effect/lib/spline/fx_spline3.inc" /* @text 0x91C */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x1B2C */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x2194 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x2708 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x2D6C */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x3458 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x3C84 */
#include "effect/lib/debris/fx_motes_step.inc" /* @text 0x41FC */
#include "effect/lib/strip/fx_strips_step.inc" /* @text 0x49CC */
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
/* @text 0x30 _unresolved (size 0x8EC) */

/*
 * The state of effect b058 (a burst of motes, a ribbon, discs, a beam and a
 * strip that follow the target model and light it), in the slot's work area.
 * It is an image of nothing on disc: the module lays it out itself (0x3514
 * bytes, cleared when the effect starts).
 */
typedef struct B058Light {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01 flicker off on odd lives, 0x02 follow an attachment point */
    /* 0x04 */ GXColor color;
    /* 0x08 */ Vec pos;
    /* 0x14 */ f32 ref_br;
    /* 0x18 */ f32 ref_dist;
    /* 0x1C */ s32 attach;
    /* 0x20 */ s32 handle;
} B058Light;

typedef struct B058Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex0;
    /* 0x0014 */ GameTexBuf* tex1;
    /* 0x0018 */ GameTexBuf* tex2;
    /* 0x001C */ FxMote motes[140];
    /* 0x1C8C */ FxHist hist[20];
    /* 0x1DCC */ FxRibbon2 ribbon[2];
    /* 0x1E5C */ FxDisc discs[3];
    /* 0x1F1C */ u8 pad1f1c[0x207C - 0x1F1C];
    /* 0x207C */ FxBeam beam;
    /* 0x20C0 */ FxStrip strip;
    /* 0x20F8 */ FxBurst burst;
    /* 0x33F0 */ B058Light light;
    /* 0x3414 */ u8 noise[256];
} B058Work;

s32 _unresolved(void* arg, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static GXColor c_rb_a = { 0x50, 0x50, 0x80, 0x60 };
    static GXColor c_rb_b = { 0x00, 0x80, 0x00, 0x40 };
    static GXColor c_beam0 = { 0x40, 0x00, 0x80, 0x00 };
    static GXColor c_beam1 = { 0x80, 0x80, 0x80, 0xC0 };
    static GXColor c_disc0a = { 0x40, 0x00, 0x80, 0x40 };
    static GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_disc1a = { 0x00, 0x00, 0x00, 0x00 };
    static GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_mote = { 0xC0, 0x40, 0x20, 0x80 };
    static GXColor c_strip = { 0x40, 0x60, 0x80, 0x80 };
    static GXColor c_light = { 0xFF, 0x80, 0x60, 0xFF };
    B058Work* w;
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
        memset(arg, 0, sizeof(B058Work));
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
        battle_model_set_attach_joint(w->target, 0, 0x3D);
        battle_model_set_attach_joint(w->target, 1, 0x3C);
        w->burst.mode = dbg_var_get(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0xF;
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
        w->ribbon[0].width = 1.0f;
        w->ribbon[0].color_a = c_rb_a;
        w->ribbon[0].color_b = c_rb_b;
        for (k = 0; k < w->ribbon[0].n + 1; k++) {
            w->ribbon[0].ring[1][k] = -1;
            w->ribbon[0].ring[0][k] = -1;
        }
        break;
    }
    case 0x1F: {
        battle_model_front_point(w->source, &v);
        v.y = 15.0f;
        w->beam.life_max = 0x18;
        w->beam.life = 0x18;
        w->beam.delay = 0;
        w->beam.flags = 0;
        w->beam.c0 = c_beam0;
        w->beam.c1 = c_beam1;
        w->beam.nseg = 0x3C;
        w->beam.seed = (rand() >> 4) & 0xFF;
        w->beam.table = w->noise;
        w->beam.scale = 1.5f;
        w->beam.half = 0.5f;
        w->beam.zscale = 1.5f;
        w->beam.pos = v;
        w->beam.drot.y = 0.031415924f;
        w->discs[0].life_max = 0x18;
        w->discs[0].life = 0x18;
        w->discs[0].delay = 0;
        w->discs[0].flags = 0x80;
        w->discs[0].nseg = 9;
        w->discs[0].c1 = c_disc0a;
        w->discs[0].c2 = c_disc0b;
        w->discs[0].radius = 2.0f;
        w->discs[0].width = 2.0f;
        w->discs[0].dradius = 1.2f;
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
        rv.y = 0.0f;
        rv.x = 0.0f;
        rv.z = -1.04719758f * w->scale;
        math_mtx_euler(m, &rv);
        for (k = 0; k < 120; k++) {
            slot = fx_find_free_mote(w->motes, 140);
            if (slot >= 0) {
                u8 dly;

                dly = ((rand() >> 4) & 0xF) + 8;
                w->motes[slot].life = w->motes[slot].life_max = 0x18;
                w->motes[slot].delay = dly;
                w->motes[slot].flags = rand() & 0x30;
                w->motes[slot].tex = w->tex1;
                w->motes[slot].variant = 0;
                w->motes[slot].blend = 1;
                w->motes[slot].color = c_mote;
                w->motes[slot].size = 1.4f;
                w->motes[slot].dsize = -0.05f;
                w->motes[slot].pos = v;
                w->motes[slot].pos.x = w->motes[slot].pos.x + (f32)((rand() >> 4) % 280 - 140) / 100.0f;
                w->motes[slot].pos.z = w->motes[slot].pos.z + (f32)((rand() >> 4) % 280 - 140) / 100.0f;
                w->motes[slot].vel.z = 0.0f;
                w->motes[slot].vel.x = 0.0f;
                if (k < 60) {
                    w->motes[slot].vel.y = 1.4f + (f32)((rand() >> 4) % 240 - 120) / 100.0f;
                } else {
                    w->motes[slot].vel.y = -1.4f + (f32)((rand() >> 4) % 240 - 120) / 100.0f;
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
        w->strip.nseg = 0x28;
        w->strip.seed = (rand() >> 4) & 0xFF;
        w->strip.table = w->noise;
        w->strip.color = c_strip;
        w->strip.scale_b = 2.5f;
        w->strip.half = 0.3f;
        w->strip.scale_a = 3.0f;
        w->strip.pos = v;
        w->strip.rot.z = -1.04719758f * w->scale;
        w->light.life_max = 0x1E;
        w->light.life = 0x1E;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = v;
        break;
    }
    case 0x4B:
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
    fx_motes_step(w->motes, ot, 140);
    fx_splines_step(w->ribbon, ot, 1);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(&w->beam, ot, 1);
    fx_strips_step(&w->strip, ot, 1);
    return w->frame == 0x1F;
}
