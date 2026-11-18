// Adapted from doldecomp/melee src/MSL/mbstring.c @ 3a2a8c0
#include "stdlib.h"
#include "string.h"

// The functions are defined in descending address order (docs/matching-notes.md, "Descending address order").
static int wctomb(char* s, wchar_t wchar)
{
    int bytes_to_write;
    char* p;
    char first_byte_mark[4] = { 0x00, 0x00, 0xC0, 0xE0 };

    if (!s) {
        return 0;
    }

    if (wchar < 0x80) {
        bytes_to_write = 1;
    } else if (wchar < 0x800) {
        bytes_to_write = 2;
    } else {
        bytes_to_write = 3;
    }

    p = s + bytes_to_write;

    switch (bytes_to_write) {
    case 3:
        *--p = (wchar & 0x3F) | 0x80;
        wchar >>= 6;
    case 2:
        *--p = (wchar & 0x3F) | 0x80;
        wchar >>= 6;
    case 1:
        *--p = wchar | first_byte_mark[bytes_to_write];
    }

    return bytes_to_write;
}

size_t wcstombs(char* dest, const wchar_t* src, size_t max)
{
    int chars_written = 0;
    int result;
    char tmp[3];
    const wchar_t* source;

    if (!dest || !src) {
        return 0;
    }

    source = src;

    while (chars_written <= max) {
        if (!*source) {
            dest[chars_written] = 0;
            break;
        } else {
            result = (0, wctomb(tmp, *source++));
            if (chars_written + result <= max) {
                strncpy(dest + chars_written, tmp, result);
                chars_written += result;
            } else {
                break;
            }
        }
    }

    return chars_written;
}
