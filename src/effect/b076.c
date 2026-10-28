/*
 * Effect module b076. Protocol and naming: effect/effect.h; the shared bodies are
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

#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0xA88 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x10F0 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x1664 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x1CC8 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x24F4 */
/* fx_tails_step is not called here and the linker strips it, but the original compiled it: its uv tables sit in the pool */
#include "effect/lib/tail/fx_tails_step.inc"
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x2A6C */
#include "effect/lib/tail/fx_tails2_step.inc" /* @text 0x3088 */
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
/* @text 0x30 _unresolved (size 0xA58) */

/*
 * The state of effect b076 (a burst, discs, two beams, sixteen tails that fly from the second
 * target toward the first and a large cloud of debris, with a light), in the slot's work area. It
 * is an image of nothing on disc: the module lays it out itself (0x397C bytes, cleared
 * when the effect starts).
 */
typedef struct B076Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex0;
    /* 0x0014 */ GameTexBuf* tex1;
    /* 0x0018 */ GameTexBuf* tex2;
    /* 0x001C */ GameTexBuf* tex3;
    /* 0x0020 */ FxDisc discs[4];
    /* 0x0120 */ FxBeam beams[2];
    /* 0x01A8 */ FxDebris debris[150];
    /* 0x2020 */ u8 unused2020[0x140];
    /* 0x2160 */ FxTail2 tails[16];
    /* 0x2560 */ FxBurst burst;
    /* 0x3858 */ FxLight light;
    /* 0x387C */ u8 noise[256];
} B076Work;

