/* _epilog of b007: releases the effect light slots 3 and 4, then clears the debug level. */
void _epilog(void)
{
    fn_800A36B0(3);
    fn_800A4B94(3);
    fn_800A36B0(4);
    fn_800A4B94(4);
    fn_8009E1C4(0);
}
