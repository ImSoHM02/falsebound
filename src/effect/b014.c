/*
 * Effect module b014. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xECC */
#include "effect/lib/prim/fx_blur_step.inc" /* @text 0x20DC */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x27D0 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x2FFC */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x3574 */
#include "effect/lib/ring/fx_coils_step.inc" /* @text 0x3B90 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x4140 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xE9C) */

/*
 * The state of effect b014 (four ribbons on the first target's attachment points, then at frame 0x4B a
 * beam, discs, forty coils and two kinds of debris at the second target, with a zoom blur, a camera
 * shake and a light), in the slot's work area. It is an image of nothing on disc: the module lays it
 * out itself (0x3308 bytes, cleared when the effect starts).
 */
typedef struct B014Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (fn_800A8684) */
    /* 0x0008 */ s32 source;  /* second target mask (fn_800A86A4) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex[5];
    /* 0x0024 */ FxDisc discs[3];
    /* 0x00E4 */ FxBeam beam;
    /* 0x0128 */ FxHist hist[64];
    /* 0x0528 */ FxRibbon2 ribbon[4];
    /* 0x0648 */ FxBlur blur[2];
    /* 0x0670 */ u8 pad0670[0xBF0 - 0x670];
    /* 0x0BF0 */ FxCoil coils[40];
    /* 0x1550 */ FxDebris debris[140];
    /* 0x31C0 */ FxCamShake shake;
    /* 0x31E4 */ FxLight light;
    /* 0x3208 */ u8 noise[256];
} B014Work;

