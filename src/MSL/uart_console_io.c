// Adapted from doldecomp/melee src/MSL/uart_console_io.c @ 3a2a8c0
#include <Runtime/platform.h>

#include "console_io.h"

s32 InitializeUART(u32);
int WriteUARTN(const void*, u32);
int __TRK_write_console(__file_handle, u8* buf, size_t* n, __idle_proc f);

// In this revision the read and close hooks live in MetroTRK/mslsupp.c.
static bool initialized;

int __write_console(__file_handle handle, u8* buf, size_t* n,
                    __idle_proc idle_proc)
{
    s32 uart_status = 0;

    if (!initialized) {
        uart_status = InitializeUART(0xE100);
        if (uart_status == 0) {
            initialized = true;
        }
    }
    if (uart_status != 0) {
        return 1;
    }
    if (WriteUARTN(buf, *n)) {
        *n = 0;
        return 1;
    }
    __TRK_write_console(handle, buf, n, idle_proc);
    return 0;
}
