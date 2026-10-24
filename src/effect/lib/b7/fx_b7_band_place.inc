/*
 * The five-row bands of part A of the b007 family (fx_band2e_place for ten beams, five rows of 33 points): row j's
 * circle radius is the progress radius moved by one of two offsets; on odd frames the angles are turned by bspin. A
 * band that has not started or has ended takes the source as its origin. Its two alphas fade out over the second half.
 */
static void fx_b7_band_place(FxWaveCtl* ctl, FxB7AWork* w, FxB7AScratch* s)
{
    s32 e;
    s32 t;
    s32 off = 0;
    s32 j;
    s32 k;
    s32 u;
    f32 f;
    f32 f0;

    if (w->frame % 2 != 0) {
        off = w->bspin;
    }
    for (e = 0; e < 10; e++) {
        t = w->prog3[e];
        if (t < 0) {
            t = 0;
        }
        if (t <= 0) {
            w->org3[e] = w->src;
        } else if (t > 0x4000) {
            w->org3[e] = w->src;
        }
        f0 = (w->rad3 * (f32)t) / 16384.0f;
        for (j = 0; j <= 4; j++) {
            switch (j) {
            case 0:
                f = f0;
                break;
            case 1:
                f = f0 - w->off3a;
                break;
            case 2:
                f = f0 + w->off3a;
                break;
            case 3:
                f = f0 - w->off3b;
                break;
            default:
                f = f0 + w->off3b;
                break;
            }
            for (k = 0; k <= 32; k++) {
                u = off + (k * 0x10000) / 32;
                s->bsn[e][j][k] = f * fn_800A99F4(u);
                s->bcs[e][j][k] = f * fn_800A99F4(u + 0x4000);
            }
        }
        if (t < 0x2000) {
            s->balpha[0][e] = w->bc0.amax;
            s->balpha[1][e] = w->bc1.amax;
        } else {
            t = 0x4000 - t;
            s->balpha[0][e] = w->bc0.amax * t / 8192;
            s->balpha[1][e] = w->bc1.amax * t / 8192;
        }
    }
}
