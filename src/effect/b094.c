/*
 * Effect module b094. Protocol and naming: effect/effect.h; the shared bodies are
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

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xAE4 */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x1CF4 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x235C */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x28D0 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x2F34 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x3620 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x3E4C */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x43C4 */
#include "effect/lib/debris/fx_motes_step.inc" /* @text 0x4BC0 */
#include "effect/lib/strip/fx_strips_step.inc" /* @text 0x5390 */
#include "effect/lib/ring/fx_loops_step.inc" /* @text 0x58AC */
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
/* @text 0x30 _unresolved (size 0xAB4) */

/*
 * The state of effect b094 (a burst, motes, a ribbon, discs, loops, a beam, a strip and four tails
 * that follow the first target, with a light), in the slot's work area. It is an image of
 * nothing on disc: the module lays it out itself (0x35D8 bytes, cleared when the effect starts).
 */
typedef struct B094Work {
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
    /* 0x1F20 */ FxLoop loops[4];
    /* 0x2060 */ FxBeam beam;
    /* 0x20A4 */ FxStrip strip;
    /* 0x20DC */ FxTail tails[4];
    /* 0x21BC */ FxBurst burst;
    /* 0x34B4 */ FxLight light;
    /* 0x34D8 */ u8 noise[256];
} B094Work;

