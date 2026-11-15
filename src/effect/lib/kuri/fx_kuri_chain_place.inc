/*
 * Places the points of Kuriboh's chains (z034, fn_12_21BC): fx_chain_place for FxKuriWork, where chain i starts at
 * the source again while its first ring has not started (progress 0 or less) and runs to target point i mod nb.
 * Point j of chain i lies on the line from the chain's start to its target at the fraction prog / 0x4000; the
 * widths, their growth past the end and the colour fade are those of fx_chain_place.
 */
static void fx_kuri_chain_place(FxSlfCtl* ctl, FxKuriWork* w, FxKuriScratch* s)
{
    Vec span;
    f32 full;
    s32 n;
    s32 i;
    s32 k2;
    s32 progress;
    s32 burst_prog;
    s32 j;
    s32 raw_prog;
    s32 fade;

    n = w->count;
    full = 16384.0f;
    for (i = 0; i < n; i++) {
        if (w->prog_c[i][0] <= 0) {
            w->from[i] = ctl->src;
        }
        PSVECSubtract(&w->bpos[FX_MOD(i, ctl->nb)], &w->from[i], &span);
        for (j = 0; j < 8; j++) {
            raw_prog = w->prog_c[i][j];
            progress = raw_prog;
            burst_prog = raw_prog - 0x4000;
            if (raw_prog > 0x4000) {
                progress = 0x4000;
            } else if (raw_prog <= 0) {
                progress = 0;
            }
            if (burst_prog > 0x4000) {
                burst_prog = 0x4000;
            } else if (burst_prog <= 0) {
                burst_prog = 0;
            }
            s->pts[i][j].x = w->from[i].x + (span.x * (f32)progress) / full;
            s->pts[i][j].y = w->from[i].y + (span.y * (f32)progress) / full;
            s->pts[i][j].z = w->from[i].z + (span.z * (f32)progress) / full;
            for (k2 = 0; k2 < 2; k2++) {
                if (progress < 0x4000) {
                    s->size[i][j][k2] = w->width[k2] * w->taper[j];
                } else {
                    s->size[i][j][k2] = w->width[k2] * w->taper[j] * (1.0f + (w->grow_k * (f32)burst_prog) / 16384.0f);
                }
                if (w->tick % 2 != 0) {
                    s->size[i][j][k2] *= 1.1f;
                }
            }
            fade = 0x4000 - burst_prog;
            if (burst_prog < 0x3000) {
                s->col[i][j][0] = w->col[3 + j][0];
                s->col[i][j][1] = w->col[3 + j][1];
                s->col[i][j][2] = w->col[3 + j][2];
            } else {
                s->col[i][j][0] = w->col[3 + j][0] * fade / 4096;
                s->col[i][j][1] = w->col[3 + j][1] * fade / 4096;
                s->col[i][j][2] = w->col[3 + j][2] * fade / 4096;
            }
        }
    }
}
