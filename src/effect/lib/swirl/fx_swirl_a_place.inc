/*
 * Places the two rings of 48 points of the swirl (ring A): ring 1 lies higher by span * phase / 16384; the
 * point k of a ring is at the radius sin(progress[k]) * (ka1 + |ka0 * sin(wobble_ang)|) round the axis, with
 * its glow size ka3 + |ka2 * sin(angle)|; the angles advance by fixed steps per point (wobble_ang keeps counting over the
 * second ring).
 */
static void fx_swirl_a_place(void* unused, FxSwirlWork* w, FxSwirlScratch* s)
{
    s32 j;
    s32 angle;
    s32 k;
    s32 wobble_ang;
    s32 progress;
    f32 ring_y;
    f64 wobble;
    f32 radius;

    wobble_ang = 0x423;
    for (j = 0; j < 2; j++) {
        if (j == 0) {
            ring_y = s->base_y;
        } else {
            ring_y = s->base_y + (s->span_y * (f32)w->phase) / 16384.0f;
        }
        for (k = 0; k < 48; k++, wobble_ang += 0x1853) {
            progress = w->progA[k];
            if (progress > 0x4000) {
                progress = 0x4000;
            } else if (progress < 0) {
                progress = 0;
            }
            angle = j * 0x7538 + k * 0x6983;
            wobble = __fabs(w->ka[2] * math_sin(angle));
            s->sizeA[j][k] = w->ka[3] + (f32)wobble;
            wobble = __fabs(w->ka[0] * math_sin(wobble_ang));
            radius = math_sin(progress);
            radius = radius * (w->ka[1] + (f32)wobble);
            s->ringA[j][k].x = radius * math_sin(angle);
            s->ringA[j][k].y = ring_y;
            s->ringA[j][k].z = radius * math_sin(angle + 0x4000);
        }
    }
}