s32 _unresolved(void* arg, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static GXColor c_rb_a = { 0x50, 0x50, 0x80, 0x60 };
    static GXColor c_rb_b = { 0x00, 0x80, 0x00, 0x40 };
    static GXColor c_beam0 = { 0x40, 0x00, 0x80, 0x00 };
    static GXColor c_beam1 = { 0x80, 0x80, 0x80, 0xC0 };
    static GXColor c_disc0a = { 0x40, 0x00, 0x80, 0x00 };
    static GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_tail_a = { 0x80, 0x80, 0x80, 0x80 };
    static GXColor c_tail_b = { 0x00, 0x60, 0x10, 0x30 };
    static GXColor c_mote = { 0xC0, 0x40, 0x20, 0x80 };
    static GXColor c_loop_b = { 0x80, 0x80, 0x80, 0x80 };
    static GXColor c_loop_a = { 0x00, 0x40, 0x00, 0x00 };
    static GXColor c_strip = { 0x80, 0x80, 0x80, 0x80 };
    static GXColor c_light = { 0x60, 0xFF, 0x80, 0xFF };
    Vec rv;
    Vec v;
    Mtx m;
    GXColor col;
    s32 i;
    s32 j;
    s32 k;
    s32 tick;
    s32 slot;
    u8* np;
    B094Work* w;
    GfxOT* ot;

    w = arg;
    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(arg, 0, sizeof(B094Work));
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
        battle_model_set_attach_joint(w->target, 0, 0x43);
        battle_model_set_attach_joint(w->target, 1, 0x47);
        w->burst.mode = dbg_var_get(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0x3C;
        w->burst.kind[0] = 1;
        w->burst.trigger[1] = 0x42;
        w->burst.kind[1] = 2;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x2D:
        w->ribbon[0].life_max = 0x1C;
        w->ribbon[0].life = 0x1C;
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
    case 0x3D:
        battle_model_front_point(w->source, &v);
        v.y = 10.0f;
        w->beam.life_max = 0x18;
        w->beam.life = 0x18;
        w->beam.delay = 0;
        w->beam.flags = 0;
        w->beam.c0 = c_beam0;
        w->beam.c1 = c_beam1;
        w->beam.nseg = 0x3C;
        w->beam.seed = (rand() >> 4) & 0xFF;
        w->beam.table = w->noise;
        w->beam.scale = 1.79999995f;
        w->beam.half = 0.600000024f;
        w->beam.zscale = 1.60000002f;
        w->beam.pos = v;
        w->beam.drot.y = 0.0314159244f;
        w->discs[0].life_max = 0x16;
        w->discs[0].life = 0x16;
        w->discs[0].delay = 0;
        w->discs[0].flags = 0x80;
        w->discs[0].nseg = 9;
        w->discs[0].c1 = c_disc0a;
        w->discs[0].c2 = c_disc0b;
        w->discs[0].radius = 2.0f;
        w->discs[0].width = 2.0f;
        w->discs[0].dradius = 1.39999998f;
        w->discs[0].pos = v;
        for (j = 0; j < 4; j++) {
            slot = fx_find_free_tail(w->tails, 4);
            if (slot >= 0) {
                u8 lf;

                lf = ((rand() >> 4) & 7) + 0x14;
                w->tails[slot].life_max = lf;
                w->tails[slot].life = lf;
                w->tails[slot].delay = 0;
                w->tails[slot].flags = 2;
                w->tails[slot].tex = w->tex2;
                w->tails[slot].variant = 5;
                w->tails[slot].nseg = 0x2D;
                w->tails[slot].seed = (rand() >> 4) & 0xFF;
                w->tails[slot].table = w->noise;
                w->tails[slot].scale = 1.79999995f;
                w->tails[slot].length = 0.800000012f;
                w->tails[slot].dlength = 0.0299999993f;
                w->tails[slot].fade = 0xE;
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
        for (i = 0; i < 120; i++) {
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
                w->motes[slot].size = 1.39999998f;
                w->motes[slot].dsize = -0.0500000007f;
                w->motes[slot].pos = v;
                w->motes[slot].pos.x = w->motes[slot].pos.x + (f32)((rand() >> 4) % 280 - 0x8C) / 100.0f;
                w->motes[slot].pos.z = w->motes[slot].pos.z + (f32)((rand() >> 4) % 280 - 0x8C) / 100.0f;
                w->motes[slot].vel.z = 0.0f;
                w->motes[slot].vel.x = 0.0f;
                if (i < 60) {
                    w->motes[slot].vel.y = 1.39999998f + (f32)((rand() >> 4) % 240 - 0x78) / 100.0f;
                } else {
                    w->motes[slot].vel.y = -1.39999998f + (f32)((rand() >> 4) % 240 - 0x78) / 100.0f;
                }
                PSMTXMultVec(m, &w->motes[slot].vel, &w->motes[slot].vel);
            }
        }
        for (j = 0; j < 3; j++) {
            slot = fx_find_free_loop(w->loops, 4);
            if (slot >= 0) {
                w->loops[slot].life = w->loops[slot].life_max = 0x14;
                w->loops[slot].delay = j;
                w->loops[slot].flags = 1;
                w->loops[slot].color_b = c_loop_b;
                w->loops[slot].color_a = c_loop_a;
                w->loops[slot].nseg = 9;
                w->loops[slot].rx = 0.0f;
                w->loops[slot].ry = 0.0f;
                w->loops[slot].drx = 2.0f;
                w->loops[slot].dry = 1.5f;
                w->loops[slot].pos = v;
                switch (j) {
                case 0:
                    w->loops[slot].rot.x = 0.785398185f;
                    w->loops[slot].rot.y = 0.785398185f;
                    w->loops[slot].rot.z = 0.0f;
                    break;
                case 1:
                    w->loops[slot].rot.x = 0.785398185f;
                    w->loops[slot].rot.y = -0.785398185f;
                    w->loops[slot].rot.z = 0.0f;
                    break;
                case 2:
                    w->loops[slot].rot.x = -0.523598790f;
                    w->loops[slot].rot.z = 0.0f;
                    w->loops[slot].rot.y = 0.0f;
                    break;
                }
            }
        }
        w->strip.life_max = 0x1C;
        w->strip.life = 0x1C;
        w->strip.delay = 0;
        w->strip.flags = 0;
        w->strip.tex = w->tex3;
        w->strip.variant = 0;
        w->strip.nseg = 0x14;
        w->strip.seed = (rand() >> 4) & 0xFF;
        w->strip.table = w->noise;
        w->strip.color = c_strip;
        w->strip.scale_b = 1.0f;
        w->strip.half = 3.0f;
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
    case 0x6E:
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
    fx_loops_step(w->loops, ot, 4);
    return w->frame == 0x3D;
}
