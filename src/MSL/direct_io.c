// Adapted from doldecomp/melee src/MSL/direct_io.c @ 3a2a8c0
#include "buffer_io.h"
#include "stdio.h"
#include "string.h"
#include "wchar.h"

extern void __stdio_atexit(void);
extern int fseek(FILE*, long, int);
extern void* __memrchr(const void*, int, size_t);

size_t __fwrite(const void* buffer, size_t memb_size, size_t num_memb,
                FILE* file);

// The functions are defined in descending address order (docs/matching-notes.md, "Descending address order").
size_t fwrite(const void* buffer, size_t memb_size, size_t num_memb,
              FILE* file)
{
    return __fwrite(buffer, memb_size, num_memb, file);
}

size_t __fwrite(const void* buffer, size_t memb_size, size_t num_memb,
                FILE* file)
{
    unsigned char* cur_ptr;
    size_t num_bytes, rem_bytes, bytes_written;
    int res, buff;

    if (fwide(file, 0) == 0) {
        fwide(file, -1);
    }

    rem_bytes = memb_size * num_memb;

    if (rem_bytes == 0 || file->state.error ||
        file->mode.file_kind == __closed_file)
    {
        return 0;
    }

    if (file->mode.file_kind == __console_file) {
        __stdio_atexit();
    }

    buff = (!file->mode.binary_io || file->mode.buffer_mode == _IOFBF ||
            file->mode.buffer_mode == _IOLBF);

    if (file->state.io_state == __neutral) {
        if (file->mode.io_mode & __write) {
            if (file->mode.io_mode & __append && fseek(file, 0, SEEK_END)) {
                return 0;
            }

            file->state.io_state = __writing;
            __prep_buffer(file);
        }
    }

    if (file->state.io_state != __writing) {
        file->state.error = 1;
        file->buffer_len = 0;
        return 0;
    }

    cur_ptr = (unsigned char*) buffer;
    bytes_written = 0;

    if (rem_bytes && (file->buffer_ptr != file->buffer || buff)) {
        file->buffer_len =
            file->buffer_size - (file->buffer_ptr - file->buffer);

        do {
            unsigned char* newline = 0;
            num_bytes = file->buffer_len;

            if (num_bytes > rem_bytes) {
                num_bytes = rem_bytes;
            }

            if (file->mode.buffer_mode == _IOLBF && num_bytes != 0) {
                if ((newline = (unsigned char*) __memrchr(cur_ptr, '\n',
                                                          num_bytes)) != NULL)
                {
                    num_bytes = newline + 1 - cur_ptr;
                }
            }

            if (num_bytes != 0) {
                memcpy(file->buffer_ptr, cur_ptr, num_bytes);
                cur_ptr += num_bytes;
                bytes_written += num_bytes;
                rem_bytes -= num_bytes;
                file->buffer_ptr += num_bytes;
                file->buffer_len -= num_bytes;
            }

            if (file->buffer_len == 0 || newline != NULL ||
                file->mode.buffer_mode == _IONBF)
            {
                res = __flush_buffer(file, NULL);

                if (res != 0) {
                    file->state.error = 1;
                    file->buffer_len = 0;
                    rem_bytes = 0;
                    break;
                }
            }
        } while (rem_bytes && buff);
    }

    if (rem_bytes && !buff) {
        unsigned char* save_buf = file->buffer;
        size_t save_size = file->buffer_size;

        file->buffer = cur_ptr;
        file->buffer_size = rem_bytes;
        file->buffer_ptr = cur_ptr + rem_bytes;

        if (__flush_buffer(file, &num_bytes) != 0) {
            file->state.error = 1;
            file->buffer_len = 0;
        }

        bytes_written += num_bytes;

        file->buffer = save_buf;
        file->buffer_size = save_size;
        __prep_buffer(file);
        file->buffer_len = 0;
    }

    if (file->mode.buffer_mode != _IOFBF) {
        file->buffer_len = 0;
    }

    return (bytes_written + memb_size - 1) / memb_size;
}
