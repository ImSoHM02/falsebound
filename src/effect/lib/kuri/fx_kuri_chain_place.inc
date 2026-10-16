/*
 * Places the points of Kuriboh's chains (z034, fn_12_21BC): fx_chain_place for FxKuriWork, where chain i starts at
 * the source again while its first ring has not started (progress 0 or less) and runs to target point i mod nb.
 * Point j of chain i lies on the line from the chain's start to its target at the fraction prog / 0x4000; the
 * widths, their growth past the end and the colour fade are those of fx_chain_place.
 */
static void fx_kuri_chain_place(FxSlfCtl* ctl, FxKuriWork* w, FxKuriScratch* s)
{
    Vec d;
    f32 k;
    s32 n;
    s32 i;
    s32 k2;
    s32 p;
    s32 u;
    s32 j;
    s32 t;
    s32 m;

    n = w->count;
    k = 16384.0f;
    for (i = 0; i < n; i++) {
        if (w->prog_c[i][0] <= 0) {
            w->from[i] = ctl->src;
        }
        PSVECSubtract(&w->bpos[FX_MOD(i, ctl->nb)], &w->from[i], &d);
        for (j = 0; j < 8; j++) {
            t = w->prog_c[i][j];
            p = t;
            u = t - 0x4000;
            if (t > 0x4000) {
                p = 0x4000;
            } else if (t <= 0) {
                p = 0;
            }
            if (u > 0x4000) {
                u = 0x4000;
            } else if (u <= 0) {
                u = 0;
            }
            s->pts[i][j].x = w->from[i].x + (d.x * (f32)p) / k;
            s->pts[i][j].y = w->from[i].y + (d.y * (f32)p) / k;
            s->pts[i][j].z = w->from[i].z + (d.z * (f32)p) / k;
            for (k2 = 0; k2 < 2; k2++) {
                if (p < 0x4000) {
                    s->size[i][j][k2] = w->width[k2] * w->taper[j];
                } else {
                    s->size[i][j][k2] = w->width[k2] * w->taper[j] * (1.0f + (w->grow_k * (f32)u) / 16384.0f);
                }
                if (w->tick % 2 != 0) {
                    s->size[i][j][k2] = 1.1f * s->size[i][j][k2];
                }
            }
            m = 0x4000 - u;
            if (u < 0x3000) {
                s->col[i][j][0] = w->col[3 + j][0];
                s->col[i][j][1] = w->col[3 + j][1];
                s->col[i][j][2] = w->col[3 + j][2];
            } else {
                s->col[i][j][0] = w->col[3 + j][0] * m / 4096;
                s->col[i][j][1] = w->col[3 + j][1] * m / 4096;
                s->col[i][j][2] = w->col[3 + j][2] * m / 4096;
            }
        }
    }
}
