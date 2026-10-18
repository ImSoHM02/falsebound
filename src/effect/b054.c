/*
 * Effect module b054. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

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

s32 _unresolved(B054Work* w, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static const GXColor c_rb_a = { 0x50, 0x50, 0x80, 0x60 };
    static const GXColor c_rb_b = { 0x10, 0x80, 0x30, 0x40 };
    static const GXColor c_streak0 = { 0x80, 0x80, 0x80, 0x00 };
    static const GXColor c_streak1 = { 0x80, 0x80, 0x80, 0xC0 };
    static const GXColor c_disc0a = { 0x40, 0x00, 0x40, 0x40 };
    static const GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_loop_b = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_loop_a = { 0x00, 0x40, 0x60, 0x00 };
    static const GXColor c_mote = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_strip = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_light = { 0xFF, 0x80, 0x60, 0xFF };
    GXColor col;
    s32 tick;
    GfxOT* ot;
    Vec rv;
    Vec v;
    FxLoop* lp;
    FxMote* mt;
    s32 i;
    s32 k;
    s16 slot;
    u8* np;

    ot = fn_800A1998();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B054Work));
        w->target = effect_get_arg_c();
        w->source = effect_get_arg_b();
        fn_800AD120(w->target, &rv);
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
        fn_800ACEB0(w->target, 0, 0x22);
        fn_800ACEB0(w->target, 1, 0x21);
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
        FxRibbon2* rb = &w->ribbon[0];

        rb->life_max = 0x10;
        rb->life = 0x10;
        rb->delay = 0;
        rb->flags = 1;
        rb->tex = w->tex[0];
        rb->hist = w->hist;
        rb->hist_count = 0x14;
        rb->n = 8;
        rb->attach[0] = 1;
        rb->attach[1] = 0;
        rb->handle = w->target;
        rb->width = 1.0f;
        rb->color_a = c_rb_a;
        rb->color_b = c_rb_b;
        for (i = 0; i < rb->n + 1; i++) {
            rb->ring[1][i] = -1;
            rb->ring[0][i] = -1;
        }
        break;
    }
    case 0x21:
        fn_800AD180(w->source, &v);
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
                lp = &w->loops[slot];
                lp->life_max = 0x18;
                lp->life = 0x18;
                lp->delay = k * 4;
                lp->flags = 1;
                lp->color_b = c_loop_b;
                lp->color_a = c_loop_a;
                lp->nseg = 9;
                lp->rx = 0.0f;
                lp->ry = 0.0f;
                lp->drx = 1.2f;
                lp->dry = 1.0f;
                lp->pos = v;
                switch (k) {
                case 0:
                    lp->rot.x = 0.7853982f;
                    lp->rot.y = 0.7853982f;
                    lp->rot.z = 0.0f;
                    break;
                case 1:
                    lp->rot.x = 0.7853982f;
                    lp->rot.y = -0.7853982f;
                    lp->rot.z = 0.0f;
                    break;
                case 2:
                    lp->rot.x = -0.5235988f;
                    lp->rot.z = 0.0f;
                    lp->rot.y = 0.0f;
                    break;
                }
            }
        }
        for (i = 0; i < 100; i++) {
            slot = fx_find_free_mote(w->motes, 100);
            if (slot >= 0) {
                mt = &w->motes[slot];
                mt->life_max = 0x1C;
                mt->life = 0x1C;
                mt->delay = ((rand() >> 4) & 0xF) + 0xC;
                mt->flags = rand() & 0x30;
                mt->tex = w->tex[2];
                mt->variant = 0xA;
                mt->blend = 1;
                mt->color = c_mote;
                mt->size = 0.6f;
                mt->dsize = 0.0f;
                mt->pos = v;
                mt->pos.x = mt->pos.x + (f32)((rand() >> 4) % 210 - 105) / 100.0f;
                mt->pos.z = mt->pos.z + (f32)((rand() >> 4) % 210 - 105) / 100.0f;
                if (i < 0x32) {
                    mt->vel.y = 1.2f + (f32)((rand() >> 4) % 220 - 110) / 100.0f;
                } else {
                    mt->vel.y = -1.2f + (f32)((rand() >> 4) % 220 - 110) / 100.0f;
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
            fn_800A4B94(3);
            light_end(3);
        } else {
            if (w->light.flags & 2) {
                fn_800ACE40(w->light.handle, w->light.attach, &w->light.pos);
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
                fn_800A46E4(3, 4, &col, &w->light.pos, &desc2);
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
