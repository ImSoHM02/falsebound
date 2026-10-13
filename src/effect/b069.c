/*
 * Effect module b069. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xA78 */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x1C88 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x22F0 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x2864 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x2EC8 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x35B4 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x3DE0 */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x4358 */
#include "effect/lib/strip/fx_strips_step.inc" /* @text 0x4974 */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x4E90 */
#include "effect/lib/ring/fx_tubes_step.inc" /* @text 0x568C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xA48) */

/*
 * The state of effect b069 (a ribbon at the first target from frame 0x1B, then at frame 0x29 discs, a beam, a strip,
 * ribbon loops, tails and debris at the second target, with a burst and a light), in the slot's work area. It is an
 * image of nothing on disc: the module lays it out itself (0x2FB4 bytes, cleared when the effect starts).
 */
typedef struct B069Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (fn_800A8684) */
    /* 0x0008 */ s32 source;  /* second target mask (fn_800A86A4) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex[3];
    /* 0x001C */ FxDebris debris[100];
    /* 0x146C */ FxHist hist[20];
    /* 0x15AC */ FxRibbon2 ribbon[2];
    /* 0x163C */ FxDisc discs[3];
    /* 0x16FC */ u8 pad16FC[0x160]; /* never used by the code */
    /* 0x185C */ FxBeam beam;
    /* 0x18A0 */ FxStrip strip;
    /* 0x18D8 */ FxTube tubes[6];
    /* 0x1AB8 */ FxTail tails[4];
    /* 0x1B98 */ FxBurst burst;
    /* 0x2E90 */ FxLight light;
    /* 0x2EB4 */ u8 noise[256];
} B069Work;

