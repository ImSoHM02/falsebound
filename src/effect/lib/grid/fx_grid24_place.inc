/*
 * Places the points of the 24 x 16 grid effect. Each of the 24 rows has a
 * ring position (an ellipse of semi-axes `k` and `m`, scaled by the sine of the
 * row's progress) and each of its 16 points a position on a sphere shell round
 * the centre, scaled by the point's progress. Progress counters that are
 * negative restart from the row's counter. The sine table is fn_800A99F4 (the
 * angle runs 0x10000 to a turn; + 0x4000 gives the cosine).
 * Match notes: the row and point angles are products of the loop index (`a`, `b`, `g` are set from `i` / `j`, which makes
 * them strength-reduced induction variables in the order the original has), and each position's y product goes through a
 * float temp before the three stores.
 */
#define FX_ABS(x) ((x) >= 0.0f ? (x) : -(x))

static void fx_grid24_place(FxGridTop* top, FxGridWork* w, FxGridScratch* s)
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

    c = top->center;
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
            s->row_alpha[i] = w->row_alpha;
        } else {
            s->row_alpha[i] = w->row_alpha * (0x4000 - t) / 4096;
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
                al = w->g_alpha;
            } else {
                al = w->g_alpha * (0x4000 - p) / 8192;
            }
            if (q < 0x2000) {
                s->alpha[i][j] = al;
            } else {
                s->alpha[i][j] = al * (0x4000 - q) / 8192;
            }
        }
    }
}
