/* _epilog: sets the debug level to 1 and releases the effect light slots 3 and 4. */
void _epilog(void)
{
    dbg_overlay_set(1);
    light_end(3);
    light_remove(3);
    light_end(4);
    light_remove(4);
}
