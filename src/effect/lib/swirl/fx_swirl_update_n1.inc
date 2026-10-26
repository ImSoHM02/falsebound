/* Callees of b117's swirl update (the cylinder and ring draws and the ring placers are b117's own retargeted copies,
 * defined after the update: they see the areas through their own views). */
struct FxSwirlWork_fxswirlcyldrawr1;
struct FxSwirlScratch_fxswirlcyldrawr1;
struct FxSwirlWork_fxswirlbdrawr1;
struct FxSwirlScratch_fxswirlbdrawr1;
struct FxSwirlWork_fxswirlcdrawr1;
struct FxSwirlScratch_fxswirlcdrawr1;
struct FxSwirlWork_fxswirlaplacer1;
struct FxSwirlScratch_fxswirlaplacer1;
struct FxSwirlWork_fxswirlcplacer1;
struct FxSwirlScratch_fxswirlcplacer1;
static void fx_swirl_cyl_place_n1(void* unused, FxSwirl4Work* w, FxSwirl4Scratch* s);
static void fx_swirl_b_place_n1(void* unused, FxSwirl4Work* w, FxSwirl4Scratch* s);
static void fx_swirl_a_draw_n1(FxWaveHost* host, FxSwirl4Work* w, FxSwirl4Scratch* s);
static void fx_swirl_cyl_draw_r1(FxWaveHost* host, struct FxSwirlWork_fxswirlcyldrawr1* w, struct FxSwirlScratch_fxswirlcyldrawr1* s);
static void fx_swirl_b_draw_r1(FxWaveHost* host, struct FxSwirlWork_fxswirlbdrawr1* w, struct FxSwirlScratch_fxswirlbdrawr1* s);
static void fx_swirl_c_draw_r1(FxWaveHost* host, struct FxSwirlWork_fxswirlcdrawr1* w, struct FxSwirlScratch_fxswirlcdrawr1* s);
static void fx_swirl_a_place_r1(void* unused, struct FxSwirlWork_fxswirlaplacer1* w, struct FxSwirlScratch_fxswirlaplacer1* s);
static void fx_swirl_c_place_r1(void* unused, struct FxSwirlWork_fxswirlcplacer1* w, struct FxSwirlScratch_fxswirlcplacer1* s);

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
    Vec d;
    HSD_LightPointDesc desc;
    Vec b;
    Vec a;
    GXColor col;
    s32 hide = 0;
    s32 fin = 0;
    GfxOT* ot;
    s32 i;
    s32 t;

    s = &sc;
    ot = gfx_get_ot();
    if (w->stage < 0xFFFF) {
        w->center = ctl->src;
    }
    s->src = w->center;
    s->dst = ctl->dst;
    PSVECSubtract(&s->dst, &s->src, &s->dir);
    s->k28 = PSVECMag(&s->dir);
    a = s->src;
    b = s->dst;
    fx_beam_aim(ctl, &a, &b);
    ctl->pos = w->center;
    fx_beam_mtx(ctl);
    if (0xFFFF <= w->stage) {
        t = w->fade;
        if (t >= 0x4000) {
            t = 0x4000;
            hide = 1;
        } else if (t < 0) {
            t = 0;
        }
        PSVECSubtract(&s->dst, &w->center, &d);
        s->src.x = w->center.x + d.x * (f32)t / 16384.0f;
        s->src.y = w->center.y + d.y * (f32)t / 16384.0f;
        s->src.z = w->center.z + (d.z * (f32)t / 16384.0f);
        PSVECSubtract(&s->src, &w->center, &d);
        s->k24 = PSVECMag(&d);
        PSVECSubtract(&s->dst, &s->src, &d);
        s->k28 = PSVECMag(&d);
    } else {
        s->k24 = 0.0f;
    }
    w->zmax = 0.0f;
    fx_swirl_cyl_place_n1(ctl, w, &sc);
    fx_swirl_b_place_n1(ctl, w, &sc);
    fx_swirl_a_place_r1(ctl, (struct FxSwirlWork_fxswirlaplacer1*)w, (struct FxSwirlScratch_fxswirlaplacer1*)&sc);
    fx_swirl_c_place_r1(ctl, (struct FxSwirlWork_fxswirlcplacer1*)w, (struct FxSwirlScratch_fxswirlcplacer1*)&sc);
    if (hide == 0) {
        fx_swirl_cyl_draw_r1((FxWaveHost*)ctl, (struct FxSwirlWork_fxswirlcyldrawr1*)w, (struct FxSwirlScratch_fxswirlcyldrawr1*)&sc);
        fx_swirl_b_draw_r1((FxWaveHost*)ctl, (struct FxSwirlWork_fxswirlbdrawr1*)w, (struct FxSwirlScratch_fxswirlbdrawr1*)&sc);
        fx_swirl_a_draw_n1((FxWaveHost*)ctl, w, &sc);
    }
    fx_swirl_c_draw_r1((FxWaveHost*)ctl, (struct FxSwirlWork_fxswirlcdrawr1*)w, (struct FxSwirlScratch_fxswirlcdrawr1*)&sc);
    gfx_queue_tex_capture(3, ot, (u32)(4.0f * (w->zmax - w->zoff)));
    if (w->stage < 0x10000) {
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
        t = 0;
        for (i = 0; i < 16; i++) {
            if (w->doneC[i] == 1) {
                t++;
            }
        }
        if (t == 16) {
            fin = 1;
        }
    }
    for (i = 0; i < 48; i++) {
        w->progA[i] += w->rate_a;
        if (w->progA[i] > 0x4000) {
            w->progA[i] -= 0x4000;
        }
    }
    if (0x10000 <= w->stage) {
        w->fade += 0x500;
        if (w->fade > 0x4000) {
            w->fade = 0x4000;
        }
    }
    if (w->stage >= 5 && w->stage <= 0xFFFF) {
        ctl->running = 1;
    }
    if (w->autop < 0) {
        if (w->k20 >= 0x50 && w->stage < 4) {
            w->stage = 4;
        }
        if (w->k20 >= 0xC8 && w->stage < 0xFFFF) {
            w->fade += 0x100;
            w->stage = 0xFFFF;
        }
        if (w->stage == 0xFFFF) {
            w->fade += 0x10;
        }
    }
    if (fin != 0) {
        w->fade = 0x4000;
        w->stage = 0x10000;
        ctl->running = 0;
    }
    w->k20++;
}
