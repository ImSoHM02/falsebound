// Adapted from doldecomp/melee src/MSL/abort_exit.c @ 3a2a8c0
#include <Runtime/platform.h>

#include <dolphin/os/init/__ppc_eabi_init.h>

void __destroy_global_chain(void);
extern void (*_dtors[])(void);

int raise(int sig);

// The bss/sbss objects are emitted in reverse order of definition.
static void (*__atexit_funcs[64])(void);

void (*__console_exit)(void);
void (*__stdio_exit)(void);
static int __atexit_curr_func;
static int __aborting;

// The functions are defined in descending address order (docs/matching-notes.md, "Descending address order").
void abort(void)
{
    raise(1);
    __aborting = 1;

    while (__atexit_curr_func > 0) {
        __atexit_funcs[--__atexit_curr_func]();
    }

    if (__console_exit != NULL) {
        __console_exit();
        __console_exit = NULL;
    }

    _ExitProcess();
}

void exit(int code)
{
    void (**dtor)(void);

    if (__aborting == 0) {
        __destroy_global_chain();
        dtor = _dtors;
        while (*dtor != NULL) {
            (*dtor)();
            dtor++;
        }
        if (__stdio_exit != NULL) {
            __stdio_exit();
            __stdio_exit = NULL;
        }
    }

    while (__atexit_curr_func > 0) {
        __atexit_funcs[--__atexit_curr_func]();
    }

    if (__console_exit != NULL) {
        __console_exit();
        __console_exit = NULL;
    }

    _ExitProcess();
}
