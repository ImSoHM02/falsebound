// Adapted from doldecomp/melee src/MSL/wchar_io.c @ 3a2a8c0
#include "stdio.h"
#include "wchar.h"

int fwide(FILE* stream, int mode)
{
    int orientation;

    if (stream == NULL || stream->mode.file_kind == __closed_file) {
        return 0;
    }

    orientation = stream->mode.file_orientation;
    switch (orientation) {
    case __unoriented:
        if (mode > 0) {
            stream->mode.file_orientation = __wide_oriented;
        } else if (mode < 0) {
            stream->mode.file_orientation = __char_oriented;
        }

        return mode;

    case __wide_oriented:
        return 1;

    case __char_oriented:
        return -1;
    }
}
