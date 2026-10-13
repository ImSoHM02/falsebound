/*
 * Effect module b070. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0xF7C */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x15E4 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x1B58 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x21BC */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x29E8 */
#include "effect/lib/debris/fx_motes_step.inc" /* @text 0x2F60 */
#include "effect/lib/ring/fx_rcoils_step.inc" /* @text 0x3730 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xF4C) */

/*
 * The state of effect b070 (at frame 0x27 six beams, two discs, three rings, sixty sprites, eighty motes and four
 * flaring cylinders at the first target, with a burst, a camera shake and a light), in the slot's work area. It is an
 * image of nothing on disc: the module lays it out itself (0x3400 bytes, cleared when the effect starts).
 */
typedef struct B070Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (fn_800A8684) */
    /* 0x0008 */ s32 source;  /* second target mask (fn_800A86A4) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex[10];
    /* 0x0038 */ FxDisc discs[3];
    /* 0x00F8 */ FxBeam beams[12];
    /* 0x0428 */ FxRing rings[3];
    /* 0x0530 */ FxSprite sprites[60];
    /* 0x0E90 */ FxMote motes[80];
    /* 0x1ED0 */ FxRCoil rcoils[4];
    /* 0x1FC0 */ FxCamShake shake;
    /* 0x1FE4 */ FxBurst burst;
    /* 0x32DC */ FxLight light;
    /* 0x3300 */ u8 noise[256];
} B070Work;

