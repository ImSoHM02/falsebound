/*
 * Effect module b161. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxrkt.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x102C */
#include "effect/lib/debris/fx_kites_step.inc" /* @text 0x1858 */
#include "effect/lib/rkt/fx_rkt_hprisms_step.inc" /* @text 0x1E5C */
#include "effect/lib/rkt/fx_rkt_rings_step.inc" /* @text 0x2518 */
#include "effect/lib/rkt/fx_rkt_beams_step.inc" /* @text 0x2BB4 */
#include "effect/lib/beam/fx_beams2_step.inc" /* @text 0x3110 */
#include "effect/lib/ring/fx_loops_step.inc" /* @text 0x3730 */
#include "effect/lib/ring/fx_rings_step.inc" /* uncalled library body: its uv templates sit here in the pool */
#include "effect/lib/prim/fx_screenglow_step.inc" /* @text 0x3BD8 */
#include "effect/lib/prim/fx_blur_step.inc" /* @text 0x4234 */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xFFC) */

/*
 * The state of effect b161 (the first target turns to face the second, a hundred homing prisms fly into its
 * attachment point 0, rings close in on it, two dozen still beams and eighteen beams at the second target, with a
 * screen glow, a zoom blur of the second target, two discs, a kite, an elliptic loop and a long camera shake), in
 * the slot's work area. It is an image of nothing on disc: the module lays it out itself (0x1DD8 bytes, cleared
 * when the effect starts).
 */
typedef struct B161Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;   /* -1 or 1: the side the first target faces */
    /* 0x0010 */ GameTexBuf* tex[3];
    /* 0x001C */ u8 pad1c[0xC];
    /* 0x0028 */ FxScreenGlow glow;
    /* 0x0048 */ FxDisc discs[3];
    /* 0x0108 */ FxKite kites[3];
    /* 0x0198 */ FxRktPrism prisms[100];
    /* 0x0FA8 */ FxRktRing rings[8];
    /* 0x1188 */ FxRktBeam beams[24];
    /* 0x1728 */ FxBeam beams2[18];
    /* 0x1BF0 */ FxLoop loops[2];
    /* 0x1C90 */ FxBlur blur;
    /* 0x1CA4 */ u8 pad1ca4[4];
    /* 0x1CA8 */ f32 ang0;    /* the first target's turn (y) at the start */
    /* 0x1CAC */ f32 ang1;    /* its turn towards the second target */
    /* 0x1CB0 */ f32 dang;    /* (ang1 - ang0) / 40 per frame */
    /* 0x1CB4 */ FxCamShake shake;
    /* 0x1CD8 */ u8 noise[256];
} B161Work;


