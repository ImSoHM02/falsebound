/*
 * One frame of the double orb ring: remembers the target point, builds the scratch of both rings (fx_orbs64_place_a/b
 * with the origin at the point between the targets), draws them from every attachment point of the second target
 * mask, updates the light (it rises while the effect runs and falls when it ends) and advances the progress of
 * every orb: an orb that reaches 0x4000 starts again at the current origin while the effect runs, else it stays
 * at the end.
 */
static void fx_orbs64_update(FxOrb64Ctl* ctl, s32 cmd, FxOrb64Work* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99f, 3.5f, 2 };
    FxOrb64Scratch sb;
    FxOrb64Scratch* sp = &sb;
    HSD_LightPointDesc desc;
    GXColor col;
    s32 i;

    gfx_get_ot();
    w->c98 = ctl->src;
    w->c14 = ctl->src;
    w->c2c = ctl->p20;
    if (w->stage < 2) {
        sb.org = w->c14;
        sb.org2 = w->c20;
    } else {
        sb.org = w->c2c;
        sb.org2 = w->c2c;
    }
    sb.org = w->c2c;
    sb.org.y = 0.0f;
    fx_orbs64_place_a(ctl, w, sp);
    fx_orbs64_place_b(ctl, w, sp);
    for (i = 0; i < ctl->nb; i++) {
        sb.org = w->bpos[i];
        sb.org.y = 0.0f;
        fx_orbs64_draw_a(ctl, w, sp);
        fx_orbs64_draw_b(ctl, w, sp);
    }
    if (w->stage < 0x10000) {
        desc = desc_tpl;
        w->light_pos = w->c2c;
        if (w->light_state == 1) {
            if (w->light_level <= 0x4000) {
                w->light_level += 0x1000;
                if (w->light_level >= 0x4000) {
                    w->light_level = 0x4000;
                }
            }
        } else if (w->light_state == 2) {
            if (w->light_level >= 0) {
                w->light_level -= 0x300;
                if (w->light_level <= 0) {
                    w->light_level = 0;
                    w->light_state = 0;
                }
            }
        }
        col.r = w->light_rgb[0] * w->light_level / 16384;
        col.g = w->light_rgb[1] * w->light_level / 16384;
        col.b = w->light_rgb[2] * w->light_level / 16384;
        col.a = 0xFF;
        light_set_point(w->light_slot, w->light_type, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    if (w->stage < 0xFFFF) {
        ctl->running = 1;
        if (w->light_state == 0) {
            w->light_state = 1;
        }
    } else if (w->light_state == 1) {
        w->light_state = 2;
    }
    for (i = 0; i < 64; i++) {
        w->prog1[i] += w->rate1;
        if (w->prog1[i] >= 0x4000) {
            if (w->stage < 0xFFFF) {
                w->prog1[i] -= 0x4000;
                w->org1[i] = sb.org;
            } else {
                w->prog1[i] = 0x4000;
            }
        }
    }
    for (i = 0; i < 64; i++) {
        w->prog2[i] += w->rate2;
        if (w->prog2[i] >= 0x4000) {
            if (w->stage < 0xFFFF) {
                w->prog2[i] -= 0x4000;
                w->org2[i] = sb.org;
            } else {
                w->prog2[i] = 0x4000;
            }
        }
    }
    w->frame++;
}
