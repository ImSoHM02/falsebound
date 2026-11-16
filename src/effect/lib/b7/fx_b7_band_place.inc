/*
 * The five-row bands of part A of the b007 family (fx_band2e_place for ten beams, five rows of 33 points): row j's
 * circle radius is the progress radius moved by one of two offsets. On odd frames the angles are turned by bspin. A
 * band that has not started or has ended takes the source as its origin. Its two alphas fade out over the second half.
 */
static void fx_b7_band_place(FxWaveCtl* ctl, FxB7AWork* w, FxB7AScratch* s)
{
    s32 e;
    s32 progress;
    s32 off = 0;
    s32 j;
    s32 k;
    s32 angle;
    f32 radius;
    f32 base_r;

    if (w->frame % 2 != 0) {
        off = w->bspin;
    }
    for (e = 0; e < 10; e++) {
        progress = w->prog3[e];
        if (progress < 0) {
            progress = 0;
        }
        if (progress <= 0) {
            w->org3[e] = w->src;
        } else if (progress > 0x4000) {
            w->org3[e] = w->src;
        }
        base_r = (w->rad3 * (f32)progress) / 16384.0f;
        for (j = 0; j <= 4; j++) {
            switch (j) {
            case 0:
                radius = base_r;
                break;
            case 1:
                radius = base_r - w->row_off1;
                break;
            case 2:
                radius = base_r + w->row_off1;
                break;
            case 3:
                radius = base_r - w->row_off2;
                break;
            default:
                radius = base_r + w->row_off2;
                break;
            }
            for (k = 0; k <= 32; k++) {
                angle = off + (k * 0x10000) / 32;
                s->bsn[e][j][k] = radius * math_sin(angle);
                s->bcs[e][j][k] = radius * math_sin(angle + 0x4000);
            }
        }
        if (progress < 0x2000) {
            s->balpha[0][e] = w->bc0.amax;
            s->balpha[1][e] = w->bc1.amax;
        } else {
            progress = 0x4000 - progress;
            s->balpha[0][e] = w->bc0.amax * progress / 8192;
            s->balpha[1][e] = w->bc1.amax * progress / 8192;
        }
    }
}
