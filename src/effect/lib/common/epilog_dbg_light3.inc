/* _epilog: clears the debug level (debug_var[11]) and releases the effect light slot 3. */
void _epilog(void)
{
    fn_8009E1C4(0);
    light_end(3);
    fn_800A4B94(3);
}
