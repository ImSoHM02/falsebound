/* _epilog: releases the effect light slot 3 (light_end drops it from the light set, light_remove removes it). */
void _epilog(void)
{
    light_end(3);
    light_remove(3);
}
