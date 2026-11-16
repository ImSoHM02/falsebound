/*
 * Places the points of the 24 x 16 grid effect. Each of the 24 rows has a
 * ring position (an ellipse of semi-axes `half_k` and `rise_k`, scaled by the sine of the
 * row's progress) and each of its 16 points a position on a sphere shell round
 * the centre, scaled by the point's progress. Progress counters that are
 * negative restart from the row's counter. The sine table is math_sin (the
 * angle runs 0x10000 to a turn; + 0x4000 gives the cosine).
 * The row and point angles are products of the loop index (`dir_angle`, `shape_angle`, `spread_angle` are set from `i` / `j`), and each
 * position's y product goes through a float temp before the three stores.
 */
#define FX_ABS(x) ((x) >= 0.0f ? (x) : -(x))

static void fx_grid24_place(FxGridTop* top, FxGridWork* w, FxGridScratch* s)
{
    Vec origin;
    Vec offset;
    f32 half_k;
    f32 rise_k;
    f32 reach;
    f32 rise_max;
    f32 sin_dir;
    f32 cos_dir;
    f32 radius;
    f32 flat;
    f32 lift;
    s32 progress;
    s32 j;
    s32 i;
    s32 dir_angle;
    s32 shape_angle;
    s32 spread_angle;
    s32 row_progress;
    s32 spread_prog;
    s32 base_alpha;

    origin = top->center;
    half_k = 0.5f * w->row_k;
    rise_k = w->row_m;
    for (i = 0; i < 24; i++) {
        dir_angle = i * 0x14E13;
        shape_angle = i * 0x7865;
        sin_dir = math_sin(dir_angle);
        cos_dir = math_sin(dir_angle + 0x4000);
        reach = half_k + FX_ABS(half_k * math_sin(shape_angle));
        rise_max = FX_ABS(rise_k * math_sin(shape_angle + 0x4000));
        row_progress = w->row_prog[i];
        if (row_progress < 0) {
            row_progress = 0;
        }
        if (row_progress > 0x4000) {
            row_progress = 0x4000;
        }
        radius = reach * math_sin(row_progress);
        lift = rise_max * math_sin(row_progress * 0x5000 / 0x4000);
        s->row_pos[i].x = sin_dir * radius;
        s->row_pos[i].y = lift;
        s->row_pos[i].z = cos_dir * radius;
        s->row_y[i] = w->row_y - (w->row_dy * (f32)row_progress) / 16384.0f;
        PSVECAdd(&origin, &s->row_pos[i], &s->row_pos[i]);
        if (row_progress < 0x3000) {
            s->row_alpha[i] = w->row_alpha;
        } else {
            s->row_alpha[i] = w->row_alpha * (0x4000 - row_progress) / 4096;
        }
        for (j = 0; j < 16; j++) {
            if (w->prog_b[i][j] < 0) {
                w->prog_a[i][j] = w->row_prog[i];
            }
            progress = w->prog_a[i][j];
            if (progress < 0) {
                progress = 0;
            }
            if (progress > 0x4000) {
                progress = 0x4000;
            }
            spread_prog = w->prog_b[i][j];
            if (spread_prog < 0) {
                spread_prog = 0;
            }
            if (spread_prog > 0x4000) {
                spread_prog = 0x4000;
            }
            radius = reach * math_sin(progress);
            lift = rise_max * math_sin(progress * 0x5000 / 0x4000);
            s->pos[i][j].x = sin_dir * radius;
            s->pos[i][j].y = lift;
            s->pos[i][j].z = cos_dir * radius;
            spread_angle = j * 0x14E13;
            radius = (w->g_r * (f32)spread_prog) / 16384.0f;
            flat = radius * math_sin(spread_angle);
            lift = radius * math_sin(spread_angle + 0x4000);
            offset.x = flat * math_sin(spread_angle);
            offset.y = lift;
            offset.z = flat * math_sin(spread_angle + 0x4000);
            s->y[i][j] = w->g_y + (w->g_r * (f32)spread_prog) / 16384.0f;
            PSVECAdd(&origin, &s->pos[i][j], &s->pos[i][j]);
            PSVECAdd(&offset, &s->pos[i][j], &s->pos[i][j]);
            if (progress < 0x2000) {
                base_alpha = w->g_alpha;
            } else {
                base_alpha = w->g_alpha * (0x4000 - progress) / 8192;
            }
            if (spread_prog < 0x2000) {
                s->alpha[i][j] = base_alpha;
            } else {
                s->alpha[i][j] = base_alpha * (0x4000 - spread_prog) / 8192;
            }
        }
    }
}
