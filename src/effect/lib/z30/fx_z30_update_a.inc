/*
 * One frame of the first effect of the z030 family (three rings of 16 points, a ring of 16 orbs, a ring of 48-sparks'
 * single band and its draws): remembers the controller's source point, builds the scratch (the band's moved centre
 * lands at +0xC of the scratch and is the origin every restarted point is born at), draws everything, then advances
 * the progress of the band, the rings and the orbs (a point that passes its end starts again while the effect runs,
 * else it stays at the end) and fades the point light in and out.
 */
typedef struct FxZ30UpdScratch {
    /* 0x000 */ Vec start;
    /* 0x00C */ Vec org;
    /* 0x018 */ u8 pad18[0x680 - 0x18];
} FxZ30UpdScratch;

static void fx_z30_update_a(FxWaveCtl* ctl, s32 cmd, FxZ30UpdWork* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99000001f, 3.5f, 2 };
    FxZ30UpdScratch sb;
    HSD_LightPointDesc desc;
    GXColor col;
    s32 i;

    gfx_get_ot();
    w->src = ctl->src;
    sb.start = ctl->src;
    fx_band2d_place(ctl, (struct FxBand2dWork*)w, (struct FxBand2dScratch*)&sb);
    fx_rings3_place(ctl, (struct FxRings3Work*)w, (struct FxRings3Scratch*)&sb);
    fx_orbs16_place(ctl, (struct FxOrbs16Work*)w, (struct FxOrbs16Scratch*)&sb);
    fx_band2e_place(ctl, (struct FxBand2eWork*)w, (struct FxBand2eScratch*)&sb);
    fx_band2f_draw((FxWaveHost230*)ctl, (struct FxBand2fDrawWork*)w, (struct FxBand2fDrawScratch*)&sb);
    fx_rings3_draw((struct FxOrbView*)ctl, (struct FxRings3DrawWork*)w, (struct FxRings3DrawScratch*)&sb);
    fx_swarm128f_draw_r2((FxWaveHost230*)ctl, (struct FxSwarm128fDrawR2Work*)w,
                         (struct FxSwarm128fDrawR2Scratch*)&sb);
    fx_band3_draw((FxWaveHost230*)ctl, (struct FxBand3DrawWork*)w, (struct FxBand3DrawScratch*)&sb);
    w->size = w->size + w->size_rate;
    if (w->size > 0x4000) {
        w->size = 0x4000;
    }
    if (w->stage >= 4) {
        w->prog_b = w->prog_b + w->rate_b;
        if (w->prog_b >= 0 && w->mode == 0) {
            w->mode = 1;
            w->org_b = w->src;
            w->light_mode = 1;
        }
        if (w->mode == 1) {
            w->mode = 2;
        }
        if (w->prog_b > 0x4000) {
            if (w->stage < FX_STAGE_CLOSE) {
                w->prog_b = 0;
                w->org_a = w->src;
                w->mode = 0;
                w->org_b = w->src;
            } else {
                w->light_mode = 2;
                w->stage = FX_STAGE_END;
                w->prog_b = 0x4000;
                w->org_a = w->src;
                w->mode = 0;
                w->org_b = w->src;
            }
        }
    }
    if (w->stage >= 4) {
        for (i = 0; i < 16; i++) {
            w->prog_r[i] = w->prog_r[i] + w->rate_r;
            if (w->prog_r[i] > 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->prog_r[i] = w->prog_r[i] - 0x4000;
                } else {
                    w->prog_r[i] = 0x4000;
                }
                w->org_r[i] = sb.org;
                w->phase_r[i] = w->phase_r[i] + 1;
            }
        }
    }
    if (w->stage >= 4) {
        for (i = 0; i < 16; i++) {
            w->prog_o[i] = w->prog_o[i] + w->rate_o;
            if (w->prog_o[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->prog_o[i] = w->prog_o[i] - 0x4000;
                    w->org_o[i] = sb.org;
                } else {
                    w->prog_o[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 4) {
        w->prog_c = w->prog_c + w->rate_c;
        if (w->prog_c > 0x4000) {
            if (w->stage < FX_STAGE_END) {
                w->prog_c = 0;
                w->mode = 3;
            } else {
                w->prog_c = 0x4000;
                w->mode = 3;
            }
        }
    }
    if (w->stage < FX_STAGE_DONE) {
        desc = desc_tpl;
        w->light_pos = ctl->src;
        if (w->light_mode == 1) {
            if (w->light_lv <= 0x4000) {
                w->light_lv += 0x800;
                if (w->light_lv >= 0x4000) {
                    w->light_lv = 0x4000;
                }
            }
        } else if (w->light_mode == 2) {
            if (w->light_lv >= 0) {
                w->light_lv -= 0x800;
                if (w->light_lv <= 0) {
                    w->light_lv = 0;
                    w->light_mode = 0;
                }
            }
        }
        col.r = (w->light_rgb[0] * w->light_lv) / 16384;
        col.g = (w->light_rgb[1] * w->light_lv) / 16384;
        col.b = (w->light_rgb[2] * w->light_lv) / 16384;
        col.a = 0xFF;
        light_set_point(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    w->frame++;
}
