/* Callees of b117's swirl update (the cylinder and ring draws and the ring placers are b117's own copies,
 * defined after the update: they see the areas through their own views). */
struct FxSwirlCylDrawR1Work;
struct FxSwirlCylDrawR1Scratch;
struct FxSwirlBDrawR1Work;
struct FxSwirlBDrawR1Scratch;
struct FxSwirlCDrawR1Work;
struct FxSwirlCDrawR1Scratch;
struct FxSwirlAPlaceR1Work;
struct FxSwirlAPlaceR1Scratch;
struct FxSwirlCPlaceR1Work;
struct FxSwirlCPlaceR1Scratch;
static void fx_swirl_cyl_place_n1(void* unused, FxSwirl4Work* w, FxSwirl4Scratch* s);
static void fx_swirl_b_place_n1(void* unused, FxSwirl4Work* w, FxSwirl4Scratch* s);
static void fx_swirl_a_draw_n1(FxWaveHost* host, FxSwirl4Work* w, FxSwirl4Scratch* s);
static void fx_swirl_cyl_draw_r1(FxWaveHost* host, struct FxSwirlCylDrawR1Work* w, struct FxSwirlCylDrawR1Scratch* s);
static void fx_swirl_b_draw_r1(FxWaveHost* host, struct FxSwirlBDrawR1Work* w, struct FxSwirlBDrawR1Scratch* s);
static void fx_swirl_c_draw_r1(FxWaveHost* host, struct FxSwirlCDrawR1Work* w, struct FxSwirlCDrawR1Scratch* s);
static void fx_swirl_a_place_r1(void* unused, struct FxSwirlAPlaceR1Work* w, struct FxSwirlAPlaceR1Scratch* s);
static void fx_swirl_c_place_r1(void* unused, struct FxSwirlCPlaceR1Work* w, struct FxSwirlCPlaceR1Scratch* s);

/*
 * One frame of the swirl effect (b037 and five siblings): follows the source point (until the effect closes,
 * then the swirl is pulled to the target), builds the transform of the effect from the two end points as in
 * the wave effect, places and draws the four parts (the rings only while the closing has not finished),
 * lights the scene and advances the state: stage 4 spins the cylinder and ring B, 5 the C rings (counting
 * the finished ones), 0xFFFF closes the effect, 0x10000 is done. With `autop` negative the stage follows the
 * frame counter (stage 4 at frame 0x50, closing at 0xC8).
 */
