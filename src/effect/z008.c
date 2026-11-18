/* Effect module z008 (effect/effect.h, docs/effect-lib.md). Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxbattleguard.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/battleguard/fx_bgd_portrait_draw.inc" /* @text 0x191C */
#include "effect/lib/battleguard/fx_bgd_split_draw.inc" /* @text 0x1C70 */
#include "effect/lib/battleguard/fx_bgd_cracks_step.inc" /* @text 0x21E0 */
#include "effect/lib/strip/fx_strips_step_z008.inc" /* @text 0x27F0 */
#include "effect/lib/ring/fx_loops_step.inc" /* @text 0x2DF8 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x32A0 */
#include "effect/lib/battleguard/fx_bgd_chips_step.inc" /* @text 0x3814 */
#include "effect/lib/prim/fx_flash_step.inc" /* @text 0x3CD0 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x3F50 */

/* The colour of the screen fade at the end of the effect (in the pool between the bodies, before fx_discs_step). */
static const GXColor c_fade = { 0x80, 0x80, 0x80, 0x00 };

#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x44C8 */
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3_cam.inc" /* @text 0x4 */
/* @text 0x34 _unresolved (size 0x18E8) */

/*
 * The state of effect z008 (the special attack of Swamp Battleguard and Lava Battleguard: the two Battleguards are
 * shown side by side in a split screen that slides apart, then they strike the ground together; cracks run out from
 * the impact, rock chips and shards rise, beams and rings flash, and the screen fades back), in the slot's work area.
 * It is an image of nothing on disc: the module lays it out itself (0x3210 bytes, cleared when the effect starts).
 */
typedef struct Z008Work {
    /* 0x0000 */ s32 frame;
    /* 0x0004 */ s32 target;  /* first target mask (effect_get_arg_c) */
    /* 0x0008 */ s32 source;  /* second target mask (effect_get_arg_b) */
    /* 0x000C */ f32 scale;   /* -1 or 1: the side the first target faces */
    /* 0x0010 */ GameTexBuf* tex[5];
    /* 0x0024 */ FxRing rings[4];       /* stepped, never started */
    /* 0x0184 */ FxLoop loops[20];
    /* 0x07C4 */ FxBgdCrack cracks[40];
    /* 0x0CC4 */ FxStripB strips[40];
    /* 0x14E4 */ FxBgdChip chips[120];
    /* 0x27A4 */ FxFlash flash;
    /* 0x27B4 */ FxBgdFade fade;        /* screen fade back at the end */
    /* 0x27B8 */ FxBeam beams[12];
    /* 0x2AE8 */ FxDisc discs[2];
    /* 0x2B68 */ f32 cx[9][12];         /* the nine cracks from the impact (12 points each) */
    /* 0x2D18 */ f32 cz[9][12];
    /* 0x2EC8 */ f32 gx[6][8];          /* six cracks of 8 points round the second point; the chips rise from them */
    /* 0x2F88 */ f32 gz[6][8];
    /* 0x3048 */ f32 lx[16];            /* one long crack towards the Battleguards */
    /* 0x3088 */ f32 lz[16];
    /* 0x30C8 */ Vec center;            /* the impact point */
    /* 0x30D4 */ Vec center2;
    /* 0x30E0 */ s32 slot[3];           /* model slots: Swamp Battleguard, Lava Battleguard, the third monster */
    /* 0x30EC */ Vec mpos[3];           /* their positions at the start */
    /* 0x3110 */ u8 noise[256];
} Z008Work; /* size 0x3210 */

