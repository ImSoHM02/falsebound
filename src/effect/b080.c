/*
 * Effect module b080. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/prim/fx_blur_step.inc" /* @text 0xB78 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x126C */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x1A98 */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x2010 */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x262C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xB48) */

/*
 * The state of effect b080 (a zoom blur and a stream of sparks along the line between two
 * attachment points of the first target for the first 0x78 frames, then at frame 0x59 a beam,
 * discs, tails and a cloud of debris at the second target, with a light), in the slot's work
 * area. It is an image of nothing on disc: the module lays it out itself (0x27F4 bytes, cleared
 * when the effect starts). b081 is the same shape with other timings and constants.
 */
typedef struct B080Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (fn_800A8684) */
    /* 0x0008 */ s32 source;  /* second target mask (fn_800A86A4) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex0;
    /* 0x0014 */ GameTexBuf* tex1;
    /* 0x0018 */ GameTexBuf* tex2;
    /* 0x001C */ FxDebris debris[180];
    /* 0x24AC */ FxDisc discs[3];
    /* 0x256C */ FxBeam beam;
    /* 0x25B0 */ FxTail tails[4];
    /* 0x2690 */ FxBlur blur[2];
    /* 0x26B8 */ Vec pa;
    /* 0x26C4 */ Vec pb;
    /* 0x26D0 */ FxLight light;
    /* 0x26F4 */ u8 noise[256];
} B080Work;

