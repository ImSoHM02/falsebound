/*
 * The picture of effect z168 (z008's fx_bgd_portrait_draw with row 0 of the id table): each of the three Harpie
 * Ladies of the first target mask (model ids 0x367, 0x368, 0x369) is drawn once with its own camera into a third of
 * the screen (0x368 the left, 0x367 the middle, 0x369 the right third), lit by a white point light at the eye, posed at
 * frame 22 (0x368: 22.2) of animation set 0. Then the screen is copied into texture slot 3 and cleared.
 */
static void fx_hrp_portrait_draw(void)
{
    ModelXform xform = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } };
    s32 ids[5][3] = {
        { 0x367, 0x368, 0x369 },
        { 0x229, 0xB, -1 },
        { 0x36A, 0x36B, -1 },
        { 0x306, 0x22, -1 },
        { 0x306, 0x2D1, -1 },
    };
    static const Vec eye_a = { 0.1f, 31.9f, 4.0f };
    static const Vec int_a = { 1.3f, 33.4f, -6.6f };
    static const Scissor sc_a = { 0xD5, 0x1AA, 0, 0x1E0 };
    static const HSD_RectS16 vp_a = { 0, 0x280, 0, 0x1E0 };
    static const Vec eye_b = { 0.05f, 32.05f, 4.3f };
    static const Vec int_b = { 7.7f, 34.0f, -12.4f };
    static const Scissor sc_b = { 0, 0xD5, 0, 0x1E0 };
    static const HSD_RectS16 vp_b = { 0, 0x280, 0, 0x1E0 };
    static const Vec eye_c = { -0.1f, 31.6f, 4.3f };
    static const Vec int_c = { -6.5f, 40.4f, -35.7f };
    static const Scissor sc_c = { 0x1AA, 0x280, 0, 0x1E0 };
    static const HSD_RectS16 vp_c = { 0, 0x280, 0, 0x1E0 };
    static const GXColor c_white = { 0xFF, 0xFF, 0xFF, 0xFF };
    static const HSD_LightPointDesc desc_tpl = { 0.99f, 3.5f, 2 };
    ModelAnim anim;
    Vec eye;
    Vec interest;
    HSD_LightPointDesc desc;
    Scissor scissor;
    HSD_RectS16 viewport;
    s32 side;
    s32 mon;
    s32 mask;
    GXColor col;
    s32 slot;
    s32 model_id;
    s32 hit;
    f32 frame;
    s32 set;
    s32 k;

    mask = effect_get_arg_c();
    while (battle_mask_pop(&mask, &side, &mon) != 0) {
        slot = battle_mon_model_slot(side, mon);
        model_id = model_get_id(slot);
        hit = 0;
        for (k = 0; k < 3; k++) {
            if (model_id == ids[0][k]) {
                hit = 1;
            }
        }
        if (hit == 0) {
            continue;
        }
        switch (model_id) {
        case 0x367:
            eye = eye_a;
            interest = int_a;
            scissor = sc_a;
            viewport = vp_a;
            set = 0;
            frame = 22.0f;
            break;
        case 0x368:
            eye = eye_b;
            interest = int_b;
            scissor = sc_b;
            viewport = vp_b;
            set = 0;
            frame = 22.2f;
            break;
        case 0x369:
            eye = eye_c;
            interest = int_c;
            scissor = sc_c;
            viewport = vp_c;
            set = 0;
            frame = 22.0f;
            break;
        default:
            continue;
        }
        if (cam_push(&eye, &interest, &scissor, &viewport) != 0) {
            light_end(-1);
            col = c_white;
            desc = desc_tpl;
            light_set_point(3, 4, &col, &eye, &desc);
            light_begin(3);
            model_anim_init(&anim);
            anim.set[0] = set;
            anim.chan[0].frame = frame;
            if (model_capture(slot, &anim, &xform, 4, NULL, NULL, NULL, NULL, 0) != NULL) {
                model_capture_end();
            }
            cam_pop();
        }
    }
    efb_tex_capture((GameTexBuf*)fx_tex_slot_get(3), 0, 1);
    gfx_cmd_color_update(1);
    gfx_cmd_alpha_update(1);
    gfx_set_z_mode(3);
    gfx_fill_backdrop();
    gfx_set_z_mode(-1);
    gfx_cmd_alpha_update(-1);
    gfx_cmd_color_update(-1);
}
