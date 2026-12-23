/*
 * Create and delete directories
 *   Run it as ./build/remove_dirs
 */
#define FS_IMPLEMENTATION
#include "../../fs.h"        // keep it first: it enables the POSIX functions

#include <stdio.h>
#include <sys/stat.h>

int main(void)
{
    // Empty directory: fs_rmdir() is enough
    mkdir("empty_dir", 0755);
    printf("Remove an empty directory: %s\n",
           fs_rmdir("empty_dir") ? "ok" : "failed");

    // A directory with a file and a symlink that points OUTSIDE of it
    mkdir("keep_dir", 0755);
    fs_write_text("keep_dir/precious.txt", "do not delete me\n");

    mkdir("another_dir", 0755);
    fs_write_text("another_dir/file.txt", "hello\n");
    if (!fs_symlink("../keep_dir", "another_dir/link_to_keep")) {
        perror("fs_symlink");
        return 1;
    }

    // Deletes the whole tree. The symlink is deleted, not followed.
    printf("Delete a non-empty directory: %s\n",
           fs_remove_all("another_dir") ? "ok" : "failed");

    printf("another_dir exists: %s\n", fs_exists("another_dir") ? "yes" : "no");
    printf("keep_dir/precious.txt exists: %s\n",
           fs_exists("keep_dir/precious.txt") ? "yes" : "no");

    fs_remove_all("keep_dir");    // clean up after ourselves
    return 0;
}
