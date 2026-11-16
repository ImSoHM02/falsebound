/*
 * Start state of the arc part (b082, b137): loads three effect textures (the result is 5 when one is missing, else 0),
 * sets the scale of the controller, the ribbon state (progress of ribbon j is -j * (n * 0x18 + 0x4000) / 6, so the
 * ribbons follow each other), widths, colours and the light, fills the table of 21 effect id pairs and asks the
 * first target's battle model for them (the pairs in a shuffled order, until all 11 slots are filled).
 */
static s32 fx_arc_init(FxWaveCtl* ctl, s32 cmd, FxArcWork* w)
{
    s32 ret;
    s32 i;
    s32 slot;
    s32 j;
    s32 k;
    s32 model;
    s32 m;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x31);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x11);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->frame = 0;
    w->stage = 0;
    w->w20 = 0;
    w->w2c = 0;
    w->w24 = 2.5f;
    w->fade = 0;
    w->n1f8 = 0x100;
    for (i = 0; i < 6; i++) {
        w->prog[i] = (-(w->n1f8 * 0x18 + 0x4000) * i) / 6;
        w->lap[i] = 0;
    }
    w->rate = 0x1000;
    w->width_max = 0.2f;
    w->width = w->width_max;
    w->w208 = 24.0f;
    w->w20c = 40.0f;
    w->w210 = 128.0f;
    w->outer_k = 2.0f;
    w->w214 = 1;
    w->w216 = 0x10;
    w->w218 = 0x80;
    w->w21a = 0x80;
    w->w21c = 0;
    w->w21e = 0;
    w->col0[0] = 0x70;
    w->col0[1] = 0x70;
    w->col0[2] = 0x80;
    w->col0[3] = 0x80;
    w->col1[0] = 0;
    w->col1[1] = 0x20;
    w->col1[2] = 0x80;
    w->col1[3] = 0x80;
    w->tex_w = 0x80;
    w->tex_cells = 0x10;
    w->scroll = 0;
    w->light_lv = 0;
    w->light_slot = 4;
    w->light_flags = 4;
    w->light_rgb[0] = 0;
    w->light_rgb[1] = 0x40;
    w->light_rgb[2] = 0xFF;
    w->ids[0][0] = 0x1;
    w->ids[0][1] = 0x44;
    w->ids[1][0] = 0x44;
    w->ids[1][1] = 0x1F;
    w->ids[2][0] = 0x1F;
    w->ids[2][1] = 0x20;
    w->ids[3][0] = 0x20;
    w->ids[3][1] = 0x21;
    w->ids[4][0] = 0x44;
    w->ids[4][1] = 0x26;
    w->ids[5][0] = 0x26;
    w->ids[5][1] = 0x28;
    w->ids[6][0] = 0x28;
    w->ids[6][1] = 0x29;
    w->ids[7][0] = 0x2D;
    w->ids[7][1] = 0x2E;
    w->ids[8][0] = 0x2E;
    w->ids[8][1] = 0x30;
    w->ids[9][0] = 0x30;
    w->ids[9][1] = 0x33;
    w->ids[10][0] = 0x33;
    w->ids[10][1] = 0x2E;
    w->ids[11][0] = 0x33;
    w->ids[11][1] = 0x2D;
    w->ids[12][0] = 0x36;
    w->ids[12][1] = 0x37;
    w->ids[13][0] = 0x37;
    w->ids[13][1] = 0x3C;
    w->ids[14][0] = 0x3C;
    w->ids[14][1] = 0x39;
    w->ids[15][0] = 0x39;
    w->ids[15][1] = 0x40;
    w->ids[16][0] = 0x39;
    w->ids[16][1] = 0x35;
    w->ids[17][0] = 0x1;
    w->ids[17][1] = 0x7;
    w->ids[18][0] = 0x7;
    w->ids[18][1] = 0xB;
    w->ids[19][0] = 0x1;
    w->ids[19][1] = 0x11;
    w->ids[20][0] = 0x11;
    w->ids[20][1] = 0x16;
    w->nids = 0x15;
    model = effect_get_arg_c();
    slot = 1;
    for (j = 0; j < w->nids; j++) {
        m = FX_MOD((j + 7) * 13, w->nids);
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
    return ret;
}
