/*
 * Effect module b059. Protocol and naming: effect/effect.h; the shared bodies are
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

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/common/light_step_c.inc"
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0xC2C */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x1458 */
#include "effect/lib/tail/fx_tails_step.inc" /* not called: the linker strips it; its uv tables stay in the pool */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x19D0 */
#include "effect/lib/tail/fx_tails2_step.inc" /* @text 0x1FEC */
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
/* @text 0x30 _unresolved (size 0xBFC) */

/*
 * The state of effect b059 (discs, two beams, eighteen tails that fan out from the second target
 * toward the first and two kinds of debris, with a light), in the slot's work area. It is an
 * image of nothing on disc: the module lays it out itself (0x1BA0 bytes, cleared when the effect
 * starts).
 */
typedef struct B059Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex0;
    /* 0x0014 */ GameTexBuf* tex1;
    /* 0x0018 */ GameTexBuf* tex2;
    /* 0x001C */ GameTexBuf* tex3;
    /* 0x0020 */ GameTexBuf* tex4;
    /* 0x0024 */ FxDebris debris[100];
    /* 0x1474 */ FxDisc discs[4];
    /* 0x1574 */ FxBeam beams[2];
    /* 0x15FC */ FxTail2 tails[18];
    /* 0x1A7C */ FxLight light;
    /* 0x1AA0 */ u8 noise[256];
} B059Work;

/*
 * The work area comes in as a byte pointer that the function reuses as the cursor of the noise
 * table (the original keeps the parameter and its B059Work view in two registers, memset gets the
 * parameter); the colour tables are writable statics (include/effect/effect.h).
 */
