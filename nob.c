#include <stdbool.h>
#define FS_IMPLEMENTATION
#include "fs.h"   // must come before any system header

#define HELP_IMPLEMENTATION
#include "help.h"

#define NOB_IMPLEMENTATION
#include "nob.h"

#define BUILD_FOLDER "build/"
#define EXAMPLES_FOLDER "examples/"

static bool is_cpp_file(const char *path)
{
    return nob_sv_ends_with_cstr(nob_sv_from_cstr(path), ".cpp");
}

static bool is_c_file(const char *path)
{
    return nob_sv_ends_with_cstr(nob_sv_from_cstr(path), ".c");
}

static void register_help(void)
{
    Fs_Entries entries = {0};
    if (fs_is_dir(EXAMPLES_FOLDER)) {
        if (!fs_dir_entries(EXAMPLES_FOLDER, FS_SHALLOW, false, &entries)) {
            perror(EXAMPLES_FOLDER);
        }
        fs_foreach(e, &entries) {
            if (!e->is_dir) continue;

            char *name = fs_base_name(e->path);
            if (!name) continue;

            help_add_command("Examples", name, nob_temp_sprintf("Build the example %s", name));
            FS_FREE(name);
        }
        fs_entries_free(&entries);
    }

    help_add_command("Command", "clean", "Remove all the build artifacts");
}

// Use Safe C when it is installed, otherwise the system compiler. A file that
// Safe C rejects is a failed build: it is not retried with another compiler.
static void cc_start(Nob_Cmd *cmd, bool is_cpp)
{
    const char *safe = is_cpp ? "safec++" : "safecc";
    bool have_safe = system(nob_temp_sprintf("command -v %s >/dev/null 2>&1", safe)) == 0;

    nob_cmd_append(cmd, have_safe ? safe : is_cpp ? "c++" : "cc", "-Wall", "-Wextra", "-I.");
    if (have_safe) nob_cmd_append(cmd, "-fsafe-c-bounds=proven");
    else nob_log(NOB_WARNING, "%s not found: building without memory-safety checks", safe);
}

// Compile every .c/.cpp file in examples/<name>/ into build/<name>
static bool build_example(const char *name)
{
    const char *dir = nob_temp_sprintf(EXAMPLES_FOLDER "%s", name);
    const char *out = nob_temp_sprintf(BUILD_FOLDER "%s", name);

    Fs_Entries entries = {0};
    if (!fs_dir_entries(dir, FS_SHALLOW, false, &entries)) {
        perror(dir);
        return false;
    }

    bool is_cpp = false;
    size_t sources = 0;
    fs_foreach(e, &entries) {
        if (is_cpp_file(e->path)) is_cpp = true;
        if (is_cpp_file(e->path) || is_c_file(e->path)) sources++;
    }
    if (sources == 0) {
        nob_log(NOB_ERROR, "No .c or .cpp files in %s", dir);
        fs_entries_free(&entries);
        return false;
    }

    Nob_Cmd cmd = {0};
    cc_start(&cmd, is_cpp);
    nob_cmd_append(&cmd, "-o", out);
    fs_foreach(e, &entries) {
        if (is_cpp_file(e->path) || is_c_file(e->path)) nob_cmd_append(&cmd, e->path);
    }

    bool ok = nob_mkdir_if_not_exists(BUILD_FOLDER) && nob_cmd_run(&cmd);
    fs_entries_free(&entries); // cmd pointed into entries, so free after compiling
    return ok;
}

int main(int argc, char *argv[])
{
    NOB_GO_REBUILD_URSELF(argc, argv);
    register_help();

    if (help_parse(argc, argv) != 0) return 1;

    // Without this check argv[1] is NULL, which caused the segfault
    if (argc < 2) {
        help_print(argv[0], "Pass an example name, a command, or a file to compile");
        return 1;
    }

    const char *arg = argv[1];

    if (help_was_called("clean")) {
        if (fs_exists(BUILD_FOLDER) && !fs_remove_all(BUILD_FOLDER)) {
            perror(BUILD_FOLDER);
            return 1;
        }
        nob_log(NOB_INFO, "Removed %s", BUILD_FOLDER);
        return 0;
    }

    // Only registered names count as "called", so this is an example
    if (help_was_called(arg)) return build_example(arg) ? 0 : 1;

    // Otherwise treat the argument as a source file
    const char *base = nob_path_name(arg);
    Nob_String_View name = nob_sv_from_cstr(base);
    if (is_cpp_file(base))    name.count -= 4;
    else if (is_c_file(base)) name.count -= 2;
    else {
        nob_log(NOB_ERROR, "'%s' is not an example, command, or .c/.cpp file", arg);
        return 1;
    }

    const char *out = nob_temp_sprintf(BUILD_FOLDER "%.*s", (int)name.count, name.data);
    if (!nob_mkdir_if_not_exists(BUILD_FOLDER)) return 1;

    Nob_Cmd cmd = {0};
    cc_start(&cmd, is_cpp_file(arg));
    nob_cmd_append(&cmd, "-o", out, arg);
    return nob_cmd_run(&cmd) ? 0 : 1;
}