s32 _unresolved(B014Work* w, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static const GXColor c_blur = { 0x80, 0x20, 0x10, 0x28 };
    static const GXColor c_rb1a = { 0x80, 0x20, 0x10, 0x60 };
    static const GXColor c_rb1b = { 0x80, 0x20, 0x10, 0x20 };
    static const GXColor c_rb2a = { 0x80, 0x20, 0x10, 0x60 };
    static const GXColor c_rb2b = { 0x80, 0x20, 0x10, 0x20 };
    static const GXColor c_beam0 = { 0xC0, 0x00, 0x00, 0x00 };
    static const GXColor c_beam1 = { 0x80, 0x80, 0x80, 0xC0 };
    static const GXColor c_disc0a = { 0xC0, 0x00, 0x00, 0x30 };
    static const GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_disc1a = { 0x00, 0x00, 0x00, 0x00 };
    static const GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_coil_a = { 0x80, 0x80, 0x80, 0x20 };
    static const GXColor c_coil_b = { 0x80, 0x80, 0x80, 0x40 };
    static const GXColor c_debris_a = { 0xC0, 0x60, 0x10, 0xC0 };
    static const GXColor c_debris_b = { 0xC0, 0x40, 0x10, 0x80 };
    static const GXColor c_light = { 0xFF, 0x70, 0x30, 0xFF };
    GfxOT* ot;
    FxRibbon2* r;
    Vec tv;
    Vec v;
    Vec va;
    Vec vb;
    Vec vc;
    s32 a0;
    s32 a1;
    s32 a2;
    s32 idx;
    Vec sv;
    GXColor col;
    f32 d;
    s32 i;
    s32 j;
    s32 k;
    s32 tick;
    s32 slot;
    u8* np;

    ot = fn_800A1998();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B014Work));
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
        w->tex[3] = (GameTexBuf*)fn_8008FC84(4, 0, 0x3B);
        w->tex[4] = (GameTexBuf*)fn_8008FC84(4, 0, 0x12);
        fn_800ACEB0(w->target, 0, 0x1D);
        fn_800ACEB0(w->target, 1, 0x20);
        fn_800ACEB0(w->target, 2, 0x22);
        fn_800ACEB0(w->target, 3, 0x34);
        fn_800ACEB0(w->target, 4, 0x3A);
        fn_800ACEB0(w->target, 5, 0x3C);
        fn_800943E8(-1, &w->shake.eye);
        fn_80094298(-1, &w->shake.interest);
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 1:
        w->blur[0].pad2 = 0x5F;
        w->blur[0].life = 0x5F;
        w->blur[0].delay = 0;
        w->blur[0].flags = 0;
        w->blur[0].count = 0;
        w->blur[0].blend = 1;
        w->blur[0].handle = w->target;
        w->blur[0].step = 0.00999999978f;
        w->blur[0].color = c_blur;
        break;
    case 0x37:
        a0 = 0;
        a1 = 1;
        a2 = 2;
        idx = 0;
        for (k = 0; k < 2; k++) {
            fn_800ACE40(w->target, a0, &va);
            fn_800ACE40(w->target, a1, &vb);
            fn_800ACE40(w->target, a2, &vc);
            r = &w->ribbon[idx];
            r->life_max = 0x28;
            r->life = 0x28;
            r->delay = 0;
            r->flags = 0;
            r->tex = w->tex[0];
            r->hist = w->hist;
            r->hist_count = 0x40;
            r->n = 8;
            r->attach[0] = a0;
            r->attach[1] = a1;
            r->handle = w->target;
            r->width = 1.0f;
            r->color_a = c_rb1a;
            r->color_b = c_rb1b;
            for (i = 0; i < r->n + 1; i++) {
                r->ring[1][i] = -1;
                r->ring[0][i] = -1;
            }
            r = &w->ribbon[idx + 1];
            r->life_max = 0x28;
            r->life = 0x28;
            r->delay = 0;
            r->flags = 0;
            r->tex = w->tex[0];
            r->hist = w->hist;
            r->hist_count = 0x40;
            r->n = 8;
            r->attach[0] = a2;
            r->attach[1] = a1;
            r->handle = w->target;
            r->width = 1.0f;
            r->color_a = c_rb2a;
            r->color_b = c_rb2b;
            for (i = 0; i < r->n + 1; i++) {
                r->ring[1][i] = -1;
                r->ring[0][i] = -1;
            }
            a2 += 3;
            a1 += 3;
            idx += 2;
            a0 += 3;
        }
        break;
    case 0x4B:
        fn_800AD180(w->source, &v);
        v.y = 18.0f;
        w->beam.life_max = 0x1C;
        w->beam.life = 0x1C;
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
        w->discs[0].life_max = 0x20;
        w->discs[0].life = 0x20;
        w->discs[0].delay = 0;
        w->discs[0].flags = 0x84;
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
        for (k = 0; k < 40; k++) {
            u8 dly;
            u8 lf;

            dly = (rand() >> 4) & 3;
            lf = ((rand() >> 4) & 3) + 0x1A;
            w->coils[k].life_max = lf;
            w->coils[k].life = lf;
            w->coils[k].delay = dly;
            w->coils[k].flags = 1;
            w->coils[k].tex = w->tex[3];
            w->coils[k].color_a = c_coil_a;
            w->coils[k].color_b = c_coil_b;
            w->coils[k].nseg = 4;
            w->coils[k].flat = w->coils[k].life_max;
            w->coils[k].pos = v;
            w->coils[k].radius = 2.0f;
            w->coils[k].rise = 4.0f;
            w->coils[k].len = 2.0f;
            w->coils[k].vrate = 0.0f;
            w->coils[k].rot.x = 3.14159274f * ((f32)(((rand() >> 4) % 180) * 200 - 0x4650) / 100.0f) / 180.0f;
            w->coils[k].rot.y = 3.14159274f * ((f32)(((rand() >> 4) % 180) * 200 - 0x4650) / 100.0f) / 180.0f;
            w->coils[k].rot.z = 3.14159274f * ((f32)(((rand() >> 4) % 180) * 200 - 0x4650) / 100.0f) / 180.0f;
        }
        for (j = 0; j < 6; j++) {
            slot = fx_find_free_debris(w->debris, 140);
            if (slot >= 0) {
                u8 dly;

                dly = (rand() >> 4) & 3;
                w->debris[slot].life_max = 0x20;
                w->debris[slot].life = 0x20;
                w->debris[slot].delay = dly;
                w->debris[slot].flags = rand() & 0x30;
                w->debris[slot].tex = w->tex[4];
                w->debris[slot].variant = 0;
                w->debris[slot].blend = 1;
                w->debris[slot].color = c_debris_a;
                w->debris[slot].size = 4.0f;
                w->debris[slot].dsize = 0.800000012f;
                w->debris[slot].accel = 0.0f;
                w->debris[slot].pos = v;
                w->debris[j].pos.x = w->debris[j].pos.x + (f32)((rand() >> 4) % 8 * 200 - 0x320) / 100.0f;
                w->debris[j].pos.y = w->debris[j].pos.y + (f32)((rand() >> 4) % 8 * 200 - 0x320) / 100.0f;
                w->debris[j].pos.z = w->debris[j].pos.z + (f32)((rand() >> 4) % 8 * 200 - 0x320) / 100.0f;
            }
        }
        for (k = 0; k < 120; k++) {
            slot = fx_find_free_debris(w->debris, 140);
            if (slot >= 0) {
                u8 lf;

                lf = ((rand() >> 4) & 0xF) + 0x16;
                w->debris[slot].life_max = lf;
                w->debris[slot].life = lf;
                w->debris[slot].delay = 4;
                w->debris[slot].flags = 0x41;
                w->debris[slot].tex = w->tex[1];
                w->debris[slot].variant = 0;
                w->debris[slot].blend = 1;
                w->debris[slot].color = c_debris_b;
                w->debris[slot].size = 1.60000002f;
                w->debris[slot].dsize = -0.0199999996f;
                w->debris[slot].accel = -0.0299999993f;
                w->debris[slot].pos = v;
                w->debris[slot].vel.x = (f32)((rand() >> 4) % 300 - 0x96) / 100.0f;
                w->debris[slot].vel.y = 0.800000012f + (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
                w->debris[slot].vel.z = (f32)((rand() >> 4) % 210 - 0x69) / 100.0f;
            }
        }
        w->shake.life_max = 0xC;
        w->shake.life = 0xC;
        w->shake.delay = 1;
        w->shake.amp = 14.0f;
        w->shake.factor = 0.800000012f;
        w->light.life_max = 0x26;
        w->light.life = 0x26;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = v;
        break;
    case 0x78:
        return 5;
    }
    if (w->frame >= 1 && w->frame < 0x10 && (w->frame & 1)) {
        w->blur[0].count++;
    }
    if (w->frame >= 0x51 && w->frame < 0x60 && (w->frame & 1)) {
        w->blur[0].count--;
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
    if (w->shake.life == 0) {
        tick = 0;
    } else if (w->shake.delay != 0) {
        w->shake.delay--;
        tick = 0;
    } else {
        w->shake.life--;
        tick = 1;
    }
    if (tick != 0) {
        if (w->shake.life == 0) {
            fn_8009436C(-1, &w->shake.eye);
            fn_8009421C(-1, &w->shake.interest);
        } else {
            if (((w->shake.life_max - w->shake.life) & 1) != 0) {
                if (w->shake.factor != 0.0f) {
                    w->shake.amp = w->shake.amp * w->shake.factor;
                }
                d = -w->shake.amp;
            } else {
                d = w->shake.amp;
            }
            sv = w->shake.eye;
            sv.y += d;
            fn_8009436C(-1, &sv);
            sv = w->shake.interest;
            sv.y += d;
            fn_8009421C(-1, &sv);
        }
    }
    fx_splines_step(w->ribbon, ot, 4);
    fx_debris_step(w->debris, ot, 140);
    fx_blur_step(w->blur, ot, 2);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(&w->beam, ot, 1);
    fx_coils_step(w->coils, ot, 40);
    return w->frame == 0x4B;
}
