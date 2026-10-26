/*
 * The picture that z008 cuts in two (fx_bgd_split_draw): every monster of the first target mask that is Swamp
 * Battleguard (model id 0x229) or Lava Battleguard (0xB) is drawn once with its own camera into a scissored half of the
 * screen (0x229 the upper half, 0xB the lower), lit by a white point light at the eye, posed at frame 109 (0x229) or
 * 66 (0xB) of animation set 3; then the screen is copied into texture slot 3 and cleared. The table holds the model
 * ids of four other effects of the same family; only row 1 is read.
 */
static void fx_bgd_portrait_draw(void)
{
    ModelXform xf = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } };
    s32 ids[5][3] = {
        { 0x367, 0x368, 0x369 },
        { 0x229, 0xB, -1 },
        { 0x36A, 0x36B, -1 },
        { 0x306, 0x22, -1 },
        { 0x306, 0x2D1, -1 },
    };
    static const Vec eye_a = { 15.5f, 8.5f, -0.5f };
    static const Vec int_a = { 0.0f, 8.5f, -0.5f };
    static const Scissor sc_a = { 0, 0x280, 0, 0xF0 };
    static const HSD_RectS16 vp_a = { 0, 0x280, 0, 0x1E0 };
    static const Vec eye_b = { -18.5f, 13.0f, -8.0f };
    static const Vec int_b = { 0.0f, 15.5f, -8.0f };
    static const Scissor sc_b = { 0, 0x280, 0xF0, 0x1E0 };
    static const HSD_RectS16 vp_b = { 0, 0x280, 0, 0x1E0 };
    static const GXColor c_white = { 0xFF, 0xFF, 0xFF, 0xFF };
    static const HSD_LightPointDesc desc_tpl = { 0.99f, 3.5f, 2 };
    ModelAnim anim;
    Vec eye;
    Vec interest;
    HSD_LightPointDesc desc;
    Scissor sc;
    HSD_RectS16 vp;
    s32 side;
    s32 mon;
    s32 mask;
    GXColor col;
    s32 slot;
    s32 id;
    s32 hit;
    f32 frame;
    s32 set;

    mask = effect_get_arg_c();
    while (battle_mask_pop(&mask, &side, &mon) != 0) {
        slot = battle_mon_model_slot(side, mon);
        id = model_get_id(slot);
        hit = 0;
        if (id == ids[1][0]) {
            hit = 1;
        }
        if (id == ids[1][1]) {
            hit = 1;
        }
        if (id == ids[1][2]) {
            hit = 1;
        }
        if (hit == 0) {
            continue;
        }
        switch (id) {
        case 0x229:
            eye = eye_a;
            interest = int_a;
            sc = sc_a;
            vp = vp_a;
            set = 3;
            frame = 109.0f;
            break;
        case 0xB:
            eye = eye_b;
            interest = int_b;
            sc = sc_b;
            vp = vp_b;
            set = 3;
            frame = 66.0f;
            break;
        default:
            continue;
        }
        if (cam_push(&eye, &interest, &sc, &vp) != 0) {
            light_end(-1);
            col = c_white;
            desc = desc_tpl;
            light_set_point(3, 4, &col, &eye, &desc);
            light_begin(3);
            model_anim_init(&anim);
            anim.set[0] = set;
            anim.chan[0].frame = frame;
            if (model_capture(slot, &anim, &xf, 4, NULL, NULL, NULL, NULL, 0) != NULL) {
                fn_8009784C();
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
