/*
 * Effect module b104. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x11D0 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x1838 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x1DAC */
#include "effect/lib/ring/fx_twists_step.inc" /* @text 0x2410 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x2AF0 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x331C */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x3894 */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x3EB0 */
#include "effect/lib/strip/fx_strips_step.inc" /* @text 0x46AC */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x11A0) */

/*
 * The state of effect b104 (a burst, seven arches of twisted bands between the two targets built
 * at frame 0x46 and drawn up band by band, three waves of flashes with tails and strips at the
 * second target, a beam, discs and a light), in the slot's work area. It is an image of nothing on
 * disc: the module lays it out itself (0x3EB0 bytes, cleared when the effect starts).
 */
typedef struct B104Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (fn_800A8684) */
    /* 0x0008 */ s32 source;  /* second target mask (fn_800A86A4) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex0;
    /* 0x0014 */ GameTexBuf* tex1;
    /* 0x0018 */ GameTexBuf* tex2;
    /* 0x001C */ FxDebris debris[50];
    /* 0x0A44 */ FxBeam beams[2];
    /* 0x0ACC */ FxTail tails[8];
    /* 0x0C8C */ FxDisc discs[9];
    /* 0x0ECC */ FxTwist twists[42];
    /* 0x1A9C */ Vec path[7][32];
    /* 0x251C */ FxStrip strips[25];
    /* 0x2A94 */ FxBurst burst;
    /* 0x3D8C */ FxLight light;
    /* 0x3DB0 */ u8 noise[256];
} B104Work;

