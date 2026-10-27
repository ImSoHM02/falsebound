/*
 * Effect module b120. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxrkt.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x1364 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x19CC */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x1F40 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x276C */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x2CE4 */
#include "effect/lib/rkt/fx_rkt_tubes_step.inc" /* @text 0x3300 */
#include "effect/lib/rkt/fx_rkt_sparks_step.inc" /* @text 0x39C0 */
#include "effect/lib/common/light_step_c.inc"
#include "effect/lib/common/shake_step.inc"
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
/* @text 0x30 _unresolved (size 0x1334) */

/*
 * The state of effect b120 (a rocket launch: eight exhaust tubes from the two arm points of the first target, fifty
 * debris, two hundred falling sparks, a hundred sprites, twelve rings, three discs, sixteen beams, a light and a
 * camera shake), in the slot's work area. It is an image of nothing on disc: the module lays it out itself
 * (0x3F04 bytes, cleared when the effect starts).
 */
typedef struct B120Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;   /* -1 or 1: the side the first target faces */
    /* 0x0010 */ s32 mode;    /* dbg_var_get(3) */
    /* 0x0014 */ GameTexBuf* tex[5];
    /* 0x0028 */ FxDebris debris[50];
    /* 0x0A50 */ FxDisc discs[3];
    /* 0x0B10 */ FxBeam beams[16];
    /* 0x0F50 */ FxSprite sprites[100];
    /* 0x1EF0 */ FxRing rings[12];
    /* 0x2310 */ FxRktTube tubes[8];
    /* 0x24B0 */ FxRktSpark sparks[200];
    /* 0x3DB0 */ FxCamShake shake;
    /* 0x3DD4 */ FxLight light;
    /* 0x3DF8 */ u8 noise[256];
    /* 0x3EF8 */ Vec src;     /* attachment point 1 of the first target, from frame 0x23 */
} B120Work;