s32 _unresolved(B080Work* w, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static const GXColor c_blur = { 0x80, 0x80, 0x80, 0x20 };
    static const GXColor c_light = { 0x60, 0x80, 0xFF, 0xFF };
    static const GXColor c_beam0 = { 0x00, 0x00, 0xC0, 0x00 };
    static const GXColor c_beam1 = { 0x80, 0x80, 0x80, 0xC0 };
    static const GXColor c_disc0a = { 0x10, 0x30, 0x80, 0x30 };
    static const GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_disc1a = { 0x00, 0x00, 0x00, 0x00 };
    static const GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_tail_a = { 0xC0, 0x70, 0x40, 0xA0 };
    static const GXColor c_tail_b = { 0xC0, 0x70, 0x40, 0x60 };
    static const GXColor c_debris = { 0x40, 0x60, 0xC0, 0x80 };
    static const GXColor c_spark = { 0x40, 0x60, 0xC0, 0x80 };
    GfxOT* ot;
    Vec tv;
    Vec v;
    GXColor col;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 r;
    s32 tick;
    s32 slot;
    u8 dly;
    u8* np;

    ot = fn_800A1998();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B080Work));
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
        fn_800ACEB0(w->target, 0, 0x1E);
        fn_800ACEB0(w->target, 1, 0x12);
        fn_800ACEB0(w->target, 2, 0x18);
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 1:
        w->blur[0].pad2 = 0xB7;
        w->blur[0].life = 0xB7;
        w->blur[0].delay = 0;
        w->blur[0].count = 0;
        w->blur[0].blend = 1;
        w->blur[0].handle = w->target;
        w->blur[0].step = 0.00999999978f;
        w->blur[0].color = c_blur;
        w->light.life_max = 0xB7;
        w->light.life = 0xB7;
        w->light.delay = 0;
        w->light.flags = 2;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = w->pa;
        w->light.attach = 0;
        w->light.handle = w->target;
        break;
    case 0x59:
        fn_800AD180(w->source, &v);
        v.y = 18.0f;
        w->beam.life_max = 0x18;
        w->beam.life = 0x18;
        w->beam.delay = 0;
        w->beam.flags = 2;
        w->beam.c0 = c_beam0;
        w->beam.c1 = c_beam1;
        w->beam.nseg = 0x3C;
        w->beam.seed = (u8)(rand() >> 4);
        w->beam.table = w->noise;
        w->beam.scale = 2.79999995f;
        w->beam.half = 1.0f;
        w->beam.pos = v;
        w->beam.drot.y = 0.0349065848f;
        w->discs[0].life_max = 0x1C;
        w->discs[0].life = 0x1C;
        w->discs[0].delay = 0;
        w->discs[0].flags = 0x80;
        w->discs[0].nseg = 9;
        w->discs[0].c1 = c_disc0a;
        w->discs[0].c2 = c_disc0b;
        w->discs[0].radius = 2.20000005f;
        w->discs[0].width = 2.0f;
        w->discs[0].dradius = 1.20000005f;
        w->discs[0].pos = v;
        slot = fx_find_free_disc(w->discs, 3);
        if (slot >= 0) {
            w->discs[slot].life_max = 8;
            w->discs[slot].life = 8;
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
        dly = 0;
        for (j = 0; j < 4; j++) {
            slot = fx_find_free_tail(w->tails, 4);
            if (slot >= 0) {
                w->tails[slot].life_max = 0x1C;
                w->tails[slot].life = 0x1C;
                w->tails[slot].delay = dly;
                w->tails[slot].flags = 2;
                w->tails[slot].tex = w->tex1;
                w->tails[slot].variant = 0;
                w->tails[slot].nseg = 0x1E;
                w->tails[slot].seed = (rand() >> 4) & 0xFF;
                w->tails[slot].table = w->noise;
                w->tails[slot].scale = 1.60000002f;
                w->tails[slot].length = 1.0f;
                w->tails[slot].dlength = 0.0f;
                w->tails[slot].fade = 0xC;
                w->tails[slot].color_a = c_tail_a;
                w->tails[slot].color_b = c_tail_b;
                w->tails[slot].pos = v;
            }
            dly++;
        }
        for (k = 0; k < 100; k++) {
            slot = fx_find_free_debris(w->debris, 180);
            if (slot >= 0) {
                u8 ddly;

                ddly = (rand() >> 4) & 0xF;
                w->debris[slot].life_max = 0x24;
                w->debris[slot].life = 0x24;
                w->debris[slot].delay = ddly;
                w->debris[slot].flags = 0x41;
                w->debris[slot].tex = w->tex1;
                w->debris[slot].variant = 0;
                w->debris[slot].blend = 1;
                w->debris[slot].color = c_debris;
                w->debris[slot].size = 1.5f;
                w->debris[slot].dsize = -0.0299999993f;
                w->debris[slot].accel = -0.0299999993f;
                w->debris[slot].pos = v;
                w->debris[slot].vel.x = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
                w->debris[slot].vel.y = 0.300000012f + (f32)((rand() >> 4) % 220 - 0x6E) / 100.0f;
                w->debris[slot].vel.z = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
            }
        }
        break;
    case 0x8C:
        return 5;
    }
    if (w->frame >= 1 && w->frame < 0x11 && (w->frame & 1)) {
        w->blur[0].count++;
    }
    if (w->frame >= 0x7C && w->frame < 0x8C && (w->frame & 1)) {
        w->blur[0].count--;
    }
    if (w->frame < 0x78) {
        fn_800AD120(w->target, &w->pa);
        for (j = 0; j < 2; j++) {
            if (j != 0) {
                fn_800ACE40(w->target, 2, &w->pb);
            } else {
                fn_800ACE40(w->target, 1, &w->pb);
            }
            dx = (w->pa.x - w->pb.x) / 15.0f;
            dy = (w->pa.y - w->pb.y) / 15.0f;
            dz = (w->pa.z - w->pb.z) / 15.0f;
            if (w->frame >= 0x46 && w->frame < 0x5D) {
                n = 4;
            } else {
                n = 2;
            }
            for (k = 0; k < n; k++) {
                slot = fx_find_free_debris(w->debris, 180);
                if (slot >= 0) {
                    u8 lf;

                    lf = ((rand() >> 4) & 7) + 0xC;
                    w->debris[slot].life_max = lf;
                    w->debris[slot].life = lf;
                    w->debris[slot].delay = 0;
                    w->debris[slot].flags = 0x40;
                    w->debris[slot].tex = w->tex1;
                    w->debris[slot].variant = 0;
                    w->debris[slot].blend = 1;
                    w->debris[slot].color = c_spark;
                    w->debris[slot].size = 1.0f;
                    w->debris[slot].dsize = -0.0299999993f;
                    w->debris[slot].accel = 0.0f;
                    r = (rand() >> 4) & 0xF;
                    w->debris[slot].pos.x = w->pb.x + dx * (f32)r;
                    w->debris[slot].pos.y = w->pb.y + dy * (f32)r;
                    w->debris[slot].pos.z = w->pb.z + dz * (f32)r;
                    w->debris[slot].vel.x = (f32)((rand() >> 4) % 50 - 0x19) / 100.0f;
                    w->debris[slot].vel.y = (f32)((rand() >> 4) % 50 - 0x19) / 100.0f;
                    w->debris[slot].vel.z = (f32)((rand() >> 4) % 50 - 0x19) / 100.0f;
                }
            }
        }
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
    fx_debris_step(w->debris, ot, 180);
    fx_blur_step(w->blur, ot, 2);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(&w->beam, ot, 1);
    fx_tails_step(w->tails, ot, 4);
    return w->frame == 0x59;
}
