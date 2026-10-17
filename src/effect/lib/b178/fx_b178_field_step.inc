/*
 * Steps b178's field: the fade-in progress grows to 0x4000, every sprite's phase turns by 0x125 and its size pulses
 * between 400 and 800; the field alpha (famax read signed) follows the fade-in.
 */
static void fx_b178_field_step(FxWaveCtl* ctl, B178Work* w, B178Scratch* s)
{
    int i;
    int j;

    w->fprog += w->frate;
    if (w->fprog > 0x4000) {
        w->fprog = 0x4000;
    }
    for (i = 0; i < 30; i++) {
        for (j = 0; j < 30; j++) {
            w->fphase[i][j] += 0x125;
            w->fsize[i][j] = 600.0f + 200.0f * fn_800A99F4(w->fphase[i][j]);
        }
    }
    s->falpha = (u8)((w->famax * w->fprog) / 16384);
}
