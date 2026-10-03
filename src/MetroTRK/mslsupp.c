// MetroTRK's MSL console hooks (stdin/stdout/stderr go over the TRK file
// support). Provisional file name; written for this game, not adapted from
// doldecomp/melee.
#include <stdio.h>

#include "msghndlr.h"
#include "msgcmd.h"
#include "target_options.h"
#include "targsupp.h"

// -inline deferred emits functions in reverse source order.
int __read_console(__file_handle handle, u8* buffer, size_t* count,
                   __idle_proc idle_proc)
{
    size_t n;
    unsigned long ioresult;
    u8 result;

    if (GetUseSerialIO() == 0) {
        return __io_error;
    }

    if (GetTRKConnected() == 0) {
        return __io_error;
    }

    n = *count;
    ioresult = TRKAccessFile(kDSReadFile, 0, &n, buffer);
    result = ioresult;
    *count = n;

    switch (result) {
    case kDSIONoError:
        return __no_io_error;
    case kDSIOEOF:
        return __io_EOF;
    case kDSIOError:
    default:
        return __io_error;
    }
}

int __TRK_write_console(__file_handle handle, u8* buffer, size_t* count,
                        __idle_proc idle_proc)
{
    size_t n;
    unsigned long ioresult;
    u8 result;

    if (GetUseSerialIO() == 0) {
        return __io_error;
    }

    if (GetTRKConnected() == 0) {
        return __io_error;
    }

    n = *count;
    ioresult = TRKAccessFile(kDSWriteFile, 1, &n, buffer);
    result = ioresult;
    *count = n;

    switch (result) {
    case kDSIONoError:
        return __no_io_error;
    case kDSIOEOF:
        return __io_EOF;
    case kDSIOError:
    default:
        return __io_error;
    }
}

int __close_console(__file_handle handle)
{
    u8 result;

    if (GetTRKConnected() == 0) {
        return __io_error;
    }

    result = TRKCloseFile(kDSCloseFile, handle);

    switch (result) {
    case kDSIONoError:
        return __no_io_error;
    case kDSIOEOF:
        return __io_EOF;
    case kDSIOError:
    default:
        return __io_error;
    }
}
