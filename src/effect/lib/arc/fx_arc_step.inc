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
    Vec d0;
    HSD_LightPointDesc desc;
    Vec b;
    Vec a;
    GXColor col;
    s32 h;
    s32 j;
    s32 k;
    s32 slot;
    s32* id;

    sc.src = ctl->src;
    ctl->pos = ctl->src;
    sc.dst = ctl->dst;
    PSVECSubtract(&ctl->dst, &ctl->src, &d0);
    PSVECSubtract(&ctl->dst, &ctl->pos, &sc.dir);
    w->p0 = ctl->pos;
    sc.len = PSVECMag(&sc.dir);
    a = sc.src;
    b = sc.dst;
    fx_beam_aim(ctl, &a, &b);
    fx_beam_mtx(ctl);
    h = effect_get_arg_c();
    for (j = 0; j < 6; j++) {
        battle_model_attach_pos(h, j * 2 + 1, &w->a[j]);
        battle_model_attach_pos(h, j * 2 + 2, &w->b[j]);
    }
    fx_arc_place(ctl, w, &sc);
    slot = 1;
    for (j = 0; j < w->nids; j++) {
        id = &w->ids[FX_MOD(w->frame + (j + 7) * 0x11, w->nids)][0];
        for (k = 0; k < 2; k++) {
            battle_model_set_attach_joint(h, slot, id[k]);
            if (slot == 0xC) {
                break;
            }
            slot++;
        }
        if (slot == 0xC) {
            break;
        }
    }
    fx_arc_draw((FxWaveHost230*)ctl, w, &sc);
    if (w->stage < 0x10000) {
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
    if (0xFFFF <= w->stage) {
        w->fade += 0x600;
        if (w->fade > 0x4000) {
            w->fade = 0x4000;
        }
        w->width = (w->w1fc * (f32)(0x4000 - w->fade)) / 16384.0f;
    }
    w->frame++;
}
