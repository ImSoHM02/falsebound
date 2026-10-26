/*
 * Effect module z168. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxhrp.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0x1920 */
#include "effect/lib/hrp/fx_hrp_portrait_draw.inc" /* @text 0x2B30 */
#include "effect/lib/hrp/fx_hrp_split_draw.inc" /* @text 0x2EEC */
#include "effect/lib/bolt/fx_bolts_step.inc" /* @text 0x3804 */
#include "effect/lib/hrp/fx_hrp_glows_step.inc" /* @text 0x423C */
#include "effect/lib/hrp/fx_hrp_prisms_step.inc" /* @text 0x4540 */
#include "effect/lib/hrp/fx_hrp_hprisms_step.inc" /* @text 0x49B4 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x5064 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x55DC */
#include "effect/lib/prim/fx_screenglow_step.inc" /* @text 0x5E08 */
#include "effect/lib/debris/fx_kites_step.inc" /* @text 0x6464 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3_cam.inc" /* @text 0x4 */
/* @text 0x34 _unresolved (size 0x18EC) */

/*
 * The state of effect z168 (the special attack of the three Harpie Ladies: the three are shown in a three-way split
 * screen, then they rise together, a triangle of light prisms and bolts joins them, homing prisms gather in its
 * middle, and a storm of discs, kites, bolts and beams strikes the point opposite them), in the slot's work area. It
 * is an image of nothing on disc: the module lays it out itself (0x25D4 bytes, cleared when the effect starts).
 */
typedef struct Z168Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;   /* -1 or 1: the side the first target faces */
    /* 0x0010 */ s32 slot[3]; /* model slots of the Harpie Ladies 0x367, 0x368, 0x369 */
    /* 0x001C */ Vec mpos[3]; /* their positions at the start */
    /* 0x0040 */ Vec mid[3];  /* middle of attachment points 0 and 1 of each */
    /* 0x0064 */ Vec center;  /* mean of the three middles */
    /* 0x0070 */ Vec center2; /* the same point mirrored in z (the strike point) */
    /* 0x007C */ FxDisc discs[40];
    /* 0x0A7C */ FxBolt bolts[24];
    /* 0x0F5C */ FxHrpBar bars[3];
    /* 0x0FE0 */ FxHrpPrism hprisms[40];
    /* 0x1440 */ FxBeam beams[16];
    /* 0x1880 */ FxKite kites[40];
    /* 0x2000 */ FxHrpGlow glows[60];
    /* 0x24B0 */ u8 fade_life;
    /* 0x24B1 */ u8 fade_delay;
    /* 0x24B2 */ u8 fade_max;
    /* 0x24B3 */ u8 pad24B3;
    /* 0x24B4 */ FxScreenGlow sglow;
    /* 0x24D4 */ u8 noise[256];
} Z168Work; /* size 0x25D4 */

