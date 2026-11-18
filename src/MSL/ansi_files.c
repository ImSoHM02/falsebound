// Adapted from doldecomp/melee src/MSL/ansi_files.c @ 3a2a8c0
#include "console_io.h"
#include "stdio.h"

extern int fflush(FILE*);
extern int fclose(FILE*);
extern void free(void*);

// The bss buffers are emitted in reverse order of definition.
static unsigned char stdin_buff[0x100];
static unsigned char stdout_buff[0x100];
static unsigned char stderr_buff[0x100];

FILE __files[4] = {
    {
        0,
        { 0, 1, 1, 2, 0, 0 },
        { 0, 0, 0, 0 },
        0,
        0,
        0,
        { 0, 0 },
        { 0, 0 },
        0,
        stdin_buff,
        sizeof(stdin_buff),
        stdin_buff,
        0,
        0,
        0,
        0,
        NULL,
        __read_console,
        __write_console,
        __close_console,
        NULL,
        &__files[1],
    },
    {
        1,
        { 0, 2, 1, 2, 0, 0 },
        { 0, 0, 0, 0 },
        0,
        0,
        0,
        { 0, 0 },
        { 0, 0 },
        0,
        stdout_buff,
        sizeof(stdout_buff),
        stdout_buff,
        0,
        0,
        0,
        0,
        NULL,
        __read_console,
        __write_console,
        __close_console,
        NULL,
        &__files[2],
    },
    {
        2,
        { 0, 2, 0, 2, 0, 0 },
        { 0, 0, 0, 0 },
        0,
        0,
        0,
        { 0, 0 },
        { 0, 0 },
        0,
        stderr_buff,
        sizeof(stderr_buff),
        stderr_buff,
        0,
        0,
        0,
        0,
        NULL,
        __read_console,
        __write_console,
        __close_console,
        NULL,
        &__files[3],
    },
};

// The functions are defined in descending address order (docs/matching-notes.md, "Descending address order").
void __close_all(void)
{
    FILE* file = &__files[0];
    FILE* last_file;

    while (file != NULL) {
        if (file->mode.file_kind != __closed_file) {
            fclose(file);
        }

        last_file = file;
        file = file->next_file_struct;

        if (last_file->is_dynamically_allocated) {
            free(last_file);
        } else {
            last_file->mode.file_kind = __unavailable_file;

            if (file != NULL && file->is_dynamically_allocated) {
                last_file->next_file_struct = NULL;
            }
        }
    }
}

int __flush_all(void)
{
    int result = 0;
    FILE* file = &__files[0];

    while (file != NULL) {
        if (file->mode.file_kind != __closed_file && fflush(file) != 0) {
            result = -1;
        }

        file = file->next_file_struct;
    }

    return result;
}
