// MSL file_io: fflush and fclose. Written for this game's MSL revision.
#include "buffer_io.h"
#include "stdio.h"
#include "stdlib.h"

extern int __flush_all(void);
extern long _ftell(FILE* file);
extern void free(void* ptr);
int fflush(FILE* file);

// The functions are defined in descending address order (docs/matching-notes.md, "Descending address order").
int fclose(FILE* file)
{
    int flush_result, close_result;

    if (file == NULL) {
        return EOF;
    }

    if (file->mode.file_kind == __closed_file) {
        return 0;
    }

    flush_result = fflush(file);
    close_result = (*file->close_proc)(file->handle);
    file->mode.file_kind = __closed_file;
    file->handle = 0;

    if (file->state.free_buffer) {
        free(file->buffer);
    }

    return ((flush_result || close_result) ? EOF : 0);
}

int fflush(FILE* file)
{
    long position;

    if (file == NULL) {
        return __flush_all();
    }

    if (file->state.error || file->mode.file_kind == __closed_file) {
        return EOF;
    }

    if (file->mode.io_mode == __read) {
        return 0;
    }

    if (file->state.io_state >= __rereading) {
        file->state.io_state = __reading;
    }

    if (file->state.io_state == __reading) {
        file->buffer_len = 0;
    }

    if (file->state.io_state != __writing) {
        file->state.io_state = __neutral;
        return 0;
    }

    if (file->mode.file_kind != __disk_file) {
        position = 0;
    } else {
        position = _ftell(file);
    }

    if (__flush_buffer(file, NULL) != 0) {
        file->state.error = 1;
        file->buffer_len = 0;
        return EOF;
    }

    file->state.io_state = __neutral;
    file->position = position;
    file->buffer_len = 0;
    return 0;
}
