/*
 * Recursively find files by name
 *   Run it as ./build/find_files <directory> <file_name>
 */
#define FS_IMPLEMENTATION
#include "../../fs.h"

#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[])
{
    if (argc < 3) {
        fprintf(stderr, "Usage: ./build/find_files <directory> <file_name>\n");
        return 1;
    }

    Fs_Entries entries = {0};

    // false: do not descend into symlinked directories
    if (!fs_dir_entries(argv[1], FS_BREADTH, false, &entries)) {
        perror(argv[1]);
        fs_entries_free(&entries);          // Safe C wants this on every path
        return 1;
    }

    fs_foreach(e, &entries) {
        if (e->is_dir || !e->path) continue;

        char *name = fs_base_name(e->path);
        if (name && strcmp(name, argv[2]) == 0) puts(e->path);
        FS_FREE(name);
    }

    // DO NOT forget this
    fs_entries_free(&entries);
    return 0;
}
