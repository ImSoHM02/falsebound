/* _epilog: releases the effect light slot 3 (fn_800A36B0 drops it from the light set, fn_800A4B94 removes it). */
void _epilog(void)
{
    fn_800A36B0(3);
    fn_800A4B94(3);
}
