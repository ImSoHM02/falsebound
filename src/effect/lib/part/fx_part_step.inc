/*
 * One frame of the particle swarm: places and draws the 256 particles, advances the progress of every
 * particle by `base + rate * tick` (a particle that has not started, below 0, jumps to the end at once in
 * the stop mode) and counts the tick.
 */
static void fx_part_step(FxWaveHost230* host, s32 unused, FxPartWork* w)
{
    FxPartScratch sc;
    s32 i;

    fx_part_place(host, w, &sc);
    fx_part_draw(host, w, &sc);
    for (i = 0; i < 128; i++) {
        if (w->mode >= 0xFFFF && w->prog[i * 2] < 0) {
            w->prog[i * 2] = 0x4000;
        } else {
            w->prog[i * 2] = w->base + (w->tick * w->rate + w->prog[i * 2]);
        }
        if (w->mode >= 0xFFFF && w->prog[i * 2 + 1] < 0) {
            w->prog[i * 2 + 1] = 0x4000;
        } else {
            w->prog[i * 2 + 1] = w->base + (w->tick * w->rate + w->prog[i * 2 + 1]);
        }
    }
    w->tick++;
}
