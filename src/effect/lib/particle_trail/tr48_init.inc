/* The start of the 48-particle trail: the module #defines the trail, ring and spark colours (TR48_TRAIL_*, TR48_RING_*,
 * TR48_SPARK_*) and the texture cell (TR48_TEX_U0/V0). */
static int fx_tr48_init(FxTr48Work* w, int cmd, FxTr48Fx* fx)
{
    int i;
    int result;

    fx->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x29);
    fx->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    fx->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    if (fx->tex[0] != NULL && fx->tex[1] != NULL && fx->tex[2] != NULL) {
        result = 0;
    } else {
        result = 5;
    }
    fx->flags |= 0x10;
    fx->progress = 0;
    fx->time = 0;
    for (i = 0; i < FX_TR48_N; i++) {
        fx->prog[i] = (i * -0x4000) / 48;
        fx->state[i] = 0;
    }
    fx->joint_count = 8;
    fx->speed = 0x380;
    fx->step = 0x700;
    fx->radius = 16.0f;
    fx->color[0] = TR48_TRAIL_R;
    fx->color[1] = TR48_TRAIL_G;
    fx->color[2] = TR48_TRAIL_B;
    fx->color[3] = 0x80;
    for (i = 0; i < FX_TR48_N; i++) {
        int j;

        fx->ring_state[i] = 0;
        for (j = 0; j < 8; j++) {
            fx->ring_prog[i][j] = 0;
        }
    }
    fx->ring_color[0] = TR48_RING_R;
    fx->ring_color[1] = TR48_RING_G;
    fx->ring_color[2] = TR48_RING_B;
    fx->ring_color[3] = TR48_RING_A;
    fx->ring_speed = 0x400;
    fx->ring_accel = 0;
    fx->ring_c = 0x152;
    fx->ring_spin = 0;
    fx->ring_r0 = 10.0f;
    fx->ring_r2 = 8.0f;
    fx->ring_r1 = 2.0f;
    for (i = 0; i < FX_TR48_N; i++) {
        int j;

        fx->spark_state[i] = 0;
        for (j = 0; j < 16; j++) {
            fx->spark_prog[i][j] = 0;
        }
    }
    fx->spark_step = 0x800;
    fx->spark_color[0] = TR48_SPARK_R;
    fx->spark_color[1] = TR48_SPARK_G;
    fx->spark_color[2] = TR48_SPARK_B;
    fx->spark_color[3] = 0x80;
    fx->spark_speed = 0x400;
    fx->spark_accel = 0;
    fx->spark_c = 0x152;
    fx->spark_spin = 0;
    fx->spark_r0 = 24.0f;
    fx->spark_r2 = 0.5f;
    fx->spark_r1 = 0.0f;
    fx->tex_w = 128.0f;
    fx->tex_h = 64.0f;
    fx->tex_u0 = TR48_TEX_U0;
    fx->tex_v0 = TR48_TEX_V0;
    fx->tex_u1 = 0x20;
    fx->tex_v1 = 0x20;
    return result;
}
