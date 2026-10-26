/*
 * Effect module b155. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xF28 */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x2138 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x27A0 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x2D14 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x3378 */

#include "effect/lib/common/light_step.inc"
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x3BA4 */
#include "effect/lib/bolt/fx_bolts_step.inc" /* @text 0x41C0 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xEF8) */

/*
 * The state of effect b155 (discs, lightning bolts and a burst of debris and sprites round the target
 * model, with a light), in the slot's work area. It is an image of nothing on disc: the module lays it
 * out itself (0x37F0 bytes, cleared when the effect starts).
 */
typedef struct B155Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex[3];
    /* 0x001C */ FxDisc discs[25];
    /* 0x065C */ FxRing rings[3];
    /* 0x0764 */ FxDebris debris[80];
    /* 0x17A4 */ FxBolt bolts[60];
    /* 0x23D4 */ FxBurst burst;
    /* 0x36CC */ FxLight light;
    /* 0x36F0 */ u8 noise[256];
} B155Work;

s32 _unresolved(B155Work* w, s32 cmd)
{
    static const GXColor c_light = { 0x40, 0xC0, 0xFF, 0xFF };
    static const GXColor c_disc0a = { 0x00, 0x00, 0x00, 0x00 };
    static const GXColor c_disc0b = { 0x70, 0x70, 0xFF, 0xFF };
    static const GXColor c_debris = { 0x40, 0x60, 0xC0, 0x80 };
    static const GXColor c_bolt1b = { 0x40, 0x40, 0x90, 0x38 };
    static const GXColor c_bolt1a = { 0x00, 0x00, 0x80, 0x00 };
    static const GXColor c_disc1a = { 0x00, 0x00, 0x00, 0x00 };
    static const GXColor c_disc1b = { 0x70, 0x70, 0xFF, 0xA0 };
    static const GXColor c_bolt2b = { 0x40, 0x40, 0x90, 0x38 };
    static const GXColor c_bolt2a = { 0x00, 0x00, 0x80, 0x00 };
    static const GXColor c_bolt3b = { 0x40, 0x40, 0x90, 0x38 };
    static const GXColor c_bolt3a = { 0x00, 0x00, 0x80, 0x00 };
    GfxOT* ot;
    Vec rv;
    Vec v;
    s32 i;
    s32 g;
    s32 slot;
    u8* np;

    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B155Work));
        w->target = effect_get_arg_c();
        w->source = effect_get_arg_b();
        battle_model_center(w->target, &rv);
        if (rv.z >= 0.0f) {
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
        battle_model_set_attach_joint(w->target, 0, 0x2C);
        w->burst.mode = dbg_var_get(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0x19;
        w->burst.trigger[1] = 0x29;
        w->burst.kind[0] = 1;
        w->burst.kind[1] = 0;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0xC:
        w->light.life_max = 0x4C;
        w->light.life = 0x4C;
        w->light.delay = 0;
        w->light.flags = 3;
        w->light.ref_br = 0.99f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.attach = 0;
        w->light.handle = w->target;
        break;
    case 0x2A:
        fn_800AD180(w->source, &v);
        v.y = 10.0f;
        slot = fx_find_free_disc(w->discs, 0x19);
        w->discs[slot].life_max = 0x19;
        w->discs[slot].life = 0x19;
        w->discs[slot].delay = 0;
        w->discs[slot].flags = 0xC2;
        w->discs[slot].nseg = 9;
        w->discs[slot].c1 = c_disc0a;
        w->discs[slot].c2 = c_disc0b;
        w->discs[slot].radius = 25.0f;
        w->discs[slot].width = 0.0f;
        w->discs[slot].dradius = 0.0f;
        w->discs[slot].pos = v;
        for (g = 0; g < 0x50; g++) {
            slot = fx_find_free_debris(w->debris, 0x50);
            if (slot >= 0) {
                {
                    u8 lf;

                    lf = ((rand() >> 4) & 7) + 0x10;
                    w->debris[slot].life_max = lf;
                    w->debris[slot].life = lf;
                }
                w->debris[slot].delay = 0;
                w->debris[slot].flags = 0x41;
                w->debris[slot].tex = w->tex[1];
                w->debris[slot].variant = 0;
                w->debris[slot].blend = 1;
                w->debris[slot].color = c_debris;
                w->debris[slot].size = 1.5f;
                w->debris[slot].dsize = -0.03f;
                w->debris[slot].accel = 0.0f;
                w->debris[slot].pos = v;
                w->debris[slot].vel.x = (f32)((rand() >> 4) % 320 - 160) / 100.0f;
                w->debris[slot].vel.y = (f32)((rand() >> 4) % 320 - 160) / 100.0f;
                w->debris[slot].vel.z = (f32)((rand() >> 4) % 320 - 160) / 100.0f;
            }
        }
        break;
    case 0x64:
        return 5;
    }
    if (w->frame >= 0xC && w->frame < 0x58) {
        battle_model_attach_pos(w->target, 0, &v);
        for (g = 0; g < 7; g++) {
            slot = fx_find_free_bolt(w->bolts, 0x3C);
            if (slot >= 0) {
                w->bolts[slot].life_max = 2;
                w->bolts[slot].life = 2;
                w->bolts[slot].delay = 0;
                w->bolts[slot].flags = 6;
                w->bolts[slot].npts = 5;
                w->bolts[slot].mode = 3;
                w->bolts[slot].width = 0.7f + (f32)((rand() >> 4) % 100 - 50) / 100.0f;
                w->bolts[slot].color_b = c_bolt1b;
                w->bolts[slot].color_a = c_bolt1a;
                w->bolts[slot].end = v;
                w->bolts[slot].start = w->bolts[slot].end;
                w->bolts[slot].end.x = w->bolts[slot].end.x + (f32)((rand() >> 4) % 9 * 200 - 900) / 100.0f;
                w->bolts[slot].end.y = w->bolts[slot].end.y + (f32)((rand() >> 4) % 9 * 200 - 900) / 100.0f;
                w->bolts[slot].end.z = w->bolts[slot].end.z + (f32)((rand() >> 4) % 9 * 200 - 900) / 100.0f;
            }
        }
        slot = fx_find_free_disc(w->discs, 0x19);
        w->discs[slot].life_max = 1;
        w->discs[slot].life = 1;
        w->discs[slot].delay = 0;
        w->discs[slot].flags = 0xC0;
        w->discs[slot].nseg = 9;
        w->discs[slot].c1 = c_disc1a;
        w->discs[slot].c2 = c_disc1b;
        w->discs[slot].width = 0.0f;
        w->discs[slot].dradius = 0.0f;
        w->discs[slot].pos = v;
        if (w->frame & 1) {
            w->discs[slot].radius = 6.0f;
        } else {
            w->discs[slot].radius = 3.0f;
        }
    }
    if (w->frame >= 0x2A && w->frame < 0x42) {
        fn_800AD180(w->source, &v);
        v.y = 10.0f;
        for (g = 0; g < 6; g++) {
            slot = fx_find_free_bolt(w->bolts, 0x3C);
            if (slot >= 0) {
                w->bolts[slot].life_max = 4;
                w->bolts[slot].life = 4;
                w->bolts[slot].delay = 0;
                w->bolts[slot].flags = 6;
                w->bolts[slot].npts = 8;
                w->bolts[slot].mode = 2;
                w->bolts[slot].width = 1.5f + (f32)((rand() >> 4) % 190 - 95) / 100.0f;
                w->bolts[slot].color_b = c_bolt2b;
                w->bolts[slot].color_a = c_bolt2a;
                w->bolts[slot].end = v;
                w->bolts[slot].start = w->bolts[slot].end;
                w->bolts[slot].end.x = w->bolts[slot].end.x + (f32)((rand() >> 4) % 40 * 200 - 4000) / 100.0f;
                w->bolts[slot].end.y = w->bolts[slot].end.y + (f32)((rand() >> 4) % 40 * 200 - 4000) / 100.0f;
                w->bolts[slot].end.z = w->bolts[slot].end.z + (f32)((rand() >> 4) % 40 * 200 - 4000) / 100.0f;
            }
        }
    }
    if (w->frame == 0x42) {
        fn_800AD180(w->source, &v);
        v.y = 10.0f;
        for (g = 0; g < 8; g++) {
            slot = fx_find_free_bolt(w->bolts, 0x3C);
            if (slot >= 0) {
                {
                    u8 lf;

                    lf = ((rand() >> 4) & 0xF) + 8;
                    w->bolts[slot].life_max = lf;
                    w->bolts[slot].life = lf;
                }
                w->bolts[slot].delay = 0;
                w->bolts[slot].flags = 6;
                w->bolts[slot].npts = 6;
                w->bolts[slot].mode = 3;
                w->bolts[slot].width = 0.7f + (f32)((rand() >> 4) % 120 - 60) / 100.0f;
                w->bolts[slot].color_b = c_bolt3b;
                w->bolts[slot].color_a = c_bolt3a;
                w->bolts[slot].start = v;
                w->bolts[slot].start.x = w->bolts[slot].start.x + (f32)((rand() >> 4) % 8 * 200 - 800) / 100.0f;
                w->bolts[slot].start.y = w->bolts[slot].start.y + (f32)((rand() >> 4) % 8 * 200 - 800) / 100.0f;
                w->bolts[slot].start.z = w->bolts[slot].start.z + (f32)((rand() >> 4) % 8 * 200 - 800) / 100.0f;
                w->bolts[slot].end = w->bolts[slot].start;
                w->bolts[slot].end.x = w->bolts[slot].end.x + (f32)((rand() >> 4) % 14 * 200 - 1400) / 100.0f;
                w->bolts[slot].end.y = w->bolts[slot].end.y + (f32)((rand() >> 4) % 14 * 200 - 1400) / 100.0f;
                w->bolts[slot].end.z = w->bolts[slot].end.z + (f32)((rand() >> 4) % 14 * 200 - 1400) / 100.0f;
            }
        }
    }
    fx_light_step(&w->light);
    fx_burst_step(&w->burst, ot, w->frame);
    fx_discs_step(w->discs, ot, 0x19);
    fx_rings_step(w->rings, ot, 3);
    fx_debris_step(w->debris, ot, 0x50);
    fx_bolts_step(w->bolts, ot, 0x3C);
    if (w->frame >= 0x2A && w->frame < 0x42) {
        return 3;
    }
    return 0;
}
