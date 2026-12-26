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
    puts(fs_rmdir("empty_dir")
             ? "Remove an empty directory: ok"
             : "Remove an empty directory: failed");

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
    puts(fs_remove_all("another_dir")
             ? "Delete a non-empty directory: ok"
             : "Delete a non-empty directory: failed");

    puts(fs_exists("another_dir") ? "another_dir exists: yes" : "another_dir exists: no");
    puts(fs_exists("keep_dir/precious.txt")
             ? "keep_dir/precious.txt exists: yes"
             : "keep_dir/precious.txt exists: no");

    fs_remove_all("keep_dir");    // clean up after ourselves
    return 0;
}
