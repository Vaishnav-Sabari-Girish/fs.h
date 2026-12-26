#define FS_IMPLEMENTATION
#include "../../fs.h"

#include <stdio.h>

int main(void)
{
    printf("Creating a file using fs_touch\n");
    const char *__null_terminated file_name = "random_file.txt";

    fs_touch(file_name);

    if (fs_exists(file_name)) {
        printf("File %s created: ok\n", file_name);
    } else {
        printf("File %s created: no\n", file_name);
    }

    printf("Create a directory\n");
    const char *__null_terminated dir_name = "random_dir_name";
    fs_mkdir(dir_name);
    if (fs_exists(dir_name)) {
        printf("Directory %s created: ok\n", dir_name);
    } else {
        printf("Directory %s created: no\n", dir_name);
    }
}
