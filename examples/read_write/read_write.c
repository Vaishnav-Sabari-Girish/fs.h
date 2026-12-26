/*
 * Write, append, read and split a text file into lines
 *   Run it as ./build/read_write <file>
 *   Warning: <file> is overwritten
 */
#define FS_IMPLEMENTATION
#include "../../fs.h"

#include <stdio.h>

int main(int argc, char *argv[])
{
    if (argc < 2) {
        fprintf(stderr, "Usage: ./build/read_write <file>\n");
        return 1;
    }
    const char *path = argv[1];

    // Create (or overwrite) the file, then add to the end of it
    if (!fs_write_text(path, "first line\nsecond line\n")) {
        perror(path);
        return 1;
    }
    if (!fs_append_text(path, "third line\n")) {
        perror(path);
        return 1;
    }

    // Read the whole file as one string
    size_t size = 0;
    char *content = fs_read_text(path, &size);
    if (!content) {
        perror(path);
        return 1;
    }
    printf("%s has %zu bytes\n", path, size);
    FS_FREE(content);                       // DO NOT forget this

    // Or read it straight into lines
    Fs_Lines lines = {0};
    if (!fs_read_lines(path, &lines)) {
        perror(path);
        fs_lines_free(&lines);              // Safe C wants this on every path
        return 1;
    }
    for (size_t i = 0; i < lines.count; i++)
        printf("%zu: %s\n", i + 1, fs_line(&lines, i));

    // DO NOT forget this: frees all the lines at once
    fs_lines_free(&lines);
    return 0;
}