s32 _unresolved(void* arg, s32 cmd)
{
    static const GXColor c_ring0 = { 0x80, 0x00, 0x10, 0x00 };
    static const GXColor c_ring1 = { 0x40, 0x40, 0x00, 0x00 };
    static const GXColor c_ring2 = { 0x10, 0x00, 0x80, 0x00 };
    static const GXColor c_ring_b = { 0xB0, 0xB0, 0xB0, 0x00 };
    static const GXColor c_bar0_1 = { 0x80, 0x30, 0x50, 0x40 };
    static const GXColor c_bar0_2 = { 0x80, 0x00, 0x20, 0x00 };
    static const GXColor c_bar1_1 = { 0x60, 0x60, 0x20, 0x40 };
    static const GXColor c_bar1_2 = { 0x20, 0x20, 0x00, 0x00 };
    static const GXColor c_bar2_1 = { 0x50, 0x50, 0x80, 0x40 };
    static const GXColor c_bar2_2 = { 0x00, 0x00, 0x80, 0x00 };
    static const GXColor c_tri_b = { 0x50, 0x50, 0x80, 0x38 };
    static const GXColor c_tri_a = { 0x00, 0x00, 0x80, 0x00 };
    static const GXColor c_mid_1 = { 0x00, 0x00, 0xC0, 0x40 };
    static const GXColor c_mid_2 = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_in0_b = { 0x80, 0x60, 0x60, 0x40 };
    static const GXColor c_in0_a = { 0x80, 0x00, 0x00, 0x00 };
    static const GXColor c_in1_b = { 0x80, 0x80, 0x60, 0x40 };
    static const GXColor c_in1_a = { 0x60, 0x60, 0x00, 0x00 };
    static const GXColor c_in2_b = { 0x60, 0x60, 0x80, 0x40 };
    static const GXColor c_in2_a = { 0x00, 0x00, 0x80, 0x00 };
    static const GXColor c_beam_b0 = { 0x40, 0x00, 0x60, 0x00 };
    static const GXColor c_beam_b1 = { 0x80, 0x80, 0x80, 0x20 };
    static const GXColor c_disc_b1 = { 0x40, 0x00, 0x60, 0x40 };
    static const GXColor c_disc_b2 = { 0xC0, 0xC0, 0xC0, 0xC0 };
    static const GXColor c_sglow1 = { 0x78, 0x78, 0x80, 0x00 };
    static const GXColor c_sglow2 = { 0x78, 0x78, 0x80, 0x00 };
    static const GXColor c_hp0_2 = { 0x00, 0x00, 0x80, 0x00 };
    static const GXColor c_hp0_1 = { 0x60, 0x60, 0x80, 0x50 };
    static const GXColor c_hp1_2 = { 0x80, 0x00, 0x00, 0x00 };
    static const GXColor c_hp1_1 = { 0x80, 0x60, 0x60, 0x50 };
    static const GXColor c_hp2_2 = { 0x00, 0x80, 0x00, 0x00 };
    static const GXColor c_hp2_1 = { 0x60, 0x80, 0x60, 0x50 };
    static const GXColor c_beam_c0 = { 0x40, 0x00, 0x60, 0x00 };
    static const GXColor c_beam_c1 = { 0x80, 0x80, 0x80, 0x30 };
    static const GXColor c_sdisc0 = { 0xC0, 0x00, 0x10, 0x50 };
    static const GXColor c_sdisc1 = { 0x40, 0x40, 0x00, 0x50 };
    static const GXColor c_sdisc2 = { 0x10, 0x00, 0xC0, 0x50 };
    static const GXColor c_sdisc_b = { 0x80, 0x80, 0x80, 0xA0 };
    static const GXColor c_kite0 = { 0xC0, 0x00, 0x00, 0x10 };
    static const GXColor c_kite1 = { 0xC0, 0xC0, 0x00, 0x10 };
    static const GXColor c_kite2 = { 0x00, 0x00, 0xC0, 0x10 };
    static const GXColor c_kite_b = { 0x80, 0x80, 0x80, 0xC0 };
    static const GXColor c_sbolt0_b = { 0x80, 0x60, 0x60, 0x40 };
    static const GXColor c_sbolt0_a = { 0x80, 0x00, 0x00, 0x00 };
    static const GXColor c_sbolt1_b = { 0x80, 0x80, 0x60, 0x40 };
    static const GXColor c_sbolt1_a = { 0x60, 0x60, 0x00, 0x00 };
    static const GXColor c_sbolt2_b = { 0x60, 0x60, 0x80, 0x40 };
    static const GXColor c_sbolt2_a = { 0x00, 0x00, 0x80, 0x00 };
    static const GXColor c_beam_d0 = { 0x40, 0x00, 0x60, 0x00 };
    static const GXColor c_beam_d1 = { 0x80, 0x80, 0x80, 0x30 };
    static const GXColor c_fade = { 0x80, 0x80, 0x80, 0x00 };
    Z168Work* w = arg;
    GfxOT* ot;
    FxQuadC fq;
    Vec p1;
    Vec p0;
    Vec v;
    GXColor col;
    s32 side;
    s32 mon;
    s32 mask;
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    s32 h;
    s32 tick;
    s32 slot;
    u8* np;

    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return 5;
    }
    if (cmd >= 0) {
        memset(w, 0, sizeof(Z168Work));
        w->target = effect_get_arg_c();
        w->source = effect_get_arg_b();
        battle_model_center(w->target, &v);
        if (v.z >= 0.0f) {
            w->scale = -1.0f;
        } else {
            w->scale = 1.0f;
        }
        np = w->noise;
        for (i = 0; i < 256; i++) {
            *np = rand() >> 4;
            np++;
        }
        mask = w->target;
        while (battle_mask_pop(&mask, &side, &mon) != 0) {
            slot = battle_mon_model_slot(side, mon);
            i = model_get_id(slot) - 0x367;
#ifdef TARGET_PC
            if (i >= 0 && i < 3) {
#else
            if (i < 3) { /* the original tests only the upper bound */
#endif
                w->slot[i] = slot;
                model_get_pos(slot, &w->mpos[i]);
                model_set_attach_joint(slot, 0, 0x3D);
                model_set_attach_joint(slot, 1, 0x57);
            }
        }
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 1:
        fx_hrp_portrait_draw();
        break;
    case 0x1C:
        for (i = 0; i < 3; i++) {
            v = w->mpos[i];
            switch (i) {
            case 0:
                v.x = 0.0f;
                break;
            case 1:
                v.x = -32.0f * w->scale;
                break;
            case 2:
                v.x = 32.0f * w->scale;
                break;
            }
            v.y = 0.0f;
            v.z = -50.0f * w->scale;
            model_set_pos(w->slot[i], &v);
            model_play_set(w->slot[i], 3);
        }
        mask = w->target >> 16;
        if (battle_mask_pop(&mask, &side, &mon) != 0) {
            cam_start_model_cam(battle_mon_model_slot(side, mon), 3, 0.0f, 1.0f);
        }
        break;
    case 0x78:
        for (i = 0; i < 3; i++) {
            model_get_attach_pos(w->slot[i], 0, &p0);
            model_get_attach_pos(w->slot[i], 1, &p1);
            w->mid[i].x = p0.x + 0.5f * (p1.x - p0.x);
            w->mid[i].y = p0.y + 0.5f * (p1.y - p0.y);
            w->mid[i].z = p0.z + 0.5f * (p1.z - p0.z);
            w->discs[i].life = w->discs[i].life_max = 0xFF;
            w->discs[i].delay = 4;
            w->discs[i].flags = 0xCC;
            w->discs[i].nseg = 9;
            switch (i) {
            case 0:
                w->discs[i].c1 = c_ring0;
                break;
            case 1:
                w->discs[i].c1 = c_ring1;
                break;
            case 2:
                w->discs[i].c1 = c_ring2;
                break;
            }
            w->discs[i].c2 = c_ring_b;
            w->discs[i].radius = 13.0f;
            w->discs[i].width = 2.5f;
            w->discs[i].dradius = 0.0f;
            w->discs[i].pos = w->mid[i];
        }
        w->center.x = (w->mid[0].x + w->mid[1].x + w->mid[2].x) / 3.0f;
        w->center.y = (w->mid[0].y + w->mid[1].y + w->mid[2].y) / 3.0f;
        w->center.z = (w->mid[0].z + w->mid[1].z + w->mid[2].z) / 3.0f;
        w->center2 = w->center;
        w->center2.z = w->center2.z * -1.0f;
        break;
    case 0x8C:
        for (i = 0; i < 3; i++) {
            slot = fx_find_free_hrp_bar(w->bars, 3);
            if (slot >= 0) {
                w->bars[slot].life = w->bars[slot].life_max = 0xF6;
                w->bars[slot].delay = 0;
                w->bars[slot].unk4 = 1.0f;
                w->bars[slot].flags = 0;
                w->bars[slot].half = 0.0f;
                w->bars[slot].start = w->mid[i];
                switch (i) {
                case 0:
                    w->bars[slot].c1 = c_bar0_1;
                    w->bars[slot].c2 = c_bar0_2;
                    break;
                case 1:
                    w->bars[slot].c1 = c_bar1_1;
                    w->bars[slot].c2 = c_bar1_2;
                    break;
                case 2:
                    w->bars[slot].c1 = c_bar2_1;
                    w->bars[slot].c2 = c_bar2_2;
                    break;
                }
                if (i == 2) {
                    w->bars[slot].end = w->mid[0];
                } else {
                    w->bars[slot].end = w->mid[i + 1];
                }
            }
        }
        break;
    case 0x93:
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 2; j++) {
                slot = fx_find_free_bolt(w->bolts, 24);
                if (slot >= 0) {
                    w->bolts[slot].life = w->bolts[slot].life_max = 0xEF;
                    w->bolts[slot].delay = 0;
                    w->bolts[slot].chance = 0x60;
                    w->bolts[slot].t = 1.0f;
                    w->bolts[slot].flags = 0;
                    w->bolts[slot].npts = 8;
                    w->bolts[slot].mode = 2;
                    w->bolts[slot].width = 0.8f;
                    w->bolts[slot].amp = 0.4f;
                    w->bolts[slot].color_b = c_tri_b;
                    w->bolts[slot].color_a = c_tri_a;
                    w->bolts[slot].start = w->mid[i];
                    if (i == 2) {
                        w->bolts[slot].end = w->mid[0];
                    } else {
                        w->bolts[slot].end = w->mid[i + 1];
                    }
                }
            }
        }
        w->discs[4].life = w->discs[4].life_max = 0xEF;
        w->discs[4].delay = 0;
        w->discs[4].flags = 0xC6;
        w->discs[4].nseg = 9;
        w->discs[4].c1 = c_mid_1;
        w->discs[4].c2 = c_mid_2;
        w->discs[4].radius = 7.0f;
        w->discs[4].width = 0.0f;
        w->discs[4].dradius = 0.0f;
        w->discs[4].pos = w->center;
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 2; j++) {
                slot = fx_find_free_bolt(w->bolts, 24);
                if (slot >= 0) {
                    w->bolts[slot].life = w->bolts[slot].life_max = 0xEF;
                    w->bolts[slot].delay = 0;
                    w->bolts[slot].chance = 0x60;
                    w->bolts[slot].t = 1.0f;
                    w->bolts[slot].flags = 0;
                    w->bolts[slot].npts = 8;
                    w->bolts[slot].mode = 2;
                    w->bolts[slot].width = 0.8f;
                    w->bolts[slot].amp = 0.4f;
                    w->bolts[slot].start = w->mid[i];
                    w->bolts[slot].end = w->center;
                    switch (i) {
                    case 0:
                        w->bolts[slot].color_b = c_in0_b;
                        w->bolts[slot].color_a = c_in0_a;
                        break;
                    case 1:
                        w->bolts[slot].color_b = c_in1_b;
                        w->bolts[slot].color_a = c_in1_a;
                        break;
                    case 2:
                        w->bolts[slot].color_b = c_in2_b;
                        w->bolts[slot].color_a = c_in2_a;
                        break;
                    }
                }
            }
        }
        break;
    case 0xB6:
        w->beams[0].life = w->beams[0].life_max = 0x1C;
        w->beams[0].delay = 0;
        w->beams[0].flags = 0x40;
        w->beams[0].c0 = c_beam_b0;
        w->beams[0].c1 = c_beam_b1;
        w->beams[0].nseg = 0xC8;
        w->beams[0].seed = rand() >> 4;
        w->beams[0].table = w->noise;
        w->beams[0].scale = 4.0f;
        w->beams[0].half = 0.7f;
        w->beams[0].zscale = 1.0f;
        w->beams[0].drot.y = 0.013962635f;
        w->beams[0].pos = w->center;
        slot = fx_find_free_disc(w->discs, 9);
        if (slot >= 0) {
            w->discs[slot].life = w->discs[slot].life_max = 0x1C;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0xC0;
            w->discs[slot].nseg = 9;
            w->discs[slot].c1 = c_disc_b1;
            w->discs[slot].c2 = c_disc_b2;
            w->discs[slot].dradius = -2.0f;
            w->discs[slot].radius = 28.0f * -w->discs[slot].dradius;
            w->discs[slot].width = 3.0f;
            w->discs[slot].pos = w->center;
        }
        break;
    case 0xD2:
        w->fade_life = w->fade_max = 0x20;
        w->fade_delay = 0;
        break;
    case 0x172:
        w->sglow.life = w->sglow.life_max = 0x10;
        w->sglow.delay = 0;
        w->sglow.flags = 0;
        w->sglow.color1 = c_sglow1;
        w->sglow.color2 = c_sglow2;
        w->sglow.inset = 0.01f;
        w->sglow.blend = 1;
        w->sglow.pos = w->center2;
        break;
    case 0x182:
        w->fade_life = w->fade_max = 0x20;
        w->fade_delay = 0;
        for (i = 0; i < 3; i++) {
            model_set_pos(w->slot[i], &w->mpos[i]);
            model_play_anim(w->slot[i], 0);
            n = (rand() >> 4) % 32 * 200;
            model_set_frame0(w->slot[i], 32.0f + (f32)(n - 3200) / 100.0f);
        }
        cam_stop_model_cam();
        break;
    case 0x1A2:
        return 5;
    }
    if (w->sglow.life != 0) {
        w->sglow.color2.a = w->sglow.color2.a + 0xF;
        w->sglow.color1.a = w->sglow.color1.a + 0xF;
    }
    if (w->frame >= 0x78 && w->frame < 0x98) {
        w->discs[0].c1.a = w->discs[0].c1.a + 2;
        w->discs[0].c2.a = w->discs[0].c2.a + 5;
        w->discs[1].c1.a = w->discs[1].c1.a + 2;
        w->discs[1].c2.a = w->discs[1].c2.a + 5;
        w->discs[2].c1.a = w->discs[2].c1.a + 2;
        w->discs[2].c2.a = w->discs[2].c2.a + 5;
    }
    if (w->frame >= 0x8C && w->frame < 0x9E) {
        w->bars[0].half = w->bars[0].half + 0.02f * (f32)(w->frame - 0x8C);
        w->bars[1].half = w->bars[1].half + 0.02f * (f32)(w->frame - 0x8C);
        w->bars[2].half = w->bars[2].half + 0.02f * (f32)(w->frame - 0x8C);
    }
    if (w->frame > 0x1C && w->frame < 0x178) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 2; j++) {
                slot = fx_find_free_hrp_glow(w->glows, 60);
                if (slot >= 0) {
                    w->glows[slot].life = w->glows[slot].life_max = 0xA;
                    w->glows[slot].delay = 0;
                    w->glows[slot].flags = 0x40;
                    w->glows[slot].size = 3.0f;
                    model_get_attach_pos(w->slot[i], j, &w->glows[slot].pos);
                    w->glows[slot].pos.x = w->glows[slot].pos.x + (f32)((rand() >> 4) % 6 * 200 - 600) / 100.0f;
                    w->glows[slot].pos.y = w->glows[slot].pos.y + (f32)((rand() >> 4) % 6 * 200 - 600) / 100.0f;
                    w->glows[slot].pos.z = w->glows[slot].pos.z + (f32)((rand() >> 4) % 6 * 200 - 600) / 100.0f;
                }
            }
        }
    }
    if (w->frame >= 0x97 && w->frame < 0xB2) {
        for (n = 0; n < 6; n++) {
            slot = fx_find_free_hrp_prism(w->hprisms, 40);
            if (slot >= 0) {
                w->hprisms[slot].life = w->hprisms[slot].life_max = ((rand() >> 4) & 3) + 8;
                w->hprisms[slot].delay = 0;
                w->hprisms[slot].flags = 0x43;
                w->hprisms[slot].half = 0.5f + (f32)((rand() >> 4) % 50 - 0x19) / 100.0f;
                switch (n % 3) {
                case 0:
                    w->hprisms[slot].c2 = c_hp0_2;
                    w->hprisms[slot].c1 = c_hp0_1;
                    break;
                case 1:
                    w->hprisms[slot].c2 = c_hp1_2;
                    w->hprisms[slot].c1 = c_hp1_1;
                    break;
                case 2:
                    w->hprisms[slot].c2 = c_hp2_2;
                    w->hprisms[slot].c1 = c_hp2_1;
                    break;
                }
                w->hprisms[slot].head = w->center;
                w->hprisms[slot].head.z = w->hprisms[slot].head.z + (f32)((rand() >> 4) % 60 * 200 - 6000) / 100.0f;
                w->hprisms[slot].head.x = w->hprisms[slot].head.x + (f32)((rand() >> 4) % 60 * 200 - 6000) / 100.0f;
                w->hprisms[slot].head.y = w->hprisms[slot].head.y + (f32)((rand() >> 4) % 60 * 200 - 6000) / 100.0f;
            }
        }
        slot = fx_find_free_beam(w->beams, 16);
        if (slot >= 0) {
            w->beams[slot].life = w->beams[slot].life_max = 0x10;
            w->beams[slot].delay = 0;
            w->beams[slot].flags = 0;
            w->beams[slot].c0 = c_beam_c0;
            w->beams[slot].c1 = c_beam_c1;
            w->beams[slot].nseg = 0xA;
            w->beams[slot].seed = rand() >> 4;
            w->beams[slot].table = w->noise;
            w->beams[slot].scale = 5.0f;
            w->beams[slot].half = 0.7f;
            w->beams[slot].zscale = 1.0f;
            w->beams[slot].pos = w->center;
        }
    }
    if (w->frame >= 0xD2 && w->frame < 0x172) {
        k = w->frame % 3;
        v.x = (f32)((rand() >> 4) % 60 * 200 - 6000) / 100.0f;
        h = (s32)w->center2.y;
        v.y = (f32)(FX_MOD(rand() >> 4, h) * 200 - ((h * 200) >> 1)) / 100.0f;
        v.z = (f32)((rand() >> 4) % 15 * 200 - 1500) / 100.0f;
        slot = fx_find_free_disc(w->discs, 40);
        if (slot >= 0) {
            w->discs[slot].life = w->discs[slot].life_max = 0x10;
            w->discs[slot].delay = 0;
            w->discs[slot].flags = 0x84;
            w->discs[slot].nseg = 9;
            switch (k) {
            case 0:
                w->discs[slot].c1 = c_sdisc0;
                break;
            case 1:
                w->discs[slot].c1 = c_sdisc1;
                break;
            case 2:
                w->discs[slot].c1 = c_sdisc2;
                break;
            }
            w->discs[slot].c2 = c_sdisc_b;
            w->discs[slot].radius = 5.0f;
            w->discs[slot].width = 3.0f;
            w->discs[slot].dradius = 1.2f;
            w->discs[slot].pos = w->center2;
            w->discs[slot].pos.x = w->discs[slot].pos.x + v.x;
            w->discs[slot].pos.y = w->discs[slot].pos.y + v.y;
            w->discs[slot].pos.z = w->discs[slot].pos.z + v.z;
        }
        slot = fx_find_free_kite(w->kites, 40);
        if (slot >= 0) {
            w->kites[slot].life = w->kites[slot].life_max = 0x10;
            w->kites[slot].delay = 0;
            w->kites[slot].flags = 0x83;
            w->kites[slot].flat = 0xC;
            switch (k) {
            case 0:
                w->kites[slot].color_b = c_kite0;
                break;
            case 1:
                w->kites[slot].color_b = c_kite1;
                break;
            case 2:
                w->kites[slot].color_b = c_kite2;
                break;
            }
            w->kites[slot].color_a = c_kite_b;
            w->kites[slot].size_b = 0.6f;
            w->kites[slot].size_a = 6.0f;
            w->kites[slot].ang = 0.0f;
            w->kites[slot].dsize_a = 4.0f;
            w->kites[slot].dang = 0.0f;
            w->kites[slot].pos = w->center2;
            w->kites[slot].pos.x = w->kites[slot].pos.x + v.x;
            w->kites[slot].pos.y = w->kites[slot].pos.y + v.y;
            w->kites[slot].pos.z = w->kites[slot].pos.z + v.z;
        }
        slot = fx_find_free_bolt(w->bolts, 24);
        if (slot >= 0) {
            w->bolts[slot].life = w->bolts[slot].life_max = 4;
            w->bolts[slot].delay = 0;
            w->bolts[slot].chance = 0;
            w->bolts[slot].t = 1.0f;
            w->bolts[slot].flags = 0x40;
            w->bolts[slot].npts = 8;
            w->bolts[slot].mode = 2;
            w->bolts[slot].width = 2.0f;
            w->bolts[slot].amp = 0.5f;
            switch (k) {
            case 0:
                w->bolts[slot].color_b = c_sbolt0_b;
                w->bolts[slot].color_a = c_sbolt0_a;
                break;
            case 1:
                w->bolts[slot].color_b = c_sbolt1_b;
                w->bolts[slot].color_a = c_sbolt1_a;
                break;
            case 2:
                w->bolts[slot].color_b = c_sbolt2_b;
                w->bolts[slot].color_a = c_sbolt2_a;
                break;
            }
            w->bolts[slot].start = w->center;
            w->bolts[slot].end = w->center2;
            w->bolts[slot].end.x = w->bolts[slot].end.x + v.x;
            w->bolts[slot].end.y = w->bolts[slot].end.y + v.y;
            w->bolts[slot].end.z = w->bolts[slot].end.z + v.z;
        }
        slot = fx_find_free_beam(w->beams, 16);
        if (slot >= 0) {
            w->beams[slot].life = w->beams[slot].life_max = 0x10;
            w->beams[slot].delay = 0;
            w->beams[slot].flags = 0;
            w->beams[slot].c0 = c_beam_d0;
            w->beams[slot].c1 = c_beam_d1;
            w->beams[slot].nseg = 0xA;
            w->beams[slot].seed = rand() >> 4;
            w->beams[slot].table = w->noise;
            w->beams[slot].scale = 5.0f;
            w->beams[slot].half = 0.7f;
            w->beams[slot].zscale = 1.0f;
            w->beams[slot].pos = w->center;
        }
    }
    if (w->fade_life == 0) {
        tick = 0;
    } else if (w->fade_delay != 0) {
        w->fade_delay--;
        tick = 0;
    } else {
        w->fade_life--;
        tick = 1;
    }
    if (tick != 0) {
        fq.hdr.flags = 6;
        fq.hdr.tag = 0x48;
        fq.hdr.count_m1 = 3;
        fq.hdr.tex_layers = 0;
        fq.hdr.vtx_prog = 0x9999Bull;
        fq.hdr.next = NULL;
        prim_set_blend_mode(&fq.hdr, 1);
        prim_set_mtx(&fq.hdr, 2);
        fq.hdr.flags |= 0x40000;
        fq.pos[0].x = fq.pos[3].x = -320.0f;
        fq.pos[1].x = fq.pos[2].x = 320.0f;
        fq.pos[0].z = fq.pos[1].z = fq.pos[2].z = fq.pos[3].z = 633.0f;
        fq.pos[0].y = fq.pos[1].y = -240.0f;
        fq.pos[2].y = fq.pos[3].y = 240.0f;
        col = c_fade;
        col.a = FX_DIV(0x80, w->fade_max) * w->fade_life;
        fq.color = col;
        gfx_submit(&fq.hdr, ot, 0);
    }
    fx_screenglow_step(&w->sglow, ot, 1);
    fx_hrp_split_draw(ot, w->frame - 1);
    fx_bolts_step(w->bolts, ot, 0x18);
    fx_discs_step(w->discs, ot, 0x28);
    fx_kites_step(w->kites, ot, 0x28);
    fx_beams_step(w->beams, ot, 0x10);
    fx_hrp_prisms_step(w->bars, ot, 3);
    fx_hrp_glows_step(w->glows, ot, 0x3C);
    fx_hrp_hprisms_step(w->hprisms, ot, 0x28, &w->center);
    if (w->frame >= 0xD2 && w->frame < 0x182) {
        return 3;
    }
    return 0;
}
