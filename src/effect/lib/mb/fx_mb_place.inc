/*
 * Places the shell of the motes burst (FxMbWork): four tables of 16 rings x 33 points of offsets, the outer edge
 * (ta, tb: cosine and sine of the point's angle times the ring's radius) and the inner edge (tc, td: the same with the
 * angle moved by a wobble of the ring), and the shell's alpha ramp (the colour's alpha times the fade, falling over
 * the last half). The origin of the shell in the scratch is the world origin.
 */
static void fx_mb_place(FxWaveCtl* ctl, FxMbWork* w, FxMbScratch* s)
{
    f32 r0;
    f32 r1;
    f32 ra;
    f32 rb;
    f32 wob;
    f32 sc;
    s32 i;
    s32 j;
    s32 k;
    s32 ph;
    s32 ang;
    s32 ang2;
    u8 c;

    r0 = (w->f21dc * (f32)w->s21e4) / 16384.0f;
    r1 = (w->f21e0 * (f32)w->s21e4) / 16384.0f;
    for (k = 0; k < 17; k++) {
        if (k < 8) {
            w->ramp[k] = (w->shell_col[3] * w->tc8) / 16384;
        } else {
            c = w->shell_col[3];
            w->ramp[k] = (w->tc8 * (c - (c * (k - 8)) / 8)) / 16384;
        }
    }
    sc = 0.0625f;
    ph = 0;
    for (j = 0; j < 16; j++) {
        ra = r0 * (f32)(j + 1) * sc;
        rb = r1 * (f32)(j + 1) * sc;
        for (i = 0; i <= 32; i++) {
            ang = (i << 16) / 32;
            wob = (f32)w->s21d0 * fn_800A99F4(ph);
            ang2 = (s32)((f32)ang + wob);
            w->ta[j][i] = ra * fn_800A99F4(ang + 0x4000);
            w->tb[j][i] = ra * fn_800A99F4(ang);
            w->tc[j][i] = rb * fn_800A99F4(ang2 + 0x4000);
            w->td[j][i] = rb * fn_800A99F4(ang2);
        }
        ph += 0x1435;
    }
    s->org.x = 0.0f;
    s->org.y = 0.0f;
    s->org.z = 0.0f;
}
