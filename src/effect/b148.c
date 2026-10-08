/*
 * Effect module b148. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xEAC */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x20BC */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x2724 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x2C98 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x32FC */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x39E8 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x4214 */
#include "effect/lib/debris/fx_motes_step.inc" /* @text 0x478C */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x4F5C */
#include "effect/lib/strip/fx_strips_step.inc" /* @text 0x5758 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xE7C) */

/*
 * The state of effect b148 (a burst, motes, two ribbons, discs, two beams, eight tails and two
 * strips that fly out of two points beside the second target, turned toward the first, with a
 * light), in the slot's work area. It is an image of nothing on disc: the module lays it out
 * itself (0x3B6C bytes, cleared when the effect starts).
 */
/*
 * A camera shake: for `life` frames after `delay` frames the eye and the interest point of the
 * camera are moved up and down by `amp` (the sign alternates every frame, the amplitude is scaled
 * by `factor` on every other frame); when it ends the saved eye and interest are put back.
 */
typedef struct FxCamShake {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags;
    /* 0x04 */ Vec eye;       /* saved camera eye */
    /* 0x10 */ Vec interest;  /* saved camera interest point */
    /* 0x1C */ f32 amp;
    /* 0x20 */ f32 factor;
} FxCamShake;

typedef struct B148Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (fn_800A8684) */
    /* 0x0008 */ s32 source;  /* second target mask (fn_800A86A4) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex0;
    /* 0x0014 */ GameTexBuf* tex1;
    /* 0x0018 */ GameTexBuf* tex2;
    /* 0x001C */ GameTexBuf* tex3;
    /* 0x0020 */ GameTexBuf* tex4;
    /* 0x0024 */ FxMote motes[160];
    /* 0x20A4 */ FxHist hist[40];
    /* 0x2324 */ FxRibbon2 ribbon[2];
    /* 0x23B4 */ FxDisc discs[3];
    /* 0x2474 */ FxBeam beams[2];
    /* 0x24FC */ FxStrip strips[2];
    /* 0x256C */ FxTail tails[8];
    /* 0x272C */ FxCamShake shake;
    /* 0x2750 */ FxBurst burst;
    /* 0x3A48 */ FxLight light;
    /* 0x3A6C */ u8 noise[256];
} B148Work;

