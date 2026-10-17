/*
 * Effect module b145. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xE14 */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x2024 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x268C */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x2C00 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x32EC */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x3B18 */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x4090 */
#include "effect/lib/strip/fx_strips_step.inc" /* @text 0x46AC */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xDE4) */

/*
 * The state of effect b145 (a ribbon and, between frames 0x10 and 0x78, a fountain of sprites
 * and rings at the first target, then three bursts of debris, strips and a disc at the second
 * target, with a light), in the slot's work area. It is an image of nothing on disc: the module
 * lays it out itself (0x3164 bytes, cleared when the effect starts).
 */
typedef struct B145Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ s32 mode;    /* dbg_var_get(3): 2 = the ring variant */
    /* 0x0014 */ GameTexBuf* tex0;
    /* 0x0018 */ GameTexBuf* tex1;
    /* 0x001C */ GameTexBuf* tex2;
    /* 0x0020 */ GameTexBuf* tex3;
    /* 0x0024 */ FxDebris debris[150];
    /* 0x1E9C */ FxHist hist[20];
    /* 0x1FDC */ FxRibbon2 ribbon[2];
    /* 0x206C */ FxDisc discs[3];
    /* 0x212C */ FxBeam beam;
    /* 0x2170 */ FxSprite sprites[60];
    /* 0x2AD0 */ FxRing rings[12];
    /* 0x2EF0 */ FxStrip strips[6];
    /* 0x3040 */ FxLight light;
    /* 0x3064 */ u8 noise[256];
} B145Work;

