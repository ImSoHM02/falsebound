/*
 * Effect module z162. Protocol and naming: effect/effect.h; the shared bodies are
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

/* fx_flash_step is not called in z162; the original module carried the library body (its uv templates and 240.0 sit
 * in the pool after the common prefix, before fx_shards_step's literals) and the linker stripped it. */
#include "effect/lib/prim/fx_flash_step.inc"
#include "effect/lib/debris/fx_shards_step.inc" /* @text 0x7E0 */
#include "effect/lib/prim/fx_blur_step.inc" /* @text 0xB84 */
#include "effect/lib/prim/fx_screenglow_step.inc" /* @text 0x1278 */
#include "effect/lib/beam/fx_beams2_step.inc" /* @text 0x18D4 */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3_cam.inc" /* @text 0x4 */
/* @text 0x34 _unresolved */

/*
 * The state of effect z162 (a zoom blur and a screen glow round the model, 200 tumbling shards that spray from
 * above, a beam and a camera shake), in the slot's work area. It is an image of nothing on disc: the module lays
 * it out itself (0x2A6C bytes, cleared when the effect starts).
 */
typedef struct Z162Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target; /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source; /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;
    /* 0x0010 */ GameTexBuf* tex[4];
    /* 0x0020 */ u8 pad20[0x10];
    /* 0x0030 */ FxShard shards[200];
    /* 0x28D0 */ FxBlur blur;
    /* 0x28E4 */ FxScreenGlow glow;
    /* 0x2904 */ FxBeam beam;
    /* 0x2948 */ FxCamShake shake;
    /* 0x296C */ u8 noise[256];
} Z162Work;

/*
 * Starts a shard's life: the retail spawn calls rand() for the delay before it stores life and life_max, which is
 * the argument evaluation of an inline helper.
 */
static inline void fx_shard_start(FxShard* s, u8 life, u8 delay)
{
    s->life = s->life_max = life;
    s->delay = delay;
    s->flags = 0;
}