s32 _unresolved(B120Work* w, s32 cmd)
{
    GXColor col;
    GfxOT* ot;
    Mtx m;
    Vec ab[2];
    Vec pts[2];
    Vec tv;
    Vec d;
    Vec rot;
    Vec* p;
    f32 h;
    f32 f;
    f32 amp;
    s32 i;
    s32 j;
    s32 k;
    s32 side;
    s32 tick;
    s32 slot;
    s32 fr;
    u8* np;

    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(B120Work));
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
        w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0);
        w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x26);
        w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
        w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x34);
        w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 7);
        battle_model_set_attach_joint(w->target, 0, 9);
        battle_model_set_attach_joint(w->target, 1, 0xA);
        battle_model_set_attach_joint(w->target, 2, 5);
        battle_model_set_attach_joint(w->target, 3, 7);
        battle_model_set_attach_joint(w->target, 4, 0x1B);
        battle_model_set_attach_joint(w->target, 5, 0x1D);
        battle_model_set_attach_joint(w->target, 6, 0x15);
        battle_model_set_attach_joint(w->target, 7, 0x16);
        w->mode = dbg_var_get(3);
        cam_get_eye(-1, &w->shake.eye);
        cam_get_interest(-1, &w->shake.interest);
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 0x16:
        battle_model_attach_pos(w->target, 0, &ab[0]);
        battle_model_attach_pos(w->target, 1, &ab[1]);
        d.x = ab[0].x - ab[1].x;
        d.y = ab[0].y - ab[1].y;
        d.z = ab[0].z - ab[1].z;
        for (j = 0; j < 2; j++) {
            for (i = 0; i < 4; i++) {
                slot = fx_find_free_rkt_tube(w->tubes, 8);
                if (slot >= 0) {
                    w->tubes[slot].life_max = 0x3A;
                    w->tubes[slot].life = 0x3A;
                    w->tubes[slot].delay = 0;
                    w->tubes[slot].flags = 6;
                    w->tubes[slot].nseg = 3;
                    w->tubes[slot].tex = w->tex[4];
                    w->tubes[slot].joint_a = j + 6;
                    w->tubes[slot].target = w->target;
                    w->tubes[slot].rad_x = 1.0f;
                    switch (i) {
                    case 0:
                        w->tubes[slot].len = 20.0f;
                        w->tubes[slot].rad_z = 0.5f;
                        w->tubes[slot].vscroll = 0.2f;
                        break;
                    case 1:
                        w->tubes[slot].len = 15.0f;
                        w->tubes[slot].rad_z = 3.0f;
                        w->tubes[slot].vscroll = 0.2f;
                        break;
                    case 2:
                        w->tubes[slot].len = 10.0f;
                        w->tubes[slot].rad_z = 4.5f;
                        w->tubes[slot].vscroll = 0.1f;
                        break;
                    case 3:
                        w->tubes[slot].len = 7.0f;
                        w->tubes[slot].rad_z = 5.0f;
                        w->tubes[slot].vscroll = 0.1f;
                        break;
                    }
                    w->tubes[slot].color_a.r = w->tubes[slot].color_a.g = w->tubes[slot].color_a.b = 0x80;
                    w->tubes[slot].color_a.a = 0;
                    w->tubes[slot].color_b.r = w->tubes[slot].color_b.g = w->tubes[slot].color_b.b = 0x80;
                    w->tubes[slot].color_b.a = 0x80;
                    w->tubes[slot].dir = d;
                }
            }
        }
        break;
    case 0x23:
        battle_model_attach_pos(w->target, 1, &w->src);
        slot = fx_find_free_disc(w->discs, 3);
        if (slot >= 0) {
            w->discs[slot].life_max = 0x2F;
            w->discs[slot].life = 0x2F;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0xC2;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = (GXColor){ 0x00, 0x00, 0x00, 0x00 };
            w->discs[slot].c2 = (GXColor){ 0xC0, 0xC0, 0xC0, 0xC0 };
            w->discs[slot].radius = 18.0f;
            w->discs[slot].width = 0.0f;
            w->discs[slot].dradius = 0.0f;
            w->discs[slot].pos = w->src;
        }
        w->light.life_max = 0x33;
        w->light.life = 0x33;
        w->light.delay = 0;
        w->light.flags = 1;
        w->light.ref_br = 0.99000001f;
        w->light.ref_dist = 3.5f;
        w->light.color = (GXColor){ 0xFF, 0x80, 0x60, 0xFF };
        w->light.pos = w->src;
        w->shake.life_max = 8;
        w->shake.life = 8;
        w->shake.delay = 0;
        w->shake.amp = 12.0f;
        w->shake.factor = 0.600000024f;
        break;
    case 0x8C:
        return 5;
    }
    if (w->frame >= 0x23 && w->frame < 0x4C) {
        slot = fx_find_free_beam(w->beams, 16);
        if (slot >= 0 && w->frame < 0x46) {
            w->beams[slot].life_max = 0x10;
            w->beams[slot].life = 0x10;
            w->beams[slot].delay = 0;
            w->beams[slot].flags = 0;
            w->beams[slot].c0 = (GXColor){ 0x80, 0x70, 0x00, 0x00 };
            w->beams[slot].c1 = (GXColor){ 0x80, 0x80, 0x80, 0x60 };
            w->beams[slot].nseg = 0x1E;
            w->beams[slot].seed = (rand() >> 4) & 0xFF;
            w->beams[slot].table = w->noise;
            w->beams[slot].scale = 5.0f;
            w->beams[slot].half = 1.0f;
            w->beams[slot].zscale = 1.0f;
            w->beams[slot].drot.y = 0.0139626348f;
            w->beams[slot].pos = w->src;
        }
        for (i = 0; i < 12; i++) {
            slot = fx_find_free_rkt_spark(w->sparks, 200);
            if (slot >= 0) {
                {
                    u8 lf;

                    lf = ((rand() >> 4) & 0xF) + 0x10;
                    w->sparks[slot].life = w->sparks[slot].life_max = lf;
                }
                w->sparks[slot].delay = 0;
                w->sparks[slot].flags = 1;
                w->sparks[slot].grav = 0xA;
                w->sparks[slot].width = 0x14;
                w->sparks[slot].pos = w->src;
                w->sparks[slot].vel.x = (f32)((rand() >> 4) % 300 - 0x96) / 100.0f;
                w->sparks[slot].vel.y = 1.39999998f + (f32)((rand() >> 4) % 280 - 0x8C) / 100.0f;
                w->sparks[slot].vel.z = (f32)((rand() >> 4) % 300 - 0x96) / 100.0f;
            }
        }
        for (j = 0; j < 2; j++) {
            slot = fx_find_free_debris(w->debris, 50);
            if (slot >= 0) {
                w->debris[slot].life_max = 0x26;
                w->debris[slot].life = 0x26;
                w->debris[slot].delay = 0;
                w->debris[slot].flags = 0x80;
                w->debris[slot].tex = w->tex[0];
                w->debris[slot].blend = 1;
                w->debris[slot].variant = 0;
                w->debris[slot].color = (GXColor){ 0xC0, 0xC0, 0xC0, 0xC0 };
                w->debris[slot].size = 0.100000001f;
                w->debris[slot].dsize = 0.400000006f;
                w->debris[slot].accel = 0.0f;
                w->debris[slot].pos = w->src;
                w->debris[slot].vel.x = (f32)((rand() >> 4) % 100 - 0x32) / 100.0f;
                w->debris[slot].vel.y = 0.75f + (f32)((rand() >> 4) % 120 - 0x3C) / 100.0f;
                w->debris[slot].vel.z = (f32)((rand() >> 4) % 100 - 0x32) / 100.0f;
            }
        }
    }
    side = 0;
    if (w->frame > 0x11 && w->frame < 0x3E) {
        side = 1;
    }
    if (w->frame > 0x5F && w->frame < 0x72) {
        side = 2;
    }
    if (side != 0) {
        battle_model_attach_pos(w->target, side + 1, &pts[0]);
        battle_model_attach_pos(w->target, side + 3, &pts[1]);
        pts[1].y = 0.0f;
        pts[0].y = 0.0f;
        battle_model_attach_pos(w->target, 0, &ab[0]);
        battle_model_attach_pos(w->target, 1, &ab[1]);
        d.x = ab[1].x - ab[0].x;
        d.z = ab[1].z - ab[0].z;
        d.y = 0.0f;
        h = fx_sqrtf(d.x * d.x + d.z * d.z);
        rot.x = fx_atan2(h, d.y);
        rot.y = fx_atan2(d.x, d.z);
        rot.z = 0.0f;
        math_mtx_euler(m, &rot);
        for (k = 0; k < 2; k++) {
            p = &pts[k];
            if (w->mode == 2) {
                if (side == 1) {
                    f = 1.5f + (f32)((rand() >> 4) % 300 - 0x96) / 100.0f;
                } else {
                    f = 0.5f + (f32)((rand() >> 4) % 100 - 0x32) / 100.0f;
                }
                f = f * w->scale;
                for (j = 0; j < 3; j++) {
                    slot = fx_find_free_sprite(w->sprites, 100);
                    if (slot >= 0) {
                        {
                            u8 dly;

                            dly = (rand() >> 4) & 7;
                            w->sprites[slot].life = w->sprites[slot].life_max = 0x18;
                            w->sprites[slot].delay = dly;
                        }
                        w->sprites[slot].flags = rand() & 0x30;
                        w->sprites[slot].type = w->mode;
                        w->sprites[slot].spin = 0xA;
                        w->sprites[slot].tint = 0;
                        w->sprites[slot].alpha = (rand() >> 4) & 0xF;
                        w->sprites[slot].size = 2.5f;
                        w->sprites[slot].size_rate = 0.600000024f;
                        w->sprites[slot].pos = *p;
                        w->sprites[slot].pos.y = 0.100000001f;
                        w->sprites[slot].vel.x = (f32)((rand() >> 4) % 150 - 0x4B) / 100.0f;
                        w->sprites[slot].vel.y = f;
                        w->sprites[slot].vel.z = 0.0f;
                        PSMTXMultVec(m, &w->sprites[slot].vel, &w->sprites[slot].vel);
                        w->sprites[slot].vel.y = 1.0f + (f32)((rand() >> 4) % 150 - 0x4B) / 100.0f;
                    }
                }
                fr = w->frame;
                if ((fr > 0x1C && fr < 0x23) || (fr > 0x5F && (fr & 1))) {
                    slot = fx_find_free_ring(w->rings, 12);
                    if (slot >= 0) {
                        w->rings[slot].life = w->rings[slot].pad2 = 0x12;
                        w->rings[slot].delay = 0;
                        w->rings[slot].flags = 0;
                        w->rings[slot].tex = w->tex[3];
                        w->rings[slot].segs = 9;
                        w->rings[slot].color_a = (GXColor){ 0x60, 0x60, 0x60, 0x40 };
                        w->rings[slot].color_b = (GXColor){ 0x20, 0x20, 0x20, 0x00 };
                        w->rings[slot].inner = 3.0f;
                        w->rings[slot].outer = 0.0f;
                        w->rings[slot].d_inner = 0.899999976f;
                        w->rings[slot].d_outer = 0.400000006f;
                        w->rings[slot].du = 0.5f;
                        w->rings[slot].pos = *p;
                        w->rings[slot].pos.y = 0.5f;
                    }
                }
            } else {
                if (side == 1) {
                    f = 3.70000005f;
                } else {
                    f = 0.699999988f;
                }
                f = f * w->scale;
                for (j = 0; j < 2; j++) {
                    slot = fx_find_free_sprite(w->sprites, 100);
                    if (slot >= 0) {
                        w->sprites[slot].type = w->mode;
                        w->sprites[slot].pos = *p;
                        {
                            u8 dly;

                            dly = (rand() >> 4) & 3;
                            w->sprites[slot].life_max = 0x16;
                            w->sprites[slot].life = 0x16;
                            w->sprites[slot].delay = dly;
                        }
                        w->sprites[slot].flags = rand() & 0x30;
                        w->sprites[slot].spin = 0;
                        w->sprites[slot].size = 3.0f;
                        w->sprites[slot].size_rate = 0.699999988f;
                        w->sprites[slot].vel.x = (f32)((rand() >> 4) % 100 - 0x32) / 100.0f;
                        w->sprites[slot].vel.y = f + (f32)((rand() >> 4) % 210 - 0x69) / 100.0f;
                        w->sprites[slot].vel.z = (f32)((rand() >> 4) % 100 - 0x32) / 100.0f;
                        PSMTXMultVec(m, &w->sprites[slot].vel, &w->sprites[slot].vel);
                    }
                }
            }
        }
    }
    fx_light_step_c(&w->light, &col);
    fx_debris_step(w->debris, ot, 50);
    fx_rkt_sparks_step(w->sparks, ot, 200);
    fx_sprites_step(w->sprites, ot, 100);
    fx_rings_step(w->rings, ot, 12);
    fx_discs_step(w->discs, ot, 3);
    fx_beams_step(w->beams, ot, 16);
    fx_rkt_tubes_step(w->tubes, ot, 8);
    fx_cam_shake_step(&w->shake);
    if (w->frame > 0x23 && w->frame < 0x4A) {
        return 3;
    }
    return 0;
}