static inline s16 fx_find_free_rkt_prism(FxRktPrism* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

static inline s16 fx_find_free_rkt_ring(FxRktRing* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

static inline s16 fx_find_free_rkt_beam(FxRktBeam* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

/* The work area of the last start (written, never read; in .bss, so it is defined before the pragma below). */
static B161Work* fx_b161_last;

/*
 * Initialised statics go to .rodata, as writable objects: the colour tables of _unresolved are not const (a const
 * static's load would be moved above the field stores before it; the retail spawn blocks keep it behind them), yet
 * they sit in .rodata with the literal pool (docs/effect-lib.md, "Writable colour statics"). The pragma also sends
 * uninitialised statics to .rodata, which is why it comes after fx_b161_last. MWCC only.
 */
#ifdef __MWERKS__
#pragma section data_type ".rodata" ".rodata"
#endif

s32 _unresolved(void* arg, s32 cmd)
{
    static GXColor c_disc1_a = { 0x00, 0x00, 0xC0, 0x80 };
    static GXColor c_disc1_b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_kite_a = { 0xA0, 0xA0, 0xC0, 0xC0 };
    static GXColor c_kite_b = { 0x00, 0x00, 0xC0, 0x20 };
    static GXColor c_disc0_a = { 0x00, 0x00, 0xC0, 0x00 };
    static GXColor c_disc0_b = { 0xC0, 0xC0, 0xC0, 0x60 };
    static GXColor c_loop_b = { 0x80, 0x80, 0x80, 0x20 };
    static GXColor c_loop_a = { 0x00, 0x00, 0xC0, 0x00 };
    static GXColor c_glow1 = { 0x80, 0x80, 0x80, 0x80 };
    static GXColor c_glow2 = { 0x80, 0x80, 0x80, 0x50 };
    static GXColor c_blur = { 0x00, 0x00, 0x00, 0x80 };
    static GXColor c_prism1 = { 0x80, 0x80, 0x80, 0x40 };
    static GXColor c_prism_b = { 0x00, 0x00, 0x80, 0x00 };
    static GXColor c_prism_r = { 0x80, 0x00, 0x00, 0x00 };
    static GXColor c_prism_g = { 0x00, 0x80, 0x00, 0x00 };
    static GXColor c_ring_a = { 0x20, 0x20, 0xC0, 0x00 };
    static GXColor c_ring_b = { 0x80, 0x80, 0x80, 0x40 };
    static GXColor c_beam0 = { 0x00, 0x00, 0x80, 0x00 };
    static GXColor c_beam1 = { 0x60, 0x60, 0x80, 0x30 };
    static GXColor c_beam2_0 = { 0x00, 0x00, 0x00, 0x00 };
    static GXColor c_beam2_1 = { 0x00, 0x00, 0x00, 0x80 };
    B161Work* w = arg;
    GfxOT* ot;
    Vec p2;
    Vec p0;
    Vec p1;
    Vec tv;
    Vec gp;
    Vec aim;
    Vec sv;
    Vec d;
    f32 h;
    f32 amp;
    int i;
    s32 k;
    s32 tick;
    s32 slot;
    u8* np;

    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(arg, 0, sizeof(B161Work));
        w->target = effect_get_arg_c();
        w->source = effect_get_arg_b();
        battle_model_center(w->target, &tv);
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
        w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
        w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 8);
        w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x2F);
        battle_model_set_attach_joint(w->target, 0, 0x54);
        battle_model_set_attach_joint(w->target, 1, 0x55);
        battle_model_set_attach_joint(w->target, 2, 0x52);
        cam_get_eye(-1, &w->shake.eye);
        cam_get_interest(-1, &w->shake.interest);
        battle_model_get_rot(w->target, &tv);
        w->ang0 = tv.y;
        battle_model_center(w->target, &p1);
        battle_model_front_point(w->source, &p0);
        d.x = p0.x - p1.x;
        d.z = p0.z - p1.z;
        d.y = 0.0f;
        h = fx_sqrtf(d.x * d.x + d.z * d.z);
        p1.x = fx_atan2(h, d.y);
        p1.y = fx_atan2(d.x, d.z);
        p1.z = 0.0f;
        w->ang1 = p1.y;
        if (w->ang1 < -1.57079637f) {
            w->ang1 += 6.28318548f;
        }
        w->dang = (w->ang1 - w->ang0) / 40.0f;
        fx_b161_last = w;
        return 0;
    }
    w->frame++;
    battle_model_attach_pos(w->target, 0, &p0);
    battle_model_attach_pos(w->target, 1, &p1);
    battle_model_attach_pos(w->target, 2, &p2);
    d.x = p0.x - (p2.x + 0.5f * (p1.x - p2.x));
    d.y = p0.y - (p2.y + 0.5f * (p1.y - p2.y));
    d.z = p0.z - (p2.z + 0.5f * (p1.z - p2.z));
    h = fx_sqrtf(d.x * d.x + d.z * d.z);
    aim.x = fx_atan2(h, d.y);
    aim.y = fx_atan2(d.x, d.z);
    aim.z = 0.0f;
    switch (w->frame) {
    case 1:
        w->discs[1].life_max = 0xE;
        w->discs[1].life = 0xE;
        w->discs[1].delay = 0;
        w->discs[1].flags = 0x84;
        w->discs[1].nseg = 9;
        w->discs[1].c1 = c_disc1_a;
        w->discs[1].c2 = c_disc1_b;
        w->discs[1].radius = 10.0f;
        w->discs[1].width = 5.0f;
        w->discs[1].dradius = 6.0f;
        w->discs[1].pos = p0;
        slot = fx_find_free_kite(w->kites, 3);
        if (slot >= 0) {
            /* the original fills entry 1 whichever entry is free */
            w->kites[1].life_max = 0xE;
            w->kites[1].life = 0xE;
            w->kites[1].delay = 0;
            w->kites[1].flags = 0x83;
            w->kites[1].flat = 0xB;
            w->kites[1].color_a = c_kite_a;
            w->kites[1].color_b = c_kite_b;
            w->kites[1].size_b = 3.0f;
            w->kites[1].size_a = 20.0f;
            w->kites[1].ang = 0.0f;
            w->kites[1].dsize_a = 18.0f;
            w->kites[1].dang = 0.0f;
            w->kites[1].pos = p0;
        }
        break;
    case 6:
        w->discs[0].life_max = 0xA0;
        w->discs[0].life = 0xA0;
        w->discs[0].delay = 0;
        w->discs[0].flags = 0x84;
        w->discs[0].nseg = 9;
        w->discs[0].c1 = c_disc0_a;
        w->discs[0].c2 = c_disc0_b;
        w->discs[0].radius = 30.0f;
        w->discs[0].width = 0.0f;
        w->discs[0].dradius = 0.0f;
        w->discs[0].pos = p0;
        break;
    case 0x14:
        w->shake.life_max = 0x8C;
        w->shake.life = 0x8C;
        w->shake.delay = 0;
        w->shake.amp = 0.300000012f;
        w->shake.factor = 0.0f;
        break;
    case 0x64:
        w->loops[0].life_max = 0x20;
        w->loops[0].life = 0x20;
        w->loops[0].delay = 0;
        w->loops[0].flags = 1;
        w->loops[0].color_b = c_loop_b;
        w->loops[0].color_a = c_loop_a;
        w->loops[0].nseg = 9;
        w->loops[0].rx = 15.0f;
        w->loops[0].ry = 0.0f;
        w->loops[0].drx = 5.0f;
        w->loops[0].dry = 0.0f;
        w->loops[0].pos = p0;
        break;
    case 0x68:
        battle_model_center(w->source, &gp);
        w->glow.life_max = 0x3C;
        w->glow.life = 0x3C;
        w->glow.delay = 0;
        w->glow.flags = 1;
        w->glow.color1 = c_glow1;
        w->glow.color2 = c_glow2;
        w->glow.inset = 0.00999999978f;
        w->glow.blend = 1;
        w->glow.pos = gp;
        w->blur.life_max = 0x40;
        w->blur.life = 0x40;
        w->blur.delay = 0;
        w->blur.flags = 2;
        w->blur.color = c_blur;
        w->blur.step = 0.00999999978f;
        w->blur.count = 1;
        w->blur.blend = 0;
        w->blur.handle = w->source;
        break;
    case 0xC3:
        p1.y = w->ang0;
        p1.z = 0.0f;
        p1.x = 0.0f;
        battle_model_set_rot(w->target, &p1);
        return 5;
    }
    if (w->frame >= 0xA && w->frame <= 0x32) {
        p1.z = 0.0f;
        p1.x = 0.0f;
        p1.y = w->ang0 + w->dang * (f32)(w->frame - 0xA);
        battle_model_set_rot(w->target, &p1);
    }
    if (w->frame >= 0x9B && w->frame <= 0xC3) {
        p1.z = 0.0f;
        p1.x = 0.0f;
        p1.y = w->ang1 - w->dang * (f32)(w->frame - 0x9B);
        battle_model_set_rot(w->target, &p1);
    }
    w->discs[0].pos = p0;
    w->discs[1].pos = p0;
    w->kites[1].pos = p0;
    w->loops[0].pos = p0;
    w->loops[0].rot = aim;
    if (w->frame >= 0x14 && w->frame <= 0x2F) {
        for (k = 0; k < 10; k++) {
            slot = fx_find_free_rkt_prism(w->prisms, 100);
            if (slot >= 0) {
                s32 lf = ((rand() >> 4) & 3) + 5;

                w->prisms[slot].life = w->prisms[slot].life_max = lf;
                w->prisms[slot].delay = 0;
                w->prisms[slot].flags = 0x41;
                w->prisms[slot].target = w->target;
                w->prisms[slot].joint = 0;
                w->prisms[slot].half = 6.0f + (f32)(((rand() >> 4) % 3) * 200 - 300) / 100.0f;
                w->prisms[slot].c1 = c_prism1;
                switch (k & 3) {
                case 0:
                case 3:
                    w->prisms[slot].c2 = c_prism_b;
                    break;
                case 1:
                    w->prisms[slot].c2 = c_prism_r;
                    break;
                case 2:
                    w->prisms[slot].c2 = c_prism_g;
                    break;
                }
                w->prisms[slot].head.z = 60.0f * w->scale;
                w->prisms[slot].head.x = (f32)(((rand() >> 4) % 180) * 200 - 18000) / 100.0f;
                w->prisms[slot].head.y = 60.0f + (f32)(((rand() >> 4) % 140) * 200 - 14000) / 100.0f;
            }
        }
        if (!(w->frame & 3)) {
            slot = fx_find_free_rkt_ring(w->rings, 8);
            if (slot >= 0) {
                w->rings[slot].life_max = 8;
                w->rings[slot].life = 8;
                w->rings[slot].delay = 0;
                w->rings[slot].flags = 0xC3;
                w->rings[slot].tex = w->tex[1];
                w->rings[slot].segs = 9;
                w->rings[slot].color_a = c_ring_a;
                w->rings[slot].color_b = c_ring_b;
                w->rings[slot].inner = 340.0f;
                w->rings[slot].outer = 240.0f;
                w->rings[slot].d_outer = -30.0f;
                w->rings[slot].d_inner = -30.0f;
                w->rings[slot].du = 1.0f;
                w->rings[slot].target = w->target;
                w->rings[slot].joint = 1;
            }
        }
    }
    if (w->blur.life < 0x20) {
        w->blur.color.a -= 4;
    }
    if (w->frame >= 0x5C && w->frame <= 0x8C) {
        slot = fx_find_free_rkt_beam(w->beams, 24);
        if (slot >= 0) {
            w->beams[slot].life_max = 0x18;
            w->beams[slot].life = 0x18;
            w->beams[slot].delay = 0;
            w->beams[slot].flags = 1;
            w->beams[slot].c0 = c_beam0;
            w->beams[slot].c1 = c_beam1;
            w->beams[slot].nseg = 0x19;
            w->beams[slot].seed = (rand() >> 4) & 0xFF;
            w->beams[slot].table = w->noise;
            w->beams[slot].half = 2.0f;
            w->beams[slot].scale = 40.0f;
            w->beams[slot].zscale = 1.0f;
            w->beams[slot].xzscale = 1.0f;
        }
    }
    for (i = 0; i < 24; i++) {
        w->beams[i].pos = p0;
        w->beams[i].rot = aim;
    }
    if (w->frame >= 0x68 && w->frame <= 0x90) {
        slot = fx_find_free_beam(w->beams2, 18);
        if (slot >= 0) {
            w->beams2[slot].life_max = 0x12;
            w->beams2[slot].life = 0x12;
            w->beams2[slot].delay = 0;
            w->beams2[slot].flags = 0x86;
            w->beams2[slot].c0 = c_beam2_0;
            w->beams2[slot].c1 = c_beam2_1;
            w->beams2[slot].nseg = 0xC;
            w->beams2[slot].seed = (rand() >> 4) & 0xFF;
            w->beams2[slot].table = w->noise;
            w->beams2[slot].half = 0.200000003f;
            w->beams2[slot].scale = 4.0f;
            battle_model_center(w->source, &w->beams2[slot].pos);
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
            cam_set_eye(-1, &w->shake.eye);
            cam_set_interest(-1, &w->shake.interest);
        } else {
            if (((w->shake.life_max - w->shake.life) & 1) != 0) {
                if (w->shake.factor != 0.0f) {
                    w->shake.amp = w->shake.amp * w->shake.factor;
                }
                amp = -w->shake.amp;
            } else {
                amp = w->shake.amp;
            }
            sv = w->shake.eye;
            sv.y += amp;
            cam_set_eye(-1, &sv);
            sv = w->shake.interest;
            sv.y += amp;
            cam_set_interest(-1, &sv);
        }
    }
    fx_discs_step(w->discs, ot, 3);
    fx_kites_step(w->kites, ot, 3);
    fx_loops_step(w->loops, ot, 2);
    fx_rkt_rings_step(w->rings, ot, 8);
    fx_rkt_hprisms_step(w->prisms, ot, 100);
    fx_rkt_beams_step(w->beams, ot, 24);
    fx_beams2_step(w->beams2, ot, 18);
    fx_screenglow_step(&w->glow, ot, 1);
    fx_blur_step(&w->blur, ot, 1);
    if (w->frame >= 0x68 && w->frame < 0x98) {
        return 3;
    }
    return 0;
}
