/* _epilog: releases the effect light slot 3 (light_end drops it from the light set, fn_800A4B94 removes it). */
void _epilog(void)
{
    light_end(3);
    fn_800A4B94(3);
}
