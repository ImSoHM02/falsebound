/*
 * Places the points of the 24 x 16 grid of the mote grid (z039): fx_grid24_place without the host's centre (the rows and
 * points stay around the origin). Each of the 24 rows has a ring position (an ellipse of semi-axes `row_reach` and `row_rise`, scaled
 * by the sine of the row's progress) and each of its 16 points a position on a sphere shell round it, scaled by the
 * point's progress. Progress counters that are negative restart from the row's counter.
 */
#define FX_ABS(x) ((x) >= 0.0f ? (x) : -(x))

static void fx_grid2_place(void* unused, FxGrid2Work* w, FxGrid2Scratch* s)
{
    Vec off;
    f32 reach;
    f32 rise;
    f32 row_reach;
    f32 row_rise;
    f32 sin_a;
    f32 cos_a;
    f32 radius;
    f32 pt_xz;
    f32 pt_y;
    s32 p;
    s32 j;
    s32 i;
    s32 row_turn;
    s32 row_seed;
    s32 cell_turn;
    s32 row_t;
    s32 cell_prog;
    s32 row_a;

    reach = 0.5f * w->row_k;
    rise = w->row_m;
    for (i = 0; i < 24; i++) {
        row_turn = i * 0x14E13;
        row_seed = i * 0x7865;
        sin_a = math_sin(row_turn);
        cos_a = math_sin(row_turn + 0x4000);
        row_reach = reach + FX_ABS(reach * math_sin(row_seed));
        row_rise = FX_ABS(rise * math_sin(row_seed + 0x4000));
        row_t = w->row_prog[i];
        if (row_t < 0) {
            row_t = 0;
        }
        if (row_t > 0x4000) {
            row_t = 0x4000;
        }
        radius = row_reach * math_sin(row_t);
        pt_y = row_rise * math_sin(row_t * 0x5000 / 0x4000);
        s->row_pos[i].x = sin_a * radius;
        s->row_pos[i].y = pt_y;
        s->row_pos[i].z = cos_a * radius;
        s->row_y[i] = w->row_y - (w->row_dy * (f32)row_t) / 16384.0f;
        if (row_t < 0x3000) {
            s->row_alpha[i] = w->row_alpha;
        } else {
            s->row_alpha[i] = w->row_alpha * (0x4000 - row_t) / 4096;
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
            cell_prog = w->prog_b[i][j];
            if (cell_prog < 0) {
                cell_prog = 0;
            }
            if (cell_prog > 0x4000) {
                cell_prog = 0x4000;
            }
            radius = row_reach * math_sin(p);
            pt_y = row_rise * math_sin(p * 0x5000 / 0x4000);
            s->pos[i][j].x = sin_a * radius;
            s->pos[i][j].y = pt_y;
            s->pos[i][j].z = cos_a * radius;
            cell_turn = j * 0x14E13;
            radius = (w->g_r * (f32)cell_prog) / 16384.0f;
            pt_xz = radius * math_sin(cell_turn);
            pt_y = radius * math_sin(cell_turn + 0x4000);
            off.x = pt_xz * math_sin(cell_turn);
            off.y = pt_y;
            off.z = pt_xz * math_sin(cell_turn + 0x4000);
            s->y[i][j] = w->g_y + (w->g_r * (f32)cell_prog) / 16384.0f;
            PSVECAdd(&off, &s->pos[i][j], &s->pos[i][j]);
            if (p < 0x2000) {
                row_a = w->g_alpha;
            } else {
                row_a = w->g_alpha * (0x4000 - p) / 8192;
            }
            if (cell_prog < 0x2000) {
                s->alpha[i][j] = row_a;
            } else {
                s->alpha[i][j] = row_a * (0x4000 - cell_prog) / 8192;
            }
        }
    }
}
