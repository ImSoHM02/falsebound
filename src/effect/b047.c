/*
 * Effect module b047. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xF3C */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x214C */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x27B4 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x2D28 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x338C */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x3A78 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x42A4 */
#include "effect/lib/debris/fx_halos_step.inc" /* @text 0x481C */
#include "effect/lib/ring/fx_coils_step.inc" /* @text 0x4E10 */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x53C0 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_empty.inc" /* @text 0x4 */
/* @text 0x8 _unresolved (size 0xF34) */

/*
 * The state of effect b047 (a burst and a ribbon, then at frame 0x1F forty coils, discs, a beam
 * and two kinds of debris at the second target, with halos spawned every frame from 0x1F to 0x36,
 * a camera shake and a light), in the slot's work area. It is an image of nothing on disc: the
 * module lays it out itself (0x3A8C bytes, cleared when the effect starts).
 */
typedef struct B047Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (fn_800A8684) */
    /* 0x0008 */ s32 source;  /* second target mask (fn_800A86A4) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex[8];
    /* 0x0030 */ FxHist hist[20];
    /* 0x0170 */ FxRibbon2 ribbon[2];
    /* 0x0200 */ FxDisc discs[3];
    /* 0x02C0 */ FxDebris debris[90];
    /* 0x1508 */ u8 pad1508[0x1668 - 0x1508];
    /* 0x1668 */ FxBeam beam;
    /* 0x16AC */ FxCoil coils[40];
    /* 0x200C */ FxHalo halos[50];
    /* 0x264C */ FxCamShake shake;
    /* 0x2670 */ FxBurst burst;
    /* 0x3968 */ FxLight light;
    /* 0x398C */ u8 noise[256];
} B047Work;

