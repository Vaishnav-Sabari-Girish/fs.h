# `fs.h`

A header-only C99 library for files and paths on POSIX systems, modelled on the `std.file` and `std.path` modules of D. C++ is not supported.

## How to Use

Copy-paste the `fs.h` file into your project. That's it.

```c
#define FS_IMPLEMENTATION   // in exactly one .c file, before any system header
#include "fs.h"
```

| Function | Does |
|---|---|
| `fs_dir_entries`, `fs_foreach`, `fs_entries_free` | List a directory (`FS_SHALLOW`, `FS_DEPTH`, `FS_BREADTH`) |
| `fs_exists`, `fs_is_dir` | Check a path |
| `fs_mkdir`, `fs_touch`, `fs_symlink`, `fs_remove`, `fs_rmdir`, `fs_remove_all` | Create and delete |
| `fs_build_path`, `fs_base_name`, `fs_dir_name`, `fs_absolute_path` | Work with paths |

Returned strings are heap allocated: release them with `FS_FREE`. On failure, functions return `false` or `NULL` and set `errno`.

For examples, check out the [`examples/`](./examples/) folder.

## Run examples

The examples are built with [`nob.h`](https://github.com/tsoding/nob.h). Put `nob.h` next to `nob.c`, then build it once

```bash
clang nob.c -o nob
```

Then build and run the examples

To see the list of examples, run `./nob --help` and then run one of the options

> [!NOTE]
> The project is compiled using the [`safe-c`](https://safe-c-project.github.io/) compiler for memory-safety. So if you want a memory-safe program install that compiler. If `safecc` is not installed on your system it'll fall back to using `clang`

```bash
./nob find_files   # Compiles that example
./build/find_files # Runs that example
```

# In the Wild

`fs.h` is being used in the following projects

1. [Zephyr-Experiment](https://codeberg.org/Vaishnav-Sabari-Girish/Zephyr-Experiment)
2. The [`nob.c`](./nob.c) of this project itself
3. [`kozmos`](https://github.com/craftty-org/kozmos)
