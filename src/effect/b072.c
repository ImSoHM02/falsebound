/*
 * Effect module b072. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x944 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0xFAC */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x1520 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x1B84 */
#include "effect/lib/debris/fx_flips_step.inc" /* @text 0x23B0 */
#include "effect/lib/debris/fx_motes_step.inc" /* @text 0x2A18 */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x31E8 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x914) */

/*
 * The state of effect b072 (a burst of sprites, a disc, flip-book sprites, motes and trails round the target model,
 * with a light), in the slot's work area. It is an image of nothing on disc: the module lays it out itself
 * (0x2DB4 bytes, cleared when the effect starts).
 */
typedef struct B072Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex[8];
    /* 0x0030 */ FxDisc discs[2];
    /* 0x00B0 */ u8 padb0[0x2C0 - 0xB0];
    /* 0x02C0 */ FxMote motes[30];
    /* 0x08D8 */ FxFlip flips[80];
    /* 0x17D8 */ FxTail tails[8];
    /* 0x1998 */ FxBurst burst;
    /* 0x2C90 */ FxLight light;
    /* 0x2CB4 */ u8 noise[256];
} B072Work;

s32 _unresolved(B072Work* w, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static const GXColor c_disc0a = { 0x40, 0x00, 0x40, 0x40 };
    static const GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_tail_a = { 0x40, 0x10, 0x60, 0xC0 };
    static const GXColor c_tail_b = { 0x60, 0x00, 0x80, 0x60 };
    static const GXColor c_mote = { 0xFF, 0x80, 0xC0, 0x80 };
    static const GXColor c_flip = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_light = { 0xFF, 0xFF, 0x40, 0xFF };
    GXColor col;
    s32 tick;
    GfxOT* ot;
    Vec rv;
    Vec v;
    FxTail* tl;
    FxMote* mt;
    FxFlip* fl;
    s32 i;
    s32 g;
    s16 slot;
    u8* np;

    ot = fn_800A1998();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B072Work));
        w->target = effect_get_arg_c();
        w->source = effect_get_arg_b();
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
        w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2B);
        w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
        w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
        w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x38);
        w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x16);
        w->tex[5] = (GameTexBuf*)asset_get_image(4, 0, 0x17);
        w->tex[6] = (GameTexBuf*)asset_get_image(4, 0, 0x18);
        w->tex[7] = w->tex[6];
        fn_800ACEB0(w->target, 0, 0x2F);
        w->burst.mode = dbg_var_get(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0x10;
        w->burst.trigger[1] = 0x21;
        w->burst.kind[0] = 1;
        w->burst.kind[1] = 0;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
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
            w->discs[slot].c1 = c_disc0a;
            w->discs[slot].c2 = c_disc0b;
            w->discs[slot].radius = 28.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.0f;
            w->discs[slot].pos = v;
        }
        for (g = 0; g < 4; g++) {
            slot = fx_find_free_tail(w->tails, 8);
            if (slot >= 0) {
                tl = &w->tails[slot];
                tl->life_max = ((rand() >> 4) & 7) + 0x12;
                tl->life = tl->life_max;
                tl->delay = 0;
                tl->flags = 2;
                tl->tex = w->tex[1];
                tl->variant = 0;
                tl->nseg = 0x1E;
                tl->seed = (rand() >> 4) & 0xFF;
                tl->table = w->noise;
                tl->scale = 2.0f;
                tl->length = 0.9f;
                tl->dlength = 0.0f;
                tl->fade = 0xC;
                tl->color_a = c_tail_a;
                tl->color_a.r = tl->color_a.r + ((rand() >> 4) & 0x3F);
                tl->color_a.g = tl->color_a.g + ((rand() >> 4) & 0x3F);
                tl->color_b = c_tail_b;
                tl->pos = v;
            }
        }
        for (g = 0; g < 0x1E; g++) {
            slot = fx_find_free_mote(w->motes, 0x1E);
            if (slot >= 0) {
                mt = &w->motes[slot];
                i = (rand() >> 4) & 7;
                mt->life_max = ((rand() >> 4) & 7) + 0x1A;
                mt->life = mt->life_max;
                mt->delay = i;
                mt->flags = rand() & 0x30;
                mt->tex = w->tex[3];
                mt->variant = 0;
                mt->blend = 0;
                mt->color = c_mote;
                mt->size = 0.3f;
                mt->dsize = 0.35f;
                mt->pos = v;
                mt->vel.x = (f32)((rand() >> 4) % 170 - 85) / 100.0f;
                mt->vel.y = (f32)((rand() >> 4) % 170 - 85) / 100.0f;
                mt->vel.z = (f32)((rand() >> 4) % 170 - 85) / 100.0f;
            }
        }
        for (g = 0; g < 0x3C; g++) {
            slot = fx_find_free_flip(w->flips, 0x50);
            if (slot >= 0) {
                i = (rand() >> 4) & 7;
                fl = &w->flips[slot];
                fl->life_max = ((rand() >> 4) & 7) + 0x14;
                fl->life = fl->life_max;
                fl->delay = i;
                fl->flags = 9;
                fl->color = c_flip;
                fl->size = 2.8f;
                fl->dsize = 0.0f;
                fl->accel = 0.0f;
                fl->wave = 1.3f;
                fl->pos = v;
                fl->vel.x = (f32)((rand() >> 4) % 410 - 205) / 100.0f;
                fl->vel.y = (f32)((rand() >> 4) % 410 - 205) / 100.0f;
                fl->vel.z = (f32)((rand() >> 4) % 410 - 205) / 100.0f;
            }
        }
        w->light.life_max = 0x12;
        w->light.life = 0x12;
        w->light.delay = 3;
        w->light.flags = 0;
        w->light.ref_br = 0.99f;
        w->light.ref_dist = 3.5f;
        w->light.color = c_light;
        w->light.pos = v;
        break;
    case 0x4E:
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
            light_end(3);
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
            light_begin(3);
        }
    }
    fx_burst_step(&w->burst, ot, w->frame);
    fx_flips_step(w->flips, ot, 0x50);
    fx_motes_step(w->motes, ot, 0x1E);
    fx_discs_step(w->discs, ot, 2);
    fx_tails_step(w->tails, ot, 8);
    return w->frame == 0x1D;
}
