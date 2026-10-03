# MetroTRK file support stubs: the debugger traps these calls (twui r0, 0),
# without a debugger attached they return immediately.
.include "macros.inc"

.section .text, "ax"

.balign 16

.global TRKAccessFile
TRKAccessFile:
    twui    r0, 0
    blr

.global TRKOpenFile
TRKOpenFile:
    twui    r0, 0
    blr

.global TRKCloseFile
TRKCloseFile:
    twui    r0, 0
    blr

.global TRKPositionFile
TRKPositionFile:
    twui    r0, 0
    blr
