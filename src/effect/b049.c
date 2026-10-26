/*
 * Effect module b049. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xF44 */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x2154 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x27BC */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x2D30 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x3394 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x3A80 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x42AC */
#include "effect/lib/debris/fx_debris_step.inc" /* uncalled */
#include "effect/lib/debris/fx_spinquads_step.inc" /* @text 0x4824 */
#include "effect/lib/debris/fx_motes_step.inc" /* uncalled */
#include "effect/lib/bolt/fx_bolts_step.inc" /* @text 0x4DD4 */
#include "effect/lib/debris/fx_halos_step.inc" /* @text 0x580C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_empty.inc" /* @text 0x4 */
/* @text 0x8 _unresolved (size 0xF3C) */

/*
 * The state of effect b049 (a burst of sprites, a ribbon, discs, a beam, spinning squares, a rain of halos
 * and lightning bolts that follow the target model and light it), in the slot's work area. It is an image of
 * nothing on disc: the module lays it out itself (0x3524 bytes, cleared when the effect starts).
 */
typedef struct B049Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex[7];
    /* 0x002C */ u8 pad2c[4];
    /* 0x0030 */ FxSpinQuad quads[64];
    /* 0x0930 */ Vec jitter[64];
    /* 0x0C30 */ FxBolt bolts[30];
    /* 0x1248 */ FxHist hist[20];
    /* 0x1388 */ FxRibbon2 ribbon[2];
    /* 0x1418 */ FxDisc discs[3];
    /* 0x14D8 */ FxRing rings[3];
    /* 0x15E0 */ u8 pad15e0[0x1944 - 0x15E0];
    /* 0x1944 */ FxHalo halos[60];
    /* 0x20C4 */ FxBeam beam;
    /* 0x2108 */ FxBurst burst;
    /* 0x3400 */ FxLight light;
    /* 0x3424 */ u8 noise[256];
} B049Work;

