/*
 * Effect module b166. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/prim/fx_blur_step.inc" /* @text 0xE90 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x1584 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x1DB0 */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x2328 */
#include "effect/lib/ring/fx_loops_step.inc" /* @text 0x2944 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x2DEC */
#include "effect/lib/ring/fx_coils_step.inc" /* @text 0x3360 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xE60) */

/*
 * The state of effect b166 (ten glowing loops and flat rings that spread over the second target
 * from frame 0x1E, with coils and debris on each, two beams and a disc at frames 0x13 and 0x22, a
 * zoom blur, a camera shake and a light), in the slot's work area. It is an image of nothing on
 * disc: the module lays it out itself (0x1E5C bytes, cleared when the effect starts).
 */
typedef struct B166Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (fn_800A8684) */
    /* 0x0008 */ s32 source;  /* second target mask (fn_800A86A4) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex[5];
    /* 0x0024 */ FxDebris debris[80];
    /* 0x1064 */ FxDisc discs[3];
    /* 0x1124 */ FxBeam beams[2];
    /* 0x11AC */ FxBlur blur[2];
    /* 0x11D4 */ FxLoop loops[10];
    /* 0x14F4 */ FxRing rings[10];
    /* 0x1864 */ FxCoil coils[20];
    /* 0x1D14 */ FxCamShake shake;
    /* 0x1D38 */ FxLight light;
    /* 0x1D5C */ u8 noise[256];
} B166Work;

