/*
 * Places z094's 64 two-layer motes: fx_kuri_motes_place for FxVkWork (z axis of the second point at turn_seed - 0x358
 * where Kuriboh has turn + 0x8358). From fx_motes128b_place without the origin (the
 * draws use the current target's matrix), plus a second point per mote at 1.2 times the first's radius on angles
 * 0x4358 further (layer 2). Layer 1's alpha fades from 0x2200 as in fx_motes128b_place, layer 2's is full up to
 * 0x3000 and fades over the last quarter.
 */
static void fx_vk_motes_place(FxSlfCtl* unused, FxVkWork* w, FxVkScratch* s)
{
    f32 out_k = 1.2f;
    f32 pt_xz2;
    s32 i;
    s32 progress;
    s32 fade_left;
    s32 elev_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 size_seed = 0x5423;
    f32 radius;
    f32 pt_y;
    f32 pt_xz;
    f32 grow;

    for (i = 0; i < 64; i++) {
        progress = w->prog3[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress <= 0) {
            progress = 0;
        }
        radius = w->r3 * math_sin(progress);
        pt_y = radius * math_sin(elev_seed + 0x4000);
        pt_xz = radius * math_sin(elev_seed);
        grow = w->size_wobble3 * math_sin(size_seed);
        grow = w->size_swing3 + grow;
        radius = math_sin(progress);
        radius = radius * grow;
        s->mote_size[i] = w->size3 + radius;
        pt_xz2 = out_k * pt_xz;
        s->mote[i].x = pt_xz * math_sin(turn_seed);
        s->mote[i].y = pt_y;
        s->mote[i].z = pt_xz * math_sin(turn_seed + 0x4000);
        s->mote2[i].x = pt_xz2 * math_sin(turn_seed + 0x4358);
        s->mote2[i].y = out_k * pt_y;
        s->mote2[i].z = pt_xz2 * math_sin(turn_seed - 0x358);
        if (progress < 0x2200) {
            s->mote_a1[i] = w->col3[3];
        } else {
            fade_left = 0x3200 - progress;
            if (fade_left < 0) {
                fade_left = 0;
            }
            s->mote_a1[i] = (w->col3[3] * fade_left) / 3584;
        }
        if (progress < 0x3000) {
            s->mote_a2[i] = w->col3[7];
        } else {
            s->mote_a2[i] = (w->col3[7] * (0x4000 - progress)) / 4096;
        }
        size_seed += 0x5853;
        elev_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