s32 _unresolved(void* arg, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static const GXColor c_light = { 0x80, 0x50, 0xFF, 0xFF };
    static const GXColor c_rb_a = { 0x40, 0x10, 0x80, 0x60 };
    static const GXColor c_rb_b = { 0x40, 0x10, 0x80, 0x20 };
    static const GXColor c_disc0a = { 0x00, 0x00, 0x00, 0x00 };
    static const GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_disc1a = { 0x00, 0x00, 0x80, 0x00 };
    static const GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_beam0 = { 0x80, 0x80, 0x00, 0x00 };
    static const GXColor c_beam1 = { 0x80, 0x80, 0x80, 0x20 };
    static const GXColor c_bolt_b = { 0x40, 0x40, 0x90, 0x38 };
    static const GXColor c_bolt_a = { 0x00, 0x00, 0x80, 0x00 };
    Vec b;
    Vec a;
    Vec rv;
    Vec v;
    GXColor col;
    FxSpinQuad* q;
    s32 i;
    s32 g;
    s32 k;
    s32 tick;
    s32 slot;
    u8* np;
    B049Work* w;
    GfxOT* ot;

    w = arg;
    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(arg, 0, sizeof(B049Work));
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
        w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x3A);
        w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x26);
        w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 7);
        w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0);
        w->tex[5] = (GameTexBuf*)asset_get_image(4, 0, 0x3A);
        w->tex[6] = (GameTexBuf*)asset_get_image(4, 0, 6);
        battle_model_set_attach_joint(w->target, 0, 0x1B);
        battle_model_set_attach_joint(w->target, 1, 0x1C);
        w->burst.mode = dbg_var_get(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0xF;
        w->burst.trigger[1] = 0x21;
        w->burst.kind[0] = 1;
        w->burst.kind[1] = 0;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 2:
        w->light.life_max = 0x4E;
        w->light.life = 0x4E;
        w->light.delay = 0;
        w->light.flags = 2;
        w->light.ref_br = 0.99f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.attach = 1;
        w->light.handle = w->target;
        break;
    case 0x11: {
        w->ribbon[0].life_max = 0x36;
        w->ribbon[0].life = 0x36;
        w->ribbon[0].delay = 0;
        w->ribbon[0].flags = 0;
        w->ribbon[0].tex = w->tex[0];
        w->ribbon[0].hist = w->hist;
        w->ribbon[0].hist_count = 0x14;
        w->ribbon[0].n = 8;
        w->ribbon[0].attach[0] = 1;
        w->ribbon[0].attach[1] = 0;
        w->ribbon[0].handle = w->target;
        w->ribbon[0].width = 1.0f;
        w->ribbon[0].color_a = c_rb_a;
        w->ribbon[0].color_b = c_rb_b;
        for (k = 0; k < w->ribbon[0].n + 1; k++) {
            w->ribbon[0].ring[1][k] = -1;
            w->ribbon[0].ring[0][k] = -1;
        }
        break;
    }
    case 0x20:
        fn_800AD180(w->source, &v);
        v.y = 16.0f;
        slot = fx_find_free_disc(w->discs, 3);
        if (slot >= 0) {
            w->discs[slot].life_max = 9;
            w->discs[slot].life = 9;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0x80;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc0a;
            w->discs[slot].c2 = c_disc0b;
            w->discs[slot].radius = 45.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.0f;
            w->discs[slot].pos = v;
        }
        slot = fx_find_free_disc(w->discs, 3);
        if (slot >= 0) {
            w->discs[slot].life_max = 0x24;
            w->discs[slot].life = 0x24;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0x84;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc1a;
            w->discs[slot].c2 = c_disc1b;
            w->discs[slot].radius = 14.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.0f;
            w->discs[slot].pos = v;
        }
        w->beam.life_max = 0x22;
        w->beam.life = 0x22;
        w->beam.delay = 0;
        w->beam.flags = 2;
        w->beam.c0 = c_beam0;
        w->beam.c1 = c_beam1;
        w->beam.nseg = 0x78;
        w->beam.seed = (rand() >> 4) & 0xFF;
        w->beam.table = w->noise;
        w->beam.scale = 2.5f;
        w->beam.half = 1.0f;
        w->beam.pos = v;
        w->beam.drot.y = 0.017453292f;
        break;
    case 0x50:
        return 5;
    }
    if (w->frame >= 0x20 && w->frame < 0x38) {
        fn_800AD180(w->source, &v);
        v.y = 16.0f;
        for (g = 0; g < 3; g++) {
            slot = fx_find_free_halo(w->halos, 0x3C);
            if (slot >= 0) {
                w->halos[slot].life_max = 0x18;
                w->halos[slot].life = 0x18;
                w->halos[slot].delay = 0;
                if (g == 2) {
                    w->halos[slot].flags = 1;
                } else {
                    w->halos[slot].flags = 2;
                }
                w->halos[slot].r = 4.5f;
                w->halos[slot].dr = 1.0f;
                w->halos[slot].ang = 0.0f;
                w->halos[slot].dang = (f32)((rand() >> 4) % 300 - 150) / 100.0f;
                w->halos[slot].pos = v;
                w->halos[slot].pos.x = w->halos[slot].pos.x + (f32)((rand() >> 4) % 12 * 200 - 1200) / 100.0f;
                w->halos[slot].pos.y = w->halos[slot].pos.y + (f32)((rand() >> 4) % 12 * 200 - 1200) / 100.0f;
                w->halos[slot].pos.z = w->halos[slot].pos.z + (f32)((rand() >> 4) % 12 * 200 - 1200) / 100.0f;
            }
        }
    }
    if (w->frame < 0x3C) {
        f32 sx;
        f32 sy;
        f32 sz;

        battle_model_attach_pos(w->target, 0, &a);
        battle_model_attach_pos(w->target, 1, &b);
        sx = (b.x - a.x) / 9.0f;
        sy = (b.y - a.y) / 9.0f;
        sz = (b.z - a.z) / 9.0f;
        for (g = 0; g < 8; g++) {
            slot = fx_find_free_spinquad(&w->quads[g * 8], 8);
            if (slot >= 0) {
                s32 dl;

                k = slot + g * 8;
                dl = (rand() >> 4) & 3;
                w->quads[k].life = w->quads[k].life_max = 0x10;
                w->quads[k].delay = dl;
                w->quads[k].flags = rand() & 0x30;
                w->quads[k].tex = w->tex[5];
                w->quads[k].color.r = 0x40;
                w->quads[k].color.g = 0x10;
                w->quads[k].color.b = ((rand() >> 4) & 0x3F) + 0x70;
                w->quads[k].color.a = ((rand() >> 4) & 0x3F) + 0x40;
                w->quads[k].r = 1.5f + 0.3f * (f32)g;
                w->quads[k].dr = 0.015f + (f32)((rand() >> 4) % 50 - 25) / 100.0f;
                w->jitter[k].x = (f32)((rand() >> 4) % 50 - 25) / 100.0f;
                w->jitter[k].y = (f32)((rand() >> 4) % 50 - 25) / 100.0f;
                w->jitter[k].z = (f32)((rand() >> 4) % 50 - 25) / 100.0f;
                w->quads[k].dang = (f32)((rand() >> 4) % 300 - 150) / 100.0f;
            }
        }
        for (i = 0; i < 64; i++) {
            k = i / 8 + 1;
            w->quads[i].pos.x = w->jitter[i].x + (a.x + sx * (f32)k);
            w->quads[i].pos.y = w->jitter[i].y + (a.y + sy * (f32)k);
            w->quads[i].pos.z = w->jitter[i].z + (a.z + sz * (f32)k);
        }
    }
    if (w->frame >= 0x20 && w->frame < 0x3A) {
        fn_800AD180(w->source, &v);
        v.y = 16.0f;
        for (g = 0; g < 3; g++) {
            slot = fx_find_free_bolt(w->bolts, 0x1E);
            if (slot >= 0) {
                w->bolts[slot].life_max = 0xC;
                w->bolts[slot].life = 0xC;
                w->bolts[slot].delay = 0;
                w->bolts[slot].flags = 6;
                w->bolts[slot].npts = 6;
                w->bolts[slot].mode = 2;
                w->bolts[slot].width = 1.8f + (f32)((rand() >> 4) % 150 - 75) / 100.0f;
                w->bolts[slot].color_b = c_bolt_b;
                w->bolts[slot].color_a = c_bolt_a;
                w->bolts[slot].end = v;
                w->bolts[slot].start = w->bolts[slot].end;
                w->bolts[slot].end.x = w->bolts[slot].end.x + (f32)((rand() >> 4) % 30 * 200 - 3000) / 100.0f;
                w->bolts[slot].end.y = w->bolts[slot].end.y + (f32)((rand() >> 4) % 30 * 200 - 3000) / 100.0f;
                w->bolts[slot].end.z = w->bolts[slot].end.z + (f32)((rand() >> 4) % 30 * 200 - 3000) / 100.0f;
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
            light_remove(3);
            light_end(3);
        } else {
            if (w->light.flags & 2) {
                battle_model_attach_pos(w->light.handle, w->light.attach, &w->light.pos);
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
                light_set_point(3, 4, &col, &w->light.pos, &desc2);
            }
            light_begin(3);
        }
    }
    fx_burst_step(&w->burst, ot, w->frame);
    fx_splines_step(w->ribbon, ot, 1);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(&w->beam, ot, 1);
    fx_spinquads_step(w->quads, ot, 64);
    fx_rings_step(w->rings, ot, 3);
    fx_bolts_step(w->bolts, ot, 30);
    fx_halos_step(w->halos, ot, 60);
    return w->frame == 0x20;
}
