/*
 * Effect module b054. Protocol and naming: effect/effect.h; the shared bodies are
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

#include "effect/lib/spline/fx_spline3.inc" /* @text 0x958 */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x1B68 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x21D0 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x2744 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x2DA8 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x3494 */
#include "effect/lib/bolt/fx_streaks_step.inc" /* @text 0x3CC0 */
#include "effect/lib/debris/fx_motes_step.inc" /* @text 0x426C */
#include "effect/lib/strip/fx_strips_step.inc" /* @text 0x4A3C */
#include "effect/lib/ring/fx_loops_step.inc" /* @text 0x4F58 */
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
/* @text 0x30 _unresolved (size 0x928) */

/*
 * The state of effect b054 (a burst of sprites, motes, a ribbon, discs, a streak, a strip and loops round the
 * target model, with a light), in the slot's work area. It is an image of nothing on disc: the module lays it out
 * itself (0x2CD0 bytes, cleared when the effect starts).
 */
typedef struct B054Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex[3];
    /* 0x001C */ u8 pad1c[4];
    /* 0x0020 */ FxMote motes[100];
    /* 0x1470 */ FxHist hist[20];
    /* 0x15B0 */ FxRibbon2 ribbon[2];
    /* 0x1640 */ FxDisc discs[3];
    /* 0x1700 */ FxStreak streak;
    /* 0x173C */ FxStrip strip;
    /* 0x1774 */ FxLoop loops[4];
    /* 0x18B4 */ FxBurst burst;
    /* 0x2BAC */ FxLight light;
    /* 0x2BD0 */ u8 noise[256];
} B054Work;

