/*
 * Effect module b067. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xA80 */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x1C90 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x22F8 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x286C */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x2ED0 */
#include "effect/lib/debris/fx_bounce_step.inc" /* @text 0x36FC */
#include "effect/lib/debris/fx_motes_step.inc" /* @text 0x3C7C */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x444C */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x4C48 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xA50) */

/*
 * The state of effect b067 (a burst, a ribbon, a shower of bouncing sparks, motes, a disc and
 * eight tails at the second target, with a light), in the slot's work area. It is an image of
 * nothing on disc: the module lays it out itself (0x3AC4 bytes, cleared when the effect starts).
 * b062 is the same; b067 differs in a few colours and textures.
 */
typedef struct B067Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (fn_800A8684) */
    /* 0x0008 */ s32 source;  /* second target mask (fn_800A86A4) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex[8];
    /* 0x0030 */ FxHist hist[20];
    /* 0x0170 */ FxRibbon2 ribbon[2];
    /* 0x0200 */ FxDisc discs[2];
    /* 0x0280 */ u8 pad280[0x490 - 0x280];
    /* 0x0490 */ FxMote motes[30];
    /* 0x0AA8 */ FxBounce bounce[120];
    /* 0x24E8 */ FxTail tails[8];
    /* 0x26A8 */ FxBurst burst;
    /* 0x39A0 */ FxLight light;
    /* 0x39C4 */ u8 noise[256];
} B067Work;

