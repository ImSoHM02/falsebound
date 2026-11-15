/*
 * Places the dome of the support aura (z261, fn_41_1F64): 9 rows of 11 points; the dome's height is `dome_h` times the
 * sine of the dome counter (clamped to 0..0x4000), row i sits at the angle `dome - i * 0x800` (clamped) of that
 * quarter circle with the radius `dome_r` times its cosine. Then the two alpha values of the dome's colours.
 */
static void fx_sup_dome_place(FxSupCtl* ctl, FxSupWork* w, FxSupScratch* s)
{
    f32 base_r;
    f32 height;
    f32 ring_r;
    f32 ring_y;
    s32 i;
    s32 k;
    s32 row_prog;
    s32 dome_c;
    s32 angle;

    dome_c = w->dome;
    if (dome_c < 0) {
        dome_c = 0;
    } else if (dome_c > 0x4000) {
        dome_c = 0x4000;
    }
    base_r = w->dome_r;
    height = w->dome_h * math_sin(dome_c);
    for (i = 0; i <= 8; i++) {
        row_prog = dome_c - (i * 0x4000) / 8;
        if (row_prog < 0) {
            row_prog = 0;
        } else if (row_prog > 0x4000) {
            row_prog = 0x4000;
        }
        ring_y = height * math_sin(row_prog);
        ring_r = base_r * math_sin(row_prog + 0x4000);
        for (k = 0; k <= 10; k++) {
            angle = (k * 0x10000) / 10;
            s->dome[i][k].x = ring_r * math_sin(angle);
            s->dome[i][k].y = ring_y;
            s->dome[i][k].z = ring_r * math_sin(angle + 0x4000);
        }
    }
    s->doa[0] = w->ca[0] * w->level / 16384;
    s->doa[1] = w->ca[1] * w->level / 16384;
}
