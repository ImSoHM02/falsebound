/*
 * Effect module z098. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

/*
 * The colour statics of _unresolved stay const here although the retail spawn blocks load each colour right after
 * the store before it (writable statics): the accepted `#pragma section data_type ".rodata" ".rodata"` would also
 * move the kite switch's jump table, which the original keeps in .data, into .rodata (docs/effect-lib.md,
 * "b143, b131, z098 lane").
 */
#include "effect/lib/pool_head_a.inc"
#include "effect/lib/common/light_step_c.inc"

#include "effect/lib/debris/fx_kites_step.inc" /* @text 0x1208 */
#include "effect/lib/ring/fx_twists_step.inc" /* @text 0x180C */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x1EEC */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x2718 */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x2C90 */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x32AC */
#include "effect/lib/debris/fx_halos_step.inc" /* @text 0x3AA8 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x11D8) */

/*
 * The state of effect z098 (the model turns towards the second target between frames 4 and 0x24 and back from 0x3C
 * to 0x5C; four twisted bands along the line to it at frame 0x2A; at frame 0x30 discs, kites, tails, debris and
 * halos at the second target, with a light), in the slot's work area. It is an image of nothing on disc: the
 * module lays it out itself (0x2FE0 bytes, cleared when the effect starts).
 */
typedef struct Z098Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex[3];
    /* 0x001C */ FxDebris debris[150];
    /* 0x1E94 */ FxDisc discs[3];
    /* 0x1F54 */ FxBeam beam;
    /* 0x1F98 */ FxTail tails[4];
    /* 0x2078 */ FxHalo halos[50];
    /* 0x26B8 */ FxTwist twists[16];
    /* 0x2B38 */ u8 pad2B38[0x2CF4 - 0x2B38]; /* never used by the code */
    /* 0x2CF4 */ FxKite kites[9];
    /* 0x2EA4 */ f32 ang_a;    /* the model's turn about Y at the start */
    /* 0x2EA8 */ f32 ang_b;    /* the turn that faces the second target */
    /* 0x2EAC */ f32 ang_step; /* (ang_b - ang_a) / 32 */
    /* 0x2EB0 */ Vec tpos;     /* position of the second target */
    /* 0x2EBC */ FxLight light;
    /* 0x2EE0 */ u8 noise[256];
} Z098Work;

