/*
 * Effect module b072. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
/*
 * Initialised statics go to .rodata, as writable objects: the colour tables of _unresolved are not const (a const
 * static's load would be moved above the field stores before it; the retail spawn blocks keep it behind them), yet
 * they sit in .rodata with the literal pool (docs/effect-lib.md, "Writable colour statics"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section data_type ".rodata" ".rodata"
#endif
#define FX_BURST_COLOR_QUAL /* fx_burst_step's ring colours are writable here too */

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x944 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0xFAC */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x1520 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x1B84 */
#include "effect/lib/debris/fx_flips_step.inc" /* @text 0x23B0 */
#include "effect/lib/debris/fx_motes_step.inc" /* @text 0x2A18 */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x31E8 */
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
    static GXColor c_disc0a = { 0x40, 0x00, 0x40, 0x40 };
    static GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_tail_a = { 0x40, 0x10, 0x60, 0xC0 };
    static GXColor c_tail_b = { 0x60, 0x00, 0x80, 0x60 };
    static GXColor c_mote = { 0xFF, 0x80, 0xC0, 0x80 };
    static GXColor c_flip = { 0x80, 0x80, 0x80, 0x80 };
    static GXColor c_light = { 0xFF, 0xFF, 0x40, 0xFF };
    GXColor col;
    s32 tick;
    GfxOT* ot;
    Vec rv;
    Vec v;
    s32 dly;
    s32 g;
    s32 slot;
    u8* np;

    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B072Work));
        w->target = effect_get_arg_c();
        w->source = effect_get_arg_b();
        battle_model_center(w->target, &rv);
        if (rv.z >= 0.0f) {
            w->scale = -1.0f;
        } else {
            w->scale = 1.0f;
        }
        np = w->noise;
        for (g = 0; g < 256; g++) {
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
        battle_model_set_attach_joint(w->target, 0, 0x2F);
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
        battle_model_front_point(w->source, &v);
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
            s32 tslot = fx_find_free_tail(w->tails, 8);

            if (tslot >= 0) {
                s32 lf;

                lf = ((rand() >> 4) & 7) + 0x12;
                w->tails[tslot].life_max = lf;
                w->tails[tslot].life = lf;
                w->tails[tslot].delay = 0;
                w->tails[tslot].flags = 2;
                w->tails[tslot].tex = w->tex[1];
                w->tails[tslot].variant = 0;
                w->tails[tslot].nseg = 0x1E;
                w->tails[tslot].seed = (rand() >> 4) & 0xFF;
                w->tails[tslot].table = w->noise;
                w->tails[tslot].scale = 2.0f;
                w->tails[tslot].length = 0.9f;
                w->tails[tslot].dlength = 0.0f;
                w->tails[tslot].fade = 0xC;
                w->tails[tslot].color_a = c_tail_a;
                w->tails[tslot].color_a.r += (rand() >> 4) & 0x3F;
                w->tails[tslot].color_a.g += (rand() >> 4) & 0x3F;
                w->tails[tslot].color_b = c_tail_b;
                w->tails[tslot].pos = v;
            }
        }
        for (g = 0; g < 0x1E; g++) {
            slot = fx_find_free_mote(w->motes, 0x1E);
            if (slot >= 0) {
                s32 lf;

                dly = (rand() >> 4) & 7;
                lf = ((rand() >> 4) & 7) + 0x1A;
                w->motes[slot].life_max = lf;
                w->motes[slot].life = lf;
                w->motes[slot].delay = dly;
                w->motes[slot].flags = rand() & 0x30;
                w->motes[slot].tex = w->tex[3];
                w->motes[slot].variant = 0;
                w->motes[slot].blend = 0;
                w->motes[slot].color = c_mote;
                w->motes[slot].size = 0.3f;
                w->motes[slot].dsize = 0.35f;
                w->motes[slot].pos = v;
                w->motes[slot].vel.x = (f32)((rand() >> 4) % 170 - 85) / 100.0f;
                w->motes[slot].vel.y = (f32)((rand() >> 4) % 170 - 85) / 100.0f;
                w->motes[slot].vel.z = (f32)((rand() >> 4) % 170 - 85) / 100.0f;
            }
        }
        for (g = 0; g < 0x3C; g++) {
            s32 fslot = fx_find_free_flip(w->flips, 0x50);

            if (fslot >= 0) {
                s32 lf;

                dly = (rand() >> 4) & 7;
                lf = ((rand() >> 4) & 7) + 0x14;
                w->flips[fslot].life_max = lf;
                w->flips[fslot].life = lf;
                w->flips[fslot].delay = dly;
                w->flips[fslot].flags = 9;
                w->flips[fslot].color = c_flip;
                w->flips[fslot].size = 2.8f;
                w->flips[fslot].dsize = 0.0f;
                w->flips[fslot].accel = 0.0f;
                w->flips[fslot].wave = 1.3f;
                w->flips[fslot].pos = v;
                w->flips[fslot].vel.x = (f32)((rand() >> 4) % 410 - 205) / 100.0f;
                w->flips[fslot].vel.y = (f32)((rand() >> 4) % 410 - 205) / 100.0f;
                w->flips[fslot].vel.z = (f32)((rand() >> 4) % 410 - 205) / 100.0f;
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
    fx_flips_step(w->flips, ot, 0x50);
    fx_motes_step(w->motes, ot, 0x1E);
    fx_discs_step(w->discs, ot, 2);
    fx_tails_step(w->tails, ot, 8);
    return w->frame == 0x1D;
}
