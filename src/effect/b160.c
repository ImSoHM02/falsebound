/*
 * Effect module b160. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0x122C */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x243C */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x2AA4 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x3018 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x367C */
#include "effect/lib/common/light_step.inc"
#include "effect/lib/debris/fx_motes_step.inc" /* @text 0x3EA8 */
#include "effect/lib/bolt/fx_cbolts_step.inc" /* @text 0x4678 */
#include "effect/lib/bolt/fx_bolts_step.inc" /* @text 0x5008 */
#include "effect/lib/bolt/fx_vbolts_step.inc" /* @text 0x5A40 */
#include "effect/lib/ring/fx_rcoils_step.inc" /* @text 0x638C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x11FC) */

/*
 * The state of effect b160 (at frame 0x28 the light and six bolts attached to the model; from frame 0x5E vertical
 * bolt bursts at the second target, at 0x5E discs, motes, cylinders and rings, at 0x88 a spray of bolts, with a
 * burst, a camera shake and the light), in the slot's work area. It is an image of nothing on disc: the module
 * lays it out itself (0x35B8 bytes, cleared when the effect starts).
 */
typedef struct B160Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex[6];
    /* 0x0028 */ FxDisc discs[3];
    /* 0x00E8 */ FxRing rings[3];
    /* 0x01F0 */ FxMote motes[120];
    /* 0x1A50 */ FxBolt bolts[10];
    /* 0x1C58 */ FxCBolt cbolts[6];
    /* 0x1D18 */ FxVBolt vbolts[20];
    /* 0x2088 */ FxRCoil rcoils[4];
    /* 0x2178 */ FxCamShake shake;
    /* 0x219C */ FxBurst burst;
    /* 0x3494 */ FxLight light;
    /* 0x34B8 */ u8 noise[256];
} B160Work;

