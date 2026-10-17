/* _epilog: sets the debug level to 1 and releases the effect light slots 3 and 4. */
void _epilog(void)
{
    fn_8009E1C4(1);
    light_end(3);
    fn_800A4B94(3);
    light_end(4);
    fn_800A4B94(4);
}
