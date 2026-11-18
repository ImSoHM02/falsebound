// Adapted from doldecomp/melee src/MetroTRK/usr_put.c @ 3a2a8c0
#include "usr_put.h"

#include "msghndlr.h"

extern void OSReport(const char*);

// The functions are defined in descending address order (docs/matching-notes.md, "Descending address order").
int usr_puts_serial(const char* msg)
{
    signed char c;
    char buf[2];
    bool connected;
    int status = 0;

    while (status == 0 && (c = *msg++) != 0) {
        connected = GetTRKConnected();
        buf[0] = c;
        buf[1] = 0;
        SetTRKConnected(false);
        OSReport(buf);
        SetTRKConnected(connected);
        status = 0;
    }
    return status;
}

void usr_put_initialize(void) {}