s32 _unresolved(u8* np, s32 cmd)
{
    static GXColor c_tail_a = { 0xC0, 0x30, 0x10, 0x90 };
    static GXColor c_tail_b = { 0xC0, 0x30, 0x10, 0x60 };
    static GXColor c_disc0a = { 0x00, 0x00, 0x00, 0x00 };
    static GXColor c_disc0b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_disc1a = { 0x00, 0x00, 0x80, 0x00 };
    static GXColor c_disc1b = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static GXColor c_debris_a = { 0x40, 0x60, 0x80, 0xA0 };
    static GXColor c_debris_b = { 0x30, 0x70, 0xC0, 0xC0 };
    static GXColor c_beam0 = { 0x00, 0x00, 0x80, 0x00 };
    static GXColor c_beam1 = { 0x80, 0x80, 0x80, 0x60 };
    static GXColor c_light = { 0x60, 0x60, 0xFF, 0xFF };
    Vec pt[2];
    Vec tv;
    Vec v;
    GXColor col;
    f32 dx;
    f32 dz;
    f32 len;
    s32 i;
    s32 k;
    s32 j;
    s32 tick;
    s32 slot;
    B059Work* w;
    GfxOT* ot;

    w = (B059Work*)np;
    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(np, 0, sizeof(B059Work));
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
        w->tex3 = (GameTexBuf*)asset_get_image(4, 0, 0x14);
        w->tex4 = (GameTexBuf*)asset_get_image(4, 0, 0x12);
        battle_model_set_attach_joint(w->target, 0, 0x57);
        battle_model_set_attach_joint(w->target, 1, 0x60);
        battle_model_set_attach_joint(w->target, 2, 0x45);
        battle_model_set_attach_joint(w->target, 3, 0x53);
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x28:
        battle_model_front_point(w->source, &v);
        v.y = 12.0f;
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 3; k++) {
                slot = fx_find_free_tail2(w->tails, 18);
                if (slot >= 0) {
                    w->tails[slot].life_max = 0x1A;
                    w->tails[slot].life = 0x1A;
                    w->tails[slot].delay = k * 4;
                    w->tails[slot].flags = 3;
                    w->tails[slot].tex = w->tex1;
                    w->tails[slot].variant = 0;
                    w->tails[slot].nseg = 0x23;
                    w->tails[slot].seed = (rand() >> 4) & 0xFF;
                    w->tails[slot].table = w->noise;
                    w->tails[slot].scale = 0.699999988f;
                    w->tails[slot].zscale = 3.0f;
                    w->tails[slot].length = 1.0f;
                    w->tails[slot].dlength = 0.0f;
                    w->tails[slot].fade = 9;
                    w->tails[slot].color_a = c_tail_a;
                    w->tails[slot].color_b = c_tail_b;
                    w->tails[slot].pos = v;
                    battle_model_center(w->target, &pt[0]);
                    battle_model_center(w->source, &pt[1]);
                    dx = pt[0].x - pt[1].x;
                    dz = pt[0].z - pt[1].z;
                    len = fx_sqrtf(dx * dx + dz * dz);
                    w->tails[slot].rot.x = fx_atan2(len, 0.0f);
                    w->tails[slot].rot.y = fx_atan2(dx, dz);
                    w->tails[slot].rot.z = 0.0f;
                    w->tails[slot].rot.x -= 0.523598790f;
                    if ((j & 1) != 0) {
                        w->tails[slot].rot.y += 0.872664630f;
                    } else {
                        w->tails[slot].rot.y -= 0.872664630f;
                    }
                }
            }
        }
        slot = fx_find_free_disc(w->discs, 4);
        if (slot >= 0) {
            w->discs[slot].life_max = 8;
            w->discs[slot].life = 8;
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
        slot = fx_find_free_disc(w->discs, 4);
        if (slot >= 0) {
            w->discs[slot].life_max = 0x1A;
            w->discs[slot].life = 0x1A;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 4;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc1a;
            w->discs[slot].c2 = c_disc1b;
            w->discs[slot].radius = 2.0f;
            w->discs[slot].width = 2.0f;
            w->discs[slot].dradius = 1.20000005f;
            w->discs[slot].pos = v;
        }
        for (k = 0; k < 8; k++) {
            slot = fx_find_free_debris(w->debris, 100);
            if (slot >= 0) {
                w->debris[slot].life = w->debris[slot].life_max = 0x22;
                w->debris[slot].delay = 0;
                w->debris[slot].flags = rand() & 0x30;
                w->debris[slot].tex = w->tex4;
                w->debris[slot].variant = 0;
                w->debris[slot].blend = 1;
                w->debris[slot].color = c_debris_a;
                w->debris[slot].size = 3.5f;
                w->debris[slot].dsize = 0.5f;
                w->debris[slot].accel = -0.00999999978f;
                w->debris[slot].pos = v;
                /* the original indexes the velocity by the loop counter, not by slot */
                w->debris[k].vel.x = (f32)((rand() >> 4) % 80 - 0x28) / 100.0f;
                w->debris[k].vel.y = 0.200000003f + (f32)((rand() >> 4) % 80 - 0x28) / 100.0f;
                w->debris[k].vel.z = (f32)((rand() >> 4) % 80 - 0x28) / 100.0f;
            }
        }
        for (k = 0; k < 80; k++) {
            slot = fx_find_free_debris(w->debris, 100);
            if (slot >= 0) {
                u8 ddly;
                s32 lf;

                ddly = (rand() >> 4) & 0xF;
                lf = ((rand() >> 4) & 7) + 0x1C;
                w->debris[slot].life_max = lf;
                w->debris[slot].life = lf;
                w->debris[slot].delay = ddly;
                w->debris[slot].flags = 8;
                w->debris[slot].tex = w->tex3;
                w->debris[slot].variant = 0;
                w->debris[slot].blend = 1;
                w->debris[slot].color = c_debris_b;
                w->debris[slot].size = 0.800000012f + (f32)((rand() >> 4) % 90 - 0x2D) / 100.0f;
                w->debris[slot].dsize = 0.0f;
                w->debris[slot].accel = -0.0500000007f;
                w->debris[slot].pos = v;
                w->debris[slot].vel.x = (f32)((rand() >> 4) % 180 - 0x5A) / 100.0f;
                w->debris[slot].vel.y = 0.899999976f + (f32)((rand() >> 4) % 180 - 0x5A) / 100.0f;
                w->debris[slot].vel.z = (f32)((rand() >> 4) % 180 - 0x5A) / 100.0f;
            }
        }
        slot = fx_find_free_beam(w->beams, 2);
        if (slot >= 0) {
            w->beams[slot].life_max = 0x18;
            w->beams[slot].life = 0x18;
            w->beams[slot].delay = 0;
            w->beams[slot].flags = 2;
            w->beams[slot].c0 = c_beam0;
            w->beams[slot].c1 = c_beam1;
            w->beams[slot].nseg = 0x3C;
            w->beams[slot].seed = (rand() >> 4) & 0xFF;
            w->beams[slot].table = w->noise;
            w->beams[slot].scale = 2.5f;
            w->beams[slot].half = 0.699999988f;
            w->beams[slot].zscale = 1.0f;
            w->beams[slot].pos = v;
            w->beams[slot].drot.y = 0.0209439527f;
        }
        w->light.life_max = 0x1C;
        w->light.life = 0x1C;
        w->light.delay = 3;
        w->light.flags = 0;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 4.0f;
        w->light.color = c_light;
        w->light.pos = v;
        break;
    case 0x64:
        return 5;
    }
    fx_light_step_c(&w->light, &col);
    fx_discs_step(w->discs, ot, 4);
    fx_beams_step(w->beams, ot, 2);
    fx_tails2_step(w->tails, ot, 18);
    fx_debris_step(w->debris, ot, 100);
    return w->frame == 0x28;
}
