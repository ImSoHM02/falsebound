/*
 * One frame of b150's grid effect (FxGB150Work): aims at the line between the first target's attachment points 1 and
 * 2 (the yaw is what the motes use), starts every mote at the controller's two points on the first frame, places and
 * draws the 64 motes and the 24 x 16 grid, advances every progress counter by its rate and sends a restarting mote
 * from its start point along the aimed direction for the length of its own flight. A counter that passes the end
 * (0x4000) starts over while the effect runs (mode below 0xFFFF; the grid counters while fewer than two phases are done)
 * and otherwise stops there and counts as done. The effect is over when the three phases (motes, rows, grid) are:
 * mode 0x10000, `running` 0. The rows and the grid run from mode 1 on (the controller sets it).
 */
struct FxGrid24PlaceR3Work;
struct FxGrid24PlaceR3Scratch;
struct FxGrid24DrawR2Work;
struct FxGrid24DrawR2Scratch;
static void fx_grid150_motes_place(FxGridTop* host, FxGB150Work* w, FxGB150Scratch* s);
static void fx_grid150_sprites_draw(FxWaveHost230* host, FxGB150Work* w, FxGB150Scratch* s);
static void fx_grid24_place_r3(FxGridTop* top, struct FxGrid24PlaceR3Work* w, struct FxGrid24PlaceR3Scratch* s);
static void fx_grid24_draw_r2(struct FxOrbView* view3d, struct FxGrid24DrawR2Work* w, struct FxGrid24DrawR2Scratch* s);

static void fx_grid150_step(FxGridTop* top, s32 unused, FxGB150Work* w)
{
    s32 i;
    FxGB150Scratch sc;
    Vec span;
    Vec to;
    Vec from;
    Vec aim_dir;
    f32 len;
    f32 flight;
    s32 done;
    s32 phase;
    s32 flag;
    s32 rows_done;
    s32 j;
    u32 mote;

    gfx_get_ot();
    flag = phase = 0;
    PSVECSubtract(&w->bpos[1], &w->bpos[0], &sc.d);
    sc.flight = PSVECMag(&sc.d);
    from = w->bpos[0];
    to = w->bpos[1];
    PSVECSubtract(&to, &from, &aim_dir);
    len = fx_sqrtf(aim_dir.x * aim_dir.x + aim_dir.z * aim_dir.z);
    sc.rot[0] = (s32)(32768.0f * fx_atan2(len, aim_dir.y) / 3.1415927f);
    sc.rot[1] = (s32)(32768.0f * fx_atan2(aim_dir.x, aim_dir.z) / 3.1415927f);
    sc.rot[2] = 0;
    if (w->frame == 0) {
        for (mote = 0; mote < 64; mote++) {
            w->a[mote] = top->src;
            w->b[mote] = top->p2;
        }
    }
    fx_grid150_motes_place(top, w, &sc);
    fx_grid24_place_r3(top, (struct FxGrid24PlaceR3Work*)w, (struct FxGrid24PlaceR3Scratch*)&sc);
    fx_grid150_sprites_draw((FxWaveHost230*)top, w, &sc);
    fx_grid24_draw_r2((struct FxOrbView*)top, (struct FxGrid24DrawR2Work*)w, (struct FxGrid24DrawR2Scratch*)&sc);
    done = 0;
    for (i = 0; i < 64; i++) {
        if (0xFFFF <= w->mode && w->prog[i] < 0) {
            w->prog[i] = 0x4000;
        } else {
            w->prog[i] = w->prog[i] + w->mote_rate;
        }
        if (w->prog[i] >= 0x4000) {
            if (w->mode < 0xFFFF) {
                w->prog[i] -= 0x4000;
            } else {
                done++;
                w->prog[i] = 0x4000;
            }
            w->a[i] = top->src;
            w->b[i] = top->p2;
            PSVECSubtract(&w->b[i], &w->a[i], &span);
            flight = PSVECMag(&span);
            w->b[i].x = w->a[i].x + flight * math_sin(sc.rot[1]);
            w->b[i].z = w->a[i].z + flight * math_sin(sc.rot[1] + 0x4000);
        }
    }
    if (done >= 0x40) {
        phase = 1;
        flag = 1;
    }
    if (w->mode >= 1) {
        rows_done = 0;
        for (j = 0; j < 24; j++) {
            w->start[j] = w->start[j] + w->row_rate;
            if (w->start[j] >= 0x4000) {
                if (w->mode < 0xFFFF) {
                    w->start[j] -= 0x4000;
                } else {
                    w->start[j] = 0x4000;
                    rows_done++;
                }
            }
        }
        if (rows_done >= 24) {
            phase++;
        }
        done = 0;
        for (i = 0; i < 24; i++) {
            for (j = 0; j < 16; j++) {
                w->cell[i][j] = w->cell[i][j] + w->grid_rate;
                if (w->cell[i][j] >= 0x4000) {
                    if (phase < 2) {
                        w->cell[i][j] -= 0x4000;
                    } else {
                        w->cell[i][j] = 0x4000;
                        done++;
                    }
                    w->lap[i][j] = w->start[i];
                }
            }
        }
        if (done >= 0x180) {
            phase++;
        }
    }
    w->frame++;
    if (w->mode >= 1 && flag == 0) {
        top->running = 1;
    }
    if (w->frame >= 0xC8) {
        w->mode = 0xFFFF;
    }
    if (phase == 3) {
        w->mode = 0x10000;
        top->running = 0;
    }
}
