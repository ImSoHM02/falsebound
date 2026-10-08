/*
 * Effect module b077. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0x924 */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x1B34 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x219C */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x2710 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x2D74 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x35A0 */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x3B18 */
#include "effect/lib/tail/fx_tails2_step.inc" /* @text 0x4134 */
#include "effect/lib/tail/fx_tailgen_step.inc" /* @text 0x48F4 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x8F4) */

/*
 * The state of effect b077 (a burst, discs, two beams, a tail generator that is started twice
 * and a large cloud of debris, with a light), in the slot's work area. It is an image of
 * nothing on disc: the module lays it out itself (0x3D64 bytes, cleared when the effect
 * starts).
 */
typedef struct B077Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (fn_800A8684) */
    /* 0x0008 */ s32 source;  /* second target mask (fn_800A86A4) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex0;
    /* 0x0014 */ GameTexBuf* tex1;
    /* 0x0018 */ GameTexBuf* tex2;
    /* 0x001C */ GameTexBuf* tex3;
    /* 0x0020 */ FxDisc discs[4];
    /* 0x0120 */ FxBeam beams[2];
    /* 0x01A8 */ FxDebris debris[150];
    /* 0x2020 */ FxHist hist[20];
    /* 0x2160 */ FxTail2 tails[30];
    /* 0x28E0 */ FxTailGen gen;
    /* 0x2948 */ FxBurst burst;
    /* 0x3C40 */ FxLight light;
    /* 0x3C64 */ u8 noise[256];
} B077Work;

s32 _unresolved(B077Work* w, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static const GXColor c_proto_a = { 0x80, 0x20, 0x30, 0x80 };
    static const GXColor c_proto_b = { 0x80, 0x20, 0x30, 0x10 };
    static const GXColor c_disc0a = { 0x00, 0x00, 0x00, 0x00 };
    static const GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_disc1a = { 0x40, 0x00, 0x80, 0x00 };
    static const GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_beam0 = { 0x00, 0x20, 0xC0, 0x00 };
    static const GXColor c_beam1 = { 0x80, 0x80, 0x80, 0xC0 };
    static const GXColor c_debris = { 0xC0, 0x20, 0x40, 0x80 };
    static const GXColor c_light = { 0xFF, 0x60, 0x20, 0xFF };
    GfxOT* ot;
    Vec tv;
    Vec v;
    GXColor col;
    s32 i;
    s32 k;
    s32 tick;
    s32 slot;
    u8 ddly;
    u8* np;

    ot = fn_800A1998();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B077Work));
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
        w->tex0 = (GameTexBuf*)fn_8008FC84(4, 0, 0x2B);
        w->tex1 = (GameTexBuf*)fn_8008FC84(4, 0, 0x26);
        w->tex2 = (GameTexBuf*)fn_8008FC84(4, 0, 0x2D);
        w->tex3 = (GameTexBuf*)fn_8008FC84(4, 0, 0x36);
        fn_800ACEB0(w->target, 0, 0x35);
        fn_800ACEB0(w->target, 1, 0x2B);
        w->burst.mode = fn_8009E22C(3);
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
    case 0x37:
        w->gen.attach = 1;
        goto gen_setup;
    case 0x1D:
        w->gen.attach = 0;
    gen_setup:
        w->gen.pad2[0] = 6;
        w->gen.life = 6;
        w->gen.delay = 0;
        w->gen.pad2[1] = 0;
        w->gen.hist = w->hist;
        w->gen.tails = w->tails;
        w->gen.hist_count = 0x14;
        w->gen.tail_count = 0x1E;
        w->gen.n = 4;
        w->gen.m = 5;
        w->gen.handle = w->target;
        for (i = 0; i < w->gen.n + 1; i++) {
            w->gen.ring[i] = -1;
            w->gen.ring[i] = -1;
        }
        w->gen.proto.life_max = 0x1C;
        w->gen.proto.life = 0x1C;
        w->gen.proto.delay = 0;
        w->gen.proto.flags = 2;
        w->gen.proto.tex = w->tex2;
        w->gen.proto.variant = 0xB;
        w->gen.proto.nseg = 0x14;
        w->gen.proto.table = w->noise;
        w->gen.proto.scale = 0.550000012f;
        w->gen.proto.zscale = 6.0f;
        w->gen.proto.length = 1.79999995f;
        w->gen.proto.dlength = -0.0199999996f;
        w->gen.proto.fade = 7;
        w->gen.proto.color_a = c_proto_a;
        w->gen.proto.color_b = c_proto_b;
        break;
    case 0x1E:
    case 0x39:
        fn_800AD180(w->source, &v);
        v.y = 13.0f;
        slot = fx_find_free_disc(w->discs, 4);
        if (slot >= 0) {
            w->discs[slot].life_max = 7;
            w->discs[slot].life = 7;
            w->discs[slot].delay = 1;
            w->discs[slot].flags = 0x80;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc0a;
            w->discs[slot].c2 = c_disc0b;
            w->discs[slot].radius = 40.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.0f;
            w->discs[slot].pos = v;
        }
        slot = fx_find_free_disc(w->discs, 4);
        if (slot >= 0) {
            w->discs[slot].life_max = 0x1A;
            w->discs[slot].life = 0x1A;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc1a;
            w->discs[slot].c2 = c_disc1b;
            w->discs[slot].radius = 2.0f;
            w->discs[slot].width = 2.0f;
            w->discs[slot].dradius = 1.0f;
            w->discs[slot].pos = v;
        }
        slot = fx_find_free_beam(w->beams, 2);
        if (slot >= 0) {
            w->beams[slot].life_max = 0x18;
            w->beams[slot].life = 0x18;
            w->beams[slot].delay = 0;
            w->beams[slot].flags = 2;
            w->beams[slot].c0 = c_beam0;
            w->beams[slot].c1 = c_beam1;
            w->beams[slot].nseg = 0x50;
            w->beams[slot].seed = (u8)(rand() >> 4);
            w->beams[slot].table = w->noise;
            w->beams[slot].scale = 3.0f;
            w->beams[slot].half = 0.800000012f;
            w->beams[slot].zscale = 1.0f;
            w->beams[slot].pos = v;
            w->beams[slot].drot.y = 0.0244346093f;
        }
        for (k = 0; k < 75; k++) {
            slot = fx_find_free_debris(w->debris, 150);
            if (slot >= 0) {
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
                w->debris[slot].vel.y = 0.449999988f + (f32)((rand() >> 4) % 220 - 0x6E) / 100.0f;
                w->debris[slot].vel.z = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
            }
        }
        w->light.life_max = 0x12;
        w->light.life = 0x12;
        w->light.delay = 3;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 4.0f;
        w->light.color = c_light;
        w->light.pos = v;
        break;
    case 0x67:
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
    fx_debris_step(w->debris, ot, 150);
    fx_discs_step(w->discs, ot, 4);
    fx_beams_step(w->beams, ot, 2);
    fx_tails2_step(w->tails, ot, 30);
    fx_tailgen_step(&w->gen, 1);
    return w->frame == 0x1E || w->frame == 0x39;
}