s32 _unresolved(Z098Work* w, s32 cmd)
{
    static const GXColor c_tw_b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_tw_a = { 0x80, 0x00, 0x00, 0x00 };
    static const GXColor c_d0a = { 0x80, 0x00, 0x00, 0x20 };
    static const GXColor c_d0b = { 0xC0, 0xC0, 0xC0, 0x80 };
    static const GXColor c_d1a = { 0x80, 0x00, 0x00, 0x20 };
    static const GXColor c_d1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_d2a = { 0x00, 0x00, 0x00, 0x00 };
    static const GXColor c_d2b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_k0a = { 0xC0, 0xA0, 0xA0, 0xC0 };
    static const GXColor c_k0b = { 0xC0, 0x00, 0x20, 0x00 };
    static const GXColor c_k1a = { 0xC0, 0xA0, 0xA0, 0xC0 };
    static const GXColor c_k1b = { 0xC0, 0x00, 0x20, 0x00 };
    static const GXColor c_tail_a = { 0xC0, 0x30, 0x10, 0x90 };
    static const GXColor c_tail_b = { 0xC0, 0x30, 0x10, 0x60 };
    static const GXColor c_debris = { 0xC0, 0x30, 0x10, 0x80 };
    static const GXColor c_light = { 0xFF, 0x60, 0x80, 0xFF };
    GfxOT* ot;
    Vec b;
    Vec a;
    Vec tv;
    Vec v;
    GXColor col;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;
    s32 i;
    s32 j;
    s32 slot;
    u8* np;

    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(Z098Work));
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
        battle_model_set_attach_joint(w->target, 0, 0x5A);
        battle_model_set_attach_joint(w->target, 1, 0x5C);
        battle_model_get_rot(w->target, &tv);
        w->ang_a = tv.y;
        battle_model_center(w->target, &a);
        battle_model_center(w->source, &b);
        dx = b.x - a.x;
        dz = b.z - a.z;
        len = fx_sqrtf(dx * dx + dz * dz);
        a.x = fx_atan2(len, 0.0f);
        a.y = fx_atan2(dx, dz);
        a.z = 0.0f;
        w->ang_b = a.y;
        if (w->ang_b < -1.5707964f) {
            w->ang_b += 6.28318548f;
        }
        w->ang_step = (w->ang_b - w->ang_a) / 32.0f;
        w->tpos = b;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x2A:
        battle_model_center(w->target, &a);
        fn_800AD180(w->source, &b);
        i = 0;
        a.y += 2.0f;
        dx = 0.01f * (b.x - a.x);
        b.y = a.y;
        dz = 0.01f * (b.z - a.z);
        dy = 0.01f * (b.y - a.y);
        for (; i < 4; i++) {
            slot = fx_find_free_twist(w->twists, 16);
            if (slot >= 0) {
                w->twists[slot].pad2 = 4;
                w->twists[slot].life = 4;
                w->twists[slot].delay = i;
                w->twists[slot].flags = 3;
                w->twists[slot].color_b = c_tw_b;
                w->twists[slot].color_a = c_tw_a;
                w->twists[slot].blend = 1;
                w->twists[slot].n = 0x12;
                w->twists[slot].tex = 0x2B;
                w->twists[slot].twist = 0.0f;
                w->twists[slot].rx = 25.0f;
                w->twists[slot].ry = 14.0f;
                w->twists[slot].drx = w->twists[slot].dry = 0.0f;
                w->twists[slot].phase = w->twists[slot].dphase = 0.0f;
                w->twists[slot].len = 2.0f;
                w->twists[slot].pos = a;
                w->twists[slot].pos.x = w->twists[slot].pos.x + dx * (f32)i;
                w->twists[slot].pos.y = w->twists[slot].pos.y + dy * (f32)i;
                w->twists[slot].pos.z = w->twists[slot].pos.z + dz * (f32)i;
                len = fx_sqrtf(dx * dx + dz * dz);
                w->twists[slot].rot.x = fx_atan2(len, dy);
                w->twists[slot].rot.y = fx_atan2(dx, dz);
                w->twists[slot].rot.z = 0.0f;
            }
        }
        break;
    case 0x30:
        battle_model_center(w->source, &v);
        slot = fx_find_free_disc(w->discs, 3);
        if (slot >= 0) {
            w->discs[slot].life_max = 0x12;
            w->discs[slot].life = 0x12;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0x84;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_d0a;
            w->discs[slot].c2 = c_d0b;
            w->discs[slot].radius = 3.0f;
            w->discs[slot].width = 4.0f;
            w->discs[slot].dradius = 3.5f;
            w->discs[slot].pos = v;
        }
        slot = fx_find_free_disc(w->discs, 3);
        if (slot >= 0) {
            w->discs[slot].life_max = 0x24;
            w->discs[slot].life = 0x24;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0x84;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_d1a;
            w->discs[slot].c2 = c_d1b;
            w->discs[slot].radius = 1.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.600000024f;
            w->discs[slot].pos = v;
        }
        slot = fx_find_free_disc(w->discs, 3);
        if (slot >= 0) {
            w->discs[slot].life_max = 2;
            w->discs[slot].life = 2;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0xC0;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_d2a;
            w->discs[slot].c2 = c_d2b;
            w->discs[slot].radius = 80.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.0f;
            w->discs[slot].pos = v;
        }
        slot = fx_find_free_kite(w->kites, 9);
        w->kites[slot].life_max = 0x1A;
        w->kites[slot].life = 0x1A;
        w->kites[slot].delay = 0;
        w->kites[slot].flags = 0xC3;
        w->kites[slot].flat = 0x16;
        w->kites[slot].color_a = c_k0a;
        w->kites[slot].color_b = c_k0b;
        w->kites[slot].size_b = 0.800000012f;
        w->kites[slot].size_a = 5.0f;
        w->kites[slot].ang = 0.0f;
        w->kites[slot].dsize_a = 5.0f;
        w->kites[slot].dang = 0.0f;
        w->kites[slot].pos = v;
        for (i = 0; i < 8; i++) {
            slot = fx_find_free_kite(w->kites, 9);
            if (slot >= 0) {
                w->kites[slot].life_max = 0x14;
                w->kites[slot].life = 0x14;
                w->kites[slot].delay = 0;
                w->kites[slot].flags = 0x81;
                w->kites[slot].flat = 0x10;
                w->kites[slot].color_a = c_k1a;
                w->kites[slot].color_b = c_k1b;
                w->kites[slot].ang = -30.0f + 22.5f * (f32)i;
                w->kites[slot].pos = v;
                w->kites[slot].size_b = 0.600000024f;
                w->kites[slot].dang = -3.0f;
                switch (i) {
                case 0:
                    w->kites[slot].size_a = 10.0f;
                    w->kites[slot].dsize_a = 2.5999999f;
                    break;
                case 1:
                case 3:
                case 5:
                case 7:
                    w->kites[slot].size_a = 4.0f;
                    w->kites[slot].dsize_a = 1.39999998f;
                    break;
                case 2:
                case 6:
                    w->kites[slot].size_a = 6.0f;
                    w->kites[slot].dsize_a = 1.79999995f;
                    break;
                case 4:
                    w->kites[slot].size_a = 8.0f;
                    w->kites[slot].dsize_a = 2.0f;
                    break;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            slot = fx_find_free_tail(w->tails, 4);
            if (slot >= 0) {
                w->tails[slot].life_max = 0x1C;
                w->tails[slot].life = 0x1C;
                w->tails[slot].delay = i;
                w->tails[slot].flags = 2;
                w->tails[slot].tex = w->tex[1];
                w->tails[slot].variant = 0;
                w->tails[slot].nseg = 0x23;
                w->tails[slot].seed = (rand() >> 4) & 0xFF;
                w->tails[slot].table = w->noise;
                w->tails[slot].scale = 1.60000002f;
                w->tails[slot].length = 0.800000012f;
                w->tails[slot].dlength = 0.0f;
                w->tails[slot].fade = 0x12;
                w->tails[slot].color_a = c_tail_a;
                w->tails[slot].color_b = c_tail_b;
                w->tails[slot].pos = v;
            }
        }
        for (j = 0; j < 150; j++) {
            slot = fx_find_free_debris(w->debris, 150);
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
                w->debris[slot].size = 1.5f + (f32)((rand() >> 4) % 180 - 0x5A) / 100.0f;
                w->debris[slot].dsize = -0.0299999993f;
                w->debris[slot].accel = -0.0399999991f;
                w->debris[slot].pos = v;
                w->debris[slot].vel.x = (f32)((rand() >> 4) % 280 - 0x8C) / 100.0f;
                w->debris[slot].vel.y = 0.600000024f + (f32)((rand() >> 4) % 250 - 0x7D) / 100.0f;
                w->debris[slot].vel.z = (f32)((rand() >> 4) % 280 - 0x8C) / 100.0f;
            }
        }
        w->light.life_max = 0x1E;
        w->light.life = 0x1E;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = v;
        break;
    case 0x76:
        a.y = w->ang_a;
        a.z = 0.0f;
        a.x = 0.0f;
        battle_model_set_rot(w->target, &a);
        return 5;
    }
    if (w->frame >= 4 && w->frame <= 0x24) {
        a.z = 0.0f;
        a.x = 0.0f;
        a.y = w->ang_a + w->ang_step * (f32)(w->frame - 4);
        battle_model_set_rot(w->target, &a);
    }
    if (w->frame >= 0x3C && w->frame <= 0x5C) {
        a.z = 0.0f;
        a.x = 0.0f;
        a.y = w->ang_b - w->ang_step * (f32)(w->frame - 0x3C);
        battle_model_set_rot(w->target, &a);
    }
    if (w->frame >= 0x30 && w->frame < 0x44) {
        for (i = 0; i < 2; i++) {
            slot = fx_find_free_halo(w->halos, 50);
            if (slot >= 0) {
                w->halos[slot].life_max = 0x14;
                w->halos[slot].life = 0x14;
                w->halos[slot].delay = 0;
                if (i & 1) {
                    w->halos[slot].flags = 1;
                } else {
                    w->halos[slot].flags = 4;
                }
                w->halos[slot].flags = w->halos[slot].flags | 0x80;
                w->halos[slot].r = 3.0f;
                w->halos[slot].dr = 1.0f;
                w->halos[slot].ang = 0.0f;
                w->halos[slot].dang = (f32)((rand() >> 4) % 150 - 0x4B) / 100.0f;
                w->halos[slot].pos = w->tpos;
                w->halos[slot].pos.x = w->halos[slot].pos.x + (f32)((rand() >> 4) % 6 * 200 - 0x258) / 100.0f;
                w->halos[slot].pos.y = w->halos[slot].pos.y + (f32)((rand() >> 4) % 6 * 200 - 0x258) / 100.0f;
                w->halos[slot].pos.z = w->halos[slot].pos.z + (f32)((rand() >> 4) % 6 * 200 - 0x258) / 100.0f;
            }
        }
    }
    fx_light_step_c(&w->light, &col);
    fx_discs_step(w->discs, ot, 3);
    fx_halos_step(w->halos, ot, 50);
    fx_twists_step(w->twists, ot, 16);
    fx_debris_step(w->debris, ot, 150);
    fx_beams_step(&w->beam, ot, 1);
    fx_tails_step(w->tails, ot, 4);
    fx_kites_step(w->kites, ot, 9);
    return w->frame == 0x30;
}