s32 _unresolved(B047Work* w, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static const GXColor c_rb_a = { 0x80, 0x80, 0x80, 0x50 };
    static const GXColor c_rb_b = { 0x00, 0x00, 0x80, 0x20 };
    static const GXColor c_coil_a = { 0xA0, 0x80, 0x80, 0x00 };
    static const GXColor c_coil_b = { 0xA0, 0x80, 0x80, 0x80 };
    static const GXColor c_disc0a = { 0x80, 0x00, 0x00, 0x20 };
    static const GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_disc1a = { 0x00, 0x00, 0x00, 0x00 };
    static const GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xFF };
    static const GXColor c_beam0 = { 0x80, 0x80, 0x20, 0x00 };
    static const GXColor c_beam1 = { 0x80, 0x80, 0x80, 0x28 };
    static const GXColor c_debris_a = { 0xC0, 0x60, 0x10, 0xC0 };
    static const GXColor c_debris_b = { 0xC0, 0x40, 0x10, 0x80 };
    static const GXColor c_light = { 0xFF, 0x80, 0x40, 0xFF };
    GfxOT* ot;
    Vec tv;
    Vec v;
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
        memset(w, 0, sizeof(B047Work));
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
        w->tex[1] = (GameTexBuf*)fn_8008FC84(4, 0, 0x3A);
        w->tex[2] = (GameTexBuf*)fn_8008FC84(4, 0, 0x26);
        w->tex[3] = (GameTexBuf*)fn_8008FC84(4, 0, 0x32);
        w->tex[4] = (GameTexBuf*)fn_8008FC84(4, 0, 0);
        w->tex[5] = (GameTexBuf*)fn_8008FC84(4, 0, 0x3A);
        w->tex[6] = (GameTexBuf*)fn_8008FC84(4, 0, 0x2F);
        w->tex[7] = (GameTexBuf*)fn_8008FC84(4, 0, 0x12);
        fn_800ACEB0(w->target, 0, 0x4A);
        fn_800ACEB0(w->target, 1, 0x4B);
        fn_800943E8(-1, &w->shake.eye);
        fn_80094298(-1, &w->shake.interest);
        w->burst.mode = fn_8009E22C(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0xF;
        w->burst.trigger[1] = 0x20;
        w->burst.kind[0] = 1;
        w->burst.kind[1] = 0;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0xF:
        w->ribbon[0].life_max = 0x1C;
        w->ribbon[0].life = 0x1C;
        w->ribbon[0].delay = 0;
        w->ribbon[0].flags = 0;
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
    case 0x1F:
        fn_800AD180(w->source, &v);
        v.y = 17.0f;
        for (k = 0; k < 40; k++) {
            u8 lf;

            lf = ((rand() >> 4) & 3) + 0x22;
            w->coils[k].life_max = lf;
            w->coils[k].life = lf;
            w->coils[k].delay = 0;
            w->coils[k].flags = 1;
            w->coils[k].tex = w->tex[6];
            w->coils[k].color_a = c_coil_a;
            w->coils[k].color_b = c_coil_b;
            w->coils[k].nseg = 4;
            w->coils[k].flat = w->coils[k].life_max;
            w->coils[k].pos = v;
            w->coils[k].radius = 1.79999995f;
            w->coils[k].rise = 2.5f;
            w->coils[k].len = 2.0f;
            w->coils[k].vrate = 0.0f;
            w->coils[k].rot.x = 3.14159274f * ((f32)(((rand() >> 4) % 180) * 200 - 0x4650) / 100.0f) / 180.0f;
            w->coils[k].rot.y = 3.14159274f * ((f32)(((rand() >> 4) % 180) * 200 - 0x4650) / 100.0f) / 180.0f;
            w->coils[k].rot.z = 3.14159274f * ((f32)(((rand() >> 4) % 180) * 200 - 0x4650) / 100.0f) / 180.0f;
        }
        w->discs[0].life_max = 0x28;
        w->discs[0].life = 0x28;
        w->discs[0].delay = 0;
        w->discs[0].flags = 0x84;
        w->discs[0].nseg = 9;
        w->discs[0].c1 = c_disc0a;
        w->discs[0].c2 = c_disc0b;
        w->discs[0].radius = 1.0f;
        w->discs[0].width = 0.0f;
        w->discs[0].dradius = 0.600000024f;
        w->discs[0].pos = v;
        w->discs[1].life_max = 6;
        w->discs[1].life = 6;
        w->discs[1].delay = 0;
        w->discs[1].flags = 0x80;
        w->discs[1].nseg = 9;
        w->discs[1].c1 = c_disc1a;
        w->discs[1].c2 = c_disc1b;
        w->discs[1].radius = 60.0f;
        w->discs[1].width = 0.0f;
        w->discs[1].dradius = 0.0f;
        w->discs[1].pos = v;
        w->beam.life_max = 0x26;
        w->beam.life = 0x26;
        w->beam.delay = 0;
        w->beam.flags = 2;
        w->beam.c0 = c_beam0;
        w->beam.c1 = c_beam1;
        w->beam.nseg = 0x78;
        w->beam.seed = (u8)(rand() >> 4);
        w->beam.table = w->noise;
        w->beam.scale = 3.5f;
        w->beam.half = 1.0f;
        w->beam.pos = v;
        w->beam.drot.y = 0.0174532924f;
        for (j = 0; j < 6; j++) {
            slot = fx_find_free_debris(w->debris, 90);
            if (slot >= 0) {
                u8 dly;

                dly = (rand() >> 4) & 3;
                w->debris[slot].life_max = 0x22;
                w->debris[slot].life = 0x22;
                w->debris[slot].delay = dly;
                w->debris[slot].flags = rand() & 0x30;
                w->debris[slot].tex = w->tex[7];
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
        for (k = 0; k < 80; k++) {
            slot = fx_find_free_debris(w->debris, 90);
            if (slot >= 0) {
                u8 lf;

                lf = ((rand() >> 4) & 0xF) + 0x1A;
                w->debris[slot].life_max = lf;
                w->debris[slot].life = lf;
                w->debris[slot].delay = 4;
                w->debris[slot].flags = 0x41;
                w->debris[slot].tex = w->tex[2];
                w->debris[slot].variant = 0;
                w->debris[slot].blend = 1;
                w->debris[slot].color = c_debris_b;
                w->debris[slot].size = 1.60000002f;
                w->debris[slot].dsize = -0.0199999996f;
                w->debris[slot].accel = -0.0299999993f;
                w->debris[slot].pos = v;
                w->debris[slot].vel.x = (f32)((rand() >> 4) % 210 - 0x69) / 100.0f;
                w->debris[slot].vel.y = 0.800000012f + (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
                w->debris[slot].vel.z = (f32)((rand() >> 4) % 210 - 0x69) / 100.0f;
            }
        }
        w->shake.life_max = 0xA;
        w->shake.life = 0xA;
        w->shake.delay = 1;
        w->shake.amp = 14.0f;
        w->shake.factor = 0.600000024f;
        w->light.life_max = 0x26;
        w->light.life = 0x26;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = v;
        break;
    case 0x50:
        return 5;
    }
    if (w->frame >= 0x1F && w->frame < 0x36) {
        fn_800AD180(w->source, &v);
        v.y = 17.0f;
        for (j = 0; j < 2; j++) {
            slot = fx_find_free_halo(w->halos, 50);
            if (slot >= 0) {
                w->halos[slot].life_max = 0x14;
                w->halos[slot].life = 0x14;
                w->halos[slot].delay = 0;
                if (j & 1) {
                    w->halos[slot].flags = 1;
                } else {
                    w->halos[slot].flags = 4;
                }
                w->halos[slot].r = 3.0f;
                w->halos[slot].dr = 1.0f;
                w->halos[slot].ang = 0.0f;
                w->halos[slot].dang = (f32)((rand() >> 4) % 150 - 0x4B) / 100.0f;
                w->halos[slot].pos = v;
                w->halos[slot].pos.x = w->halos[slot].pos.x + (f32)((rand() >> 4) % 8 * 200 - 0x320) / 100.0f;
                w->halos[slot].pos.y = w->halos[slot].pos.y + (f32)((rand() >> 4) % 8 * 200 - 0x320) / 100.0f;
                w->halos[slot].pos.z = w->halos[slot].pos.z + (f32)((rand() >> 4) % 8 * 200 - 0x320) / 100.0f;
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
    fx_burst_step(&w->burst, ot, w->frame);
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
    fx_splines_step(w->ribbon, ot, 1);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(&w->beam, ot, 1);
    fx_debris_step(w->debris, ot, 90);
    fx_coils_step(w->coils, ot, 40);
    fx_halos_step(w->halos, ot, 50);
    return w->frame == 0x1F;
}
