/* _epilog: releases the effect light slots 3 and 4. */
void _epilog(void)
{
    light_end(3);
    light_remove(3);
    light_end(4);
    light_remove(4);
}