static void fx_swirl_update_n1(FxWaveCtl* ctl, s32 unused, FxSwirl4Work* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99000001f, 3.5f, 2 };
    FxSwirl4Scratch sc;
    FxSwirl4Scratch* s;
    Vec delta;
    HSD_LightPointDesc desc;
    Vec beam_b;
    Vec beam_a;
    GXColor col;
    s32 hide = 0;
    s32 fin = 0;
    GfxOT* ot;
    s32 i;
    s32 tmp_val;

    s = &sc;
    ot = gfx_get_ot();
    if (w->stage < FX_STAGE_END) {
        w->center = ctl->src;
    }
    s->src = w->center;
    s->dst = ctl->dst;
    PSVECSubtract(&s->dst, &s->src, &s->dir);
    s->span_y = PSVECMag(&s->dir);
    beam_a = s->src;
    beam_b = s->dst;
    fx_beam_aim(ctl, &beam_a, &beam_b);
    ctl->pos = w->center;
    fx_beam_mtx(ctl);
    if (FX_STAGE_END <= w->stage) {
        tmp_val = w->fade;
        if (tmp_val >= 0x4000) {
            tmp_val = 0x4000;
            hide = 1;
        } else if (tmp_val < 0) {
            tmp_val = 0;
        }
        PSVECSubtract(&s->dst, &w->center, &delta);
        s->src.x = w->center.x + delta.x * (f32)tmp_val / 16384.0f;
        s->src.y = w->center.y + delta.y * (f32)tmp_val / 16384.0f;
        s->src.z = w->center.z + (delta.z * (f32)tmp_val / 16384.0f);
        PSVECSubtract(&s->src, &w->center, &delta);
        s->base_y = PSVECMag(&delta);
        PSVECSubtract(&s->dst, &s->src, &delta);
        s->span_y = PSVECMag(&delta);
    } else {
        s->base_y = 0.0f;
    }
    w->zmax = 0.0f;
    fx_swirl_cyl_place_n1(ctl, w, &sc);
    fx_swirl_b_place_n1(ctl, w, &sc);
    fx_swirl_a_place_r1(ctl, (struct FxSwirlAPlaceR1Work*)w, (struct FxSwirlAPlaceR1Scratch*)&sc);
    fx_swirl_c_place_r1(ctl, (struct FxSwirlCPlaceR1Work*)w, (struct FxSwirlCPlaceR1Scratch*)&sc);
    if (hide == 0) {
        fx_swirl_cyl_draw_r1((FxWaveHost*)ctl, (struct FxSwirlCylDrawR1Work*)w, (struct FxSwirlCylDrawR1Scratch*)&sc);
        fx_swirl_b_draw_r1((FxWaveHost*)ctl, (struct FxSwirlBDrawR1Work*)w, (struct FxSwirlBDrawR1Scratch*)&sc);
        fx_swirl_a_draw_n1((FxWaveHost*)ctl, w, &sc);
    }
    fx_swirl_c_draw_r1((FxWaveHost*)ctl, (struct FxSwirlCDrawR1Work*)w, (struct FxSwirlCDrawR1Scratch*)&sc);
    gfx_queue_tex_capture(3, ot, (u32)(4.0f * (w->zmax - w->zoff)));
    if (w->stage < FX_STAGE_DONE) {
        desc = desc_tpl;
        w->light_pos = w->center;
        if (w->stage < 1) {
            if (w->light_lv < 0x1000) {
                w->light_lv += 0x400;
                if (w->light_lv > 0x1000) {
                    w->light_lv = 0x1000;
                }
            }
        } else if (w->light_lv > 0) {
            w->light_lv -= 0x200;
            if (w->light_lv < 0) {
                w->light_lv = 0;
            }
        }
        col.r = (w->lr * w->light_lv) / 16384;
        col.g = (w->lg * w->light_lv) / 16384;
        col.b = (w->lb * w->light_lv) / 16384;
        col.a = 0xFF;
        light_set_point(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    if (w->stage >= 4) {
        w->phase += w->rate_cyl;
        if (w->phase > 0x4000) {
            w->phase = 0x4000;
            if (w->stage <= 4) {
                w->stage = 5;
            }
        }
        for (i = 0; i < 32; i++) {
            w->progB[i] += w->rate_b;
            if (w->progB[i] > 0x4000) {
                w->progB[i] -= 0x4000;
            }
        }
    }
    if (w->stage >= 5) {
        for (i = 0; i < 16; i++) {
            w->progC[i] += w->rate_c;
            if (w->progC[i] > 0x4000) {
                if (w->fade >= 0x4000) {
                    w->progC[i] = 0x4000;
                    w->doneC[i] = 1;
                } else {
                    w->progC[i] -= 0x4000;
                }
            }
        }
        tmp_val = 0;
        for (i = 0; i < 16; i++) {
            if (w->doneC[i] == 1) {
                tmp_val++;
            }
        }
        if (tmp_val == 16) {
            fin = 1;
        }
    }
    for (i = 0; i < 48; i++) {
        w->progA[i] += w->rate_a;
        if (w->progA[i] > 0x4000) {
            w->progA[i] -= 0x4000;
        }
    }
    if (FX_STAGE_DONE <= w->stage) {
        w->fade += 0x500;
        if (w->fade > 0x4000) {
            w->fade = 0x4000;
        }
    }
    if (w->stage >= 5 && w->stage <= FX_STAGE_END) {
        ctl->running = 1;
    }
    if (w->autop < 0) {
        if (w->frame >= 0x50 && w->stage < 4) {
            w->stage = 4;
        }
        if (w->frame >= 0xC8 && w->stage < FX_STAGE_END) {
            w->fade += 0x100;
            w->stage = FX_STAGE_END;
        }
        if (w->stage == FX_STAGE_END) {
            w->fade += 0x10;
        }
    }
    if (fin != 0) {
        w->fade = 0x4000;
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
    w->frame++;
}
