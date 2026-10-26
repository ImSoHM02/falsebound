/* _epilog: clears the debug level (debug_var[11]) and releases the effect light slot 3. */
void _epilog(void)
{
    dbg_overlay_set(0);
    light_end(3);
    light_remove(3);
}
