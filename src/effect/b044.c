/*
 * Effect module b044. Protocol and naming: effect/effect.h; the shared bodies are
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

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xBEC */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x1DFC */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x2464 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x29D8 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x303C */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x3728 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x3F54 */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x44CC */
#include "effect/lib/debris/fx_motes_step.inc" /* @text 0x4CC8 */
#include "effect/lib/strip/fx_strips_step.inc" /* @text 0x5498 */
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
/* @text 0x30 _unresolved (size 0xBBC) */

/*
 * The state of effect b044 (a burst, motes, two ribbons, discs, two beams, eight tails and two
 * strips that follow the target model and light it), in the slot's work area. It is an
 * image of nothing on disc: the module lays it out itself (0x3C24 bytes, cleared when
 * the effect starts).
 */
typedef struct B044Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex0;
    /* 0x0014 */ GameTexBuf* tex1;
    /* 0x0018 */ GameTexBuf* tex2;
    /* 0x001C */ GameTexBuf* tex3;
    /* 0x0020 */ FxMote motes[160];
    /* 0x20A0 */ FxHist hist[32];
    /* 0x22A0 */ FxRibbon2 ribbon[2];
    /* 0x2330 */ FxDisc discs[3];
    /* 0x23F0 */ u8 pad23f0[0x2550 - 0x23F0];
    /* 0x2550 */ FxBeam beams[2];
    /* 0x25D8 */ FxStrip strips[2];
    /* 0x2648 */ FxTail tails[8];
    /* 0x2808 */ FxBurst burst;
    /* 0x3B00 */ FxLight light;
    /* 0x3B24 */ u8 noise[256];
} B044Work;

