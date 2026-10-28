/*
 * Effect module b055. Protocol and naming: effect/effect.h; the shared bodies are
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

#include "effect/lib/spline/fx_spline3.inc" /* @text 0x874 */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x1A84 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x20EC */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x2660 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x2CC4 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x33B0 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x3BDC */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x4154 */
#include "effect/lib/strip/fx_strips_step.inc" /* @text 0x4770 */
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
/* @text 0x30 _unresolved (size 0x844) */

/*
 * The state of effect b055 (a burst, debris, a ribbon, discs, a beam and a strip that
 * follow the target model and light it), in the slot's work area. It is an image of
 * nothing on disc: the module lays it out itself (0x2CF4 bytes, cleared when the
 * effect starts).
 */
typedef struct B055Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex0;
    /* 0x0014 */ GameTexBuf* tex1;
    /* 0x0018 */ GameTexBuf* tex2;
    /* 0x001C */ FxDebris debris[100];
    /* 0x146C */ FxHist hist[20];
    /* 0x15AC */ FxRibbon2 ribbon[2];
    /* 0x163C */ FxDisc discs[3];
    /* 0x16FC */ u8 pad16fc[0x185C - 0x16FC];
    /* 0x185C */ FxBeam beam;
    /* 0x18A0 */ FxStrip strip;
    /* 0x18D8 */ FxBurst burst;
    /* 0x2BD0 */ FxLight light;
    /* 0x2BF4 */ u8 noise[256];
} B055Work;

s32 _unresolved(void* arg, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static GXColor c_rb_a = { 0x50, 0x50, 0x80, 0x60 };
    static GXColor c_rb_b = { 0x80, 0x00, 0x20, 0x40 };
    static GXColor c_beam0 = { 0x20, 0x00, 0xC0, 0x00 };
    static GXColor c_beam1 = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_disc0a = { 0x20, 0x00, 0x80, 0x40 };
    static GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_disc1a = { 0x00, 0x00, 0x00, 0x00 };
    static GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_debris = { 0xC0, 0x40, 0x40, 0x80 };
    static GXColor c_strip = { 0x80, 0x60, 0x40, 0x80 };
    static GXColor c_light = { 0xFF, 0x80, 0x60, 0xFF };
    B055Work* w;
    GfxOT* ot;
    Vec tv;
    Vec v;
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
        memset(arg, 0, sizeof(B055Work));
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
        battle_model_set_attach_joint(w->target, 0, 0x26);
        battle_model_set_attach_joint(w->target, 1, 0x27);
        battle_model_set_attach_joint(w->target, 2, 0x28);
        w->burst.mode = dbg_var_get(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0xF;
        w->burst.trigger[1] = 0x1D;
        w->burst.kind[0] = 1;
        w->burst.kind[1] = 0;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x13: {
        w->ribbon[0].life_max = 0x18;
        w->ribbon[0].life = 0x18;
        w->ribbon[0].delay = 0;
        w->ribbon[0].flags = 1;
        w->ribbon[0].tex = w->tex0;
        w->ribbon[0].hist = w->hist;
        w->ribbon[0].hist_count = 0x14;
        w->ribbon[0].n = 8;
        w->ribbon[0].mode = 1;
        w->ribbon[0].attach[0] = 1;
        w->ribbon[0].attach[1] = 2;
        w->ribbon[0].attach[2] = 0;
        w->ribbon[0].handle = w->target;
        w->ribbon[0].width = 1.60000002f;
        w->ribbon[0].color_a = c_rb_a;
        w->ribbon[0].color_b = c_rb_b;
        for (slot = 0; slot < w->ribbon[0].n + 1; slot++) {
            w->ribbon[0].ring[1][slot] = -1;
            w->ribbon[0].ring[0][slot] = -1;
        }
        break;
    }
    case 0x1C: {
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
        w->beam.scale = 2.20000005f;
        w->beam.half = 0.5f;
        w->beam.zscale = 0.699999988f;
        w->beam.pos = v;
        w->beam.drot.y = 0.0314159244f;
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
        for (k = 0; k < 100; k++) {
            s32 dslot = fx_find_free_debris(w->debris, 100);

            if (dslot >= 0) {
                s32 dly;

                dly = (rand() >> 4) & 0xF;
                w->debris[dslot].life_max = 0x24;
                w->debris[dslot].life = 0x24;
                w->debris[dslot].delay = dly;
                w->debris[dslot].flags = 0x41;
                w->debris[dslot].tex = w->tex1;
                w->debris[dslot].variant = 0;
                w->debris[dslot].blend = 1;
                w->debris[dslot].color = c_debris;
                w->debris[dslot].size = 1.5f;
                w->debris[dslot].dsize = -0.03f;
                w->debris[dslot].accel = -0.04f;
                w->debris[dslot].pos = v;
                w->debris[dslot].vel.x = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
                w->debris[dslot].vel.y = 0.3f + (f32)((rand() >> 4) % 220 - 0x6E) / 100.0f;
                w->debris[dslot].vel.z = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
            }
        }
        w->strip.life_max = 0x1C;
        w->strip.life = 0x1C;
        w->strip.delay = 0;
        w->strip.flags = 0;
        w->strip.tex = w->tex2;
        w->strip.variant = 0xB;
        w->strip.nseg = 0x28;
        w->strip.seed = (rand() >> 4) & 0xFF;
        w->strip.table = w->noise;
        w->strip.color = c_strip;
        w->strip.scale_b = 3.0f;
        w->strip.half = 0.3f;
        w->strip.scale_a = 3.0f;
        w->strip.pos = v;
        w->strip.rot.z = 0.69813174f * w->scale;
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
    case 0x50:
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
    fx_debris_step(w->debris, ot, 100);
    fx_splines_step(w->ribbon, ot, 1);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(&w->beam, ot, 1);
    fx_strips_step(&w->strip, ot, 1);
    return w->frame == 0x1C;
}
