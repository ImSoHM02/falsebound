/*
 * Copies the effect's current draw parameters from its work area to the
 * scratch: a position, two floats, and an alpha scaled by a fade value.
 */
static void fx_copy_params(FxWaveCtl* ctl, FxCopyWork* w, FxCopyScratch* s)
{
    s->pos = w->pos;
    s->f0 = w->f0;
    s->f1 = w->f1;
    s->alpha = w->alpha * w->fade / 16384;
}
