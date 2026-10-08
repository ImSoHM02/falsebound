/*
 * Effect module b095. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x8F0 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0xF58 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x14CC */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x1B30 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x235C */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x28D4 */
#include "effect/lib/tail/fx_tails2_step.inc" /* @text 0x2EF0 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x8C0) */

/*
 * The state of effect b095 (a burst, discs, two beams, sixteen tails and debris that
 * follow the two target models and light them), in the slot's work area. It is an
 * image of nothing on disc: the module lays it out itself (0x2880 bytes, cleared when
 * the effect starts).
 */
typedef struct B095Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (fn_800A8684) */
    /* 0x0008 */ s32 source;  /* second target mask (fn_800A86A4) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex0;
    /* 0x0014 */ GameTexBuf* tex1;
    /* 0x0018 */ GameTexBuf* tex2;
    /* 0x001C */ GameTexBuf* tex3;
    /* 0x0020 */ FxDisc discs[2];
    /* 0x00A0 */ FxBeam beams[2];
    /* 0x0128 */ FxTail2 tails[16];
    /* 0x0528 */ FxDebris debris[75];
    /* 0x1464 */ FxBurst burst;
    /* 0x275C */ FxLight light;
    /* 0x2780 */ u8 noise[256];
} B095Work;

s32 _unresolved(B095Work* w, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static const GXColor c_tail_a = { 0x80, 0x30, 0x30, 0x80 };
    static const GXColor c_tail_b = { 0x80, 0x30, 0x30, 0x40 };
    static const GXColor c_disc0a = { 0x00, 0x00, 0x00, 0x00 };
    static const GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_disc1a = { 0x40, 0x00, 0x80, 0x00 };
    static const GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_beam0 = { 0x00, 0x00, 0xC0, 0x00 };
    static const GXColor c_beam1 = { 0x80, 0x80, 0x80, 0xC0 };
    static const GXColor c_debris = { 0xC0, 0x20, 0x40, 0x80 };
    static const GXColor c_light = { 0xFF, 0x80, 0x90, 0xFF };
    GfxOT* ot;
    Vec tv;
    Vec v;
    Vec va;
    Vec vb;
    GXColor col;
    s32 i;
    s32 k;
    s32 tick;
    s16 slot;
    u8* np;

    ot = fn_800A1998();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B095Work));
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
        w->tex1 = (GameTexBuf*)fn_8008FC84(4, 0, 0x26);
        w->tex2 = (GameTexBuf*)fn_8008FC84(4, 0, 0x2D);
        w->tex3 = (GameTexBuf*)fn_8008FC84(4, 0, 0x36);
        fn_800ACEB0(w->target, 0, 0x2E);
        fn_800ACEB0(w->target, 1, 0x31);
        fn_800ACEB0(w->target, 2, 0x41);
        fn_800ACEB0(w->target, 3, 0x44);
        w->burst.mode = fn_8009E22C(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0xE;
        w->burst.trigger[1] = 0x1E;
        w->burst.kind[0] = 1;
        w->burst.kind[1] = 0;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x1E:
        fn_800AD180(w->source, &v);
        v.y = 10.0f;
        for (k = 0; k < 16; k++) {
            slot = fx_find_free_tail2(w->tails, 16);
            if (slot >= 0) {
                FxTail2* tl = &w->tails[slot];

                tl->life_max = 0x18;
                tl->life = 0x18;
                tl->delay = k;
                tl->flags = 2;
                tl->tex = w->tex2;
                tl->variant = 0xB;
                tl->nseg = 0x23;
                tl->seed = (rand() >> 4) & 0xFF;
                tl->table = w->noise;
                tl->scale = 1.0f;
                tl->zscale = 2.5f;
                tl->length = 1.60000002f;
                tl->dlength = -0.0199999996f;
                tl->fade = 0xA;
                tl->color_a = c_tail_a;
                tl->color_b = c_tail_b;
                tl->pos = v;
                tl->pos.y = 0.0f;
                fn_800AD120(w->target, &va);
                fn_800AD120(w->source, &vb);
            }
        }
        slot = fx_find_free_disc(w->discs, 2);
        if (slot >= 0) {
            w->discs[slot].life_max = 7;
            w->discs[slot].life = 7;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0x80;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc0a;
            w->discs[slot].c2 = c_disc0b;
            w->discs[slot].radius = 40.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.0f;
            w->discs[slot].pos = v;
        }
        slot = fx_find_free_disc(w->discs, 2);
        if (slot >= 0) {
            w->discs[slot].life_max = 0x1A;
            w->discs[slot].life = 0x1A;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc1a;
            w->discs[slot].c2 = c_disc1b;
            w->discs[slot].radius = 2.0f;
            w->discs[slot].width = 2.0f;
            w->discs[slot].dradius = 1.20000005f;
            w->discs[slot].pos = v;
        }
        slot = fx_find_free_beam(w->beams, 2);
        if (slot >= 0) {
            FxBeam* bm = &w->beams[slot];

            bm->life_max = 0x18;
            bm->life = 0x18;
            bm->delay = 0;
            bm->flags = 0;
            bm->c0 = c_beam0;
            bm->c1 = c_beam1;
            bm->nseg = 0x50;
            bm->seed = (rand() >> 4) & 0xFF;
            bm->table = w->noise;
            bm->scale = 3.5f;
            bm->half = 0.699999988f;
            bm->zscale = 0.699999988f;
            bm->pos = v;
            bm->drot.y = 0.0314159244f;
        }
        for (k = 0; k < 75; k++) {
            slot = fx_find_free_debris(w->debris, 75);
            if (slot >= 0) {
                FxDebris* d = &w->debris[slot];
                s8 dly;

                dly = (rand() >> 4) & 0x1F;
                d->life_max = 0x20;
                d->life = 0x20;
                d->delay = dly;
                d->flags = 1;
                d->tex = w->tex1;
                d->variant = 0;
                d->blend = 1;
                d->color = c_debris;
                d->size = 1.79999995f;
                d->dsize = -0.0199999996f;
                d->accel = -0.0599999987f;
                d->pos = v;
                d->pos.y = 0.0f;
                d->vel.x = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
                d->vel.y = 1.5f + (f32)((rand() >> 4) % 220 - 0x6E) / 100.0f;
                d->vel.z = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
            }
        }
        w->light.life_max = 0x18;
        w->light.life = 0x18;
        w->light.delay = 3;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 4.0f;
        w->light.color = c_light;
        w->light.pos = v;
        break;
    case 0x5A:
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
    fx_discs_step(w->discs, ot, 2);
    fx_beams_step(w->beams, ot, 2);
    fx_tails2_step(w->tails, ot, 16);
    fx_debris_step(w->debris, ot, 75);
    return w->frame == 0x1E;
}
