/* _epilog of b007: releases the effect light slots 3 and 4, then clears the debug level. */
void _epilog(void)
{
    light_end(3);
    fn_800A4B94(3);
    light_end(4);
    fn_800A4B94(4);
    dbg_overlay_set(0);
}