s32 _unresolved(B160Work* w, s32 cmd)
{
    static const GXColor c_light = { 0x40, 0xC0, 0xFF, 0xFF };
    static const GXColor c_cb_b = { 0x40, 0x40, 0x90, 0x38 };
    static const GXColor c_cb_a = { 0x00, 0x00, 0x80, 0x00 };
    static const GXColor c_d0a = { 0x00, 0x00, 0x00, 0x00 };
    static const GXColor c_d0b = { 0x70, 0x70, 0xC0, 0xC0 };
    static const GXColor c_d1a = { 0x40, 0x00, 0x80, 0x00 };
    static const GXColor c_d1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_mote = { 0x60, 0x80, 0xFF, 0xC0 };
    static const GXColor c_rc_a = { 0x00, 0x00, 0x00, 0x00 };
    static const GXColor c_rc_b = { 0x80, 0x80, 0xA0, 0x60 };
    static const GXColor c_ring_a = { 0x80, 0x80, 0x80, 0x10 };
    static const GXColor c_ring_b = { 0x80, 0x80, 0x80, 0xC0 };
    static const GXColor c_vb_b = { 0x40, 0x40, 0x90, 0x38 };
    static const GXColor c_vb_a = { 0x00, 0x00, 0x80, 0x00 };
    static const GXColor c_bo_b = { 0x40, 0x40, 0x90, 0x38 };
    static const GXColor c_bo_a = { 0x00, 0x00, 0x80, 0x00 };
    GfxOT* ot;
    Vec tv;
    Vec v;
    Vec sv;
    f32 d;
    f32 hgt;
    f32 hgt2;
    s32 i;
    s32 j;
    s32 tick;
    s32 slot;
    s8 dly;
    s8 lf;
    u8* np;

    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B160Work));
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
        w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2B);
        w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x26);
        w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
        w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x34);
        w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 8);
        w->tex[5] = (GameTexBuf*)asset_get_image(4, 0, 0x31);
        battle_model_set_attach_joint(w->target, 0, 0xD);
        battle_model_set_attach_joint(w->target, 1, 0xF);
        w->burst.mode = dbg_var_get(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0xE;
        w->burst.trigger[1] = 0x57;
        w->burst.kind[0] = 3;
        w->burst.kind[1] = 3;
        cam_get_eye(-1, &w->shake.eye);
        cam_get_interest(-1, &w->shake.interest);
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x28:
        w->light.life_max = 0x8C;
        w->light.life = 0x8C;
        w->light.delay = 0;
        w->light.flags = 3;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.attach = 0;
        w->light.handle = w->target;
        for (i = 0; i < 6; i++) {
            slot = fx_find_free_cbolt(w->cbolts, 6);
            if (slot >= 0) {
                w->cbolts[slot].life_max = 0x8C;
                w->cbolts[slot].life = 0x8C;
                w->cbolts[slot].delay = 0;
                w->cbolts[slot].flags = 2;
                w->cbolts[slot].chance = 0x60;
                w->cbolts[slot].npts = 8;
                w->cbolts[slot].mode = 2;
                w->cbolts[slot].width = 0.800000012f + (f32)((rand() >> 4) % 80 - 0x28) / 100.0f;
                w->cbolts[slot].color_b = c_cb_b;
                w->cbolts[slot].color_a = c_cb_a;
                w->cbolts[slot].attach_a = 1;
                w->cbolts[slot].attach_b = 0;
                w->cbolts[slot].handle = w->target;
                w->cbolts[slot].t = 0.800000012f;
            }
        }
        break;
    case 0x5E:
        fn_800AD180(w->source, &v);
        v.y = 0.0f;
        w->discs[0].life_max = 0x2C;
        w->discs[0].life = 0x2C;
        w->discs[0].delay = 0;
        w->discs[0].flags = 0xC2;
        w->discs[0].nseg = 9;
        w->discs[0].c1 = c_d0a;
        w->discs[0].c2 = c_d0b;
        w->discs[0].radius = 45.0f;
        w->discs[0].width = 0.0f;
        w->discs[0].dradius = 0.0f;
        w->discs[0].pos = v;
        w->discs[0].pos.y = w->discs[0].pos.y + 6.0f;
        slot = fx_find_free_disc(w->discs, 4);
        if (slot >= 0) {
            w->discs[slot].life_max = 1;
            w->discs[slot].life = 1;
            w->discs[slot].delay = 1;
            w->discs[slot].flags = 0xC0;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_d1a;
            w->discs[slot].c2 = c_d1b;
            w->discs[slot].radius = 100.0f;
            w->discs[slot].width = 2.5f;
            w->discs[slot].dradius = 0.0f;
            w->discs[slot].pos = v;
            w->discs[slot].pos.y = w->discs[slot].pos.y + 15.0f;
        }
        for (i = 0; i < 120; i++) {
            slot = fx_find_free_mote(w->motes, 120);
            if (slot >= 0) {
                dly = ((rand() >> 4) & 0xF) + 0x12;
                w->motes[slot].life_max = 0x26;
                w->motes[slot].life = 0x26;
                w->motes[slot].delay = dly;
                w->motes[slot].flags = rand() & 0x30;
                w->motes[slot].tex = w->tex[1];
                w->motes[slot].variant = 0;
                w->motes[slot].blend = 1;
                w->motes[slot].color = c_mote;
                w->motes[slot].size = 2.20000005f;
                w->motes[slot].dsize = -0.0599999987f;
                w->motes[slot].pos = v;
                w->motes[slot].pos.x = w->motes[slot].pos.x + (f32)((rand() >> 4) % 15 * 200 - 0x5DC) / 100.0f;
                w->motes[slot].pos.z = w->motes[slot].pos.z + (f32)((rand() >> 4) % 15 * 200 - 0x5DC) / 100.0f;
                w->motes[slot].vel.y = 4.0f + (f32)((rand() >> 4) % 600 - 0x12C) / 100.0f;
            }
        }
        for (j = 0; j < 3; j++) {
            w->rcoils[j].life_max = 0x28;
            w->rcoils[j].life = 0x28;
            w->rcoils[j].delay = 2;
            w->rcoils[j].tex = w->tex[5];
            w->rcoils[j].nseg = 6;
            w->rcoils[j].flat = 0x18;
            w->rcoils[j].radius = 7.0f + 7.0f * (f32)j;
            w->rcoils[j].y = 0.0f;
            w->rcoils[j].vy = 9.0f;
            w->rcoils[j].len = 2.0f;
            w->rcoils[j].color_a = c_rc_a;
            w->rcoils[j].color_b = c_rc_b;
            w->rcoils[j].pos = v;
            w->rcoils[j].rot.y = 3.14159274f * (f32)((rand() >> 4) % 90) / 180.0f;
        }
        for (j = 0; j < 2; j++) {
            slot = fx_find_free_ring(w->rings, 3);
            if (slot >= 0) {
                w->rings[slot].pad2 = 0x28;
                w->rings[slot].life = 0x28;
                w->rings[slot].delay = 0;
                w->rings[slot].flags = 0;
                w->rings[slot].tex = w->tex[5];
                w->rings[slot].segs = 9;
                w->rings[slot].color_a = c_ring_a;
                w->rings[slot].color_b = c_ring_b;
                w->rings[slot].inner = 20.0f;
                w->rings[slot].outer = 4.0f;
                w->rings[slot].d_inner = 0.300000012f;
                w->rings[slot].d_outer = 0.100000001f;
                w->rings[slot].du = 0.125f;
                w->rings[slot].pos = v;
                w->rings[slot].pos.y = 0.5f;
                w->rings[slot].rot.y = 0.5f * (f32)j;
                if (j != 0) {
                    w->rings[slot].drot.y = 0.00999999978f;
                } else {
                    w->rings[slot].drot.y = -0.00999999978f;
                }
            }
        }
        w->shake.life_max = 0xA;
        w->shake.life = 0xA;
        w->shake.delay = 0;
        w->shake.amp = 14.0f;
        w->shake.factor = 0.600000024f;
        break;
    case 0xB4:
        return 5;
    }
    if (w->frame >= 0x5E && w->frame < 0x88) {
        hgt = 120.0f + (f32)((rand() >> 4) % 40 * 200 - 0xFA0) / 100.0f;
        fn_800AD180(w->source, &v);
        v.y = 0.0f;
        v.x = v.x + (f32)((rand() >> 4) % 15 * 200 - 0x5DC) / 100.0f;
        v.z = v.z + (f32)((rand() >> 4) % 15 * 200 - 0x5DC) / 100.0f;
        hgt2 = 240.0f - hgt;
        for (j = 0; j < 2; j++) {
            slot = fx_find_free_vbolt(w->vbolts, 20);
            if (slot >= 0) {
                w->vbolts[slot].life_max = 4;
                w->vbolts[slot].life = 4;
                w->vbolts[slot].delay = 0;
                w->vbolts[slot].flags = 2;
                w->vbolts[slot].npts = 8;
                w->vbolts[slot].mode = 2;
                w->vbolts[slot].count = 2;
                w->vbolts[slot].width = 1.60000002f + (f32)((rand() >> 4) % 180 - 0x5A) / 100.0f;
                w->vbolts[slot].dwidth = 0.0f;
                w->vbolts[slot].amp = 0.400000006f;
                w->vbolts[slot].color_b = c_vb_b;
                w->vbolts[slot].color_a = c_vb_a;
                w->vbolts[slot].pos = v;
                if (j == 0) {
                    w->vbolts[slot].height = hgt;
                } else {
                    w->vbolts[slot].height = hgt2;
                    w->vbolts[slot].pos.y = hgt;
                }
            }
        }
    }
    if (w->frame == 0x88) {
        fn_800AD180(w->source, &v);
        v.y = 15.0f;
        for (j = 0; j < 10; j++) {
            slot = fx_find_free_bolt(w->bolts, 10);
            if (slot >= 0) {
                dly = (rand() >> 4) & 0xF;
                lf = ((rand() >> 4) & 0xF) + 8;
                w->bolts[slot].life_max = lf;
                w->bolts[slot].life = lf;
                w->bolts[slot].delay = dly;
                w->bolts[slot].flags = 6;
                w->bolts[slot].npts = 6;
                w->bolts[slot].mode = 3;
                w->bolts[slot].width = 0.699999988f + (f32)((rand() >> 4) % 120 - 0x3C) / 100.0f;
                w->bolts[slot].color_b = c_bo_b;
                w->bolts[slot].color_a = c_bo_a;
                w->bolts[slot].start = v;
                w->bolts[slot].start.x = w->bolts[slot].start.x + (f32)((rand() >> 4) % 8 * 200 - 0x320) / 100.0f;
                w->bolts[slot].start.y = w->bolts[slot].start.y + (f32)((rand() >> 4) % 5 * 200 - 0x1F4) / 100.0f;
                w->bolts[slot].start.z = w->bolts[slot].start.z + (f32)((rand() >> 4) % 8 * 200 - 0x320) / 100.0f;
                w->bolts[slot].end = w->bolts[slot].start;
                w->bolts[slot].end.x = w->bolts[slot].end.x + (f32)((rand() >> 4) % 20 * 200 - 0x7D0) / 100.0f;
                w->bolts[slot].end.y = w->bolts[slot].end.y + (f32)((rand() >> 4) % 20 * 200 - 0x7D0) / 100.0f;
                w->bolts[slot].end.z = w->bolts[slot].end.z + (f32)((rand() >> 4) % 20 * 200 - 0x7D0) / 100.0f;
            }
        }
    }
    fx_light_step(&w->light);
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
            cam_set_eye(-1, &w->shake.eye);
            cam_set_interest(-1, &w->shake.interest);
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
            cam_set_eye(-1, &sv);
            sv = w->shake.interest;
            sv.y += d;
            cam_set_interest(-1, &sv);
        }
    }
    fx_discs_step(w->discs, ot, 3);
    fx_rings_step(w->rings, ot, 3);
    fx_cbolts_step(w->cbolts, ot, 6);
    fx_bolts_step(w->bolts, ot, 10);
    fx_vbolts_step(w->vbolts, ot, 20);
    fx_motes_step(w->motes, ot, 120);
    fx_rcoils_step(w->rcoils, ot, 4);
    if (w->frame >= 0x5E && w->frame < 0x86) {
        return 3;
    }
    return 0;
}
