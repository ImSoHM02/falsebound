/*
 * Effect module b053. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x109C */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x1704 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x1C78 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x22DC */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x2B08 */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x3080 */
#include "effect/lib/tail/fx_tails2_step.inc" /* @text 0x369C */
#include "effect/lib/ring/fx_tubes_step.inc" /* @text 0x3E5C */
#include "effect/lib/ring/fx_coils_step.inc" /* @text 0x4828 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x106C) */

/*
 * The state of effect b053 (at frames 0x28 and 0x3C a spray of coils round the model, ribbon tubes and tails along
 * the line between two attachment points, discs, a beam and debris, with a burst, a camera shake and a light), in the
 * slot's work area. It is an image of nothing on disc: the module lays it out itself (0x3B50 bytes, cleared when the
 * effect starts).
 */
typedef struct B053Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (fn_800A8684) */
    /* 0x0008 */ s32 source;  /* second target mask (fn_800A86A4) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex[4];
    /* 0x0020 */ FxDebris debris[100];
    /* 0x1470 */ FxDisc discs[3];
    /* 0x1530 */ FxBeam beams[2];
    /* 0x15B8 */ FxTube tubes[10];
    /* 0x18D8 */ FxTail2 tails[10];
    /* 0x1B58 */ FxCoil coils[50];
    /* 0x2710 */ FxCamShake shake;
    /* 0x2734 */ FxBurst burst;
    /* 0x3A2C */ FxLight light;
    /* 0x3A50 */ u8 noise[256];
} B053Work;

