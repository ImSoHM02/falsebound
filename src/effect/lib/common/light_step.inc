/*
 * The per-frame light update every effect carries (a `static inline` helper of the original, inlined into
 * _unresolved: its {0, 0, 2} template is created where the helper is defined, so a module includes this file
 * where the original source had it, right before _unresolved in most modules).
 */
static inline void fx_light_step(FxLight* l)
{
    static const HSD_LightPointDesc desc_tpl = { 0.0f, 0.0f, 2 };
    GXColor col;
    s32 tick;

    if (l->life == 0) {
        tick = 0;
    } else if (l->delay != 0) {
        l->delay--;
        tick = 0;
    } else {
        l->life--;
        tick = 1;
    }
    if (tick != 0) {
        if (((l->flags & 1) && (l->life & 1)) || l->life == 1) {
            light_remove(3);
            light_end(3);
        } else {
            if (l->flags & 2) {
                battle_model_attach_pos(l->handle, l->attach, &l->pos);
            }
            if (l->life < 8) {
                col.r = (l->color.r >> 3) * l->life;
                col.g = (l->color.g >> 3) * l->life;
                col.b = (l->color.b >> 3) * l->life;
            } else {
                col = l->color;
            }
            {
                HSD_LightPointDesc desc2;
                HSD_LightPointDesc desc = desc_tpl;

                desc.ref_br = l->ref_br;
                desc.ref_dist = l->ref_dist;
                desc2 = desc;
                light_set_point(3, 4, &col, &l->pos, &desc2);
            }
            light_begin(3);
        }
    }
}