s32 _unresolved(void* arg, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static GXColor c_rb_a = { 0x50, 0x50, 0x80, 0x60 };
    static GXColor c_rb_b = { 0x10, 0x80, 0x30, 0x40 };
    static GXColor c_streak0 = { 0x80, 0x80, 0x80, 0x00 };
    static GXColor c_streak1 = { 0x80, 0x80, 0x80, 0xC0 };
    static GXColor c_disc0a = { 0x40, 0x00, 0x40, 0x40 };
    static GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_loop_b = { 0x80, 0x80, 0x80, 0x80 };
    static GXColor c_loop_a = { 0x00, 0x40, 0x60, 0x00 };
    static GXColor c_mote = { 0x80, 0x80, 0x80, 0x80 };
    static GXColor c_strip = { 0x80, 0x80, 0x80, 0x80 };
    static GXColor c_light = { 0xFF, 0x80, 0x60, 0xFF };
    GXColor col;
    s32 tick;
    Vec rv;
    Vec v;
    s32 i;
    s32 k;
    s32 slot;
    u8* np;
    B054Work* w;
    GfxOT* ot;

    w = arg;
    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(arg, 0, sizeof(B054Work));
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
        w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2B);
        w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 7);
        w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
        battle_model_set_attach_joint(w->target, 0, 0x22);
        battle_model_set_attach_joint(w->target, 1, 0x21);
        w->burst.mode = dbg_var_get(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0x10;
        w->burst.trigger[1] = 0x20;
        w->burst.kind[0] = 1;
        w->burst.kind[1] = 0;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x1C: {
        w->ribbon[0].life_max = 0x10;
        w->ribbon[0].life = 0x10;
        w->ribbon[0].delay = 0;
        w->ribbon[0].flags = 1;
        w->ribbon[0].tex = w->tex[0];
        w->ribbon[0].hist = w->hist;
        w->ribbon[0].hist_count = 0x14;
        w->ribbon[0].n = 8;
        w->ribbon[0].attach[0] = 1;
        w->ribbon[0].attach[1] = 0;
        w->ribbon[0].handle = w->target;
        w->ribbon[0].width = 1.0f;
        w->ribbon[0].color_a = c_rb_a;
        w->ribbon[0].color_b = c_rb_b;
        for (tick = 0; tick < w->ribbon[0].n + 1; tick++) {
            w->ribbon[0].ring[1][tick] = -1;
            w->ribbon[0].ring[0][tick] = -1;
        }
        break;
    }
    case 0x21:
        battle_model_front_point(w->source, &v);
        v.y = 15.0f;
        w->streak.life_max = 0x18;
        w->streak.life = 0x18;
        w->streak.delay = 0;
        w->streak.flags = 1;
        w->streak.tex = w->tex[1];
        w->streak.c0 = c_streak0;
        w->streak.c0 = c_streak1;
        w->streak.blend = 1;
        w->streak.nseg = 0x3C;
        w->streak.seed = (rand() >> 4) & 0xFF;
        w->streak.table = w->noise;
        w->streak.scale = 1.5f;
        w->streak.half = 0.3f;
        w->streak.pos = v;
        w->discs[0].life_max = 0x1C;
        w->discs[0].life = 0x1C;
        w->discs[0].delay = 0;
        w->discs[0].flags = 0x80;
        w->discs[0].nseg = 9;
        w->discs[0].c1 = c_disc0a;
        w->discs[0].c2 = c_disc0b;
        w->discs[0].radius = 2.0f;
        w->discs[0].width = 0.0f;
        w->discs[0].dradius = 1.0f;
        w->discs[0].pos = v;
        for (k = 0; k < 3; k++) {
            slot = fx_find_free_loop(w->loops, 4);
            if (slot >= 0) {
                w->loops[slot].life = w->loops[slot].life_max = 0x18;
                w->loops[slot].delay = k * 4;
                w->loops[slot].flags = 1;
                w->loops[slot].color_b = c_loop_b;
                w->loops[slot].color_a = c_loop_a;
                w->loops[slot].nseg = 9;
                w->loops[slot].rx = 0.0f;
                w->loops[slot].ry = 0.0f;
                w->loops[slot].drx = 1.2f;
                w->loops[slot].dry = 1.0f;
                w->loops[slot].pos = v;
                switch (k) {
                case 0:
                    w->loops[slot].rot.x = 0.7853982f;
                    w->loops[slot].rot.y = 0.7853982f;
                    w->loops[slot].rot.z = 0.0f;
                    break;
                case 1:
                    w->loops[slot].rot.x = 0.7853982f;
                    w->loops[slot].rot.y = -0.7853982f;
                    w->loops[slot].rot.z = 0.0f;
                    break;
                case 2:
                    w->loops[slot].rot.x = -0.5235988f;
                    w->loops[slot].rot.z = 0.0f;
                    w->loops[slot].rot.y = 0.0f;
                    break;
                }
            }
        }
        for (i = 0; i < 100; i++) {
            slot = fx_find_free_mote(w->motes, 100);
            if (slot >= 0) {
                s32 dl = ((rand() >> 4) & 0xF) + 0xC;

                w->motes[slot].life = w->motes[slot].life_max = 0x1C;
                w->motes[slot].delay = dl;
                w->motes[slot].flags = rand() & 0x30;
                w->motes[slot].tex = w->tex[2];
                w->motes[slot].variant = 0xA;
                w->motes[slot].blend = 1;
                w->motes[slot].color = c_mote;
                w->motes[slot].size = 0.6f;
                w->motes[slot].dsize = 0.0f;
                w->motes[slot].pos = v;
                w->motes[slot].pos.x = w->motes[slot].pos.x + (f32)((rand() >> 4) % 210 - 105) / 100.0f;
                w->motes[slot].pos.z = w->motes[slot].pos.z + (f32)((rand() >> 4) % 210 - 105) / 100.0f;
                if (i < 0x32) {
                    w->motes[slot].vel.y = 1.2f + (f32)((rand() >> 4) % 220 - 110) / 100.0f;
                } else {
                    w->motes[slot].vel.y = -1.2f + (f32)((rand() >> 4) % 220 - 110) / 100.0f;
                }
            }
        }
        w->strip.life_max = 0x1C;
        w->strip.life = 0x1C;
        w->strip.delay = 0;
        w->strip.flags = 0;
        w->strip.tex = w->tex[2];
        w->strip.variant = 0xA;
        w->strip.nseg = 0x32;
        w->strip.seed = (rand() >> 4) & 0xFF;
        w->strip.table = w->noise;
        w->strip.color = c_strip;
        w->strip.scale_b = 3.0f;
        w->strip.half = 0.4f;
        w->strip.scale_a = 2.2f;
        w->strip.pos = v;
        w->light.life_max = 0x1E;
        w->light.life = 0x1E;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99f;
        w->light.ref_dist = 3.0f;
        w->light.color = c_light;
        w->light.pos = v;
        break;
    case 0x52:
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
    fx_motes_step(w->motes, ot, 100);
    fx_splines_step(w->ribbon, ot, 1);
    fx_discs_step(w->discs, ot, 3);
    fx_streaks_step(&w->streak, ot, 1);
    fx_strips_step(&w->strip, ot, 1);
    fx_loops_step(w->loops, ot, 4);
    return w->frame == 0x21;
}