s32 _unresolved(void* arg, s32 cmd)
{
    Z008Work* w = arg;
    GfxOT* ot;
    Vec seg[4];
    Mtx m;
    Vec pos_tmp;
    Vec p;
    s32 seen[3];
    Vec ang;
    s32 side;
    s32 mon;
    s32 mask;
    f32 horiz_len;
    f32 dx;
    f32 hdz;
    f32 gdx;
    f32 hdx;
    f32 dz;
    f32 crack_x0;
    f32 angle;
    f32 crack_x1;
    f32 crack_x2;
    f32 gdz;
    f32 len;
    f32 cos_a;
    f32 sin_a;
    s32 nb;
    s32 kh;
    s32 n;
    s32 ks;
    s32 kb;
    s32 tick;
    s32 ih;
    s32 ig;
    s32 kg;
    s32 k;
    s32 is;
    s32 i;
    s32 ib;
    s32 slot;
    s32 model_id;
    u8* noise_p;
    s32 ia;
    FxQuadC quad;
    GXColor col;

    ot = gfx_get_ot();
    if (cmd == -2 || cmd == -3) {
        return EFFECT_RESULT_DONE;
    }
    if (cmd >= 0) {
        memset(arg, 0, sizeof(Z008Work));
        w->target = effect_get_arg_c();
        w->source = effect_get_arg_b();
        battle_model_center(w->target, &pos_tmp);
        if (pos_tmp.z >= 0.0f) {
            w->scale = -1.0f;
        } else {
            w->scale = 1.0f;
        }
        noise_p = w->noise;
        for (i = 0; i < 256; i++) {
            *noise_p = (rand() >> 4) & 0xFF;
            noise_p++;
        }
        w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2B);
        w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x26);
        w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
        w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x34);
        w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 8);
        mask = w->target;
        seen[2] = 0;
        seen[1] = 0;
        seen[0] = 0;
        while (battle_mask_pop(&mask, &side, &mon) != 0) {
            slot = battle_mon_model_slot(side, mon);
            model_id = model_get_id(slot);
            seen[mon] = 1;
            switch (model_id) {
            case 0x229:
                w->slot[0] = slot;
                model_get_pos(slot, &w->mpos[0]);
                break;
            case 0xB:
                w->slot[1] = slot;
                model_get_pos(slot, &w->mpos[1]);
                break;
            }
        }
        for (i = 0; i < 3; i++) {
            if (seen[i] == 0) {
                slot = battle_mon_model_slot(side, i);
                w->slot[2] = slot;
                model_get_pos(slot, &w->mpos[2]);
            }
        }
        w->center.y = 0.0f;
        w->center.x = 0.0f;
        w->center2.y = 0.0f;
        w->center2.x = 0.0f;
        w->center.z = -39.0f * w->scale;
        w->center2.z = 50.0f * w->scale;
        return 0;
    }
    w->frame++;
    switch (w->frame) {
    case 1:
        fx_bgd_portrait_draw();
        break;
    case 9:
        for (i = 0; i < 3; i++) {
            pos_tmp = w->mpos[i];
            switch (i) {
            case 0:
                pos_tmp.x = 10.0f * w->scale;
                break;
            case 1:
                pos_tmp.x = -10.0f * w->scale;
                break;
            case 2:
                pos_tmp.y = 800.0f;
                break;
            }
            model_set_pos(w->slot[i], &pos_tmp);
            if (i < 2) {
                model_play_set(w->slot[i], 3);
            }
        }
        mask = w->target >> 16;
        if (battle_mask_pop(&mask, &side, &mon) != 0) {
            cam_start_model_cam(battle_mon_model_slot(side, mon), 3, 0.0f, 1.0f);
        }
        break;
    case 0x76:
        w->discs[0].life = w->discs[0].life_max = 2;
        w->discs[0].delay = 0;
        w->discs[0].flags = 0xC0;
        w->discs[0].nseg = 9;
        w->discs[0].c1 = (GXColor){ 0x00, 0x00, 0x00, 0x00 };
        w->discs[0].c2 = (GXColor){ 0xC0, 0xC0, 0xC0, 0xFF };
        w->discs[0].radius = 60.0f;
        w->discs[0].width = 0.0f;
        w->discs[0].dradius = 0.0f;
        w->discs[0].pos = w->center;
        break;
    case 0x77:
        for (ib = 0; ib < 6; ib++) {
            slot = fx_find_free_beam(w->beams, 12);
            if (slot >= 0) {
                w->beams[slot].life = w->beams[slot].life_max = 0x10;
                w->beams[slot].delay = ib;
                w->beams[slot].flags = 1;
                w->beams[slot].c0 = (GXColor){ 0x80, 0x80, 0x00, 0x00 };
                w->beams[slot].c1 = (GXColor){ 0x80, 0x80, 0x80, 0x20 };
                w->beams[slot].nseg = 0x1E;
                w->beams[slot].seed = (rand() >> 4) & 0xFF;
                w->beams[slot].table = w->noise;
                w->beams[slot].scale = 18.0f;
                w->beams[slot].half = 1.6f;
                w->beams[slot].zscale = 0.35f;
                w->beams[slot].drot.y = 3.1415927f * (1.0f + (f32)((rand() >> 4) % 100 - 0x32) / 100.0f) / 180.0f;
                w->beams[slot].pos = w->center;
                w->beams[slot].pos.y = 0.06f;
            }
        }
        slot = fx_find_free_loop(w->loops, 20);
        if (slot >= 0) {
            w->loops[slot].life = w->loops[slot].life_max = 0x3B;
            w->loops[slot].delay = 0;
            w->loops[slot].flags = 0;
            w->loops[slot].nseg = 9;
            w->loops[slot].color_b = (GXColor){ 0xC0, 0x50, 0x00, 0x00 };
            w->loops[slot].color_a = (GXColor){ 0xC0, 0xC0, 0xC0, 0xC0 };
            w->loops[slot].rx = 15.0f;
            w->loops[slot].ry = 0.0f;
            w->loops[slot].drx = 0.1f;
            w->loops[slot].dry = 0.0f;
            w->loops[slot].pos = w->center;
            w->loops[slot].pos.y = 0.06f;
        }
        slot = fx_find_free_loop(w->loops, 20);
        if (slot >= 0) {
            w->loops[slot].life = w->loops[slot].life_max = 0x10;
            w->loops[slot].delay = 0;
            w->loops[slot].flags = 0;
            w->loops[slot].nseg = 9;
            w->loops[slot].color_b = (GXColor){ 0x80, 0x80, 0x80, 0x60 };
            w->loops[slot].color_a = (GXColor){ 0xC0, 0x60, 0x00, 0x00 };
            w->loops[slot].rx = 10.0f;
            w->loops[slot].ry = 0.0f;
            w->loops[slot].drx = 20.0f;
            w->loops[slot].dry = 10.0f;
            w->loops[slot].pos = w->center;
            w->loops[slot].pos.y = 0.05f;
        }
        for (ia = 0; ia < 9; ia++) {
            seg[0] = w->center;
            seg[1] = w->center;
            len = 70.0f * -w->scale + (f32)((rand() >> 4) % 6 * 200 - 600) / 100.0f;
            angle = 3.1415927f * (180.0f + 20.0f * (f32)ia) / 180.0f;
            cos_a = cos(angle);
            seg[1].x = seg[1].x + len * cos_a;
            sin_a = sin(angle);
            crack_x0 = seg[0].x;
            seg[1].z = seg[1].z + len * sin_a;
            dx = (seg[1].x - crack_x0) / 11.0f;
            dz = (seg[1].z - seg[0].z) / 11.0f;
            w->cx[ia][0] = crack_x0;
            w->cz[ia][0] = seg[0].z;
            w->cx[ia][11] = seg[1].x;
            w->cz[ia][11] = seg[1].z;
            for (k = 1; k < 11; k++) {
                w->cx[ia][k] = crack_x0 + dx * (f32)k + (f32)((rand() >> 4) % 5 * 200 - 500) / 100.0f;
                w->cz[ia][k] = seg[0].z + dz * (f32)k + (f32)((rand() >> 4) % 5 * 200 - 500) / 100.0f;
            }
            slot = fx_find_free_bgd_crack(w->cracks, 40);
            if (slot >= 0) {
                w->cracks[slot].life = w->cracks[slot].life_max = 0x3B;
                w->cracks[slot].delay = 0;
                w->cracks[slot].flags = 3;
                w->cracks[slot].npts = 0xC;
                w->cracks[slot].size = 1.2f;
                w->cracks[slot].color_a = (GXColor){ 0x80, 0x80, 0x80, 0x40 };
                w->cracks[slot].color_b = (GXColor){ 0x80, 0x80, 0x80, 0x00 };
                w->cracks[slot].xs = w->cx[ia];
                w->cracks[slot].zs = w->cz[ia];
            }
        }
        seg[0].y = 0.0f;
        seg[0].x = 0.0f;
        seg[0].z = -38.0f * w->scale;
        seg[1].y = 0.0f;
        seg[1].x = 0.0f;
        seg[1].z = seg[1].x + w->scale;
        dx = seg[1].x - seg[0].x;
        dz = seg[1].z - seg[0].z;
        horiz_len = fx_sqrtf(dx * dx + dz * dz);
        ang.x = fx_atan2(horiz_len, 0.0f);
        ang.y = fx_atan2(dx, dz);
        ang.z = 0.0f;
        math_mtx_euler(m, &ang);
        p.y = 7.0f;
        p.z = 0.0f;
        p.x = 0.0f;
        PSMTXMultVec(m, &p, &p);
        for (kb = 0; kb < 16; kb++) {
            if (kb == 0) {
                w->lx[kb] = seg[0].x;
                w->lz[kb] = seg[0].z;
            } else {
                w->lx[kb] = seg[0].x + (p.x * (f32)kb + (f32)((rand() >> 4) % 6 * 200 - 600) / 100.0f);
                w->lz[kb] = seg[0].z + p.z * (f32)kb;
            }
        }
        slot = fx_find_free_bgd_crack(w->cracks, 30);
        if (slot >= 0) {
            w->cracks[slot].life = w->cracks[slot].life_max = 0x3B;
            w->cracks[slot].delay = 0;
            w->cracks[slot].flags = 3;
            w->cracks[slot].npts = 0x10;
            w->cracks[slot].size = 3.0f;
            w->cracks[slot].dsize = 0.1f;
            w->cracks[slot].color_a = (GXColor){ 0x80, 0x80, 0x80, 0x60 };
            w->cracks[slot].color_b = (GXColor){ 0x80, 0x80, 0x80, 0x00 };
            w->cracks[slot].xs = w->lx;
            w->cracks[slot].zs = w->lz;
        }
        for (ig = 0; ig < 4; ig++) {
            seg[0] = w->center2;
            seg[1] = w->center2;
            angle = 3.1415927f * (45.0f + 90.0f * (f32)ig) / 180.0f;
            cos_a = cos(angle);
            seg[1].x = seg[1].x + 70.0f * cos_a;
            sin_a = sin(angle);
            crack_x1 = seg[0].x;
            seg[1].z = seg[1].z + 70.0f * sin_a;
            gdx = (seg[1].x - crack_x1) / 7.0f;
            gdz = (seg[1].z - seg[0].z) / 7.0f;
            w->gx[ig][0] = crack_x1;
            w->gz[ig][0] = seg[0].z;
            w->gx[ig][7] = seg[1].x;
            w->gz[ig][7] = seg[1].z;
            for (kg = 1; kg < 7; kg++) {
                w->gx[ig][kg] = crack_x1 + gdx * (f32)kg + (f32)((rand() >> 4) % 8 * 200 - 800) / 100.0f;
                w->gz[ig][kg] = seg[0].z + gdz * (f32)kg + (f32)((rand() >> 4) % 8 * 200 - 800) / 100.0f;
            }
            slot = fx_find_free_bgd_crack(w->cracks, 40);
            if (slot >= 0) {
                w->cracks[slot].life = w->cracks[slot].life_max = 0x2D;
                w->cracks[slot].delay = 0xE;
                w->cracks[slot].flags = 3;
                w->cracks[slot].npts = 8;
                w->cracks[slot].size = 4.0f;
                w->cracks[slot].dsize = 0.1f;
                w->cracks[slot].color_a = (GXColor){ 0x80, 0x80, 0x80, 0x60 };
                w->cracks[slot].color_b = (GXColor){ 0x80, 0x80, 0x80, 0x00 };
                w->cracks[slot].xs = w->gx[ig];
                w->cracks[slot].zs = w->gz[ig];
            }
        }
        for (ih = 4; ih < 6; ih++) {
            seg[0] = w->center2;
            seg[1] = w->center2;
            angle = 3.1415927f * (180.0f * (f32)ih) / 180.0f;
            cos_a = cos(angle);
            seg[1].x = seg[1].x + 80.0f * cos_a;
            sin_a = sin(angle);
            crack_x2 = seg[0].x;
            seg[1].z = seg[1].z + 80.0f * sin_a;
            hdx = (seg[1].x - crack_x2) / 7.0f;
            hdz = (seg[1].z - seg[0].z) / 7.0f;
            w->gx[ih][0] = crack_x2;
            w->gz[ih][0] = seg[0].z;
            w->gx[ih][7] = seg[1].x;
            w->gz[ih][7] = seg[1].z;
            for (kh = 1; kh < 7; kh++) {
                w->gx[ih][kh] = crack_x2 + hdx * (f32)kh + (f32)((rand() >> 4) % 6 * 200 - 600) / 100.0f;
                w->gz[ih][kh] = seg[0].z + hdz * (f32)kh + (f32)((rand() >> 4) % 6 * 200 - 600) / 100.0f;
            }
            slot = fx_find_free_bgd_crack(w->cracks, 40);
            if (slot >= 0) {
                w->cracks[slot].life = w->cracks[slot].life_max = 0x2D;
                w->cracks[slot].delay = 0xE;
                w->cracks[slot].flags = 3;
                w->cracks[slot].npts = 8;
                w->cracks[slot].size = 4.0f;
                w->cracks[slot].dsize = 0.1f;
                w->cracks[slot].color_a = (GXColor){ 0x80, 0x80, 0x80, 0x60 };
                w->cracks[slot].color_b = (GXColor){ 0x80, 0x80, 0x80, 0x00 };
                w->cracks[slot].xs = w->gx[ih];
                w->cracks[slot].zs = w->gz[ih];
            }
        }
        for (is = 0; is < 6; is++) {
            for (ks = 1; ks < 7; ks++) {
                slot = fx_find_free_bgd_strip(w->strips, 40);
                if (slot >= 0) {
                    w->strips[slot].life = w->strips[slot].life_max = 0x2C - ks;
                    w->strips[slot].delay = ks + 0xF;
                    w->strips[slot].flags = 2;
                    w->strips[slot].variant = 0xA;
                    w->strips[slot].nseg = 0x12;
                    w->strips[slot].seed = (rand() >> 4) & 0xFF;
                    w->strips[slot].table = w->noise;
                    w->strips[slot].color = (GXColor){ 0x80, 0x60, 0x30, 0x18 };
                    w->strips[slot].scale_b = 3.5f;
                    w->strips[slot].half = 1.0f;
                    w->strips[slot].scale_a = 9.0f;
                    w->strips[slot].pos.x = w->gx[is][ks];
                    w->strips[slot].pos.z = w->gz[is][ks];
                    w->strips[slot].pos.y = 0.0f;
                }
            }
        }
        break;
    case 0xA2:
        w->flash.life = w->flash.life_max = 0x10;
        w->flash.delay = 0;
        w->flash.flags = 0;
        w->flash.blend = 1;
        w->flash.color = (GXColor){ 0x80, 0x78, 0x78, 0x00 };
        w->flash.grow = 1.0f;
        break;
    case 0xB2:
        for (i = 0; i < 3; i++) {
            model_set_pos(w->slot[i], &w->mpos[i]);
        }
        cam_stop_model_cam();
        w->fade.life = w->fade.life_max = 0x10;
        w->fade.delay = 0;
        break;
    case 0xC2:
        return EFFECT_RESULT_DONE;
    }
    if (w->flash.life != 0) {
        w->flash.color.a = w->flash.color.a + 0xA;
    }
    if (w->frame >= 0x8B && w->frame < 0xAA) {
        for (n = 0; n < 9; n++) {
            s32 crack_i = (rand() >> 4) % 6;
            s32 crack_pt = (rand() >> 4) % 6 + 1;

            slot = fx_find_free_bgd_chip(w->chips, 120);
            if (slot >= 0) {
                w->chips[slot].life = w->chips[slot].life_max = 0xC;
                w->chips[slot].delay = 0;
                w->chips[slot].flags = 0;
                w->chips[slot].spin[0] = (rand() >> 4) & 0xF;
                w->chips[slot].spin[1] = (rand() >> 4) & 0xF;
                w->chips[slot].spin[2] = (rand() >> 4) & 0xF;
                w->chips[slot].shape = (rand() >> 4) & 7;
                w->chips[slot].size = 3.0f + (f32)((rand() >> 4) % 250 - 0x7D) / 100.0f;
                w->chips[slot].vy = 5.5f + (f32)((rand() >> 4) % 2 * 200 - 200) / 100.0f;
                w->chips[slot].pos.x = w->gx[crack_i][crack_pt];
                w->chips[slot].pos.z = w->gz[crack_i][crack_pt];
                w->chips[slot].pos.y = 0.0f;
            }
        }
    }
    if (w->frame >= 0x77 && w->frame <= 0x7F) {
        for (nb = 0; nb < 15; nb++) {
            slot = fx_find_free_bgd_chip(w->chips, 120);
            if (slot >= 0) {
                w->chips[slot].life = w->chips[slot].life_max = 0xC;
                w->chips[slot].delay = 0;
                w->chips[slot].flags = 0;
                w->chips[slot].spin[0] = (rand() >> 4) & 7;
                w->chips[slot].spin[1] = (rand() >> 4) & 7;
                w->chips[slot].spin[2] = (rand() >> 4) & 7;
                w->chips[slot].shape = (rand() >> 4) & 7;
                w->chips[slot].size = 1.0f + (f32)((rand() >> 4) % 100 - 0x32) / 100.0f;
                w->chips[slot].vy = 3.5f + (f32)((rand() >> 4) % 150 - 0x4B) / 100.0f;
                w->chips[slot].pos = w->center;
                w->chips[slot].pos.x = w->chips[slot].pos.x + (f32)((rand() >> 4) % 15 * 200 - 1500) / 100.0f;
                w->chips[slot].pos.z = w->chips[slot].pos.z + (f32)((rand() >> 4) % 15 * 200 - 1500) / 100.0f;
                w->chips[slot].pos.y = 0.0f;
            }
        }
    }
    fx_bgd_split_draw(ot, w->frame - 1);
        if (w->fade.life == 0) {
            tick = 0;
        } else if (w->fade.delay != 0) {
            w->fade.delay--;
            tick = 0;
        } else {
            w->fade.life--;
            tick = 1;
        }
        if (tick != 0) {
            quad.hdr.flags = GFX_PRIM_QUADS;
            quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_POS_X4;
            quad.hdr.count_m1 = 3;
            quad.hdr.tex_layers = 0;
            quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_POS_X4;
            quad.hdr.next = NULL;
            prim_set_blend_mode(&quad.hdr, 1);
            prim_set_mtx(&quad.hdr, 2);
            quad.hdr.flags |= GFX_PRIM_Z_ALWAYS;
            quad.pos[0].x = quad.pos[3].x = -320.0f;
            quad.pos[1].x = quad.pos[2].x = 320.0f;
            quad.pos[0].z = quad.pos[1].z = quad.pos[2].z = quad.pos[3].z = 633.0f;
            quad.pos[0].y = quad.pos[1].y = -240.0f;
            quad.pos[2].y = quad.pos[3].y = 240.0f;
            col = c_fade;
            col.a = FX_DIV(0x80, w->fade.life_max) * w->fade.life;
            quad.color = col;
            gfx_submit(&quad.hdr, ot, 0);
        }
    fx_flash_step(&w->flash, ot, 1);
    fx_bgd_cracks_step(w->cracks, ot, 0x28);
    fx_strips_step_z008(w->strips, ot, 0x28);
    fx_loops_step(w->loops, ot, 0x14);
    fx_rings_step(w->rings, ot, 4);
    fx_bgd_chips_step(w->chips, ot, 0x78);
    fx_beams_step(w->beams, ot, 0xC);
    fx_discs_step(w->discs, ot, 2);
    if (w->frame >= 0x87 && w->frame <= 0xB2) {
        return EFFECT_RESULT_HIT_HOLD;
    }
    return 0;
}
