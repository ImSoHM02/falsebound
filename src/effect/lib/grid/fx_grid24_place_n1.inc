/* Retargeted from fx_grid24_place (same code at other offsets and constants). */
/*
 * Places the points of the 24 x 16 grid effect. Each of the 24 rows has a
 * ring position (an ellipse of semi-axes `k` and `m`, scaled by the sine of the
 * row's progress) and each of its 16 points a position on a sphere shell round
 * the centre, scaled by the point's progress. Progress counters that are
 * negative restart from the row's counter. The sine table is fn_800A99F4 (the
 * angle runs 0x10000 to a turn; + 0x4000 gives the cosine).
 */
#define FX_ABS(x) ((x) >= 0.0f ? (x) : -(x))

typedef struct FxGridWork_fxgrid24placen1 {
    /* 0x000 */ u8 pad0[0x15CC];
    /* 0x15CC */ s32 row_prog[24];
    /* 0x162C */ u8 pad162C[0x4];
    /* 0x1630 */ f32 row_k;
    /* 0x1634 */ f32 row_m;
    /* 0x1638 */ f32 row_y;
    /* 0x163C */ f32 row_dy;
    /* 0x1640 */ u8 pad1640[0x3];
    /* 0x1643 */ u8 row_alpha;
    /* 0x1644 */ s32 prog_a[24][16];
    /* 0x1C44 */ s32 prog_b[24][16];
    /* 0x2244 */ u8 pad2244[0x4];
    /* 0x2248 */ f32 g_r;
    /* 0x224C */ f32 g_y;
    /* 0x2250 */ u8 pad2250[0x3];
    /* 0x2253 */ u8 g_alpha;
} FxGridWork_fxgrid24placen1;

typedef struct FxGridScratch_fxgrid24placen1 {
    /* 0x000 */ u8 pad0[0x1E10];
    /* 0x1E10 */ Vec row_pos[24];
    /* 0x1F30 */ f32 row_y[24];
    /* 0x1F90 */ u8 row_alpha[24];
    /* 0x1FA8 */ Vec pos[24][16];
    /* 0x31A8 */ f32 y[24][16];
    /* 0x37A8 */ u8 alpha[24][16];
} FxGridScratch_fxgrid24placen1;

static void fx_grid24_place_n1(FxGridTop* top, FxGridWork_fxgrid24placen1* w, FxGridScratch_fxgrid24placen1* s)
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
    s32 i;
    s32 j;
    s32 a;
    s32 b;
    s32 g;
    s32 t;
    s32 p;
    s32 q;
    s32 al;

    c = top->center;
    a = 0;
    b = 0;
    k = 0.5f * w->row_k;
    m = w->row_m;
    for (i = 0; i < 24; i++) {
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
        s->row_pos[i].x = sa * rr;
        s->row_pos[i].y = my * fn_800A99F4(t * 0x5000 / 0x4000);
        s->row_pos[i].z = ca * rr;
        s->row_y[i] = w->row_y - (w->row_dy * (f32)t) / 16384.0f;
        PSVECAdd(&c, &s->row_pos[i], &s->row_pos[i]);
        if (t < 0x3000) {
            s->row_alpha[i] = w->row_alpha;
        } else {
            s->row_alpha[i] = w->row_alpha * (0x4000 - t) / 4096;
        }
        g = 0;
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
            s->pos[i][j].x = sa * rr;
            s->pos[i][j].y = my * fn_800A99F4(p * 0x5000 / 0x4000);
            s->pos[i][j].z = ca * rr;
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
            g += 0x14E13;
        }
        a += 0x14E13;
        b += 0x7865;
    }
}
