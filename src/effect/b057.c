/*
 * Effect module b057. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xB98 */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x1DA8 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x2410 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x2984 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x2FE8 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x36D4 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x3F00 */
#include "effect/lib/debris/fx_motes_step.inc" /* @text 0x4478 */
#include "effect/lib/strip/fx_strips_step.inc" /* @text 0x4C48 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xB68) */

/*
 * The state of effect b057 (smoke motes, a burst, a ribbon with an afterimage, discs, a
 * beam, motes and a strip that follow the target model and light it), in the slot's
 * work area. It is an image of nothing on disc: the module lays it out itself (0x33D8
 * bytes, cleared when the effect starts).
 */
typedef struct B057Work {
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
    /* 0x1F20 */ FxBeam beam;
    /* 0x1F64 */ FxStrip strip;
    /* 0x1F9C */ FxAfterimage ai;
    /* 0x1FBC */ FxBurst burst;
    /* 0x32B4 */ FxLight light;
    /* 0x32D8 */ u8 noise[256];
} B057Work;

s32 _unresolved(B057Work* w, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static const GXColor c_rb_a = { 0x80, 0x80, 0x80, 0x60 };
    static const GXColor c_rb_b = { 0x10, 0x10, 0xC0, 0x40 };
    static const GXColor c_ai_from = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_ai_to = { 0x80, 0x80, 0x80, 0x00 };
    static const GXColor c_beam0 = { 0x80, 0x00, 0x60, 0x00 };
    static const GXColor c_beam1 = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_disc0a = { 0x80, 0x40, 0x00, 0x40 };
    static const GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_disc1a = { 0x00, 0x00, 0x00, 0x00 };
    static const GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_mote = { 0x80, 0x40, 0x00, 0x80 };
    static const GXColor c_strip = { 0x60, 0x60, 0xC0, 0x60 };
    static const GXColor c_light = { 0xFF, 0x80, 0x60, 0xFF };
    GfxOT* ot;
    Vec tv;
    Vec v;
    Vec rv;
    Mtx m;
    GXColor col;
    s32 i;
    s32 k;
    s32 tick;
    s16 slot;
    u8* np;

    ot = fn_800A1998();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B057Work));
        w->target = effect_get_arg_c();
        w->source = effect_get_arg_b();
        fn_800AD120(w->target, &tv);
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
        w->tex1 = (GameTexBuf*)asset_get_image(4, 0, 7);
        w->tex2 = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
        w->tex3 = (GameTexBuf*)asset_get_image(4, 0, 0x38);
        fn_800ACEB0(w->target, 0, 0x3D);
        fn_800ACEB0(w->target, 1, 0x40);
        w->burst.mode = dbg_var_get(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0x10;
        w->burst.trigger[1] = 0x35;
        w->burst.kind[0] = 2;
        w->burst.kind[1] = 2;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x20:
        for (k = 0; k < 50; k++) {
            slot = fx_find_free_mote(w->motes, 140);
            if (slot >= 0) {
                FxMote* mt = &w->motes[slot];
                s8 dly;
                s8 lf;

                dly = (rand() >> 4) & 7;
                lf = ((rand() >> 4) & 7) + 0x10;
                mt->life_max = lf;
                mt->life = lf;
                mt->delay = dly;
                mt->flags = rand() & 0x30;
                mt->tex = w->tex3;
                mt->variant = 0;
                mt->blend = 0;
                mt->color.r = 0x90;
                mt->color.g = 0x90;
                mt->color.b = 0x90;
                mt->color.a = 0x80;
                mt->size = 0.2f;
                mt->dsize = 0.4f;
                fn_800AD120(w->target, &mt->pos);
                mt->vel.x = (f32)((rand() >> 4) % 120 - 0x3C) / 100.0f;
                mt->vel.y = (f32)((rand() >> 4) % 210 - 0x69) / 100.0f;
                mt->vel.z = (f32)((rand() >> 4) % 120 - 0x3C) / 100.0f;
            }
        }
        break;
    case 0x28: {
        FxRibbon2* rb = &w->ribbon[0];

        rb->life_max = 0x1C;
        rb->life = 0x1C;
        rb->delay = 0;
        rb->flags = 1;
        rb->tex = w->tex0;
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
        w->ai.start = 0x28;
        w->ai.end = 0x34;
        w->ai.target = w->target;
        w->ai.blend = 0;
        w->ai.mask = 3;
        w->ai.life = 9;
        w->ai.flag = 0;
        w->ai.from = c_ai_from;
        w->ai.to = c_ai_to;
        break;
    }
    case 0x34: {
        fn_800AD180(w->source, &v);
        v.y = 15.0f;
        w->beam.life_max = 0x17;
        w->beam.life = 0x17;
        w->beam.delay = 0;
        w->beam.flags = 0;
        w->beam.c0 = c_beam0;
        w->beam.c1 = c_beam1;
        w->beam.nseg = 0x37;
        w->beam.seed = (rand() >> 4) & 0xFF;
        w->beam.table = w->noise;
        w->beam.scale = 1.5f;
        w->beam.half = 0.699999988f;
        w->beam.zscale = 0.800000012f;
        w->beam.pos = v;
        w->beam.drot.y = 0.0314159244f;
        w->discs[0].life_max = 0x17;
        w->discs[0].life = 0x17;
        w->discs[0].delay = 0;
        w->discs[0].flags = 0x80;
        w->discs[0].nseg = 9;
        w->discs[0].c1 = c_disc0a;
        w->discs[0].c2 = c_disc0b;
        w->discs[0].radius = 0.0f;
        w->discs[0].width = 1.5f;
        w->discs[0].dradius = 1.0f;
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
        rv.z = 0.52359879f * w->scale;
        math_mtx_euler(m, &rv);
        for (k = 0; k < 100; k++) {
            slot = fx_find_free_mote(w->motes, 140);
            if (slot >= 0) {
                FxMote* mt = &w->motes[slot];
                s8 dly;

                dly = ((rand() >> 4) & 0xF) + 8;
                mt->life_max = 0x18;
                mt->life = 0x18;
                mt->delay = dly;
                mt->flags = rand() & 0x30;
                mt->tex = w->tex2;
                mt->variant = 0xB;
                mt->blend = 1;
                mt->color = c_mote;
                mt->size = 1.20000005f;
                mt->dsize = -0.0399999991f;
                mt->pos = v;
                mt->pos.x = mt->pos.x + (f32)((rand() >> 4) % 220 - 0x6E) / 100.0f;
                mt->pos.z = mt->pos.z + (f32)((rand() >> 4) % 220 - 0x6E) / 100.0f;
                mt->vel.z = 0.0f;
                mt->vel.x = 0.0f;
                if (k < 50) {
                    mt->vel.y = 1.29999995f + (f32)((rand() >> 4) % 220 - 0x6E) / 100.0f;
                } else {
                    mt->vel.y = -1.29999995f + (f32)((rand() >> 4) % 220 - 0x6E) / 100.0f;
                }
                PSMTXMultVec(m, &mt->vel, &mt->vel);
            }
        }
        w->strip.life_max = 0x18;
        w->strip.life = 0x18;
        w->strip.delay = 0;
        w->strip.flags = 0;
        w->strip.tex = w->tex2;
        w->strip.variant = 0xC;
        w->strip.nseg = 0x28;
        w->strip.seed = (rand() >> 4) & 0xFF;
        w->strip.table = w->noise;
        w->strip.scale_a = 2.79999995f;
        w->strip.scale_b = 2.0f;
        w->strip.half = 0.300000012f;
        w->strip.color = c_strip;
        w->strip.pos = v;
        w->strip.rot.z = 0.52359879f * w->scale;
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
    case 0x5E:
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
    if (w->ai.start != 0 && !(w->frame & w->ai.mask) && w->frame >= w->ai.start && w->frame <= w->ai.end) {
        fn_800ACDB8(w->ai.target, w->ai.life, w->ai.blend, &w->ai.from, &w->ai.to, NULL, w->ai.flag);
    }
    fx_motes_step(w->motes, ot, 140);
    fx_splines_step(w->ribbon, ot, 1);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(&w->beam, ot, 1);
    fx_strips_step(&w->strip, ot, 1);
    return w->frame == 0x34;
}
