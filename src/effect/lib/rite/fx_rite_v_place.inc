/*
 * Places the eight columns of the rite: column e is six rings of 17 points at the height base * progress[e]
 * / 16384; the radii of the six rings are the column radius plus -dv1, -dv0, 0, +dv0, +dv1 and a sixth
 * ring of the same radius as the fifth. The circles are turned by `ph_v` on odd frames.
 */
static void fx_rite_v_place(void* unused, FxRiteWork* w, FxRiteScratch* s)
{
    s32 off = 0;
    s32 e;
    s32 c;
    s32 k;
    s32 t;
    s32 a;
    f32 r;
    f32 h;

    if (w->frame % 2 != 0) {
        off = w->ph_v;
    }
    for (e = 0; e < 8; e++) {
        t = w->prog_v[e];
        if (t < 0) {
            t = 0;
        }
        if (t > 0x4000) {
            t = 0x4000;
        }
        h = (s->k24 * (f32)t) / 16384.0f;
        for (c = 0; c <= 5; c++) {
            switch (c) {
            case 0:
                r = w->rad_v[e] - w->dv1;
                break;
            case 1:
                r = w->rad_v[e] - w->dv0;
                break;
            case 2:
                r = w->rad_v[e];
                break;
            case 3:
                r = w->rad_v[e] + w->dv0;
                break;
            case 4:
                r = w->rad_v[e] + w->dv1;
                break;
            }
            for (k = 0; k <= 16; k++) {
                a = off + (k * 0x10000) / 16;
                s->ring_v[e][c][k].x = r * fn_800A99F4(a);
                s->ring_v[e][c][k].y = h;
                s->ring_v[e][c][k].z = r * fn_800A99F4(a + 0x4000);
            }
        }
    }
}
