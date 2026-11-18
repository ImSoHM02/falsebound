// MSL FILE_POS: fseek, _fseek and _ftell. Written for this game's MSL revision.
#include "buffer_io.h"
#include "errno.h"
#include "stdio.h"

// The functions are defined in descending address order (docs/matching-notes.md, "Descending address order").
long _ftell(FILE* file)
{
    int charsInUndoBuffer = 0;
    long position;

    if ((file->mode.file_kind != __disk_file &&
         file->mode.file_kind != __console_file) ||
        file->state.error)
    {
        errno = EFPOS;
        return -1;
    }

    if (file->state.io_state == __neutral) {
        return file->position;
    }

    position = file->buffer_pos + (file->buffer_ptr - file->buffer);

    if (file->state.io_state >= __rereading) {
        charsInUndoBuffer = file->state.io_state - __rereading + 1;
        position -= charsInUndoBuffer;
    }

    return position;
}

static int _fseek(FILE* file, long offset, int file_mode)
{
    if (file->mode.file_kind != __disk_file || file->state.error) {
        errno = EFPOS;
        return -1;
    }

    if (file->state.io_state == __writing && __flush_buffer(file, NULL) != 0) {
        file->state.error = 1;
        file->buffer_len = 0;
        errno = EFPOS;
        return -1;
    }

    if (file_mode == SEEK_CUR) {
        file_mode = SEEK_SET;
        offset += _ftell(file);
    }

    if (file_mode != SEEK_END && file->mode.io_mode != __read_write &&
        (file->state.io_state == __reading ||
         file->state.io_state == __rereading))
    {
        if (offset >= file->position || offset < file->buffer_pos) {
            file->state.io_state = __neutral;
        } else {
            file->buffer_ptr = file->buffer + (offset - file->buffer_pos);
            file->buffer_len = file->position - offset;
            file->state.io_state = __reading;
        }
    } else {
        file->state.io_state = __neutral;
    }

    if (file->state.io_state == __neutral) {
        if (file->position_proc != NULL) {
            if (file->position_proc(file->handle, (fpos_t*) &offset, file_mode,
                                    file->idle_proc) != 0)
            {
                file->state.error = 1;
                file->buffer_len = 0;
                errno = EFPOS;
                return -1;
            }
        }

        file->state.eof = 0;
        file->position = offset;
        file->buffer_len = 0;
    }

    return 0;
}

int fseek(FILE* file, long offset, int file_mode)
{
    return _fseek(file, offset, file_mode);
}
