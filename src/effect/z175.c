/*
 * Effect module z175. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxrkt.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x186C */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x1ED4 */
#include "effect/lib/burst/fx_burst_step_z175.inc" /* @text 0x2448 */
#include "effect/lib/rkt/fx_rkt_tubes_step.inc" /* @text 0x2AAC */
#include "effect/lib/rkt/fx_rkt_sparks_step.inc" /* @text 0x316C */
#include "effect/lib/rkt/fx_rkt_hprisms_step.inc" /* @text 0x34E0 */
#include "effect/lib/ring/fx_loops_step.inc" /* @text 0x3B9C */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x4044 */
#include "effect/lib/debris/fx_spinquads_step.inc" /* uncalled */
#include "effect/lib/debris/fx_halos_step.inc" /* @text 0x4660 */
#include "effect/lib/rkt/fx_rkt_flakes_step.inc" /* @text 0x4C54 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x505C */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x5888 */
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
/* @text 0x30 _unresolved (size 0x183C) */

/*
 * The state of effect z175 (Rocket Warrior's special attack: the first target turns to the second, fires sparks from
 * four attachment points, four exhaust tubes, homing prisms into its attachment point 0, then a burst at the second
 * target with debris, six rising columns of diamonds, forty flakes, a turning beam, discs, an elliptic loop and a
 * camera shake), in the slot's work area. It is an image of nothing on disc: the module lays it out itself
 * (0x3898 bytes, cleared when the effect starts).
 */
typedef struct Z175Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;   /* -1 or 1: the side the first target faces */
    /* 0x0010 */ GameTexBuf* tex[4];
    /* 0x0020 */ FxDisc discs[3];
    /* 0x00E0 */ FxBeam beams[1];
    /* 0x0124 */ FxRktTube tubes[4];
    /* 0x01F4 */ FxRktSpark sparks[30];
    /* 0x05B4 */ FxRktPrism prisms[50];
    /* 0x0CBC */ FxLoop loops[2];
    /* 0x0D5C */ FxRktFlake flakes[40];
    /* 0x157C */ FxDebris debris[8];
    /* 0x171C */ FxHalo halos[168];
    /* 0x2C1C */ Vec cpos[8]; /* the six rising columns (eight are started) */
    /* 0x2C7C */ Vec cvel[8];
    /* 0x2CDC */ f32 ang0;    /* the first target's turn (y) at the start */
    /* 0x2CE0 */ f32 ang1;    /* its turn towards the second target */
    /* 0x2CE4 */ f32 dang;    /* (ang1 - ang0) / 40 per frame */
    /* 0x2CE8 */ FxCamShake shake;
    /* 0x2D0C */ FxBurst2 burst;
    /* 0x3798 */ u8 noise[256];
} Z175Work;

