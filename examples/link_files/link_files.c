/*
 * Create a symlink to a file inside a directory
 *   Run it as ./build/link_files <file> <directory>
 */
#define FS_IMPLEMENTATION
#include "../../fs.h"

#include <stdio.h>

int main(int argc, char *argv[])
{
    if (argc < 3) {
        fprintf(stderr, "Usage: ./build/link_files <file> <directory>\n");
        return 1;
    }
    if (!fs_exists(argv[1]) || !fs_is_dir(argv[2])) {
        fprintf(stderr, "Need an existing file and an existing directory\n");
        return 1;
    }

    // An absolute target keeps the link valid wherever it lives
    char *target = fs_absolute_path(argv[1]);
    char *name   = fs_base_name(argv[1]);
    FS_STRING link = NULL;                  // fs.h's type for an owned string
    if (name) link = fs_build_path(argv[2], name);

    // Fails (and leaves things alone) if the link path already exists
    bool ok = target && link && fs_symlink(target, link);
    if (ok) printf("%s -> %s\n", link, target);
    else    perror("link_file");

    FS_FREE(target);
    FS_FREE(name);
    FS_FREE(link);
    return ok ? 0 : 1;
}