s32 _unresolved(B148Work* w, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static const GXColor c_rb_a = { 0x80, 0x80, 0x80, 0x60 };
    static const GXColor c_rb_b = { 0x10, 0x10, 0xC0, 0x40 };
    static const GXColor c_beam0 = { 0x20, 0x20, 0xC0, 0x00 };
    static const GXColor c_beam1 = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_disc0a = { 0x00, 0x00, 0x00, 0x00 };
    static const GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_mote = { 0xC0, 0x40, 0x20, 0x80 };
    static const GXColor c_tail_a = { 0x80, 0x40, 0x30, 0x80 };
    static const GXColor c_tail_b = { 0xA0, 0x60, 0x30, 0x60 };
    static const GXColor c_strip = { 0x60, 0x60, 0xC0, 0x70 };
    static const GXColor c_disc1a = { 0x00, 0x00, 0x00, 0x00 };
    static const GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_light = { 0xFF, 0x80, 0x60, 0xFF };
    GfxOT* ot;
    Vec tv;
    Vec v;
    Vec va;
    Vec pts[2];
    Vec rv;
    Vec rv2;
    Vec sv;
    f32 d;
    Vec* p;
    Mtx m;
    GXColor col;
    f32 dx;
    f32 dz;
    f32 len;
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
        memset(w, 0, sizeof(B148Work));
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
        w->tex1 = (GameTexBuf*)fn_8008FC84(4, 0, 7);
        w->tex2 = (GameTexBuf*)fn_8008FC84(4, 0, 0x2D);
        w->tex3 = (GameTexBuf*)fn_8008FC84(4, 0, 1);
        w->tex4 = (GameTexBuf*)fn_8008FC84(4, 0, 0x26);
        fn_800ACEB0(w->target, 0, 0x28);
        fn_800ACEB0(w->target, 1, 0x29);
        fn_800ACEB0(w->target, 2, 0x3E);
        fn_800ACEB0(w->target, 3, 0x3F);
        w->burst.mode = fn_8009E22C(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0x13;
        w->burst.trigger[1] = 0x24;
        w->burst.kind[0] = 1;
        w->burst.kind[1] = 2;
        fn_800943E8(-1, &w->shake.eye);
        fn_80094298(-1, &w->shake.interest);
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x20:
        for (j = 0; j < 2; j++) {
            w->ribbon[j].life_max = 0x12;
            w->ribbon[j].life = 0x12;
            w->ribbon[j].delay = 0;
            w->ribbon[j].flags = 1;
            w->ribbon[j].tex = w->tex0;
            w->ribbon[j].hist = w->hist;
            w->ribbon[j].hist_count = 0x28;
            w->ribbon[j].n = 8;
            w->ribbon[j].attach[0] = j * 2 + 1;
            w->ribbon[j].attach[1] = j * 2;
            w->ribbon[j].handle = w->target;
            w->ribbon[j].width = 1.0f;
            w->ribbon[j].color_a = c_rb_a;
            w->ribbon[j].color_b = c_rb_b;
            for (i = 0; i < w->ribbon[j].n + 1; i++) {
                w->ribbon[j].ring[1][i] = -1;
                w->ribbon[j].ring[0][i] = -1;
            }
        }
        break;
    case 0x24:
        fn_800AD180(w->source, &v);
        fn_800AD120(w->target, &va);
        dx = v.x - va.x;
        dz = v.z - va.z;
        len = fx_sqrtf(dx * dx + dz * dz);
        rv.x = fx_atan2(len, 0.0f);
        rv.y = fx_atan2(dx, dz);
        rv.z = 0.0f;
        fn_800A28F4(m, &rv);
        pts[1].z = 0.0f;
        pts[1].y = 0.0f;
        pts[0].z = 0.0f;
        pts[0].y = 0.0f;
        pts[0].x = -8.0f;
        pts[1].x = 8.0f;
        PSMTXMultVec(m, &pts[0], &pts[0]);
        PSMTXMultVec(m, &pts[1], &pts[1]);
        p = pts;
        pts[0].x += v.x;
        pts[0].y += 15.0f;
        pts[0].z += v.z;
        pts[1].x += v.x;
        pts[1].y += 15.0f;
        pts[1].z += v.z;
        for (j = 0; j < 2; j++) {
            slot = fx_find_free_beam(w->beams, 2);
            if (slot >= 0) {
                w->beams[slot].life_max = 0x18;
                w->beams[slot].life = 0x18;
                w->beams[slot].delay = 0;
                w->beams[slot].flags = 0;
                w->beams[slot].c0 = c_beam0;
                w->beams[slot].c1 = c_beam1;
                w->beams[slot].nseg = 0x37;
                w->beams[slot].seed = (u8)(rand() >> 4);
                w->beams[slot].table = w->noise;
                w->beams[slot].scale = 1.79999995f;
                w->beams[slot].half = 0.800000012f;
                w->beams[slot].zscale = 0.699999988f;
                w->beams[slot].pos = *p;
                w->beams[slot].drot.y = 0.0314159244f;
            }
            slot = fx_find_free_disc(w->discs, 3);
            if (slot >= 0) {
                w->discs[slot].life_max = 0x17;
                w->discs[slot].life = 0x17;
                w->discs[slot].delay = 0;
                w->discs[slot].flags = 0x80;
                w->discs[slot].nseg = 9;
                w->discs[slot].c1 = c_disc0a;
                w->discs[slot].c2 = c_disc0b;
                w->discs[slot].radius = 0.0f;
                w->discs[slot].width = 1.5f;
                w->discs[slot].dradius = 1.0f;
                w->discs[slot].pos = *p;
            }
            rv2.y = 0.0f;
            rv2.x = 0.0f;
            if (j != 0) {
                rv2.z = -0.523598790f * w->scale;
            } else {
                rv2.z = 0.523598790f * w->scale;
            }
            fn_800A28F4(m, &rv2);
            for (k = 0; k < 80; k++) {
                slot = fx_find_free_mote(w->motes, 160);
                if (slot >= 0) {
                    s8 dly;

                    dly = ((rand() >> 4) & 0xF) + 8;
                    w->motes[slot].life_max = 0x18;
                    w->motes[slot].life = 0x18;
                    w->motes[slot].delay = dly;
                    w->motes[slot].flags = rand() & 0x30;
                    w->motes[slot].tex = w->tex4;
                    w->motes[slot].variant = 0;
                    w->motes[slot].blend = 1;
                    w->motes[slot].color = c_mote;
                    w->motes[slot].size = 1.5f;
                    w->motes[slot].dsize = -0.0500000007f;
                    w->motes[slot].pos = *p;
                    w->motes[slot].pos.x = w->motes[slot].pos.x + (f32)((rand() >> 4) % 400 - 0xC8) / 100.0f;
                    w->motes[slot].pos.z = w->motes[slot].pos.z + (f32)((rand() >> 4) % 400 - 0xC8) / 100.0f;
                    w->motes[slot].vel.z = 0.0f;
                    w->motes[slot].vel.x = 0.0f;
                    if (k < 70) {
                        w->motes[slot].vel.y = 1.5f + (f32)((rand() >> 4) % 280 - 0x8C) / 100.0f;
                    } else {
                        w->motes[slot].vel.y = -1.5f + (f32)((rand() >> 4) % 280 - 0x8C) / 100.0f;
                    }
                    PSMTXMultVec(m, &w->motes[slot].vel, &w->motes[slot].vel);
                }
            }
            for (k = 0; k < 4; k++) {
                slot = fx_find_free_tail(w->tails, 8);
                if (slot >= 0) {
                    s8 lf;

                    lf = ((rand() >> 4) & 7) + 0x10;
                    w->tails[slot].life_max = lf;
                    w->tails[slot].life = lf;
                    w->tails[slot].delay = 0;
                    w->tails[slot].flags = 2;
                    w->tails[slot].tex = w->tex1;
                    w->tails[slot].nseg = 0x19;
                    w->tails[slot].seed = (rand() >> 4) & 0xFF;
                    w->tails[slot].table = w->noise;
                    w->tails[slot].scale = 2.0f;
                    w->tails[slot].length = 0.800000012f;
                    w->tails[slot].dlength = 0.0f;
                    w->tails[slot].variant = 0;
                    w->tails[slot].fade = 9;
                    w->tails[slot].color_a = c_tail_a;
                    w->tails[slot].color_a.r += (rand() >> 4) & 0x3F;
                    w->tails[slot].color_a.g += (rand() >> 4) & 0x3F;
                    w->tails[slot].color_b = c_tail_b;
                    w->tails[slot].pos = *p;
                }
            }
            slot = fx_find_free_strip(w->strips, 2);
            if (slot >= 0) {
                w->strips[slot].life_max = 0x18;
                w->strips[slot].life = 0x18;
                w->strips[slot].delay = 0;
                w->strips[slot].flags = 0;
                w->strips[slot].tex = w->tex2;
                w->strips[slot].variant = 0xC;
                w->strips[slot].nseg = 0x2D;
                w->strips[slot].seed = (rand() >> 4) & 0xFF;
                w->strips[slot].table = w->noise;
                w->strips[slot].color = c_strip;
                w->strips[slot].scale_b = 3.0f;
                w->strips[slot].half = 0.400000006f;
                w->strips[slot].scale_a = 3.0f;
                w->strips[slot].pos = *p;
                if (j != 0) {
                    w->strips[slot].rot.z = -0.523598790f * w->scale;
                } else {
                    w->strips[slot].rot.z = 0.523598790f * w->scale;
                }
            }
            p++;
        }
        slot = fx_find_free_disc(w->discs, 3);
        if (slot >= 0) {
            w->discs[slot].life_max = 2;
            w->discs[slot].life = 2;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0xC0;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc1a;
            w->discs[slot].c2 = c_disc1b;
            w->discs[slot].radius = 60.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.0f;
            fn_800AD180(w->source, &w->discs[slot].pos);
            w->discs[slot].pos.y = 15.0f;
        }
        w->light.life_max = 0x1E;
        w->light.life = 0x1E;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = pts[0];
        w->shake.life_max = 0xC;
        w->shake.life = 0xC;
        w->shake.delay = 0;
        w->shake.amp = 14.0f;
        w->shake.factor = 0.5f;
        break;
    case 0x58:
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
    fx_motes_step(w->motes, ot, 160);
    fx_splines_step(w->ribbon, ot, 2);
    fx_tails_step(w->tails, ot, 8);
    fx_beams_step(w->beams, ot, 2);
    fx_strips_step(w->strips, ot, 2);
    fx_discs_step(w->discs, ot, 3);
    return w->frame == 0x24;
}
