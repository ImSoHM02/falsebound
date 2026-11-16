/*
 * Places the 256 motes of the b015 family's whirl: mote i has the progress prog[i] (a negative one restarts at
 * the host source), its lap count lap[i] seeds three angles that advance by fixed steps per mote, the point is a
 * wobbling spiral (radius spiral_r * sin(time left), height from two sines), the glow size is glow_size + glow_amp *
 * sin(time left) + 0.2 * glow_amp * sin(angle), the alpha rises over the first half of the progress and a flag says
 * that the mote is alive.
 */
static void fx_motes256b_place(FxMotes256bHost* host, FxMotes256bWork* w, FxMotes256bScratch* s)
{
    f32 glow_amp = w->glow_amp;
    f32 spiral_r = w->spiral_r;
    s32 remain;
    s32 lap;
    f32 radius;
    f32 glow_size = w->glow_size;
    f32 wobble_amp = 0.2f * glow_amp;
    s32 i;
    s32 turn_base = w->spin_rate * w->tick;
    s32 turn;
    s32 progress;
    s32 tilt;
    s32 bob_angle;
    f32 lift;
    f32 flat;
    f32 z_shift;
    f32 bob;

    for (i = 0; i < 256; i++) {
        lap = w->lap[i];
        turn = i * 0x3850 + lap * 0x3586 + turn_base;
        tilt = i * 0xA235 + lap * 0x1503;
        if (w->prog[i] < 0) {
            w->start[i] = host->src;
        }
        progress = w->prog[i];
        bob_angle = (progress * 0x6000) / 16384 + 0x2000;
        if (progress >= 0 && progress < 0x4000) {
            s->live[i] = 1;
        } else {
            s->live[i] = 0;
        }
        if (progress <= 0) {
            progress = 0;
        } else if (progress >= 0x4000) {
            progress = 0x4000;
        }
        if (progress <= 0x2000) {
            w->alpha[i] = (w->amax * progress) / 8192;
        } else {
            w->alpha[i] = w->amax;
        }
        remain = 0x4000 - progress;
        radius = spiral_r * math_sin(remain);
        lift = radius * math_sin(tilt + 0x4000);
        flat = radius * math_sin(tilt);
        z_shift = w->rise_amp * math_sin(remain + 0x4000);
        bob = w->bob_amp * math_sin(bob_angle);
        s->size[i] = glow_size + glow_amp * math_sin(remain) + wobble_amp * math_sin(turn);
        s->pts[i].x = flat * math_sin(turn);
        s->pts[i].y = lift + bob;
        s->pts[i].z = z_shift + flat * math_sin(turn + 0x4000);
    }
}