s32 _unresolved(B070Work* w, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static const GXColor c_beam0 = { 0x00, 0x00, 0xC0, 0x00 };
    static const GXColor c_beam1 = { 0x80, 0x80, 0x80, 0x60 };
    static const GXColor c_disc0a = { 0x40, 0x00, 0x40, 0x00 };
    static const GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_disc1a = { 0x00, 0x00, 0x00, 0x00 };
    static const GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_ring2a = { 0x60, 0x60, 0x60, 0x40 };
    static const GXColor c_ring2b = { 0x20, 0x20, 0x20, 0x00 };
    static const GXColor c_ring_a = { 0x80, 0x80, 0x80, 0x50 };
    static const GXColor c_ring_b = { 0x30, 0x30, 0x30, 0x00 };
    static const GXColor c_mote = { 0xFF, 0x60, 0x60, 0xC0 };
    static const GXColor c_coil_a = { 0x00, 0x00, 0x00, 0x00 };
    static const GXColor c_coil_b = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_light = { 0xFF, 0x80, 0x60, 0xFF };
    GfxOT* ot;
    Vec tv;
    Vec v;
    Vec sv;
    GXColor col;
    f32 d;
    f32 ang;
    f32 rad;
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
        memset(w, 0, sizeof(B070Work));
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
        w->tex[3] = (GameTexBuf*)fn_8008FC84(4, 0, 0x34);
        w->tex[4] = (GameTexBuf*)fn_8008FC84(4, 0, 8);
        w->tex[5] = (GameTexBuf*)fn_8008FC84(4, 0, 6);
        w->tex[6] = (GameTexBuf*)fn_8008FC84(4, 0, 0x16);
        w->tex[7] = (GameTexBuf*)fn_8008FC84(4, 0, 0x17);
        w->tex[8] = (GameTexBuf*)fn_8008FC84(4, 0, 0x18);
        w->tex[9] = w->tex[6];
        fn_800ACEB0(w->target, 0, 0x1B);
        w->burst.mode = fn_8009E22C(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0xF;
        w->burst.trigger[1] = 0x26;
        w->burst.kind[0] = 1;
        w->burst.kind[1] = 0;
        fn_800943E8(-1, &w->shake.eye);
        fn_80094298(-1, &w->shake.interest);
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x27:
        fn_800ACE40(w->target, 0, &v);
        v.y = 0.0f;
        for (i = 0; i < 6; i++) {
            slot = fx_find_free_beam(w->beams, 12);
            if (slot >= 0) {
                w->beams[slot].life_max = 0x14;
                w->beams[slot].life = 0x14;
                w->beams[slot].delay = i * 2;
                w->beams[slot].flags = 1;
                w->beams[slot].c0 = c_beam0;
                w->beams[slot].c1 = c_beam1;
                w->beams[slot].nseg = 0x1E;
                w->beams[slot].seed = (rand() >> 4) & 0xFF;
                w->beams[slot].table = w->noise;
                w->beams[slot].scale = 6.0f;
                w->beams[slot].half = 1.79999995f;
                w->beams[slot].zscale = 0.600000024f;
                w->beams[slot].pos = v;
                w->beams[slot].drot.y = 3.14159274f * (1.0f + (f32)((rand() >> 4) % 100 - 0x32) / 100.0f) / 180.0f;
            }
        }
        w->discs[0].life_max = 0x21;
        w->discs[0].life = 0x21;
        w->discs[0].delay = 0;
        w->discs[0].flags = 0x80;
        w->discs[0].nseg = 9;
        w->discs[0].c1 = c_disc0a;
        w->discs[0].c2 = c_disc0b;
        w->discs[0].radius = 10.0f;
        w->discs[0].width = 0.0f;
        w->discs[0].dradius = 0.800000012f;
        w->discs[0].pos = v;
        w->discs[0].pos.y = w->discs[0].pos.y + 2.0f;
        slot = fx_find_free_disc(w->discs, 3);
        if (slot >= 0) {
            w->discs[slot].life_max = 8;
            w->discs[slot].life = 8;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0x80;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc1a;
            w->discs[slot].c2 = c_disc1b;
            w->discs[slot].radius = 50.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.0f;
            w->discs[slot].pos = v;
        }
        for (j = 0; j < 3; j++) {
            slot = fx_find_free_ring(w->rings, 3);
            if (slot >= 0) {
                w->rings[slot].pad2 = 0x1C;
                w->rings[slot].life = 0x1C;
                w->rings[slot].delay = j * 3;
                w->rings[slot].flags = 0;
                if (w->burst.mode == 2) {
                    w->rings[slot].tex = w->tex[3];
                    w->rings[slot].segs = 9;
                    w->rings[slot].color_a = c_ring2a;
                    w->rings[slot].color_b = c_ring2b;
                    w->rings[slot].inner = 4.0f;
                    w->rings[slot].outer = 0.0f;
                    w->rings[slot].d_inner = 2.0f;
                    w->rings[slot].d_outer = 1.5f;
                    w->rings[slot].du = 0.5f;
                } else {
                    w->rings[slot].tex = w->tex[4];
                    w->rings[slot].segs = 9;
                    w->rings[slot].color_a = c_ring_a;
                    w->rings[slot].color_b = c_ring_b;
                    w->rings[slot].inner = 3.0f;
                    w->rings[slot].outer = 0.0f;
                    w->rings[slot].d_inner = 2.0f;
                    w->rings[slot].d_outer = 1.5f;
                    w->rings[slot].du = 2.0f;
                }
                w->rings[slot].pos = v;
                w->rings[slot].pos.y = 0.5f;
                w->rings[slot].rot.y = 0.129999995f * (f32)j;
            }
        }
        for (i = 0; i < 60; i++) {
            slot = fx_find_free_sprite(w->sprites, 90);
            if (slot >= 0) {
                w->sprites[slot].type = w->burst.mode;
                w->sprites[slot].pos = v;
                if (w->burst.mode == 2) {
                    w->sprites[slot].life_max = 0x1C;
                    w->sprites[slot].life = 0x1C;
                    w->sprites[slot].delay = (rand() >> 4) & 3;
                    w->sprites[slot].flags = rand() & 0x30;
                    w->sprites[slot].spin = 0xF;
                    w->sprites[slot].size = 1.5f;
                    w->sprites[slot].size_rate = 0.400000006f;
                    ang = 3.14159274f * (f32)(i * 6) / 180.0f;
                    rad = 1.39999998f + (f32)((rand() >> 4) % 80 - 0x28) / 100.0f;
                    w->sprites[slot].vel.x = rad * (f32)sin(ang);
                    w->sprites[slot].vel.y = 1.5f + (f32)((rand() >> 4) % 80 - 0x28) / 100.0f;
                    w->sprites[slot].vel.z = rad * (f32)cos(ang);
                } else {
                    w->sprites[slot].delay = (rand() >> 4) & 7;
                    w->sprites[slot].life = w->sprites[slot].life_max = ((rand() >> 4) & 7) + 0x1C;
                    w->sprites[slot].flags = rand() & 0x30;
                    w->sprites[slot].spin = 0;
                    w->sprites[slot].size = 1.79999995f;
                    w->sprites[slot].size_rate = 0.200000003f;
                    ang = 3.14159274f * (f32)(i * 6) / 180.0f;
                    rad = 1.79999995f + (f32)((rand() >> 4) % 100 - 0x32) / 100.0f;
                    w->sprites[slot].vel.x = rad * (f32)sin(ang);
                    w->sprites[slot].vel.y = 0.0199999996f;
                    w->sprites[slot].vel.z = rad * (f32)cos(ang);
                }
            }
        }
        for (i = 0; i < 80; i++) {
            slot = fx_find_free_mote(w->motes, 80);
            if (slot >= 0) {
                w->motes[slot].delay = ((rand() >> 4) & 0xF) + 0xC;
                w->motes[slot].life_max = 0x24;
                w->motes[slot].life = 0x24;
                w->motes[slot].flags = rand() & 0x30;
                w->motes[slot].tex = w->tex[1];
                w->motes[slot].variant = 0;
                w->motes[slot].blend = 1;
                w->motes[slot].color = c_mote;
                w->motes[slot].size = 2.20000005f;
                w->motes[slot].dsize = -0.0599999987f;
                w->motes[slot].pos = v;
                w->motes[slot].pos.x = w->motes[slot].pos.x + (f32)((rand() >> 4) % 1400 - 0x2BC) / 100.0f;
                w->motes[slot].pos.z = w->motes[slot].pos.z + (f32)((rand() >> 4) % 1400 - 0x2BC) / 100.0f;
                w->motes[slot].vel.y = 2.29999995f + (f32)((rand() >> 4) % 420 - 0xD2) / 100.0f;
            }
        }
        for (i = 0; i < 4; i++) {
            w->rcoils[i].life_max = 0x1E;
            w->rcoils[i].life = 0x1E;
            w->rcoils[i].delay = 0;
            w->rcoils[i].tex = w->tex[5];
            w->rcoils[i].nseg = 6;
            w->rcoils[i].flat = 0x16;
            w->rcoils[i].radius = 3.0f + 2.5f * (f32)i;
            w->rcoils[i].y = 0.0f;
            w->rcoils[i].vy = 10.0f;
            w->rcoils[i].len = 5.0f;
            w->rcoils[i].color_a = c_coil_a;
            w->rcoils[i].color_b = c_coil_b;
            w->rcoils[i].pos = v;
            w->rcoils[i].rot.y = 3.14159274f * (f32)((rand() >> 4) % 90) / 180.0f;
        }
        w->light.life_max = 0x24;
        w->light.life = 0x24;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = v;
        w->light.pos.y = 16.0f;
        w->shake.life_max = 0xE;
        w->shake.life = 0xE;
        w->shake.delay = 0;
        w->shake.amp = 15.0f;
        w->shake.factor = 0.800000012f;
        break;
    case 0x63:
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
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(w->beams, ot, 12);
    fx_rings_step(w->rings, ot, 3);
    fx_sprites_step(w->sprites, ot, 60);
    fx_motes_step(w->motes, ot, 80);
    fx_rcoils_step(w->rcoils, ot, 4);
    return w->frame == 0x27;
}
