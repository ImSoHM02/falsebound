/*
 * One frame of the arc part (b082, b137): follows the source point and builds the transform of the effect from the
 * two end points as the swirl does, takes the attachment points of the first target for the ribbons' ends, places
 * and draws the six ribbons, asks the battle model for its effect ids again (the shuffled order moves with the
 * frame), lights the scene (the light fades in until the stage reaches 1, then out) and, from stage 0xFFFF, shrinks the
 * ribbons' width to nothing.
 */
static void fx_arc_step(FxWaveCtl* ctl, s32 unused, FxArcWork* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99000001f, 3.5f, 2 };
    FxArcScratch sc;
    Vec span;
    HSD_LightPointDesc desc;
    Vec beam_dst;
    Vec beam_src;
    GXColor col;
    s32 j;
    s32 slot;
    s32 model;
    s32 k;
    s32 n;
    s32 m;

    sc.src = ctl->src;
    ctl->pos = ctl->src;
    sc.dst = ctl->dst;
    PSVECSubtract(&ctl->dst, &ctl->src, &span);
    PSVECSubtract(&ctl->dst, &ctl->pos, &sc.dir);
    w->p0 = ctl->pos;
    sc.len = PSVECMag(&sc.dir);
    beam_src = sc.src;
    beam_dst = sc.dst;
    fx_beam_aim(ctl, &beam_src, &beam_dst);
    fx_beam_mtx(ctl);
    model = effect_get_arg_c();
    for (j = 0, n = 1; j < 6; j++, n += 2) {
        battle_model_attach_pos(model, n, &w->a[j]);
        battle_model_attach_pos(model, n + 1, &w->b[j]);
    }
    fx_arc_place(ctl, w, &sc);
    slot = 1;
    for (j = 0; j < w->nids; j++) {
        m = FX_MOD(w->frame + (j + 7) * 0x11, w->nids);
        for (k = 0; k < 2; k++, slot++) {
            battle_model_set_attach_joint(model, slot, w->ids[m][k]);
            if (slot == 0xC) {
                break;
            }
        }
        if (slot == 0xC) {
            break;
        }
    }
    fx_arc_draw((FxWaveHost230*)ctl, w, &sc);
    if (w->stage < FX_STAGE_DONE) {
        desc = desc_tpl;
        w->light_pos = ctl->src;
        if (w->stage < 1) {
            if (w->light_lv < 0x4000) {
                w->light_lv += 0x800;
                if (w->light_lv > 0x4000) {
                    w->light_lv = 0x4000;
                }
            }
        } else if (w->light_lv > 0) {
            w->light_lv -= 0x800;
            if (w->light_lv < 0) {
                w->light_lv = 0;
            }
        }
        col.r = (w->light_rgb[0] * w->light_lv) / 16384;
        col.g = (w->light_rgb[1] * w->light_lv) / 16384;
        col.b = (w->light_rgb[2] * w->light_lv) / 16384;
        col.a = 0xFF;
        light_set_point(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    if (FX_STAGE_END <= w->stage) {
        w->fade += 0x600;
        if (w->fade > 0x4000) {
            w->fade = 0x4000;
        }
        w->width = (w->width_max * (f32)(0x4000 - w->fade)) / 16384.0f;
    }
    w->frame++;
}