s32 _unresolved(Z162Work* w, s32 cmd)
{
    static GXColor c_blur = { 0x80, 0x80, 0x80, 0x30 };
    static GXColor c_glow1 = { 0x80, 0x80, 0x80, 0x70 };
    static GXColor c_glow2 = { 0x80, 0x80, 0x80, 0x50 };
    static GXColor c_shard = { 0xC0, 0xC0, 0x10, 0xFF };
    static GXColor c_beam0 = { 0x10, 0x10, 0x10, 0x10 };
    static GXColor c_beam1 = { 0x00, 0x00, 0x00, 0x00 };
    GfxOT* ot;
    Vec tv;
    Vec v;
    Vec sv;
    f32 d;
    s32 i;
    s32 tick;
    s32 slot;
    u8* np;

    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(Z162Work));
        w->target = effect_get_arg_c();
        w->source = effect_get_arg_b();
        battle_model_center(w->target, &tv);
        if (tv.z >= 0.0f) {
            w->scale = -1.0f;
        } else {
            w->scale = 1.0f;
        }
        np = w->noise;
        for (slot = 0; slot < 256; slot++) {
            *np = (rand() >> 4) & 0xFF;
            np++;
        }
        w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2B);
        w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x26);
        w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
        w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x36);
        cam_get_eye(-1, &w->shake.eye);
        cam_get_interest(-1, &w->shake.interest);
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x28:
        w->blur.life_max = 0x3A;
        w->blur.life = 0x3A;
        w->blur.delay = 0;
        w->blur.flags = 0;
        w->blur.color = c_blur;
        w->blur.step = 0.01f;
        w->blur.count = 0;
        w->blur.blend = 1;
        w->blur.handle = w->target;
        break;
    case 0x62:
        v.y = 10.0f;
        v.x = 0.0f;
        v.z = 40.0f * w->scale;
        w->glow.life_max = 0x38;
        w->glow.life = 0x38;
        w->glow.delay = 0;
        w->glow.flags = 1;
        w->glow.color1 = c_glow1;
        w->glow.color2 = c_glow2;
        w->glow.inset = 0.01f;
        w->glow.blend = 1;
        w->glow.pos = v;
        model_play_set(0x16, 1);
        for (i = 0; i < 200; i++) {
            slot = fx_find_free_shard(w->shards, 200);
            if (slot >= 0) {
                fx_shard_start(&w->shards[slot], 0x12, (rand() >> 4) & 0xF);
                w->shards[slot].spin[0] = (rand() >> 4) & 0x3F;
                w->shards[slot].spin[1] = (rand() >> 4) & 0x3F;
                w->shards[slot].spin[2] = (rand() >> 4) & 0x3F;
                w->shards[slot].size = 10.0f + (f32)((rand() >> 4) % 4 * 200 - 400) / 100.0f;
                w->shards[slot].blend = 2;
                w->shards[slot].color = c_shard;
                w->shards[slot].pos.x = (f32)((rand() >> 4) % 80 * 200 - 8000) / 100.0f;
                w->shards[slot].pos.y = -5.0f + (f32)((rand() >> 4) % 30 * 200 - 3000) / 100.0f;
                w->shards[slot].pos.z = (f32)((rand() >> 4) % 40 * 200 - 4000) / 100.0f;
                w->shards[slot].vel.x = 2.0f + (f32)((rand() >> 4) % 3 * 200 - 300) / 100.0f;
                w->shards[slot].vel.y = 2.0f + (f32)((rand() >> 4) % 3 * 200 - 300) / 100.0f;
                w->shards[slot].vel.z = 3.0f + (f32)((rand() >> 4) % 2 * 200 - 200) / 100.0f;
            }
        }
        w->beam.life_max = 0x20;
        w->beam.life = 0x20;
        w->beam.delay = 0;
        w->beam.flags = 2;
        w->beam.c0 = c_beam0;
        w->beam.c1 = c_beam1;
        w->beam.nseg = 0xC8;
        w->beam.seed = (rand() >> 4) & 0xFF;
        w->beam.table = w->noise;
        w->beam.scale = 50.0f;
        w->beam.half = 1.0f;
        w->beam.pos = v;
        w->shake.life_max = 0x10;
        w->shake.life = 0x10;
        w->shake.delay = 0;
        w->shake.amp = 50.0f;
        w->shake.factor = 0.7f;
        break;
    case 0x8C:
        model_play_anim(0x16, 2);
        break;
    case 0xAA:
        return 5;
    }
    if (w->frame < 0x62 && (w->frame & 1) && w->blur.count < 8) {
        w->blur.count++;
    }
    if (w->shake.life == 0) {
        tick = 0;
    } else if (w->shake.delay != 0) {
        w->shake.delay--;
        tick = 0;
    } else {
        w->shake.life--;
        tick = 1;
    }
    if (tick != 0) {
        if (w->shake.life == 0) {
            cam_set_eye(-1, &w->shake.eye);
            cam_set_interest(-1, &w->shake.interest);
        } else {
            if (((w->shake.life_max - w->shake.life) & 1) != 0) {
                if (w->shake.factor != 0.0f) {
                    w->shake.amp = w->shake.amp * w->shake.factor;
                }
                d = -w->shake.amp;
            } else {
                d = w->shake.amp;
            }
            sv = w->shake.eye;
            sv.y += d;
            cam_set_eye(-1, &sv);
            sv = w->shake.interest;
            sv.y += d;
            cam_set_interest(-1, &sv);
        }
    }
    fx_beams2_step(&w->beam, ot, 1);
    fx_blur_step(&w->blur, ot, 1);
    fx_shards_step(w->shards, ot, 200);
    fx_screenglow_step(&w->glow, ot, 1);
    if (w->frame >= 0x62 && w->frame < 0x82) {
        return 3;
    }
    return 0;
}
