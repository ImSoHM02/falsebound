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

/* The per-frame light update every effect carries (an inline helper of the original: its template is created
   where it is defined). */
static inline void fx_light_step(FxLight* l)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    GXColor col;
    s32 tick;

    if (l->life == 0) {
        tick = 0;
    } else if (l->delay != 0) {
        l->delay--;
        tick = 0;
    } else {
        l->life--;
        tick = 1;
    }
    if (tick != 0) {
        if (((l->flags & 1) && (l->life & 1)) || l->life == 1) {
            fn_800A4B94(3);
            fn_800A36B0(3);
        } else {
            if (l->flags & 2) {
                fn_800ACE40(l->handle, l->attach, &l->pos);
            }
            if (l->life < 8) {
                col.r = (l->color.r >> 3) * l->life;
                col.g = (l->color.g >> 3) * l->life;
                col.b = (l->color.b >> 3) * l->life;
            } else {
                col = l->color;
            }
            {
                HSD_LightPointDesc desc = desc_tpl;
                HSD_LightPointDesc desc2;

                desc.ref_br = l->ref_br;
                desc.ref_dist = l->ref_dist;
                desc2 = desc;
                fn_800A46E4(3, 4, &col, &l->pos, &desc2);
            }
            fn_800A3740(3);
        }
    }
}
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
    /* 0x0004 */ s32 target;  /* first target mask (fn_800A8684) */
    /* 0x0008 */ s32 source;  /* second target mask (fn_800A86A4) */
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
    FxBolt* bt;
    FxDebris* db;
    s32 i;
    s32 g;
    s16 slot;
    u8* np;

    ot = fn_800A1998();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B155Work));
        w->target = fn_800A8684();
        w->source = fn_800A86A4();
        fn_800AD120(w->target, &rv);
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
        w->tex[0] = (GameTexBuf*)fn_8008FC84(4, 0, 0x2B);
        w->tex[1] = (GameTexBuf*)fn_8008FC84(4, 0, 0x26);
        w->tex[2] = (GameTexBuf*)fn_8008FC84(4, 0, 0x2D);
        fn_800ACEB0(w->target, 0, 0x2C);
        w->burst.mode = fn_8009E22C(3);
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
                db = &w->debris[slot];
                db->life_max = ((rand() >> 4) & 7) + 0x10;
                db->life = db->life_max;
                db->delay = 0;
                db->flags = 0x41;
                db->tex = w->tex[1];
                db->variant = 0;
                db->blend = 1;
                db->color = c_debris;
                db->size = 1.5f;
                db->dsize = -0.03f;
                db->accel = 0.0f;
                db->pos = v;
                db->vel.x = (f32)((rand() >> 4) % 320 - 160) / 100.0f;
                db->vel.y = (f32)((rand() >> 4) % 320 - 160) / 100.0f;
                db->vel.z = (f32)((rand() >> 4) % 320 - 160) / 100.0f;
            }
        }
        break;
    case 0x64:
        return 5;
    }
    if (w->frame >= 0xC && w->frame < 0x58) {
        fn_800ACE40(w->target, 0, &v);
        for (g = 0; g < 7; g++) {
            slot = fx_find_free_bolt(w->bolts, 0x3C);
            if (slot >= 0) {
                bt = &w->bolts[slot];
                bt->life_max = 2;
                bt->life = 2;
                bt->delay = 0;
                bt->flags = 6;
                bt->npts = 5;
                bt->mode = 3;
                bt->width = 0.7f + (f32)((rand() >> 4) % 100 - 50) / 100.0f;
                bt->color_b = c_bolt1b;
                bt->color_a = c_bolt1a;
                bt->end = v;
                bt->start = bt->end;
                bt->end.x = bt->end.x + (f32)((rand() >> 4) % 9 * 200 - 900) / 100.0f;
                bt->end.y = bt->end.y + (f32)((rand() >> 4) % 9 * 200 - 900) / 100.0f;
                bt->end.z = bt->end.z + (f32)((rand() >> 4) % 9 * 200 - 900) / 100.0f;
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
                bt = &w->bolts[slot];
                bt->life_max = 4;
                bt->life = 4;
                bt->delay = 0;
                bt->flags = 6;
                bt->npts = 8;
                bt->mode = 2;
                bt->width = 1.5f + (f32)((rand() >> 4) % 190 - 95) / 100.0f;
                bt->color_b = c_bolt2b;
                bt->color_a = c_bolt2a;
                bt->end = v;
                bt->start = bt->end;
                bt->end.x = bt->end.x + (f32)((rand() >> 4) % 40 * 200 - 4000) / 100.0f;
                bt->end.y = bt->end.y + (f32)((rand() >> 4) % 40 * 200 - 4000) / 100.0f;
                bt->end.z = bt->end.z + (f32)((rand() >> 4) % 40 * 200 - 4000) / 100.0f;
            }
        }
    }
    if (w->frame == 0x42) {
        fn_800AD180(w->source, &v);
        v.y = 10.0f;
        for (g = 0; g < 8; g++) {
            slot = fx_find_free_bolt(w->bolts, 0x3C);
            if (slot >= 0) {
                bt = &w->bolts[slot];
                bt->life_max = ((rand() >> 4) & 0xF) + 8;
                bt->life = bt->life_max;
                bt->delay = 0;
                bt->flags = 6;
                bt->npts = 6;
                bt->mode = 3;
                bt->width = 0.7f + (f32)((rand() >> 4) % 120 - 60) / 100.0f;
                bt->color_b = c_bolt3b;
                bt->color_a = c_bolt3a;
                bt->start = v;
                bt->start.x = bt->start.x + (f32)((rand() >> 4) % 8 * 200 - 800) / 100.0f;
                bt->start.y = bt->start.y + (f32)((rand() >> 4) % 8 * 200 - 800) / 100.0f;
                bt->start.z = bt->start.z + (f32)((rand() >> 4) % 8 * 200 - 800) / 100.0f;
                bt->end = bt->start;
                bt->end.x = bt->end.x + (f32)((rand() >> 4) % 14 * 200 - 1400) / 100.0f;
                bt->end.y = bt->end.y + (f32)((rand() >> 4) % 14 * 200 - 1400) / 100.0f;
                bt->end.z = bt->end.z + (f32)((rand() >> 4) % 14 * 200 - 1400) / 100.0f;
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
