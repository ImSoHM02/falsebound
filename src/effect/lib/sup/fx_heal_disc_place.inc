/*
 * Places the disc of the healing aura (z273, fn_46_1468): five rings of 33 points on the ground round the target, radius
 * `radius + (j - 2) * step` scaled by the sine of the grow counter (clamped to 0..0x4000), and the alpha values of the
 * disc's two colours at the current alpha level (as fx_sup_disc_place with twice the points).
 */
static void fx_heal_disc_place(FxSupCtl* ctl, FxHealWork* w, FxHealScratch* s)
{
    Vec pt;
    f32 ring_r;
    f32 ring_y;
    s32 grow_c;
    s32 j;
    s32 n;
    s32 k;
    s32 angle;
    u8 alpha0;
    u8 alpha1;

    alpha0 = w->dc0[3] * w->level / 16384;
    alpha1 = w->dc1[3] * w->level / 16384;
    grow_c = w->grow;
    if (grow_c <= 0) {
        grow_c = 0;
    } else if (grow_c > 0x4000) {
        grow_c = 0x4000;
    }
    ring_y = 0.0f;
    for (j = 0, n = -2; j <= 4; j++, n++) {
        ring_r = (w->radius + (f32)n * w->step) * math_sin(grow_c);
        for (k = 0; k <= 32; k++) {
            angle = (k * 0x10000) / 32;
            pt.x = ring_r * math_sin(angle);
            pt.y = ring_y;
            pt.z = ring_r * math_sin(angle + 0x4000);
            s->disc[j][k] = pt;
        }
    }
    s->da[0] = alpha0;
    s->da[1] = alpha1;
}
