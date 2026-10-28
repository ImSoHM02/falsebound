/*
 * Effect module b060. Protocol and naming: effect/effect.h; the shared bodies are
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

#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x974 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0xFDC */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x1550 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x1BB4 */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x23E0 */
#include "effect/lib/debris/fx_motes_step.inc" /* @text 0x29FC */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x31CC */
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
/* @text 0x30 _unresolved (size 0x944) */

/*
 * The state of effect b060 (a burst, motes, debris, discs and tails that follow the
 * target model and light it), in the slot's work area. It is an image of nothing on
 * disc: the module lays it out itself (0x3500 bytes, cleared when the effect starts).
 */
typedef struct B060Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex0;
    /* 0x0014 */ GameTexBuf* tex1;
    /* 0x0018 */ GameTexBuf* tex2;
    /* 0x001C */ GameTexBuf* tex3;
    /* 0x0020 */ GameTexBuf* tex4;
    /* 0x0024 */ FxDisc discs[2];
    /* 0x00A4 */ u8 pad00a4[0x2B4 - 0xA4];
    /* 0x02B4 */ FxMote motes[40];
    /* 0x0AD4 */ FxDebris debris[100];
    /* 0x1F24 */ FxTail tails[8];
    /* 0x20E4 */ FxBurst burst;
    /* 0x33DC */ FxLight light;
    /* 0x3400 */ u8 noise[256];
} B060Work;

s32 _unresolved(B060Work* w, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static GXColor c_disc_a = { 0x40, 0x00, 0x40, 0x40 };
    static GXColor c_disc_b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_tail_a = { 0x80, 0x40, 0x30, 0x80 };
    static GXColor c_tail_b = { 0xA0, 0x60, 0x30, 0x60 };
    static GXColor c_debris = { 0xC0, 0x60, 0x40, 0x80 };
    static GXColor c_light = { 0xFF, 0xC0, 0x40, 0xFF };
    GfxOT* ot;
    Vec tv;
    Vec v;
    GXColor col;
    s32 k;
    s32 tick;
    s32 slot;
    u8* np;
    s32 dly;

    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B060Work));
        w->target = effect_get_arg_c();
        w->source = effect_get_arg_b();
        battle_model_center(w->target, &tv);
        if (tv.z >= 0.0f) {
            w->scale = -1.0f;
        } else {
            w->scale = 1.0f;
        }
        np = w->noise;
        for (cmd = 0; cmd < 256; cmd++) {
            *np = (rand() >> 4) & 0xFF;
            np++;
        }
        w->tex0 = (GameTexBuf*)asset_get_image(4, 0, 0x2B);
        w->tex1 = (GameTexBuf*)asset_get_image(4, 0, 7);
        w->tex2 = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
        w->tex3 = (GameTexBuf*)asset_get_image(4, 0, 1);
        w->tex4 = (GameTexBuf*)asset_get_image(4, 0, 0x26);
        w->burst.mode = dbg_var_get(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0xF;
        w->burst.trigger[1] = 0x20;
        w->burst.kind[0] = 1;
        w->burst.kind[1] = 0;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x4B:
    case 0x3A:
        battle_model_front_point(w->source, &v);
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
            w->discs[slot].radius = 25.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.0f;
            w->discs[slot].pos = v;
        }
        for (k = 0; k < 4; k++) {
            s32 tslot = fx_find_free_tail(w->tails, 8);
            
            if (tslot >= 0) {
                s32 lf;

                lf = ((rand() >> 4) & 7) + 0x12;
                w->tails[tslot].life_max = lf;
                w->tails[tslot].life = lf;
                w->tails[tslot].delay = 0;
                w->tails[tslot].flags = 2;
                w->tails[tslot].tex = w->tex1;
                w->tails[tslot].variant = 0;
                w->tails[tslot].nseg = 0x19;
                w->tails[tslot].seed = (rand() >> 4) & 0xFF;
                w->tails[tslot].table = w->noise;
                w->tails[tslot].scale = 2.0f;
                w->tails[tslot].length = 0.300000012f;
                w->tails[tslot].dlength = 0.0f;
                w->tails[tslot].fade = 9;
                w->tails[tslot].color_a = c_tail_a;
                w->tails[tslot].color_a.r += (rand() >> 4) & 0x3F;
                w->tails[tslot].color_a.g += (rand() >> 4) & 0x3F;
                w->tails[tslot].color_b = c_tail_b;
                w->tails[tslot].pos = v;
            }
        }
        for (k = 0; k < 20; k++) {
            slot = fx_find_free_mote(w->motes, 40);
            if (slot >= 0) {
                s32 lf;

                dly = (rand() >> 4) & 7;
                lf = ((rand() >> 4) & 7) + 0x18;
                w->motes[slot].life_max = lf;
                w->motes[slot].life = lf;
                w->motes[slot].delay = dly;
                w->motes[slot].flags = rand() & 0x30;
                w->motes[slot].tex = w->tex3;
                w->motes[slot].variant = 0;
                w->motes[slot].blend = 0;
                w->motes[slot].color.r = ((rand() >> 4) & 0xF) + 0x80;
                w->motes[slot].color.g = ((rand() >> 4) & 0xF) + 0x80;
                w->motes[slot].color.b = ((rand() >> 4) & 0xF) + 0x80;
                w->motes[slot].color.a = 0x60;
                w->motes[slot].size = 0.300000012f;
                w->motes[slot].dsize = 0.400000006f;
                w->motes[slot].pos = v;
                w->motes[slot].vel.x = (f32)((rand() >> 4) % 180 - 0x5A) / 100.0f;
                w->motes[slot].vel.y = (f32)((rand() >> 4) % 180 - 0x5A) / 100.0f;
                w->motes[slot].vel.z = (f32)((rand() >> 4) % 180 - 0x5A) / 100.0f;
            }
        }
        for (k = 0; k < 45; k++) {
            s32 slot3 = fx_find_free_debris(w->debris, 100);

            if (slot3 >= 0) {
                s32 dly;

                dly = (rand() >> 4) & 0xF;
                w->debris[slot3].life_max = 0x24;
                w->debris[slot3].life = 0x24;
                w->debris[slot3].delay = dly;
                w->debris[slot3].flags = 0x41;
                w->debris[slot3].tex = w->tex4;
                w->debris[slot3].variant = 0;
                w->debris[slot3].blend = 1;
                w->debris[slot3].color = c_debris;
                w->debris[slot3].size = 1.5f;
                w->debris[slot3].dsize = -0.0299999993f;
                w->debris[slot3].accel = -0.0399999991f;
                w->debris[slot3].pos = v;
                w->debris[slot3].vel.x = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
                w->debris[slot3].vel.y = 0.300000012f + (f32)((rand() >> 4) % 220 - 0x6E) / 100.0f;
                w->debris[slot3].vel.z = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
            }
        }
        w->light.life_max = 0x10;
        w->light.life = 0x10;
        w->light.delay = 0;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.0f;
        w->light.color = c_light;
        w->light.pos = v;
        break;
    case 0x80:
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
    fx_debris_step(w->debris, ot, 100);
    fx_motes_step(w->motes, ot, 40);
    fx_discs_step(w->discs, ot, 2);
    fx_tails_step(w->tails, ot, 8);
    if (w->frame == 0x3A || w->frame == 0x4B) {
        return 1;
    }
    return 0;
}
