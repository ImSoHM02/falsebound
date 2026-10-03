// Adapted from doldecomp/melee src/MSL/misc_io.c @ 3a2a8c0
extern void (*__stdio_exit)(void);
extern void __close_all(void);

void __stdio_atexit(void);

void __stdio_atexit(void)
{
    __stdio_exit = __close_all;
}