s32 _unresolved(B044Work* w, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static GXColor c_rb_a = { 0x50, 0x50, 0x80, 0x60 };
    static GXColor c_rb_b = { 0x00, 0x80, 0x00, 0x40 };
    static GXColor c_beam0 = { 0x40, 0x00, 0x80, 0x00 };
    static GXColor c_beam1 = { 0x80, 0x80, 0x80, 0xC0 };
    static GXColor c_disc0a = { 0x40, 0x00, 0x80, 0x00 };
    static GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_disc1a = { 0x00, 0x00, 0x00, 0x00 };
    static GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_tail_a = { 0xC0, 0x80, 0x60, 0x80 };
    static GXColor c_tail_b = { 0xC0, 0x40, 0x40, 0x60 };
    static GXColor c_mote = { 0xC0, 0x40, 0x20, 0x80 };
    static GXColor c_strip = { 0x80, 0x80, 0x80, 0x80 };
    static GXColor c_light = { 0xFF, 0x60, 0x80, 0xFF };
    GfxOT* ot;
    s32 frame;
    Vec rv;
    Vec v;
    Mtx m;
    GXColor col;
    s32 i;
    s32 k;
    s32 tick;
    s32 slot;
    s32 sel;
    u8* np;

    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B044Work));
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
        battle_model_set_attach_joint(w->target, 0, 0x2E);
        battle_model_set_attach_joint(w->target, 1, 0x31);
        battle_model_set_attach_joint(w->target, 2, 0x41);
        battle_model_set_attach_joint(w->target, 3, 0x44);
        w->burst.mode = dbg_var_get(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0xE;
        w->burst.trigger[1] = 0x21;
        w->burst.kind[0] = 1;
        w->burst.kind[1] = 2;
        return 0;
    }
    w->frame++;
    frame = w->frame;
    switch (frame) {
    case 0x14:
    case 0x24: {
        sel = (frame == 0x14) ? 2 : 0;
        slot = fx_find_free_ribbon2(w->ribbon, 2);
        if (slot >= 0) {
            w->ribbon[slot].life_max = 0x1A;
            w->ribbon[slot].life = 0x1A;
            w->ribbon[slot].delay = 0;
            w->ribbon[slot].flags = 1;
            w->ribbon[slot].tex = w->tex0;
            w->ribbon[slot].hist = w->hist;
            w->ribbon[slot].hist_count = 0x20;
            w->ribbon[slot].n = 8;
            w->ribbon[slot].attach[0] = sel + 1;
            w->ribbon[slot].attach[1] = sel;
            w->ribbon[slot].handle = w->target;
            w->ribbon[slot].width = 1.0f;
            w->ribbon[slot].color_a = c_rb_a;
            w->ribbon[slot].color_b = c_rb_b;
            for (i = 0; i < w->ribbon[slot].n + 1; i++) {
                w->ribbon[slot].ring[1][i] = -1;
                w->ribbon[slot].ring[0][i] = -1;
            }
        }
        break;
    }
    case 0x1E:
    case 0x31: {
        battle_model_front_point(w->source, &v);
        v.y = 15.0f;
        slot = fx_find_free_beam(w->beams, 2);
        if (slot >= 0) {
            w->beams[slot].life_max = 0x18;
            w->beams[slot].life = 0x18;
            w->beams[slot].delay = 0;
            w->beams[slot].flags = 0;
            w->beams[slot].c0 = c_beam0;
            w->beams[slot].c1 = c_beam1;
            w->beams[slot].nseg = 0x3C;
            w->beams[slot].seed = (rand() >> 4) & 0xFF;
            w->beams[slot].table = w->noise;
            w->beams[slot].scale = 1.5f;
            w->beams[slot].half = 0.5f;
            w->beams[slot].zscale = 1.5f;
            w->beams[slot].pos = v;
            w->beams[slot].drot.y = 0.0314159244f;
        }
        slot = fx_find_free_disc(w->discs, 3);
        if (slot >= 0) {
            w->discs[slot].life_max = 0x18;
            w->discs[slot].life = 0x18;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0x80;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc0a;
            w->discs[slot].c2 = c_disc0b;
            w->discs[slot].radius = 2.0f;
            w->discs[slot].width = 2.0f;
            w->discs[slot].dradius = 1.20000005f;
            w->discs[slot].pos = v;
        }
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
            slot = fx_find_free_tail(w->tails, 8);
            if (slot >= 0) {
                s8 lf;

                lf = ((rand() >> 4) & 7) + 0x10;
                w->tails[slot].life_max = lf;
                w->tails[slot].life = lf;
                w->tails[slot].delay = 0;
                w->tails[slot].flags = 2;
                w->tails[slot].tex = w->tex2;
                w->tails[slot].variant = 3;
                w->tails[slot].nseg = 0x19;
                w->tails[slot].seed = (rand() >> 4) & 0xFF;
                w->tails[slot].table = w->noise;
                w->tails[slot].scale = 1.79999995f;
                w->tails[slot].length = 0.600000024f;
                w->tails[slot].dlength = 0.0199999996f;
                w->tails[slot].fade = 0xC;
                w->tails[slot].color_a = c_tail_a;
                w->tails[slot].color_b = c_tail_b;
                w->tails[slot].pos = v;
            }
        }
        rv.y = 0.0f;
        rv.x = 0.0f;
        if (w->frame == 0x1E) {
            rv.z = 0.785398185f * w->scale;
        } else {
            rv.z = -0.785398185f * w->scale;
        }
        math_mtx_euler(m, &rv);
        for (k = 0; k < 80; k++) {
            slot = fx_find_free_mote(w->motes, 160);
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
                if (k < 40) {
                    w->motes[slot].vel.y = 1.39999998f + (f32)((rand() >> 4) % 240 - 0x78) / 100.0f;
                } else {
                    w->motes[slot].vel.y = -1.39999998f + (f32)((rand() >> 4) % 240 - 0x78) / 100.0f;
                }
                PSMTXMultVec(m, &w->motes[slot].vel, &w->motes[slot].vel);
            }
        }
        slot = fx_find_free_strip(w->strips, 2);
        if (slot >= 0) {
            w->strips[slot].life_max = 0x1C;
            w->strips[slot].life = 0x1C;
            w->strips[slot].delay = 0;
            w->strips[slot].flags = 0;
            w->strips[slot].tex = w->tex3;
            w->strips[slot].variant = 0;
            w->strips[slot].nseg = 0x14;
            w->strips[slot].seed = (rand() >> 4) & 0xFF;
            w->strips[slot].table = w->noise;
            w->strips[slot].color = c_strip;
            w->strips[slot].scale_b = 1.0f;
            w->strips[slot].half = 3.0f;
            w->strips[slot].scale_a = 2.20000005f;
            w->strips[slot].pos = v;
            if (w->frame == 0x1E) {
                w->strips[slot].rot.z = 0.785398185f * w->scale;
            } else {
                w->strips[slot].rot.z = -0.785398185f * w->scale;
            }
        }
        w->light.life_max = 0x10;
        w->light.life = 0x10;
        w->light.delay = 3;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = v;
        break;
    }
    case 0x62:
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
    fx_tails_step(w->tails, ot, 8);
    fx_motes_step(w->motes, ot, 160);
    fx_splines_step(w->ribbon, ot, 2);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(w->beams, ot, 2);
    fx_strips_step(w->strips, ot, 2);
    if (w->frame == 0x1E || w->frame == 0x31) {
        return 1;
    }
    return 0;
}
