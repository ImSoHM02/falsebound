/*
 * b107's 128 sparks (fx_orbs_place_a round the controller's source point instead of a centre in the work area): spark i
 * sits on a sphere whose radius shrinks with its progress, scaled by the sine of the remaining progress and a wobble;
 * it fades in over the first half.
 */
static void fx_vgrid_sparks_place_b107(FxWaveCtl* ctl, FxVgWork107* w, FxVgScratch107* s)
{
    s32 i;
    s32 t;
    s32 r;
    s32 a = 0x5863;
    s32 b = 0x2356;
    s32 c = 0x5423;
    f32 k;
    f32 ky;
    f32 h;
    f32 kx;

    for (i = 0; i < 128; i++) {
        t = w->sp_prog[i];
        if (t > 0x4000) {
            t = 0x4000;
        } else if (t < 0) {
            t = 0;
        }
        r = 0x4000 - t;
        k = w->sp_r * fn_800A99F4(r);
        ky = k * fn_800A99F4(a + 0x4000);
        kx = k * fn_800A99F4(a);
        s->sp_size[i] = fn_800A99F4(r) * (w->sp_s0 + w->sp_s1 * fn_800A99F4(c));
        s->sp_pts[i].x = kx * fn_800A99F4(b);
        s->sp_pts[i].y = ky;
        s->sp_pts[i].z = kx * fn_800A99F4(b + 0x4000);
        PSVECAdd(&ctl->src, &s->sp_pts[i], &s->sp_pts[i]);
        if (t < 0x2000) {
            s->sp_alpha[i] = w->sp_col[3] * t / 8192;
        } else {
            s->sp_alpha[i] = w->sp_col[3];
        }
        c += 0x5853;
        a += 0x2358;
        b += 0x5358;
    }
}
