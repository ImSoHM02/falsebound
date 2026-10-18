/* _epilog: clears the debug level and releases the effect light slots 3 and 4. */
void _epilog(void)
{
    dbg_overlay_set(0);
    light_end(3);
    fn_800A4B94(3);
    light_end(4);
    fn_800A4B94(4);
}