s32 _unresolved(B053Work* w, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static const GXColor c_coil_a = { 0x80, 0x80, 0x80, 0x00 };
    static const GXColor c_coil_b = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_tube_b = { 0xC0, 0x00, 0x20, 0x00 };
    static const GXColor c_tube_a = { 0xC0, 0x60, 0x80, 0x80 };
    static const GXColor c_tail_a = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_tail_b = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_disc0a = { 0x00, 0x00, 0x80, 0x00 };
    static const GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_disc1a = { 0x00, 0x00, 0x00, 0x00 };
    static const GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_beam0 = { 0x80, 0x80, 0x00, 0x00 };
    static const GXColor c_beam1 = { 0x80, 0x80, 0x80, 0x28 };
    static const GXColor c_debris = { 0xC0, 0x30, 0x50, 0x80 };
    static const GXColor c_light = { 0xFF, 0x80, 0x60, 0xFF };
    GfxOT* ot;
    Vec b;
    Vec a;
    Vec tv;
    Vec v;
    Vec sv;
    GXColor col;
    f32 d;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;
    s32 i;
    s32 j;
    s32 tick;
    s32 slot;
    s8 dly;
    u8* np;

    ot = fn_800A1998();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B053Work));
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
        w->tex[3] = (GameTexBuf*)fn_8008FC84(4, 0, 0x36);
        fn_800ACEB0(w->target, 0, 0x1E);
        fn_800ACEB0(w->target, 1, 0x1D);
        fn_800ACEB0(w->target, 2, 0x2A);
        fn_800ACEB0(w->target, 3, 0x29);
        fn_800943E8(-1, &w->shake.eye);
        fn_80094298(-1, &w->shake.interest);
        w->burst.mode = fn_8009E22C(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0x14;
        w->burst.trigger[1] = 0x25;
        w->burst.kind[0] = 1;
        w->burst.kind[1] = 0;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x3C:
    case 0x28:
        fn_800AD180(w->source, &v);
        v.y = 17.0f;
        for (i = 0; i < 24; i++) {
            slot = fx_find_free_coil(w->coils, 50);
            if (slot >= 0) {
                u8 lf;

                lf = ((rand() >> 4) & 3) + 0x15;
                w->coils[slot].life_max = lf;
                w->coils[slot].life = lf;
                w->coils[slot].delay = 0;
                w->coils[slot].flags = 1;
                w->coils[slot].tex = w->tex[3];
                w->coils[slot].color_a = c_coil_a;
                w->coils[slot].color_b = c_coil_b;
                w->coils[slot].nseg = 4;
                w->coils[slot].flat = w->coils[slot].life_max;
                w->coils[slot].pos = v;
                w->coils[slot].radius = 1.5f;
                w->coils[slot].rise = 3.0f;
                w->coils[slot].len = 3.0f;
                w->coils[slot].vrate = 0.0f;
                w->coils[slot].rot.x = 3.14159274f * ((f32)(((rand() >> 4) % 180) * 200 - 0x4650) / 100.0f) / 180.0f;
                w->coils[slot].rot.y = 3.14159274f * ((f32)(((rand() >> 4) % 180) * 200 - 0x4650) / 100.0f) / 180.0f;
                w->coils[slot].rot.z = 3.14159274f * ((f32)(((rand() >> 4) % 180) * 200 - 0x4650) / 100.0f) / 180.0f;
            }
        }
        if (w->frame == 0x28) {
            fn_800ACE40(w->target, 2, &a);
            fn_800ACE40(w->target, 3, &b);
        } else {
            fn_800ACE40(w->target, 0, &a);
            fn_800ACE40(w->target, 1, &b);
        }
        dx = 0.5f * (b.x - a.x);
        dz = 0.5f * (b.z - a.z);
        dy = 0.5f * (b.y - a.y);
        dly = 0;
        for (i = 0; i < 5; i++) {
            slot = fx_find_free_tube(w->tubes, 10);
            if (slot >= 0) {
                w->tubes[slot].life_max = 0x18;
                w->tubes[slot].life = 0x18;
                w->tubes[slot].delay = dly;
                w->tubes[slot].flags = 1;
                w->tubes[slot].color_b = c_tube_b;
                w->tubes[slot].color_a = c_tube_a;
                w->tubes[slot].nseg = 9;
                w->tubes[slot].radius = 0.0f;
                w->tubes[slot].dradius = 1.20000005f;
                w->tubes[slot].half = 1.0f;
                w->tubes[slot].pos.x = b.x + dx * (f32)i;
                w->tubes[slot].pos.y = b.y + dy * (f32)i;
                w->tubes[slot].pos.z = b.z + dz * (f32)i;
                len = fx_sqrtf(dx * dx + dz * dz);
                w->tubes[slot].rot.x = fx_atan2(len, dy);
                w->tubes[slot].rot.y = fx_atan2(dx, dz);
                w->tubes[slot].rot.z = 0.0f;
            }
            slot = fx_find_free_tail2(w->tails, 16);
            if (slot >= 0) {
                w->tails[slot].life_max = 0x18;
                w->tails[slot].life = 0x18;
                w->tails[slot].delay = dly;
                w->tails[slot].flags = 2;
                w->tails[slot].tex = w->tex[2];
                w->tails[slot].variant = 2;
                w->tails[slot].nseg = 0x32;
                w->tails[slot].seed = (rand() >> 4) & 0xFF;
                w->tails[slot].table = w->noise;
                w->tails[slot].scale = 1.20000005f;
                w->tails[slot].zscale = 2.5f;
                w->tails[slot].length = 1.79999995f;
                w->tails[slot].dlength = -0.0199999996f;
                w->tails[slot].fade = 0xC;
                w->tails[slot].color_a = c_tail_a;
                w->tails[slot].color_b = c_tail_b;
                w->tails[slot].pos.x = b.x + dx * (f32)(i + 1);
                w->tails[slot].pos.y = b.y + dy * (f32)(i + 1);
                w->tails[slot].pos.z = b.z + dz * (f32)(i + 1);
                a.x = -dx;
                a.y = -dy;
                a.z = -dz;
                len = fx_sqrtf(a.x * a.x + a.z * a.z);
                w->tails[slot].rot.x = fx_atan2(len, a.y);
                w->tails[slot].rot.y = fx_atan2(a.x, a.z);
                w->tails[slot].rot.z = 0.0f;
            }
            dly += 2;
        }
        slot = fx_find_free_disc(w->discs, 3);
        if (slot >= 0) {
            w->discs[slot].life_max = 0x1A;
            w->discs[slot].life = 0x1A;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0;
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
            w->discs[slot].life_max = 9;
            w->discs[slot].life = 9;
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
        slot = fx_find_free_beam(w->beams, 2);
        if (slot >= 0) {
            w->beams[slot].life_max = 0x1A;
            w->beams[slot].life = 0x1A;
            w->beams[slot].delay = 0;
            w->beams[slot].flags = 2;
            w->beams[slot].c0 = c_beam0;
            w->beams[slot].c1 = c_beam1;
            w->beams[slot].nseg = 0x3C;
            w->beams[slot].seed = (rand() >> 4) & 0xFF;
            w->beams[slot].table = w->noise;
            w->beams[slot].scale = 4.0f;
            w->beams[slot].half = 1.29999995f;
            w->beams[slot].pos = v;
            w->beams[slot].drot.y = 0.0174532924f;
        }
        for (j = 0; j < 40; j++) {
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
                w->debris[slot].size = 1.60000002f;
                w->debris[slot].dsize = -0.0199999996f;
                w->debris[slot].accel = -0.0399999991f;
                w->debris[slot].pos = v;
                w->debris[slot].vel.x = (f32)((rand() >> 4) % 210 - 0x69) / 100.0f;
                w->debris[slot].vel.y = 0.800000012f + (f32)((rand() >> 4) % 220 - 0x6E) / 100.0f;
                w->debris[slot].vel.z = (f32)((rand() >> 4) % 210 - 0x69) / 100.0f;
            }
        }
        w->shake.life_max = 0xA;
        w->shake.life = 0xA;
        w->shake.delay = 1;
        w->shake.amp = 14.0f;
        w->shake.factor = 0.600000024f;
        w->light.life_max = 0x16;
        w->light.life = 0x16;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = v;
        break;
    case 0x75:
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
    fx_debris_step(w->debris, ot, 100);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(w->beams, ot, 2);
    fx_tubes_step(w->tubes, ot, 10);
    fx_tails2_step(w->tails, ot, 10);
    fx_coils_step(w->coils, ot, 50);
    if (w->frame == 0x28 || w->frame == 0x3C) {
        return 3;
    }
    return 0;
}
