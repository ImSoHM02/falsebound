/*
 * Places the ten sprite groups of part B of the spray effects (b004 family), ten sprites each: group i has the
 * progress prog10[i] (clamped to 0..0x4000) and a lap count that turns its two angle seeds; its centre is on a
 * sphere round the effect centre (radius k94 + |cen_amp sin(progress)|) and its ten sprites lie on a second sphere
 * round that centre (radius k94 + |cen_amp k98 sin(progress)|, angles from a running pair of seeds). The glow size
 * is size_base + size_grow progress / 16384 + |0.3 size_grow sin(angle)|; both alphas ramp up over the first eighth of the
 * progress and fade over the last half (the second one over the last three quarters).
 */
static void fx_spray_b_place10(void* unused, FxSprayB* w, FxSprayScratchB* s)
{
    Vec cen;
    Vec off;
    s32 i;
    s32 j;
    s32 n;
    s32 progress;
    s32 lap;
    s32 off_tilt;
    s32 off_turn;
    s32 cen_tilt;
    s32 cen_turn;
    s32 k;
    f32 cen_amp;
    f32 size_grow;
    f32 off_amp;
    f32 size_base;
    f32 cen_out;
    f32 cen_up;
    f32 cen_r;
    f32 off_r;
    f32 pt_size;
    f32 size_wob;
    f32 off_out;
    f32 off_up;
    s32 spin;

    gfx_get_ot();
    spin = w->frame * w->spin_a;
    cen_amp = w->cen_amp;
    off_amp = cen_amp * w->off_amp_scale;
    size_grow = w->size_grow;
    size_wob = 0.3f * size_grow;
    size_base = w->size_base;
    k = 7;
    n = 7;
    for (i = 0; i < 10; i++, n++) {
        progress = w->prog10[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress < 0) {
            progress = 0;
        }
        lap = w->lap10[i];
        cen_turn = n * 0x4353 + lap * 0x6862;
        cen_tilt = n * 0x3932 + lap * 0x4225;
        cen_r = w->base_r + (f32)fx_fabs(cen_amp * math_sin(progress));
        cen_up = cen_r * math_sin(cen_turn);
        cen_out = cen_r * math_sin(cen_turn + 0x4000);
        cen.x = cen_out * math_sin(cen_tilt);
        cen.y = cen_up;
        cen.z = cen_out * math_sin(cen_tilt + 0x4000);
        PSVECAdd(&w->center, &cen, &cen);
        off_r = w->base_r + (f32)fx_fabs(off_amp * math_sin(progress));
        pt_size = size_base + (size_grow * (f32)progress) / 16384.0f;
        for (j = 0; j < 10; j++, k++) {
            off_turn = w->lap10[i] * 0x3583 + n * (k * 0x6253) + spin;
            off_tilt = w->lap10[i] * 0x6837 + n * (k * 0x4932) + spin;
            off_up = off_r * math_sin(off_turn);
            off_out = off_r * math_sin(off_turn + 0x4000);
            off.x = off_out * math_sin(off_tilt);
            off.y = off_up;
            off.z = off_out * math_sin(off_tilt + 0x4000);
            PSVECAdd(&cen, &off, &s->pts[i][j]);
            s->size[i][j] = pt_size + (f32)__fabs(size_wob * math_sin(off_turn));
        }
        if (progress < 0x800) {
            s->alpha1[i] = (w->amax10a * progress) / 2048;
        } else if (progress < 0x2000) {
            s->alpha1[i] = w->amax10a;
        } else {
            s->alpha1[i] = (w->amax10a * (0x4000 - progress)) / 8192;
        }
        if (progress < 0x800) {
            s->alpha2[i] = (w->amax10b * progress) / 2048;
        } else if (progress < 0x2000) {
            s->alpha2[i] = w->amax10b;
        } else {
            s->alpha2[i] = (w->amax10b * (0x4000 - progress)) / 8192;
        }
    }
}
