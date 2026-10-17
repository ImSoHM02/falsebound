/*
 * Places b045's 24 rows and 24 x 16 grid points (fn_92_1614; fx_grid24_place_r3 on the FxGr45Work layout, round the
 * controller's dst point, with row i's and its points' alpha taken from colour set i % 3).
 */
#define FX_ABS(x) ((x) >= 0.0f ? (x) : -(x))

static void fx_gr45_grid_place(FxWaveCtl* top, FxGr45Work* w, FxGr45Scratch* s)
{
    Vec c;
    Vec off;
    f32 k;
    f32 m;
    f32 kx;
    f32 my;
    f32 sa;
    f32 ca;
    f32 rr;
    f32 u;
    f32 v;
    s32 p;
    s32 j;
    s32 i;
    s32 a;
    s32 b;
    s32 g;
    s32 t;
    s32 q;
    s32 al;

    c = top->dst;
    k = 0.5f * w->row_k;
    m = w->row_m;
    for (i = 0; i < 24; i++) {
        a = i * 0x14E13;
        b = i * 0x7865;
        sa = fn_800A99F4(a);
        ca = fn_800A99F4(a + 0x4000);
        kx = k + FX_ABS(k * fn_800A99F4(b));
        my = FX_ABS(m * fn_800A99F4(b + 0x4000));
        t = w->row_prog[i];
        if (t < 0) {
            t = 0;
        }
        if (t > 0x4000) {
            t = 0x4000;
        }
        rr = kx * fn_800A99F4(t);
        v = my * fn_800A99F4(t * 0x5000 / 0x4000);
        s->row_pos[i].x = sa * rr;
        s->row_pos[i].y = v;
        s->row_pos[i].z = ca * rr;
        s->row_y[i] = w->row_y - (w->row_dy * (f32)t) / 16384.0f;
        PSVECAdd(&c, &s->row_pos[i], &s->row_pos[i]);
        if (t < 0x3000) {
            s->row_alpha[i] = w->row_a[i % 3];
        } else {
            s->row_alpha[i] = w->row_a[i % 3] * (0x4000 - t) / 4096;
        }
        for (j = 0; j < 16; j++) {
            if (w->prog_b[i][j] < 0) {
                w->prog_a[i][j] = w->row_prog[i];
            }
            p = w->prog_a[i][j];
            if (p < 0) {
                p = 0;
            }
            if (p > 0x4000) {
                p = 0x4000;
            }
            q = w->prog_b[i][j];
            if (q < 0) {
                q = 0;
            }
            if (q > 0x4000) {
                q = 0x4000;
            }
            rr = kx * fn_800A99F4(p);
            v = my * fn_800A99F4(p * 0x5000 / 0x4000);
            s->pos[i][j].x = sa * rr;
            s->pos[i][j].y = v;
            s->pos[i][j].z = ca * rr;
            g = j * 0x14E13;
            rr = (w->g_r * (f32)q) / 16384.0f;
            u = rr * fn_800A99F4(g);
            v = rr * fn_800A99F4(g + 0x4000);
            off.x = u * fn_800A99F4(g);
            off.y = v;
            off.z = u * fn_800A99F4(g + 0x4000);
            s->y[i][j] = w->g_y + (w->g_r * (f32)q) / 16384.0f;
            PSVECAdd(&c, &s->pos[i][j], &s->pos[i][j]);
            PSVECAdd(&off, &s->pos[i][j], &s->pos[i][j]);
            if (p < 0x2000) {
                al = w->g_ca[i % 3];
            } else {
                al = w->g_ca[i % 3] * (0x4000 - p) / 8192;
            }
            if (q < 0x2000) {
                s->galpha[i][j] = al;
            } else {
                s->galpha[i][j] = al * (0x4000 - q) / 8192;
            }
        }
    }
}
