/*
 * Places the sprite clusters of part B of the b007 family (fx_spray_b_place10 for five groups of ten clusters of five
 * sprites): cluster j of group i sits on a sphere round the centre (radius sphere_r + |cen_amp sin(progress)|, angles
 * the running cluster counter n (from 7) times two constants), its five sprites on a second sphere round it (radius
 * sphere_r + |cen_amp cluster_ratio sin(progress)|, angles n times the running sprite counter m (from 7) times two more
 * constants, plus the frame's spin). The glow size is size_base + size_grow progress / 16384 + |0.3 size_grow
 * sin(angle)|. The first alpha fades over the second half, the second fades in from 0x1000 and out again.
 */
static void fx_b7_sprites_place(FxWaveCtl* ctl, FxB7BWork* w, FxB7BScratch* s)
{
    Vec cen;
    Vec off;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 progress;
    s32 m;
    s32 off_tilt;
    s32 off_turn;
    s32 cen_turn;
    s32 cen_tilt;
    f32 pt_size;
    f32 cen_amp;
    f32 size_grow;
    f32 off_amp;
    f32 size_base;
    f32 cen_out;
    f32 cen_up;
    f32 cen_r;
    f32 off_r;
    f32 size_wob;
    f32 off_out;
    f32 off_up;
    s32 spin;

    gfx_get_ot();
    spin = w->frame * w->spin_a;
    cen_amp = w->sphere_amp;
    off_amp = cen_amp * w->cluster_ratio;
    size_grow = w->size_grow;
    size_wob = 0.3f * size_grow;
    size_base = w->size_base;
    n = 7;
    m = 7;
    for (i = 0; i < 5; i++) {
        progress = w->prog_a[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress < 0) {
            progress = 0;
        }
        for (j = 0; j < 10; j++, n++) {
            cen_turn = n * 0x4953;
            cen_tilt = n * 0x9932;
            cen_r = w->sphere_r + (f32)fx_fabs(cen_amp * math_sin(progress));
            cen_up = cen_r * math_sin(cen_turn);
            cen_out = cen_r * math_sin(cen_turn + 0x4000);
            cen.x = cen_out * math_sin(cen_tilt);
            cen.y = cen_up;
            cen.z = cen_out * math_sin(cen_tilt + 0x4000);
            PSVECAdd(&w->center, &cen, &cen);
            off_r = w->sphere_r + (f32)fx_fabs(off_amp * math_sin(progress));
            pt_size = size_base + (size_grow * (f32)progress) / 16384.0f;
            for (k = 0; k < 5; k++, m++) {
                off_turn = spin + n * (m * 0x9253);
                off_tilt = spin + n * (m * 0x6432);
                off_up = off_r * math_sin(off_turn);
                off_out = off_r * math_sin(off_turn + 0x4000);
                off.x = off_out * math_sin(off_tilt);
                off.y = off_up;
                off.z = off_out * math_sin(off_tilt + 0x4000);
                PSVECAdd(&cen, &off, &s->pts[i][j][k]);
                s->size[i][j][k] = pt_size + (f32)__fabs(size_wob * math_sin(off_turn));
            }
        }
        if (progress < 0x2000) {
            s->alpha1[i] = w->col_a[3];
        } else {
            s->alpha1[i] = (w->col_a[3] * (0x4000 - progress)) / 8192;
        }
        if (progress < 0x1000) {
            s->alpha2[i] = 0;
        } else if (progress < 0x2000) {
            s->alpha2[i] = (w->col_b[3] * (progress - 0x1000)) / 4096;
        } else {
            s->alpha2[i] = (w->col_b[3] * (0x4000 - progress)) / 8192;
        }
    }
}
