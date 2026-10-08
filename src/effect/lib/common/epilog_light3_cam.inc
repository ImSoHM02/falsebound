/* _epilog: releases the effect light slot 3, then stops the model camera (fn_800935A8). */
void _epilog(void)
{
    fn_800A36B0(3);
    fn_800A4B94(3);
    fn_800935A8();
}