static inline s16 fx_find_free_rkt_prism_z175(FxRktPrism* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

static inline s16 fx_find_free_rkt_flake(FxRktFlake* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

s32 _unresolved(void* arg, s32 cmd)
{
    /* ot declared before w gives w the target's register (lane SL303); an exact match needs w first again
       (docs/hard-functions.md, z175 rows) */
    GfxOT* ot;
    Z175Work* w = arg;
    Vec p1;
    Vec p0;
    Vec tv;
    Vec sv0;
    Vec sv;
    Vec d;
    f32 h;
    f32 amp;
    f32 ang;
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    s32 tick;
    s32 slot;
    u8* np;

    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(arg, 0, sizeof(Z175Work));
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
        w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 7);
        w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 2);
        w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
        w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x38);
        battle_model_set_attach_joint(w->target, 0, 0x4A);
        battle_model_set_attach_joint(w->target, 1, 0x4D);
        battle_model_set_attach_joint(w->target, 2, 0x4F);
        battle_model_set_attach_joint(w->target, 3, 0x14);
        battle_model_set_attach_joint(w->target, 4, 0x22);
        w->burst.mode = dbg_var_get(3);
        w->burst.target = w->target;
        w->burst.side = w->scale;
        w->burst.trigger[0] = 0xD;
        w->burst.kind[0] = 2;
        battle_model_get_rot(w->target, &tv);
        w->ang0 = tv.y;
        battle_model_center(w->target, &p0);
        battle_model_front_point(w->source, &p1);
        d.x = p1.x - p0.x;
        d.z = p1.z - p0.z;
        d.y = 0.0f;
        h = fx_sqrtf(d.x * d.x + d.z * d.z);
        p0.x = fx_atan2(h, d.y);
        p0.y = fx_atan2(d.x, d.z);
        p0.z = 0.0f;
        w->ang1 = p0.y;
        if (w->ang1 < -1.57079637f) {
            w->ang1 += 6.28318548f;
        }
        w->dang = (w->ang1 - w->ang0) / 40.0f;
        cam_get_eye(-1, &w->shake.eye);
        cam_get_interest(-1, &w->shake.interest);
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x28:
    case 0x2E:
    case 0x38:
    case 0x42:
        n = 0;
        switch (w->frame) {
        case 0x28:
            battle_model_attach_pos(w->target, 0, &p0);
            n = 10;
            break;
        case 0x2E:
            battle_model_attach_pos(w->target, 1, &p0);
            n = 10;
            break;
        case 0x38:
            battle_model_attach_pos(w->target, 2, &p0);
            n = 10;
            break;
        case 0x42:
            battle_model_attach_pos(w->target, 3, &p0);
            battle_model_attach_pos(w->target, 4, &p1);
            n = 20;
            break;
        }
        for (k = 0; k < n; k++) {
            slot = fx_find_free_rkt_spark(w->sparks, 30);
            if (slot >= 0) {
                s32 d;

                d = ((rand() >> 4) & 7) + 0xA;
                w->sparks[slot].life = w->sparks[slot].life_max = d;
                w->sparks[slot].delay = 0;
                w->sparks[slot].flags = 1;
                w->sparks[slot].grav = 9;
                w->sparks[slot].width = 0xF;
                if (k < 10) {
                    w->sparks[slot].pos = p0;
                } else {
                    w->sparks[slot].pos = p1;
                }
                w->sparks[slot].vel.x = (f32)((rand() >> 4) % 150 - 0x4B) / 100.0f;
                w->sparks[slot].vel.y = 0.800000012f + (f32)((rand() >> 4) % 150 - 0x4B) / 100.0f;
                w->sparks[slot].vel.z = (f32)((rand() >> 4) % 150 - 0x4B) / 100.0f;
            }
        }
        break;
    case 0x37:
        for (j = 0; j < 4; j++) {
            slot = fx_find_free_rkt_tube(w->tubes, 4);
            if (slot >= 0) {
                w->tubes[slot].life_max = 0x41;
                w->tubes[slot].life = 0x41;
                w->tubes[slot].delay = 0;
                w->tubes[slot].flags = 4;
                w->tubes[slot].nseg = 4;
                w->tubes[slot].tex = w->tex[0];
                w->tubes[slot].joint_a = 1;
                w->tubes[slot].joint_b = 0;
                w->tubes[slot].target = w->target;
                w->tubes[slot].rad_x = 1.0f;
                switch (j) {
                case 0:
                    w->tubes[slot].len = 12.0f;
                    w->tubes[slot].rad_z = 0.200000003f;
                    w->tubes[slot].vscroll = 0.200000003f;
                    break;
                case 1:
                    w->tubes[slot].len = 10.0f;
                    w->tubes[slot].rad_z = 1.0f;
                    w->tubes[slot].vscroll = 0.200000003f;
                    break;
                case 2:
                    w->tubes[slot].len = 8.0f;
                    w->tubes[slot].rad_z = 1.79999995f;
                    w->tubes[slot].vscroll = 0.100000001f;
                    break;
                case 3:
                    w->tubes[slot].len = 6.0f;
                    w->tubes[slot].rad_z = 2.0f;
                    w->tubes[slot].vscroll = 0.100000001f;
                    break;
                }
                /* the original writes both colours to color_a (color_b stays 0 from the start's clear) */
                w->tubes[slot].color_a = (GXColor){ 0x80, 0x80, 0x80, 0x00 };
                w->tubes[slot].color_a = (GXColor){ 0x80, 0x80, 0x80, 0x80 };
            }
        }
        w->discs[0].life_max = 0x4E;
        w->discs[0].life = 0x4E;
        w->discs[0].delay = 0;
        w->discs[0].flags = 0x86;
        w->discs[0].nseg = 9;
        w->discs[0].c1 = (GXColor){ 0x80, 0x40, 0x00, 0x00 };
        w->discs[0].c2 = (GXColor){ 0xC0, 0xC0, 0xC0, 0x30 };
        w->discs[0].radius = 10.0f;
        w->discs[0].width = 0.0f;
        w->discs[0].dradius = 0.0f;
        break;
    case 0x65:
        battle_model_attach_pos(w->target, 0, &p0);
        battle_model_attach_pos(w->target, 1, &p1);
        d.x = p1.x - p0.x;
        d.y = p1.y - p0.y;
        d.z = p1.z - p0.z;
        slot = fx_find_free_loop(w->loops, 2);
        if (slot >= 0) {
            w->loops[slot].life_max = 0x10;
            w->loops[slot].life = 0x10;
            w->loops[slot].delay = 0;
            w->loops[slot].flags = 1;
            w->loops[slot].color_b = (GXColor){ 0x80, 0x80, 0x80, 0x50 };
            w->loops[slot].color_a = (GXColor){ 0xA0, 0x20, 0x00, 0x00 };
            w->loops[slot].nseg = 9;
            w->loops[slot].rx = 5.0f;
            w->loops[slot].ry = 3.0f;
            w->loops[slot].drx = 2.5f;
            w->loops[slot].dry = 1.5f;
            w->loops[slot].pos = p0;
            h = fx_sqrtf(d.x * d.x + d.z * d.z);
            w->loops[slot].rot.x = fx_atan2(h, d.y);
            w->loops[slot].rot.y = fx_atan2(d.x, d.z);
            w->loops[slot].rot.z = 0.0f;
        }
        break;
    case 0x69:
        battle_model_front_point(w->source, &sv0);
        sv0.y = 13.0f;
        slot = fx_find_free_disc(w->discs, 3);
        if (slot >= 0) {
            w->discs[slot].life_max = 2;
            w->discs[slot].life = 2;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0xC0;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = (GXColor){ 0x00, 0x00, 0x00, 0x00 };
            w->discs[slot].c2 = (GXColor){ 0xC0, 0xC0, 0xC0, 0xC0 };
            w->discs[slot].radius = 70.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.0f;
            w->discs[slot].pos = sv0;
        }
        break;
    case 0x6A:
        battle_model_front_point(w->source, &sv0);
        sv0.y = 13.0f;
        for (i = 0; i < 8; i++) {
            s32 d;

            d = (rand() >> 4) & 3;
            w->debris[i].life_max = 0x20;
            w->debris[i].life = 0x20;
            w->debris[i].delay = d;
            w->debris[i].flags = rand() & 0x30;
            w->debris[i].tex = w->tex[2];
            w->debris[i].variant = 0;
            w->debris[i].blend = 1;
            w->debris[i].color = (GXColor){ 0xC0, 0x60, 0x10, 0xC0 };
            w->debris[i].size = 2.0f;
            w->debris[i].dsize = 0.699999988f;
            w->debris[i].accel = -0.00999999978f;
            w->debris[i].pos = sv0;
            switch (i) {
            case 0:
                w->debris[i].dsize = 1.0f;
                break;
            case 1:
                break;
            case 2:
                w->debris[i].pos.y += 5.0f;
                break;
            case 3:
                w->debris[i].pos.y = w->debris[i].pos.y - 5.0f;
                break;
            case 4:
                w->debris[i].pos.x += 5.0f;
                break;
            case 5:
                w->debris[i].pos.x = w->debris[i].pos.x - 5.0f;
                break;
            case 6:
                /* the original moves entries 6 and 7 the same way (no +z) */
                w->debris[i].pos.z = w->debris[i].pos.z - 5.0f;
                break;
            case 7:
                w->debris[i].pos.z = w->debris[i].pos.z - 5.0f;
                break;
            }
            w->debris[i].vel.x = (f32)((rand() >> 4) % 100 - 0x32) / 100.0f;
            w->debris[i].vel.y = 0.5f + (f32)((rand() >> 4) % 100 - 0x32) / 100.0f;
            w->debris[i].vel.z = (f32)((rand() >> 4) % 100 - 0x32) / 100.0f;
        }
        for (i = 0; i < 8; i++) {
            ang = 3.14159274f * (f32)(i * 60) / 180.0f;
            w->cvel[i].x = 4.0f * (f32)cos(ang);
            w->cvel[i].z = 4.0f * (f32)sin(ang);
            w->cvel[i].y = 4.0f + (f32)((rand() >> 4) % 250 - 0x7D) / 100.0f;
            w->cpos[i] = sv0;
        }
        for (i = 0; i < 40; i++) {
            slot = fx_find_free_rkt_flake(w->flakes, 40);
            if (slot >= 0) {
                s32 d;

                d = (rand() >> 4) & 7;
                w->flakes[slot].life = w->flakes[slot].life_max = 0x2A;
                w->flakes[slot].delay = d;
                w->flakes[slot].spin[0] = (rand() >> 4) & 0x1F;
                w->flakes[slot].spin[1] = (rand() >> 4) & 0x1F;
                w->flakes[slot].spin[2] = (rand() >> 4) & 0x1F;
                w->flakes[slot].size = 3.4000001f;
                w->flakes[slot].shape = (rand() >> 4) & 3;
                w->flakes[slot].accel = -0.0599999987f;
                w->flakes[slot].pos = sv0;
                w->flakes[slot].vel.x = (f32)((rand() >> 4) % 260 - 0x82) / 100.0f;
                w->flakes[slot].vel.y = 1.39999998f + (f32)((rand() >> 4) % 180 - 0x5A) / 100.0f;
                w->flakes[slot].vel.z = (f32)((rand() >> 4) % 260 - 0x82) / 100.0f;
            }
        }
        w->beams[0].life_max = 0x24;
        w->beams[0].life = 0x24;
        w->beams[0].delay = 0;
        w->beams[0].flags = 2;
        w->beams[0].c0 = (GXColor){ 0x80, 0x80, 0x00, 0x00 };
        w->beams[0].c1 = (GXColor){ 0x80, 0x80, 0x80, 0x20 };
        w->beams[0].nseg = 0x78;
        w->beams[0].seed = (rand() >> 4) & 0xFF;
        w->beams[0].table = w->noise;
        w->beams[0].scale = 2.5f;
        w->beams[0].half = 1.0f;
        w->beams[0].pos = sv0;
        w->beams[0].drot.y = 0.0174532924f;
        slot = fx_find_free_disc(w->discs, 3);
        if (slot >= 0) {
            w->discs[slot].life_max = 0x26;
            w->discs[slot].life = 0x26;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0x84;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = (GXColor){ 0x90, 0x40, 0x00, 0x00 };
            w->discs[slot].c2 = (GXColor){ 0x90, 0x80, 0x80, 0x80 };
            w->discs[slot].radius = 5.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.5f;
            w->discs[slot].pos = sv0;
        }
        w->shake.life_max = 0x18;
        w->shake.life = 0x18;
        w->shake.delay = 0;
        w->shake.amp = 18.0f;
        w->shake.factor = 0.699999988f;
        break;
    case 0x78:
        p0.y = w->ang0;
        p0.z = 0.0f;
        p0.x = 0.0f;
        battle_model_set_rot(w->target, &p0);
        break;
    case 0x99:
        return 5;
    }
    if (w->frame >= 0xA && w->frame <= 0x32) {
        p0.z = 0.0f;
        p0.x = 0.0f;
        p0.y = w->ang0 + w->dang * (f32)(w->frame - 0xA);
        battle_model_set_rot(w->target, &p0);
    }
    if (w->frame >= 0x46 && w->frame <= 0x5B) {
        battle_model_attach_pos(w->target, 0, &p0);
        for (i = 0; i < 6; i++) {
            slot = fx_find_free_rkt_prism_z175(w->prisms, 50);
            if (slot >= 0) {
                w->prisms[slot].life = w->prisms[slot].life_max = 8;
                w->prisms[slot].delay = 0;
                w->prisms[slot].flags = 0x43;
                w->prisms[slot].target = w->target;
                w->prisms[slot].joint = 0;
                w->prisms[slot].half = 0.5f;
                w->prisms[slot].c1 = (GXColor){ 0xC0, 0x60, 0x40, 0x40 };
                w->prisms[slot].c2 = (GXColor){ 0xC0, 0x40, 0x00, 0x00 };
                w->prisms[slot].head = p0;
                w->prisms[slot].head.z = w->prisms[slot].head.z + (f32)(((rand() >> 4) % 40) * 200 - 4000) / 100.0f;
                w->prisms[slot].head.x = w->prisms[slot].head.x + (f32)(((rand() >> 4) % 40) * 200 - 4000) / 100.0f;
                w->prisms[slot].head.y = w->prisms[slot].head.y + (f32)(((rand() >> 4) % 40) * 200 - 4000) / 100.0f;
            }
        }
    }
    if (w->frame >= 0x6A && w->frame <= 0x7A) {
        for (i = 0; i < 6; i++) {
            w->cvel[i].y = w->cvel[i].y - 0.400000006f;
            w->cpos[i].x = w->cpos[i].x + w->cvel[i].x;
            w->cpos[i].y = w->cpos[i].y + w->cvel[i].y;
            w->cpos[i].z = w->cpos[i].z + w->cvel[i].z;
            if (!(w->frame & 1)) {
                for (k = 0; k < 3; k++) {
                    slot = fx_find_free_halo(w->halos, 168);
                    if (slot >= 0) {
                        if (k == 2) {
                            w->halos[slot].flags = 1;
                            w->halos[slot].life_max = 0x1E;
                            w->halos[slot].life = 0x1E;
                            w->halos[slot].delay = 0;
                        } else {
                            w->halos[slot].flags = 0;
                            w->halos[slot].life_max = 0x1A;
                            w->halos[slot].life = 0x1A;
                            w->halos[slot].delay = 0;
                        }
                        w->halos[slot].r = 2.79999995f;
                        w->halos[slot].dr = 0.449999988f;
                        w->halos[slot].ang = 90.0f + (f32)(((rand() >> 4) % 90) * 200 - 9000) / 100.0f;
                        w->halos[slot].dang = (f32)((rand() >> 4) % 250 - 0x7D) / 100.0f;
                        w->halos[slot].pos = w->cpos[i];
                        w->halos[slot].pos.x = w->halos[slot].pos.x + (f32)((rand() >> 4) % 650 - 0x145) / 100.0f;
                        w->halos[slot].pos.y = w->halos[slot].pos.y + (f32)((rand() >> 4) % 650 - 0x145) / 100.0f;
                        w->halos[slot].pos.z = w->halos[slot].pos.z + (f32)((rand() >> 4) % 650 - 0x145) / 100.0f;
                    }
                }
            }
        }
    }
    if (w->frame >= 0x37 && w->frame < 0x78) {
        battle_model_attach_pos(w->target, 0, &p0);
        battle_model_attach_pos(w->target, 1, &p1);
        w->discs[0].pos.x = p0.x;
        w->discs[0].pos.y = p0.y;
        w->discs[0].pos.z = p0.z;
    }
    fx_burst_step_z175(&w->burst, ot, w->frame);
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
                amp = -w->shake.amp;
            } else {
                amp = w->shake.amp;
            }
            sv = w->shake.eye;
            sv.y += amp;
            cam_set_eye(-1, &sv);
            sv = w->shake.interest;
            sv.y += amp;
            cam_set_interest(-1, &sv);
        }
    }
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(w->beams, ot, 1);
    fx_rkt_tubes_step(w->tubes, ot, 4);
    fx_debris_step(w->debris, ot, 8);
    fx_rkt_sparks_step(w->sparks, ot, 30);
    fx_rkt_hprisms_step(w->prisms, ot, 50);
    fx_loops_step(w->loops, ot, 2);
    fx_halos_step(w->halos, ot, 168);
    fx_rkt_flakes_step(w->flakes, ot, 40);
    return w->frame == 0x6A;
}