s32 _unresolved(B076Work* w, s32 cmd)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    static GXColor c_tail_a = { 0x80, 0x30, 0x30, 0x80 };
    static GXColor c_tail_b = { 0x80, 0x30, 0x30, 0x40 };
    static GXColor c_disc0a = { 0x00, 0x00, 0x00, 0x00 };
    static GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_disc1a = { 0x40, 0x00, 0x80, 0x00 };
    static GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_beam0 = { 0xC0, 0x60, 0x00, 0x00 };
    static GXColor c_beam1 = { 0x80, 0x80, 0x80, 0xC0 };
    static GXColor c_debris = { 0xC0, 0x20, 0x40, 0x80 };
    static GXColor c_light = { 0xFF, 0x60, 0x20, 0xFF };
    GfxOT* ot;
    Vec p[2];
    Vec tv;
    Vec v;
    GXColor col;
    f32 dx;
    f32 dz;
    f32 len;
    f32 dy;
    s32 i;
    s32 k;
    s32 tick;
    s32 slot;
    u8 ddly;
    u8* np;

    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B076Work));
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
        w->tex0 = (GameTexBuf*)asset_get_image(4, 0, 0x2B);
        w->tex1 = (GameTexBuf*)asset_get_image(4, 0, 0x26);
        w->tex2 = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
        w->tex3 = (GameTexBuf*)asset_get_image(4, 0, 0x36);
        battle_model_set_attach_joint(w->target, 0, 0xF);
        battle_model_set_attach_joint(w->target, 1, 0x13);
        battle_model_set_attach_joint(w->target, 2, 0x19);
        battle_model_set_attach_joint(w->target, 3, 0x1E);
        w->burst.mode = dbg_var_get(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0xD;
        w->burst.trigger[1] = 0x1C;
        w->burst.kind[0] = 1;
        w->burst.kind[1] = 0;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x18:
    case 0x25:
        battle_model_front_point(w->source, &v);
        v.y = 13.0f;
        for (k = 0; k < 8; k++) {
            slot = fx_find_free_tail2(w->tails, 16);
            if (slot >= 0) {
                w->tails[slot].life_max = 0x16;
                w->tails[slot].life = 0x16;
                w->tails[slot].delay = k * 2;
                w->tails[slot].flags = 2;
                w->tails[slot].tex = w->tex2;
                w->tails[slot].variant = 0xB;
                w->tails[slot].nseg = 0x23;
                w->tails[slot].seed = (rand() >> 4) & 0xFF;
                w->tails[slot].table = w->noise;
                w->tails[slot].scale = 0.899999976f;
                w->tails[slot].zscale = 3.5f;
                w->tails[slot].length = 1.29999995f;
                w->tails[slot].dlength = 0.0f;
                w->tails[slot].fade = 7;
                w->tails[slot].color_a = c_tail_a;
                w->tails[slot].color_b = c_tail_b;
                w->tails[slot].pos = v;
                battle_model_center(w->target, &p[0]);
                battle_model_center(w->source, &p[1]);
                dx = p[0].x - p[1].x;
                dz = p[0].z - p[1].z;
                dy = p[0].y - p[1].y;
                len = fx_sqrtf(dx * dx + dz * dz);
                w->tails[slot].rot.x = fx_atan2(len, dy);
                w->tails[slot].rot.y = fx_atan2(dx, dz);
                w->tails[slot].rot.z = 0.0f;
                if (w->frame == 0x18) {
                    w->tails[slot].rot.x -= 0.610865295f;
                    w->tails[slot].rot.y += 1.04719758f;
                } else {
                    w->tails[slot].rot.x += 0.349065870f;
                    w->tails[slot].rot.y -= 1.04719758f;
                }
            }
        }
        slot = fx_find_free_disc(w->discs, 4);
        if (slot >= 0) {
            w->discs[slot].life_max = 7;
            w->discs[slot].life = 7;
            w->discs[slot].delay = 3;
            w->discs[slot].flags = 0x80;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc0a;
            w->discs[slot].c2 = c_disc0b;
            w->discs[slot].radius = 40.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.0f;
            w->discs[slot].pos = v;
        }
        slot = fx_find_free_disc(w->discs, 4);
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
            w->discs[slot].dradius = 1.0f;
            w->discs[slot].pos = v;
        }
        slot = fx_find_free_beam(w->beams, 2);
        if (slot >= 0) {
            w->beams[slot].life_max = 0x18;
            w->beams[slot].life = 0x18;
            w->beams[slot].delay = 0;
            w->beams[slot].flags = 2;
            w->beams[slot].c0 = c_beam0;
            w->beams[slot].c1 = c_beam1;
            w->beams[slot].nseg = 0x50;
            w->beams[slot].seed = (rand() >> 4) & 0xFF;
            w->beams[slot].table = w->noise;
            w->beams[slot].scale = 3.0f;
            w->beams[slot].half = 0.800000012f;
            w->beams[slot].zscale = 1.0f;
            w->beams[slot].pos = v;
            w->beams[slot].drot.y = 0.0244346093f;
        }
        for (k = 0; k < 75; k++) {
            slot = fx_find_free_debris(w->debris, 150);
            if (slot >= 0) {
                ddly = (rand() >> 4) & 0xF;
                w->debris[slot].life_max = 0x20;
                w->debris[slot].life = 0x20;
                w->debris[slot].delay = ddly;
                w->debris[slot].flags = 1;
                w->debris[slot].tex = w->tex1;
                w->debris[slot].variant = 0;
                w->debris[slot].blend = 1;
                w->debris[slot].color = c_debris;
                w->debris[slot].size = 1.79999995f;
                w->debris[slot].dsize = -0.0199999996f;
                w->debris[slot].accel = -0.0599999987f;
                w->debris[slot].pos = v;
                w->debris[slot].vel.x = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
                w->debris[slot].vel.y = 0.449999988f + (f32)((rand() >> 4) % 220 - 0x6E) / 100.0f;
                w->debris[slot].vel.z = (f32)((rand() >> 4) % 190 - 0x5F) / 100.0f;
            }
        }
        w->light.life_max = 0x12;
        w->light.life = 0x12;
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
    fx_debris_step(w->debris, ot, 150);
    fx_discs_step(w->discs, ot, 4);
    fx_beams_step(w->beams, ot, 2);
    fx_tails2_step(w->tails, ot, 16);
    if (w->frame == 0x18 || w->frame == 0x25) {
        return 1;
    }
    return 0;
}
