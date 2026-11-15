/*
 * Places the points of the chain effect: point j of chain i lies on the line from the chain's start point to the
 * end point at the fraction prog / 0x4000 (progress clamped to 0..0x4000). The two ribbon widths of a point are
 * the base width times the point's taper; once the point has reached the end (progress above 0x4000) the width
 * grows by `grow` per 0x4000 of the excess, and on odd frames it is multiplied by 1.1. The colour is the point's
 * table colour, faded to black over the last quarter of the excess (from 0x3000 on).
 */
static void fx_chain_place(void* unused, FxChainWork* w, FxChainScratch* s)
{
    Vec path;
    f32 k;
    s32 n;
    s32 i;
    s32 layer;
    s32 progress;
    s32 grow_prog;
    s32 j;
    s32 raw_prog;
    s32 fade_left;

    n = w->count;
    k = 16384.0f;
    for (i = 0; i < n; i++) {
        PSVECSubtract(&w->to, &w->from[i], &path);
        for (j = 0; j < 16; j++) {
            raw_prog = w->prog[i][j];
            progress = raw_prog;
            grow_prog = raw_prog - 0x4000;
            if (raw_prog > 0x4000) {
                progress = 0x4000;
            } else if (raw_prog <= 0) {
                progress = 0;
            }
            if (grow_prog > 0x4000) {
                grow_prog = 0x4000;
            } else if (grow_prog <= 0) {
                grow_prog = 0;
            }
            s->pts[i][j].x = w->from[i].x + (path.x * (f32)progress) / k;
            s->pts[i][j].y = w->from[i].y + (path.y * (f32)progress) / k;
            s->pts[i][j].z = w->from[i].z + (path.z * (f32)progress) / k;
            for (layer = 0; layer < 2; layer++) {
                if (progress < 0x4000) {
                    s->size[i][j][layer] = w->width[layer] * w->taper[j];
                } else {
                    s->size[i][j][layer] = w->width[layer] * w->taper[j] * (1.0f + (w->grow * (f32)grow_prog) / 16384.0f);
                }
                if (w->step % 2 != 0) {
                    s->size[i][j][layer] *= 1.1f;
                }
            }
            fade_left = 0x4000 - grow_prog;
            if (grow_prog < 0x3000) {
                s->col[i][j][0] = w->col[j][0];
                s->col[i][j][1] = w->col[j][1];
                s->col[i][j][2] = w->col[j][2];
            } else {
                s->col[i][j][0] = w->col[j][0] * fade_left / 4096;
                s->col[i][j][1] = w->col[j][1] * fade_left / 4096;
                s->col[i][j][2] = w->col[j][2] * fade_left / 4096;
            }
        }
    }
}