s32 _unresolved(B145Work* w, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static const GXColor c_rb_a = { 0x50, 0x50, 0x80, 0x60 };
    static const GXColor c_rb_b = { 0x60, 0x00, 0x40, 0x40 };
    static const GXColor c_disc_a = { 0x60, 0x00, 0x80, 0xFF };
    static const GXColor c_disc_b = { 0xFF, 0xFF, 0xFF, 0xFF };
    static const GXColor c_debris = { 0xC0, 0x60, 0x40, 0x80 };
    static const GXColor c_strip = { 0x80, 0x60, 0x40, 0x80 };
    static const GXColor c_light = { 0xFF, 0x80, 0x60, 0xFF };
    static const GXColor c_ring_a = { 0x60, 0x60, 0x60, 0x40 };
    static const GXColor c_ring_b = { 0x20, 0x20, 0x20, 0x00 };
    GfxOT* ot;
    Vec tv;
    Vec v;
    Vec p;
    Vec va;
    Vec vb;
    Vec rv;
    Mtx m;
    GXColor col;
    f32 dx;
    f32 dz;
    f32 len;
    f32 rad;
    f32 radial;
    s32 i;
    s32 j;
    s32 k;
    s32 ang;
    s32 tick;
    s32 slot;
    u8* np;

    ot = fn_800A1998();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B145Work));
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
        w->tex1 = (GameTexBuf*)asset_get_image(4, 0, 0x26);
        w->tex2 = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
        w->tex3 = (GameTexBuf*)asset_get_image(4, 0, 0x34);
        fn_800ACEB0(w->target, 0, 0x24);
        fn_800ACEB0(w->target, 1, 0x25);
        w->mode = dbg_var_get(3);
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x10:
        w->ribbon[0].life_max = 0x7A;
        w->ribbon[0].life = 0x7A;
        w->ribbon[0].delay = 0;
        w->ribbon[0].flags = 1;
        w->ribbon[0].tex = w->tex0;
        w->ribbon[0].hist = w->hist;
        w->ribbon[0].hist_count = 0x14;
        w->ribbon[0].n = 8;
        w->ribbon[0].mode = 0;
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
    case 0x3D:
    case 0x41:
    case 0x45:
        fn_800AD120(w->source, &va);
        fn_800AD120(w->target, &vb);
        dx = vb.x - va.x;
        dz = vb.z - va.z;
        len = fx_sqrtf(dx * dx + dz * dz);
        rv.x = fx_atan2(len, 0.0f);
        rv.y = fx_atan2(dx, dz);
        rv.z = 0.0f;
        math_mtx_euler(m, &rv);
        p.z = 0.0f;
        p.y = 0.0f;
        p.x = 0.0f;
        if (w->frame == 0x3D) {
            p.x = 0.0f + 7.0f;
        }
        if (w->frame == 0x45) {
            p.x -= 7.0f;
        }
        PSMTXMultVec(m, &p, &p);
        fn_800AD180(w->source, &va);
        p.x += va.x;
        p.y = 14.0f;
        p.z += va.z;
        slot = fx_find_free_disc(w->discs, 3);
        if (slot >= 0) {
            w->discs[slot].life_max = 0xC;
            w->discs[slot].life = 0xC;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0x80;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc_a;
            w->discs[slot].c2 = c_disc_b;
            w->discs[slot].radius = 15.0f;
            w->discs[slot].width = 1.5f;
            w->discs[slot].dradius = 0.5f;
            w->discs[slot].pos = p;
        }
        for (k = 0; k < 50; k++) {
            slot = fx_find_free_debris(w->debris, 150);
            if (slot >= 0) {
                s8 dly;

                dly = (rand() >> 4) & 0xF;
                w->debris[slot].life_max = 0x20;
                w->debris[slot].life = 0x20;
                w->debris[slot].delay = dly;
                w->debris[slot].flags = 0x41;
                w->debris[slot].tex = w->tex1;
                w->debris[slot].variant = 0;
                w->debris[slot].blend = 1;
                w->debris[slot].color = c_debris;
                w->debris[slot].size = 1.5f;
                w->debris[slot].dsize = -0.0299999993f;
                w->debris[slot].accel = -0.0500000007f;
                w->debris[slot].pos = p;
                w->debris[slot].vel.x = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
                w->debris[slot].vel.y = 0.300000012f + (f32)((rand() >> 4) % 220 - 0x6E) / 100.0f;
                w->debris[slot].vel.z = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
            }
        }
        for (j = 0; j < 2; j++) {
            slot = fx_find_free_strip(w->strips, 6);
            if (slot >= 0) {
                w->strips[slot].life_max = 0x1C;
                w->strips[slot].life = 0x1C;
                w->strips[slot].delay = 0;
                w->strips[slot].flags = 0;
                w->strips[slot].tex = w->tex2;
                w->strips[slot].variant = 0xA;
                w->strips[slot].nseg = 0x1E;
                w->strips[slot].seed = (rand() >> 4) & 0xFF;
                w->strips[slot].table = w->noise;
                w->strips[slot].color = c_strip;
                w->strips[slot].scale_b = 2.0f;
                w->strips[slot].half = 0.200000003f;
                w->strips[slot].scale_a = 2.5f;
                w->strips[slot].pos = p;
                if (j != 0) {
                    w->strips[slot].rot.z = 0.785398185f;
                } else {
                    w->strips[slot].rot.z = -0.785398185f;
                }
            }
        }
        w->light.life_max = 0x10;
        w->light.life = 0x10;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = p;
        break;
    case 0x96:
        return 5;
    }
    if (w->frame > 0x10 && w->frame < 0x78) {
        fn_800AD120(w->target, &p);
        p.y = 0.0f;
        if (w->mode == 2) {
            if (!(w->frame & 1)) {
                ang = 0;
                for (j = 0; j < 3; j++) {
                    slot = fx_find_free_sprite(w->sprites, 60);
                    if (slot >= 0) {
                        FxSprite* sp = &w->sprites[slot];
                        s8 dly;

                        dly = (rand() >> 4) & 7;
                        sp->life_max = 0x18;
                        sp->life = 0x18;
                        sp->delay = dly;
                        sp->flags = rand() & 0x30;
                        sp->type = w->mode;
                        sp->spin = 0xF;
                        sp->tint = 0;
                        sp->alpha = (rand() >> 4) & 0xF;
                        sp->size = 2.0f;
                        sp->size_rate = 0.400000006f;
                        sp->pos = p;
                        sp->pos.y = 0.100000001f;
                        rad = 3.14159274f * (f32)ang / 180.0f;
                        radial = 0.5f + (f32)((rand() >> 4) % 30 - 15) / 100.0f;
                        sp->vel.x = radial * (f32)sin(rad);
                        sp->vel.y = 1.20000005f + (f32)((rand() >> 4) % 120 - 0x3C) / 100.0f;
                        sp->vel.z = radial * (f32)cos(rad);
                    }
                    ang += 0x78;
                }
            }
            if (!(w->frame & 3)) {
                slot = fx_find_free_ring(w->rings, 12);
                if (slot >= 0) {
                    w->rings[slot].life = 0x18;
                    w->rings[slot].pad2 = 0x18;
                    w->rings[slot].delay = 0;
                    w->rings[slot].flags = 0;
                    w->rings[slot].tex = w->tex3;
                    w->rings[slot].segs = 9;
                    w->rings[slot].color_a = c_ring_a;
                    w->rings[slot].color_b = c_ring_b;
                    w->rings[slot].inner = 2.0f;
                    w->rings[slot].outer = 0.0f;
                    w->rings[slot].d_inner = 0.600000024f;
                    w->rings[slot].d_outer = 0.200000003f;
                    w->rings[slot].du = 0.5f;
                    w->rings[slot].pos = p;
                    w->rings[slot].pos.y = 0.5f;
                }
            }
        } else if (!(w->frame & 1)) {
            for (j = 0; j < 3; j++) {
                slot = fx_find_free_sprite(w->sprites, 60);
                if (slot >= 0) {
                    FxSprite* sp = &w->sprites[slot];
                    s8 lf;
                    s8 fl;

                    sp->type = w->mode;
                    sp->pos = p;
                    lf = ((rand() >> 4) & 7) + 0x1A;
                    sp->life_max = lf;
                    sp->life = lf;
                    sp->delay = 0;
                    fl = rand() & 0x30;
                    sp->flags = fl;
                    sp->spin = 0;
                    sp->size = 2.0f;
                    sp->size_rate = 0.219999999f;
                    sp->vel.x = (f32)((rand() >> 4) % 120 - 0x3C) / 100.0f;
                    sp->vel.y = 0.0399999991f;
                    sp->vel.z = (f32)((rand() >> 4) % 120 - 0x3C) / 100.0f;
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
    fx_debris_step(w->debris, ot, 150);
    fx_sprites_step(w->sprites, ot, 60);
    fx_rings_step(w->rings, ot, 12);
    fx_splines_step(w->ribbon, ot, 1);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(&w->beam, ot, 1);
    fx_strips_step(w->strips, ot, 6);
    return w->frame == 0x3D || w->frame == 0x41 || w->frame == 0x45;
}