s32 _unresolved(B069Work* w, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static const GXColor c_rb_a = { 0x80, 0x80, 0x80, 0x40 };
    static const GXColor c_rb_b = { 0x80, 0x20, 0x00, 0x40 };
    static const GXColor c_disc0a = { 0x00, 0x00, 0x80, 0x00 };
    static const GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_disc1a = { 0x00, 0x00, 0x00, 0x00 };
    static const GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_beam0 = { 0x80, 0x80, 0x00, 0x00 };
    static const GXColor c_beam1 = { 0x80, 0x80, 0x80, 0x30 };
    static const GXColor c_tube_b = { 0x00, 0x00, 0xC0, 0x00 };
    static const GXColor c_tube_a = { 0x60, 0x60, 0x80, 0x80 };
    static const GXColor c_debris = { 0xA0, 0x60, 0x30, 0x80 };
    static const GXColor c_tail_a = { 0xA0, 0x60, 0x30, 0x80 };
    static const GXColor c_tail_b = { 0xA0, 0x60, 0x30, 0x60 };
    static const GXColor c_strip = { 0xA0, 0x60, 0x30, 0x80 };
    static const GXColor c_light = { 0xFF, 0x80, 0x60, 0xFF };
    GfxOT* ot;
    Vec tv;
    Vec v;
    GXColor col;
    s32 i;
    s32 j;
    s32 tick;
    s32 slot;
    u8* np;

    ot = fn_800A1998();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B069Work));
        w->target = fn_800A8684();
        w->source = fn_800A86A4();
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
        w->tex[0] = (GameTexBuf*)fn_8008FC84(4, 0, 0x2B);
        w->tex[1] = (GameTexBuf*)fn_8008FC84(4, 0, 0x26);
        w->tex[2] = (GameTexBuf*)fn_8008FC84(4, 0, 0x2D);
        fn_800ACEB0(w->target, 0, 0x30);
        fn_800ACEB0(w->target, 1, 0x31);
        w->burst.mode = fn_8009E22C(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0x14;
        w->burst.trigger[1] = 0x29;
        w->burst.kind[0] = 1;
        w->burst.kind[1] = 0;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x1B:
        w->ribbon[0].life_max = 0x18;
        w->ribbon[0].life = 0x18;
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
        for (i = 0; i < w->ribbon[0].n + 1; i++) {
            w->ribbon[0].ring[1][i] = -1;
            w->ribbon[0].ring[0][i] = -1;
        }
        break;
    case 0x29:
        fn_800AD180(w->source, &v);
        v.y = 17.0f;
        w->discs[0].life_max = 0x1D;
        w->discs[0].life = 0x1D;
        w->discs[0].delay = 0;
        w->discs[0].flags = 0x80;
        w->discs[0].nseg = 9;
        w->discs[0].c1 = c_disc0a;
        w->discs[0].c2 = c_disc0b;
        w->discs[0].radius = 2.0f;
        w->discs[0].width = 2.0f;
        w->discs[0].dradius = 1.20000005f;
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
        w->beam.life_max = 0x1C;
        w->beam.life = 0x1C;
        w->beam.delay = 0;
        w->beam.flags = 2;
        w->beam.c0 = c_beam0;
        w->beam.c1 = c_beam1;
        w->beam.nseg = 0x78;
        w->beam.seed = (rand() >> 4) & 0xFF;
        w->beam.table = w->noise;
        w->beam.scale = 2.5f;
        w->beam.half = 1.0f;
        w->beam.pos = v;
        w->beam.drot.y = 0.0174532924f;
        for (j = 0; j < 3; j++) {
            slot = fx_find_free_tube(w->tubes, 4);
            if (slot >= 0) {
                w->tubes[slot].life_max = 0x16;
                w->tubes[slot].life = 0x16;
                w->tubes[slot].delay = j * 3;
                w->tubes[slot].flags = 1;
                w->tubes[slot].color_b = c_tube_b;
                w->tubes[slot].color_a = c_tube_a;
                w->tubes[slot].nseg = 9;
                w->tubes[slot].radius = 0.0f;
                w->tubes[slot].dradius = 1.5f;
                w->tubes[slot].half = 1.70000005f;
                w->tubes[slot].pos = v;
                switch (j) {
                case 0:
                    w->tubes[slot].rot.x = -0.785398185f;
                    w->tubes[slot].rot.y = -0.785398185f;
                    w->tubes[slot].rot.z = 0.0f;
                    break;
                case 1:
                    w->tubes[slot].rot.x = -0.785398185f;
                    w->tubes[slot].rot.y = 0.785398185f;
                    w->tubes[slot].rot.z = 0.0f;
                    break;
                case 2:
                    w->tubes[slot].rot.x = 0.523598790f;
                    w->tubes[slot].rot.z = 0.0f;
                    w->tubes[slot].rot.y = 0.0f;
                    break;
                }
            }
        }
        for (i = 0; i < 100; i++) {
            slot = fx_find_free_debris(w->debris, 100);
            if (slot >= 0) {
                u8 ddly;

                ddly = (rand() >> 4) & 0xF;
                w->debris[slot].life_max = 0x24;
                w->debris[slot].life = 0x24;
                w->debris[slot].delay = ddly;
                w->debris[slot].flags = 0x41;
                w->debris[slot].tex = w->tex[1];
                w->debris[slot].variant = 0;
                w->debris[slot].blend = 1;
                w->debris[slot].color = c_debris;
                w->debris[slot].size = 1.5f;
                w->debris[slot].dsize = -0.0299999993f;
                w->debris[slot].accel = -0.0399999991f;
                w->debris[slot].pos = v;
                w->debris[slot].vel.x = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
                w->debris[slot].vel.y = 0.300000012f + (f32)((rand() >> 4) % 220 - 0x6E) / 100.0f;
                w->debris[slot].vel.z = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
            }
        }
        for (j = 0; j < 4; j++) {
            slot = fx_find_free_tail(w->tails, 4);
            if (slot >= 0) {
                w->tails[slot].life_max = 0x18;
                w->tails[slot].life = 0x18;
                w->tails[slot].delay = j;
                w->tails[slot].flags = 2;
                w->tails[slot].tex = w->tex[1];
                w->tails[slot].variant = 0;
                w->tails[slot].nseg = 0x32;
                w->tails[slot].seed = (rand() >> 4) & 0xFF;
                w->tails[slot].table = w->noise;
                w->tails[slot].scale = 2.0f;
                w->tails[slot].length = 0.800000012f;
                w->tails[slot].dlength = 0.0f;
                w->tails[slot].fade = 0xC;
                w->tails[slot].color_a = c_tail_a;
                w->tails[slot].color_b = c_tail_b;
                w->tails[slot].pos = v;
            }
        }
        w->strip.life_max = 0x1C;
        w->strip.life = 0x1C;
        w->strip.delay = 0;
        w->strip.flags = 0;
        w->strip.tex = w->tex[2];
        w->strip.variant = 0xA;
        w->strip.nseg = 0x28;
        w->strip.seed = (rand() >> 4) & 0xFF;
        w->strip.table = w->noise;
        w->strip.color = c_strip;
        w->strip.scale_b = 3.0f;
        w->strip.half = 0.300000012f;
        w->strip.scale_a = 2.79999995f;
        w->strip.pos = v;
        w->strip.rot.z = 1.04719758f * w->scale;
        w->light.life_max = 0x1E;
        w->light.life = 0x1E;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = v;
        break;
    case 0x5F:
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
            fn_800A36B0(3);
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
            fn_800A3740(3);
        }
    }
    fx_burst_step(&w->burst, ot, w->frame);
    fx_debris_step(w->debris, ot, 100);
    fx_splines_step(w->ribbon, ot, 1);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(&w->beam, ot, 1);
    fx_strips_step(&w->strip, ot, 1);
    fx_tubes_step(w->tubes, ot, 6);
    fx_tails_step(w->tails, ot, 4);
    return w->frame == 0x29;
}