s32 _unresolved(B166Work* w, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static const GXColor c_blur = { 0xA0, 0x60, 0x60, 0x28 };
    static const GXColor c_beam0 = { 0x80, 0x80, 0x00, 0x00 };
    static const GXColor c_beam1 = { 0x80, 0x80, 0x80, 0x20 };
    static const GXColor c_disc_a = { 0xC0, 0x00, 0x00, 0x40 };
    static const GXColor c_disc_b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_loop_b = { 0xA0, 0x00, 0x00, 0x00 };
    static const GXColor c_loop_a = { 0x00, 0x00, 0x00, 0x10 };
    static const GXColor c_ring_a = { 0x80, 0x80, 0x80, 0x00 };
    static const GXColor c_ring_b = { 0x80, 0x80, 0x80, 0x00 };
    static const GXColor c_coil_a = { 0x80, 0x80, 0x80, 0x30 };
    static const GXColor c_coil_b = { 0x80, 0x80, 0x80, 0x60 };
    static const GXColor c_debris = { 0xC0, 0x60, 0x10, 0xC0 };
    static const GXColor c_light = { 0xFF, 0x60, 0x40, 0xFF };
    GfxOT* ot;
    FxLoop* lp;
    FxRing* rg;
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
        memset(w, 0, sizeof(B166Work));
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
        fn_800ACEB0(w->target, 0, 0x32);
        fn_800ACEB0(w->target, 1, 0x26);
        fn_800943E8(-1, &w->shake.eye);
        fn_80094298(-1, &w->shake.interest);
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
        break;
    case 0x22:
    case 0x13:
        if (w->frame == 0x13) {
            fn_800ACE40(w->target, 0, &v);
        } else {
            fn_800ACE40(w->target, 1, &v);
        }
        slot = fx_find_free_beam(w->beams, 2);
        if (slot >= 0) {
            w->beams[slot].life_max = 0x10;
            w->beams[slot].life = 0x10;
            w->beams[slot].delay = 0;
            w->beams[slot].flags = 2;
            w->beams[slot].c0 = c_beam0;
            w->beams[slot].c1 = c_beam1;
            w->beams[slot].nseg = 0x64;
            w->beams[slot].seed = (u8)(rand() >> 4);
            w->beams[slot].table = w->noise;
            w->beams[slot].scale = 8.0f;
            w->beams[slot].half = 1.0f;
            w->beams[slot].pos = v;
            w->beams[slot].drot.y = 0.0174532924f;
        }
        slot = fx_find_free_disc(w->discs, 4);
        if (slot >= 0) {
            w->discs[slot].life_max = 0x12;
            w->discs[slot].life = 0x12;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0x84;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc_a;
            w->discs[slot].c2 = c_disc_b;
            w->discs[slot].radius = 2.0f;
            w->discs[slot].width = 1.5f;
            w->discs[slot].dradius = 1.0f;
            w->discs[slot].pos = v;
        }
        break;
    case 0x1E:
        fn_800AD180(w->source, &v);
        v.y = 0.5f;
        for (i = 0; i < 10; i++) {
            w->loops[i].life_max = 0x36;
            w->loops[i].life = 0x36;
            w->loops[i].delay = i * 4;
            w->loops[i].flags = 0;
            w->loops[i].color_b = c_loop_b;
            w->loops[i].color_a = c_loop_a;
            w->loops[i].nseg = 9;
            w->loops[i].rx = 18.0f;
            w->loops[i].ry = 0.0f;
            w->loops[i].dry = 0.0f;
            w->loops[i].drx = 0.0f;
            w->loops[i].pos = v;
            w->loops[i].pos.x = w->loops[i].pos.x + (f32)((rand() >> 4) % 18 * 200 - 0x708) / 100.0f;
            w->loops[i].pos.z = w->loops[i].pos.z + (5.0f * w->scale + (f32)((rand() >> 4) % 10 * 200 - 0x3E8) / 100.0f);
            w->rings[i].pad2 = 0x36;
            w->rings[i].life = 0x36;
            w->rings[i].delay = i * 4;
            w->rings[i].flags = 0;
            w->rings[i].tex = w->tex[3];
            w->rings[i].color_a = c_ring_a;
            w->rings[i].color_b = c_ring_b;
            w->rings[i].segs = 9;
            w->rings[i].inner = 1.0f;
            w->rings[i].outer = 0.5f;
            w->rings[i].d_inner = 0.400000006f;
            w->rings[i].d_outer = 0.0f;
            w->rings[i].du = 0.25f;
            w->rings[i].pos = w->loops[i].pos;
            w->rings[i].pos.y = w->rings[i].pos.y + 0.0500000007f;
            for (j = 0; j < 2; j++) {
                w->coils[i * 2 + j].life_max = 0x18;
                w->coils[i * 2 + j].life = 0x18;
                w->coils[i * 2 + j].delay = i * 4 + 0x18;
                w->coils[i * 2 + j].flags = 0;
                w->coils[i * 2 + j].tex = w->tex[3];
                w->coils[i * 2 + j].color_a = c_coil_a;
                w->coils[i * 2 + j].color_b = c_coil_b;
                w->coils[i * 2 + j].nseg = 4;
                w->coils[i * 2 + j].flat = 0x11;
                w->coils[i * 2 + j].pos = w->loops[i].pos;
                if (j != 0) {
                    w->coils[i * 2 + j].radius = 6.0f;
                    w->coils[i * 2 + j].rise = 10.0f;
                    w->coils[i * 2 + j].len = 1.0f;
                    w->coils[i * 2 + j].vrate = 0.00999999978f;
                } else {
                    w->coils[i * 2 + j].radius = 3.0f;
                    w->coils[i * 2 + j].rise = 12.0f;
                    w->coils[i * 2 + j].len = 1.0f;
                    w->coils[i * 2 + j].vrate = -0.0199999996f;
                }
            }
            for (k = 0; k < 5; k++) {
                slot = fx_find_free_debris(w->debris, 80);
                if (slot >= 0) {
                    w->debris[slot].life_max = 0x22;
                    w->debris[slot].life = 0x22;
                    w->debris[slot].delay = i * 4 + 0x14;
                    w->debris[slot].flags = rand() & 0x30;
                    w->debris[slot].tex = w->tex[4];
                    w->debris[slot].variant = 0;
                    w->debris[slot].blend = 1;
                    w->debris[slot].color = c_debris;
                    w->debris[slot].size = 3.0f;
                    w->debris[slot].dsize = 0.600000024f;
                    w->debris[slot].accel = -0.0199999996f;
                    w->debris[slot].pos = w->loops[i].pos;
                    w->debris[slot].pos.x = w->debris[slot].pos.x + (f32)((rand() >> 4) % 150 - 0x4B) / 100.0f;
                    w->debris[slot].pos.z = w->debris[slot].pos.z + (f32)((rand() >> 4) % 150 - 0x4B) / 100.0f;
                    w->debris[slot].vel.x = (f32)((rand() >> 4) % 50 - 0x19) / 100.0f;
                    w->debris[slot].vel.y = 1.20000005f + (f32)((rand() >> 4) % 150 - 0x4B) / 100.0f;
                    w->debris[slot].vel.z = (f32)((rand() >> 4) % 50 - 0x19) / 100.0f;
                }
            }
        }
        break;
    case 0x32:
        w->shake.life_max = 0x3C;
        w->shake.life = 0x3C;
        w->shake.delay = 0;
        w->shake.amp = 0.800000012f;
        w->shake.factor = 0.0f;
        fn_800AD180(w->source, &v);
        v.y = 20.0f;
        w->light.life_max = 0x40;
        w->light.life = 0x40;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = v;
        break;
    case 0x82:
        return 5;
    }
    for (i = 0; i < 5; i++) {
        lp = &w->loops[i * 2];
        rg = &w->rings[i * 2];
        if (lp[0].delay == 0 && lp[0].life != 0) {
            if (lp[0].color_a.r < 0xF9) {
                lp[0].color_a.r += 7;
            }
            if (lp[0].color_a.g < 0xFC) {
                lp[0].color_a.g += 4;
            }
            if (lp[0].color_a.b < 0xFD) {
                lp[0].color_a.b += 3;
            }
            if (lp[0].color_a.a < 0xFC) {
                lp[0].color_a.a += 4;
            }
            if (rg[0].color_b.a < 0xFC) {
                rg[0].color_b.a += 4;
            }
        }
        if (lp[1].delay == 0 && lp[1].life != 0) {
            if (lp[1].color_a.r < 0xF9) {
                lp[1].color_a.r += 7;
            }
            if (lp[1].color_a.g < 0xFC) {
                lp[1].color_a.g += 4;
            }
            if (lp[1].color_a.b < 0xFD) {
                lp[1].color_a.b += 3;
            }
            if (lp[1].color_a.a < 0xFC) {
                lp[1].color_a.a += 4;
            }
            if (rg[1].color_b.a < 0xFC) {
                rg[1].color_b.a += 4;
            }
        }
    }
    if (w->frame >= 1 && w->frame < 0xE && (w->frame & 1)) {
        w->blur[0].count++;
    }
    if (w->frame >= 0x6F && w->frame < 0x7C && (w->frame & 1)) {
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
    fx_debris_step(w->debris, ot, 80);
    fx_blur_step(w->blur, ot, 2);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(w->beams, ot, 2);
    fx_loops_step(w->loops, ot, 10);
    fx_rings_step(w->rings, ot, 10);
    fx_coils_step(w->coils, ot, 20);
    if (w->frame >= 0x32 && w->frame < 0x68) {
        return 3;
    }
    return 0;
}
