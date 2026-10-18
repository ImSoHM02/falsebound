/* _epilog: clears the debug level (debug_var[11]). */
void _epilog(void)
{
    dbg_overlay_set(0);
}
