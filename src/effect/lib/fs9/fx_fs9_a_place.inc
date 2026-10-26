/*
 * Places z009's set A: row i starts at the point i / 12 of the way along the attacker's line p0 -> p1. A flame that
 * (re)starts takes that point and a flight vector: 1.5 times its distance to the targets' centre, in the flame's
 * direction a_angle (turned half round when p0.z >= 0), at the height of the centre above it. Each frame it is at
 * start + vector * progress / 16384, drifting on a small sphere of radius a_wob0 + a_wob1 * progress / 16384; size
 * a_size0 + a_size1 * progress / 16384; alpha a_col[3] less a half of it over the rows, fading over the second half
 * of the progress.
 */
static void fx_fs9_a_place(void* unused, FxFs9Work* w, FxFs9Scratch* s)
{
    Vec d;
    Vec e;
    Vec base;
    Vec off;
    s32 j;
    s32 i;
    s32 c1 = 0x5863;
    s32 c2 = 0x2356;
    s32 q;
    s32 a;
    f32 r;
    f32 y;
    f32 h;
    f32 len;

    PSVECSubtract(&w->p1, &w->p0, &d);
    PSVECMag(&d);
    for (i = 0; i < 12; i++) {
        base.x = (d.x * (f32)i) / 12.0f;
        base.y = (d.y * (f32)i) / 12.0f;
        base.z = (d.z * (f32)i) / 12.0f;
        PSVECAdd(&w->p0, &base, &base);
        for (j = 0; j < 20; j++) {
            q = w->a_prog[i][j];
            if (q <= 0) {
                q = 0;
                w->a_live[i][j] = 0;
            } else if (q > 0x4000) {
                q = 0x4000;
            }
            if (w->a_live[i][j] == 0) {
                w->a_start[i][j] = base;
                PSVECSubtract(&w->centre, &w->a_start[i][j], &e);
                len = PSVECMag(&e);
                len *= 1.5f;
                a = w->a_angle[i][j];
                if (0.0f <= w->p0.z) {
                    a += 0x8000;
                }
                w->a_dir[i][j].x = len * math_sin(a + 0x4000);
                w->a_dir[i][j].y = e.y;
                w->a_dir[i][j].z = len * math_sin(a);
                w->a_live[i][j] = 1;
            }
            e = w->a_dir[i][j];
            off.x = (e.x * (f32)q) / 16384.0f;
            off.y = (e.y * (f32)q) / 16384.0f;
            off.z = (e.z * (f32)q) / 16384.0f;
            PSVECAdd(&off, &w->a_start[i][j], &s->a_pos[i][j]);
            r = w->a_wob0 + (w->a_wob1 * (f32)q) / 16384.0f;
            y = r * math_sin(c1 + 0x4000);
            h = r * math_sin(c1);
            off.x = h * math_sin(c2);
            off.y = y;
            off.z = h * math_sin(c2 + 0x4000);
            PSVECAdd(&off, &s->a_pos[i][j], &s->a_pos[i][j]);
            s->a_size[i][j] = w->a_size0 + (w->a_size1 * (f32)q) / 16384.0f;
            if (q < 0x2000) {
                s->a_alpha[i][j] = w->a_col[3] - ((w->a_col[3] / 2) * i) / 12;
            } else {
                s->a_alpha[i][j] = ((0x4000 - q) * (w->a_col[3] - ((w->a_col[3] / 2) * i) / 12)) / 8192;
            }
            c1 += 0x2358;
            c2 += 0x5358;
        }
    }
}
