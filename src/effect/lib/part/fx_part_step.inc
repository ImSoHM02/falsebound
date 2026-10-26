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
    for (i = 0; i < 256; i++) {
        if (0xFFFF <= w->mode && w->prog[i] < 0) {
            w->prog[i] = 0x4000;
        } else {
            w->prog[i] += w->base + w->tick * w->rate;
        }
    }
    w->tick++;
}