s32 _unresolved(B067Work* w, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static const GXColor c_rb_a = { 0x3C, 0x1E, 0x0A, 0x80 };
    static const GXColor c_rb_b = { 0x3C, 0x1E, 0x0A, 0x40 };
    static const GXColor c_disc_a = { 0x40, 0x00, 0x40, 0x40 };
    static const GXColor c_disc_b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_tail_a = { 0x60, 0x60, 0x20, 0xC0 };
    static const GXColor c_tail_b = { 0xA0, 0x00, 0x00, 0x60 };
    static const GXColor c_bounce = { 0x60, 0x60, 0xB0, 0x80 };
    static const GXColor c_light = { 0xFF, 0xC0, 0x40, 0xFF };
    GfxOT* ot;
    Vec tv;
    Vec v;
    GXColor col;
    s32 i;
    s32 k;
    s32 tick;
    s32 slot;
    u8* np;

    ot = fn_800A1998();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B067Work));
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
        w->tex[1] = (GameTexBuf*)fn_8008FC84(4, 0, 0x25);
        w->tex[2] = (GameTexBuf*)fn_8008FC84(4, 0, 0x2D);
        w->tex[3] = (GameTexBuf*)fn_8008FC84(4, 0, 1);
        w->tex[4] = (GameTexBuf*)fn_8008FC84(4, 0, 0x16);
        w->tex[5] = (GameTexBuf*)fn_8008FC84(4, 0, 0x17);
        w->tex[6] = (GameTexBuf*)fn_8008FC84(4, 0, 0x18);
        w->tex[7] = w->tex[6];
        fn_800ACEB0(w->target, 0, 0x17);
        fn_800ACEB0(w->target, 1, 0x18);
        w->burst.mode = fn_8009E22C(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0x10;
        w->burst.trigger[1] = 0x1E;
        w->burst.kind[0] = 1;
        w->burst.kind[1] = 0;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x14:
        w->ribbon[0].life_max = 0x14;
        w->ribbon[0].life = 0x14;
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
        for (i = 0; i < w->ribbon[0].n + 1; i++) {
            w->ribbon[0].ring[1][i] = -1;
            w->ribbon[0].ring[0][i] = -1;
        }
        break;
    case 0x1D:
        fn_800AD180(w->source, &v);
        v.y = 15.0f;
        slot = fx_find_free_disc(w->discs, 2);
        if (slot >= 0) {
            w->discs[slot].life_max = 9;
            w->discs[slot].life = 9;
            w->discs[slot].delay = 2;
            w->discs[slot].flags = 0x80;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc_a;
            w->discs[slot].c2 = c_disc_b;
            w->discs[slot].radius = 28.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.0f;
            w->discs[slot].pos = v;
        }
        for (k = 0; k < 4; k++) {
            slot = fx_find_free_tail(w->tails, 8);
            if (slot >= 0) {
                u8 lf;

                lf = ((rand() >> 4) & 7) + 0x12;
                w->tails[slot].life_max = lf;
                w->tails[slot].life = lf;
                w->tails[slot].delay = 0;
                w->tails[slot].flags = 2;
                w->tails[slot].tex = w->tex[1];
                w->tails[slot].variant = 0;
                w->tails[slot].nseg = 0x19;
                w->tails[slot].seed = (rand() >> 4) & 0xFF;
                w->tails[slot].table = w->noise;
                w->tails[slot].scale = 2.0f;
                w->tails[slot].length = 0.5f;
                w->tails[slot].dlength = 0.0f;
                w->tails[slot].fade = 0xC;
                w->tails[slot].color_a = c_tail_a;
                w->tails[slot].color_a.r += (rand() >> 4) & 0x3F;
                w->tails[slot].color_a.g += (rand() >> 4) & 0x3F;
                w->tails[slot].color_b = c_tail_b;
                w->tails[slot].pos = v;
            }
        }
        for (k = 0; k < 30; k++) {
            slot = fx_find_free_mote(w->motes, 30);
            if (slot >= 0) {
                u8 dly;
                u8 lf;

                dly = (rand() >> 4) & 7;
                lf = ((rand() >> 4) & 7) + 0x1C;
                w->motes[slot].life_max = lf;
                w->motes[slot].life = lf;
                w->motes[slot].delay = dly;
                w->motes[slot].flags = rand() & 0x30;
                w->motes[slot].tex = w->tex[3];
                w->motes[slot].variant = 0;
                w->motes[slot].blend = 0;
                w->motes[slot].color.r = ((rand() >> 4) & 0xF) + 0x80;
                w->motes[slot].color.g = ((rand() >> 4) & 0xF) + 0x80;
                w->motes[slot].color.b = ((rand() >> 4) & 0xF) + 0x80;
                w->motes[slot].color.a = 0x50;
                w->motes[slot].size = 0.300000012f;
                w->motes[slot].dsize = 0.400000006f;
                w->motes[slot].pos = v;
                w->motes[slot].vel.x = (f32)((rand() >> 4) % 180 - 0x5A) / 100.0f;
                w->motes[slot].vel.y = (f32)((rand() >> 4) % 180 - 0x5A) / 100.0f;
                w->motes[slot].vel.z = (f32)((rand() >> 4) % 180 - 0x5A) / 100.0f;
            }
        }
        for (k = 0; k < 80; k++) {
            slot = fx_find_free_bounce(w->bounce, 120);
            if (slot >= 0) {
                u8 dly;
                u8 lf;

                dly = (rand() >> 4) & 0xF;
                lf = ((rand() >> 4) & 0xF) + 0x1C;
                w->bounce[slot].life_max = lf;
                w->bounce[slot].life = lf;
                w->bounce[slot].delay = dly;
                w->bounce[slot].flags = rand() & 0x30;
                w->bounce[slot].flags |= 0x43;
                w->bounce[slot].bounces = 1;
                w->bounce[slot].tex = w->tex[4 + ((rand() >> 4) & 3)];
                w->bounce[slot].blend = 0;
                w->bounce[slot].color = c_bounce;
                w->bounce[slot].size = 1.60000002f;
                w->bounce[slot].dsize = -0.00999999978f;
                w->bounce[slot].accel = -0.100000001f;
                w->bounce[slot].wave = 1.29999995f;
                w->bounce[slot].pos = v;
                w->bounce[slot].vel.x = (f32)((rand() >> 4) % 150 - 0x4B) / 100.0f;
                w->bounce[slot].vel.y = 0.25f + (f32)((rand() >> 4) % 180 - 0x5A) / 100.0f;
                w->bounce[slot].vel.z = (f32)((rand() >> 4) % 150 - 0x4B) / 100.0f;
            }
        }
        w->light.life_max = 0x10;
        w->light.life = 0x10;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = v;
        break;
    case 0x52:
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
    fx_splines_step(w->ribbon, ot, 1);
    fx_bounce_step(w->bounce, ot, 120);
    fx_motes_step(w->motes, ot, 30);
    fx_discs_step(w->discs, ot, 2);
    fx_tails_step(w->tails, ot, 8);
    return w->frame == 0x1D;
}
