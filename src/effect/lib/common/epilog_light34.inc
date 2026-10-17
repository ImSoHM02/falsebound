/* _epilog: releases the effect light slots 3 and 4. */
void _epilog(void)
{
    light_end(3);
    fn_800A4B94(3);
    light_end(4);
    fn_800A4B94(4);
}