s32 _unresolved(B104Work* w, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static const GXColor c_beam0 = { 0x00, 0x00, 0x60, 0x10 };
    static const GXColor c_beam1 = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_disc0a = { 0x40, 0x00, 0x60, 0x40 };
    static const GXColor c_disc0b = { 0xB0, 0xB0, 0xB0, 0xB0 };
    static const GXColor c_light_a = { 0x80, 0xC0, 0xFF, 0xFF };
    static const GXColor c_tail_a = { 0x40, 0x40, 0xB0, 0x80 };
    static const GXColor c_tail_b = { 0x30, 0x30, 0xB0, 0x10 };
    static const GXColor c_light_b = { 0x80, 0xC0, 0xFF, 0xFF };
    static const GXColor c_tw_b = { 0x80, 0x80, 0x80, 0xC0 };
    static const GXColor c_tw_a = { 0x00, 0x00, 0xC0, 0x40 };
    static const GXColor c_disc1a = { 0x20, 0x00, 0x80, 0x40 };
    static const GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_tail2_a = { 0x80, 0x50, 0x20, 0xC0 };
    static const GXColor c_tail2_b = { 0x80, 0x40, 0x20, 0x40 };
    static const GXColor c_strip = { 0x40, 0x40, 0x80, 0x80 };
    u8 counts[8] = { 0x1A, 0x16, 0x14, 0x1F, 0x10, 0x1C, 0x12, 0x00 };
    GfxOT* ot;
    struct {
        s32 n;
        f32 amp;
        f32 a0;
        f32 da;
        Vec a;
        Vec b;
    } hx;
    Vec p;
    Vec d;
    Vec lp;
    Vec rv;
    Vec* pp;
    Mtx m;
    GXColor col;
    f32 mag;
    f32 len;
    f32 stepdeg;
    f32 r;
    f32 ang;
    f32 dx;
    f32 dz;
    f32 wa;
    f32 wb;
    f32 r0;
    f32 r1;
    f32 r2;
    s32 ret;
    s32 i;
    s32 j;
    s32 k;
    s32 idx;
    s32 tick;
    s32 slot;
    u8* np;

    ot = fn_800A1998();
    ret = 0;
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B104Work));
        w->target = fn_800A8684();
        w->source = fn_800A86A4();
        fn_800AD120(w->target, &p);
        if (p.z >= 0.0f) {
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
        w->burst.mode = fn_8009E22C(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0x14;
        w->burst.kind[0] = 2;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x24:
        fn_800AD120(w->target, &p);
        slot = fx_find_free_beam(w->beams, 2);
        if (slot >= 0) {
            w->beams[slot].life_max = 0x22;
            w->beams[slot].life = 0x22;
            w->beams[slot].delay = 0;
            w->beams[slot].flags = 0;
            w->beams[slot].c0 = c_beam0;
            w->beams[slot].c1 = c_beam1;
            w->beams[slot].nseg = 0x8C;
            w->beams[slot].seed = (u8)(rand() >> 4);
            w->beams[slot].table = w->noise;
            w->beams[slot].scale = 1.79999995f;
            w->beams[slot].half = 0.800000012f;
            w->beams[slot].pos = p;
            w->beams[slot].drot.y = 0.0349065848f;
        }
        break;
    case 0x28:
        fn_800AD120(w->target, &p);
        slot = fx_find_free_disc(w->discs, 9);
        if (slot >= 0) {
            w->discs[slot].life_max = 0x1C;
            w->discs[slot].life = 0x1C;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0xC0;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc0a;
            w->discs[slot].c2 = c_disc0b;
            w->discs[slot].radius = 43.5f;
            w->discs[slot].width = 2.0f;
            w->discs[slot].dradius = -1.5f;
            w->discs[slot].pos = p;
        }
        w->light.life_max = 0x1C;
        w->light.life = 0x1C;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 4.0f;
        w->light.color = c_light_a;
        fn_800AD180(w->target, &w->light.pos);
        break;
    case 0x46:
        for (j = 0; j < 7; j++) {
            hx.n = counts[j] - 1;
            hx.amp = 35.0f;
            hx.a0 = 150.0f + 40.0f * (f32)j;
            hx.da = 0.0f;
            pp = w->path[j];
            fn_800AD120(w->target, &hx.a);
            fn_800AD120(w->source, &hx.b);
            pp[0] = hx.a;
            d.x = hx.b.x - hx.a.x;
            d.y = hx.b.y - hx.a.y;
            d.z = hx.b.z - hx.a.z;
            mag = PSVECMag(&d);
            len = fx_sqrtf(d.x * d.x + d.z * d.z);
            rv.x = fx_atan2(len, d.y);
            rv.y = fx_atan2(d.x, d.z);
            rv.z = 0.0f;
            fn_800A28F4(m, &rv);
            for (k = 1; k < hx.n + 1; k++) {
                r = hx.amp * (f32)sin(3.14159274f * ((180.0f / (f32)hx.n) * (f32)k) / 180.0f);
                ang = 3.14159274f * (hx.a0 + (f32)k * hx.da) / 180.0f;
                lp.x = r * (f32)cos(ang);
                lp.z = r * (f32)sin(ang);
                lp.y = (mag / (f32)hx.n) * (f32)k;
                PSMTXMultVec(m, &lp, &pp[k]);
                pp[k].x = pp[k].x + hx.a.x;
                pp[k].y = pp[k].y + hx.a.y;
                pp[k].z = pp[k].z + hx.a.z;
            }
        }
        slot = fx_find_free_tail(w->tails, 8);
        if (slot >= 0) {
            w->tails[slot].life_max = 0x12;
            w->tails[slot].life = 0x12;
            w->tails[slot].delay = 0;
            w->tails[slot].flags = 2;
            w->tails[slot].tex = w->tex2;
            w->tails[slot].variant = 4;
            w->tails[slot].nseg = 0x96;
            w->tails[slot].seed = (rand() >> 4) & 0xFF;
            w->tails[slot].table = w->noise;
            w->tails[slot].scale = 2.5f;
            w->tails[slot].length = 1.5f;
            w->tails[slot].dlength = 0.0f;
            w->tails[slot].fade = 3;
            w->tails[slot].color_a = c_tail_a;
            w->tails[slot].color_b = c_tail_b;
            fn_800AD120(w->target, &w->tails[slot].pos);
        }
        break;
    case 0x56:
        w->light.life_max = 0x24;
        w->light.life = 0x24;
        w->light.delay = 2;
        w->light.flags = 1;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 4.0f;
        w->light.color = c_light_b;
        fn_800AD180(w->source, &w->light.pos);
        break;
    case 0x8C:
        return 5;
    }
    if (w->frame >= 0x46 && w->frame < 0x66) {
        idx = w->frame - 0x46;
        pp = &w->path[0][idx];
        wa = -45.0f * (f32)idx;
        wb = 45.0f * (f32)idx;
        for (j = 0; j < 7; j++) {
            if (idx < counts[j]) {
                slot = fx_find_free_twist(w->twists, 0x2A);
                if (slot >= 0) {
                    FxTwist* tw = &w->twists[slot];

                    tw->pad2 = 6;
                    tw->life = 6;
                    tw->delay = 0;
                    tw->flags = 7;
                    tw->color_b = c_tw_b;
                    tw->color_a = c_tw_a;
                    tw->blend = 1;
                    tw->n = 9;
                    tw->tex = 0x2B;
                    tw->twist = 0.0f;
                    tw->rx = 10.0f;
                    tw->ry = 4.0f;
                    tw->dry = 0.0f;
                    tw->drx = 0.0f;
                    if (j & 1) {
                        tw->phase = wa;
                        tw->dphase = 0.0f;
                    } else {
                        tw->phase = wb;
                        tw->dphase = 0.0f;
                    }
                    tw->len = 2.0f;
                    tw->pos = pp[0];
                    dx = pp[1].x - pp[0].x;
                    dz = pp[1].z - pp[0].z;
                    len = fx_sqrtf(dx * dx + dz * dz);
                    tw->rot.x = fx_atan2(len, pp[1].y - pp[0].y);
                    tw->rot.y = fx_atan2(dx, dz);
                    tw->rot.z = 0.0f;
                }
            }
            pp += 32;
        }
    }
    for (i = 0; i < 7; i++) {
        if (w->frame == counts[i] + 0x44) {
            ret = 1;
            fn_800AD120(w->source, &p);
            p.x += (f32)((rand() >> 4) % 2000 - 1000) / 100.0f;
            p.y += (f32)((rand() >> 4) % 1800 - 900) / 100.0f;
            p.z += (f32)((rand() >> 4) % 900 - 450) / 100.0f;
            slot = fx_find_free_disc(w->discs, 9);
            if (slot >= 0) {
                w->discs[slot].life_max = 0x1B;
                w->discs[slot].life = 0x1B;
                w->discs[slot].delay = 0;
                w->discs[slot].flags = 0x80;
                w->discs[slot].nseg = 9;
                w->discs[slot].c1 = c_disc1a;
                w->discs[slot].c2 = c_disc1b;
                w->discs[slot].radius = 5.0f;
                w->discs[slot].width = 0.0f;
                w->discs[slot].dradius = 0.300000012f;
                w->discs[slot].pos = p;
            }
            slot = fx_find_free_tail(w->tails, 8);
            if (slot >= 0) {
                w->tails[slot].life_max = 0x1C;
                w->tails[slot].life = 0x1C;
                w->tails[slot].delay = 0;
                w->tails[slot].flags = 2;
                w->tails[slot].tex = w->tex1;
                w->tails[slot].variant = 0;
                w->tails[slot].nseg = 0x23;
                w->tails[slot].seed = (rand() >> 4) & 0xFF;
                w->tails[slot].table = w->noise;
                w->tails[slot].scale = 1.70000005f;
                w->tails[slot].length = 0.800000012f;
                w->tails[slot].dlength = 0.0f;
                w->tails[slot].fade = 9;
                w->tails[slot].color_a = c_tail2_a;
                w->tails[slot].color_b = c_tail2_b;
                w->tails[slot].pos = p;
            }
            for (j = 0; j < 3; j++) {
                r0 = (f32)((rand() >> 4) % 90);
                r1 = (f32)((rand() >> 4) % 90);
                r2 = (f32)((rand() >> 4) % 90);
                slot = fx_find_free_strip(w->strips, 0x19);
                if (slot >= 0) {
                    w->strips[slot].life_max = 0x1A;
                    w->strips[slot].life = 0x1A;
                    w->strips[slot].delay = 0;
                    w->strips[slot].flags = 0;
                    w->strips[slot].tex = w->tex2;
                    w->strips[slot].variant = 0xC;
                    w->strips[slot].nseg = 0x19;
                    w->strips[slot].seed = (rand() >> 4) & 0xFF;
                    w->strips[slot].table = w->noise;
                    w->strips[slot].color = c_strip;
                    w->strips[slot].scale_b = 1.5f;
                    w->strips[slot].half = 0.300000012f;
                    w->strips[slot].scale_a = 3.20000005f;
                    w->strips[slot].pos = p;
                    switch (j) {
                    case 0:
                        w->strips[slot].rot.x = 3.14159274f * r0 / 180.0f;
                        w->strips[slot].rot.y = 3.14159274f * r1 / 180.0f;
                        w->strips[slot].rot.z = 3.14159274f * r2 / 180.0f;
                        break;
                    case 1:
                        w->strips[slot].rot.x = 3.14159274f * r0 / 180.0f;
                        w->strips[slot].rot.y = 3.14159274f * r1 / 180.0f;
                        w->strips[slot].rot.z = 3.14159274f * (90.0f + r2) / 180.0f;
                        break;
                    case 2:
                        w->strips[slot].rot.x = 3.14159274f * (90.0f + r0) / 180.0f;
                        w->strips[slot].rot.y = 3.14159274f * r1 / 180.0f;
                        w->strips[slot].rot.z = 3.14159274f * r2 / 180.0f;
                        break;
                    }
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
    fx_burst_step(&w->burst, ot, w->frame);
    fx_twists_step(w->twists, ot, 0x2A);
    fx_debris_step(w->debris, ot, 50);
    fx_discs_step(w->discs, ot, 9);
    fx_beams_step(w->beams, ot, 2);
    fx_tails_step(w->tails, ot, 8);
    fx_strips_step(w->strips, ot, 0x19);
    return ret != 0 ? 3 : 0;
}
