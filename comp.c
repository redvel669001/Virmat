#define VMT_DEF static __inline__

#include <sys/stat.h>
#include <sys/time.h>

#if defined(__WIN32)
typedef char i8;
typedef short int i16;
typedef int i32;
typedef long long int i64;

typedef unsigned char u8;
typedef unsigned short int u16;
typedef unsigned int u32;
typedef unsigned long long int u64;
#endif /* __WIN32 */

#if defined(__linux__)
typedef __int8_t i8;
typedef __int16_t i16;
typedef __int32_t i32;
typedef __int64_t i64;

typedef __uint8_t u8;
typedef __uint16_t u16;
typedef __uint32_t u32;
typedef __uint64_t u64;
#endif /* __linux__ */

#define CMD_IMPLEMENTATION
#include "cmd.h"

#if defined(__WIN32)
#define U64_FMT "%llu"
#endif /* __WIN32 */

#if defined(__linux__)
#define U64_FMT "%lu"
#endif /* __linux__ */

#define FLAGS_IMPLEMENTATION
#include "flags.h"

#define CFLAGS_COUNT 44
#define CFLAGS "-std=c89", "-Wall", "-Wextra", "-pedantic", "-Wduplicated-cond", "-Wduplicated-branches", "-Wlogical-op", "-Wnull-dereference", "-Wjump-misses-init", "-Wdouble-promotion", "-Wshadow", "-Wformat=2", "-Wformat-overflow=2", "-Wformat-truncation=2", "-Wformat-signedness", "-Winit-self", "-Wmissing-include-dirs", "-Wsync-nand", "-Wtrivial-auto-var-init", "-Wunused-const-variable=2", "-Wuse-after-free=3", "-Wstrict-flex-arrays", "-Walloc-zero", "-Wtrampolines", "-Wundef", "-Wunused-macros", "-Wbad-function-cast", "-Wcast-align", "-Wstrict-prototypes", "-Wold-style-definition", "-Wpacked", "-Wnested-externs", "-fstrict-flex-arrays", "-Wstrict-overflow=2", "-Wstringop-overflow=4", "-Warray-bounds=2", "-Warith-conversion", "-Wwrite-strings", "-Wdate-time", "-Wredundant-decls", "-Wrestrict", "-Wswitch-enum", "-Wpadded", "-Wconversion"

VMT_DEF void verify_flags(void);

VMT_DEF bool needs_rebuild(const char *program, const char *source);
VMT_DEF bool needs_rebuild_multi(const char *program, const char **sources, u64 sources_count);
VMT_DEF bool get_file_time(const char *path, struct stat *statbuf);

VMT_DEF bool compile(const char *source_path, const char *output_path, Cmd *cmd, Redirect redirect, bool display);

enum {
  COMP_SOURCES_COMP,
  COMP_SOURCES_DARR,
  COMP_SOURCES_CMD,
  COMP_SOURCES_FLAGS,
  COMP_SOURCES_COUNT
};

enum {
  VIRMAT_SOURCES_VIRMAT,
  VIRMAT_SOURCES_DARR,
  VIRMAT_SOURCES_ARENA,
  VIRMAT_SOURCES_FLAGS,
  VIRMAT_SOURCES_STR,
  VIRMAT_SOURCES_VMT,
  VIRMAT_SOURCES_TASM,
  VIRMAT_SOURCES_COUNT
};

enum {
  FLAG_FAST = 0,
  FLAG_REBUILD,
  FLAG_NO_REBUILD,
  FLAG_REBUILD_REST,
  FLAG_DEBUG,
  FLAG_ANALYZE,
  FLAG_SANITIZE_MEMORY,
  FLAG_PROFILE,
  FLAG_TEST,
  FLAG_HELP,
  FLAGS_COUNT
};

Flag fast = {
  "-f",                                                      /* name_short    */
  "--fast",                                                  /* name_long     */
  "use optimization when compiling [-O3 flag].",             /* description   */
  FLAG_TYPE_BOOL,                                            /* type          */
  false,                                                     /* parsed        */
  {0},                                                       /* pad           */
  {0},                                                       /* value         */
  {0},                                                       /* default_value */
};

Flag rebuild = {
  "-rb",                                                     /* name_short    */
  "--rebuild",                                               /* name_long     */
  "force the compiler to rebuild itself.",                   /* description   */
  FLAG_TYPE_BOOL,                                            /* type          */
  false,                                                     /* parsed        */
  {0},                                                       /* pad           */
  {0},                                                       /* value         */
  {0},                                                       /* default_value */
};

Flag no_rebuild = {
  "-nrb",                                                    /* name_short    */
  "--no-rebuild",                                            /* name_long     */
  "force the compiler to NOT rebuild itself.",               /* description   */
  FLAG_TYPE_BOOL,                                            /* type          */
  false,                                                     /* parsed        */
  {0},                                                       /* pad           */
  {0},                                                       /* value         */
  {0},                                                       /* default_value */
};

Flag rebuild_rest = {
  "-rbr",                                                    /* name_short    */
  "--rebuild-rest",                                          /* name_long     */
  "force the compiler to rebuild the project.",              /* description   */
  FLAG_TYPE_BOOL,                                            /* type          */
  false,                                                     /* parsed        */
  {0},                                                       /* pad           */
  {0},                                                       /* value         */
  {0},                                                       /* default_value */
};

Flag debug = {
  "-g",                                                      /* name_short    */
  "--debug",                                                 /* name_long     */
  "compile with debug information [-g or --ggdb flag].",     /* description   */
  FLAG_TYPE_BOOL,                                            /* type          */
  false,                                                     /* parsed        */
  {0},                                                       /* pad           */
  {0},                                                       /* value         */
  {0},                                                       /* default_value */
};

Flag analyze = {
  "-a",                                                      /* name_short    */
  "--analyze",                                               /* name_long     */
  "enable static analysis during compilation [-fanalyzer].", /* description   */
  FLAG_TYPE_BOOL,                                            /* type          */
  false,                                                     /* parsed        */
  {0},                                                       /* pad           */
  {0},                                                       /* value         */
  {0},                                                       /* default_value */
};

Flag sanitize_memory = {
  "-sm",                                                     /* name_short    */
  "--sanitize-memory",                                       /* name_long     */
  "enable a memory sanitizer [-fsanitize=address].",         /* description   */
  FLAG_TYPE_BOOL,                                            /* type          */
  false,                                                     /* parsed        */
  {0},                                                       /* pad           */
  {0},                                                       /* value         */
  {0},                                                       /* default_value */
};

Flag profile = {
  "-p",                                                      /* name_short    */
  "--profile",                                               /* name_long     */
  "profile with valgrind to fix bugs and improve it.",       /* description   */
  FLAG_TYPE_BOOL,                                            /* type          */
  false,                                                     /* parsed        */
  {0},                                                       /* pad           */
  {0},                                                       /* value         */
  {0},                                                       /* default_value */
};

Flag test = {
  "-t",                                                      /* name_short    */
  "--test",                                                  /* name_long     */
  "run some examples to verify `tare` working as intended.", /* description   */
  FLAG_TYPE_BOOL,                                            /* type          */
  false,                                                     /* parsed        */
  {0},                                                       /* pad           */
  {0},                                                       /* value         */
  {0},                                                       /* default_value */
};

Flag help = {
  "-h",                                                      /* name_short    */
  "--help",                                                  /* name_long     */
  "present this infromation.",                               /* description   */
  FLAG_TYPE_BOOL,                                            /* type          */
  false,                                                     /* parsed        */
  {0},                                                       /* pad           */
  {0},                                                       /* value         */
  {0},                                                       /* default_value */
};

Flag *flag_array[FLAGS_COUNT] = {
  &fast,
  &rebuild,
  &no_rebuild,
  &rebuild_rest,
  &debug,
  &analyze,
  &sanitize_memory,
  &profile,
  &test,
  &help,
};

Flags flags = {
  flag_array,  /* array */
  FLAGS_COUNT, /* count */
};

int main(int argc, char **argv) {
  Args args;
  const char *bin_path;
  const char *src_path;
  const char *virmat_src;
  const char *virmat_bin;
  Cmd cmd;
  Redirect redirect;
  bool display;
  const char *comp_sources[] = {
    __FILE__, "./darr.h", "./cmd.h",
    "./flags.h"
  };
  const char *virmat_sources[] = {
    "./virmat.c", "./darr.h",
    "./arena.h", "./flags.h", "str.h", "./vmt.h",
    "./tasm.h"
  };

  assert(sizeof comp_sources / sizeof *comp_sources == COMP_SOURCES_COUNT && "update comp sources");
  assert(sizeof virmat_sources / sizeof *virmat_sources == VIRMAT_SOURCES_COUNT && "update virmat sources");

  memset(&args, 0, sizeof args);
  memset(&cmd, 0, sizeof cmd);
  memset(&redirect, 0, sizeof redirect);

  bin_path = *argv;
  src_path = __FILE__;
  virmat_src = virmat_sources[VIRMAT_SOURCES_VIRMAT];
  virmat_bin = "virmat";

  display = true;

  assert(sizeof flag_array / sizeof *flag_array == FLAGS_COUNT && "impossible");
  args.array = (const char**) argv;
  args.count = (u64) argc;
  if (!parse_flags(&args, &flags)) {
    if (args.iter != NULL)
      fprintf(stderr, "Error: Incorrect usage of `%s` flag!\n", args.iter);
    print_usage(stderr, bin_path, flags);
    return 1;
  }

  if (help.value.on) {
    print_usage(stdout, bin_path, flags);
    return 0;
  }

  if ((needs_rebuild_multi(bin_path, comp_sources, COMP_SOURCES_COUNT) ||
       rebuild.value.on) && !no_rebuild.value.on) {
    u64 i;
    printf("Recompiling...\n");
    if (!compile(src_path, bin_path, &cmd, redirect, display)) return 1;
    if (rebuild.value.on) rebuild.value.on = false;
    no_rebuild.value.on = true;
    cmd_add(&cmd, bin_path, NULL);
    for (i = 0; i < flags.count; i++) {
      Flag *flag = flags.array[i];
      if (flag->value.on) cmd_add(&cmd, flag->name_short, NULL);
    }
    if (!run_cmd(&cmd, redirect, display)) return 1;
    if (cmd.array) free(cmd.array);
    return 0;
  }

  if (needs_rebuild_multi(virmat_bin, virmat_sources, VIRMAT_SOURCES_COUNT) ||
      rebuild_rest.value.on) {
    if (!compile(virmat_src, virmat_bin, &cmd, redirect, display)) return 1;
  }

  if (profile.value.on) {
    cmd_add(&cmd, "valgrind", "--leak-check=full", "-s", "--track-origins=yes", NULL);
  }
  cmd_add(&cmd, "./virmat", "-i", "./examples/read_source.tasm", "-o", "./read_source.vmt", NULL);
  if (!run_cmd(&cmd, redirect, display)) return 1;

  if (cmd.array) free(cmd.array);

  return 0;
}

VMT_DEF void verify_flags(void) {
  u64 i;
  const char *cflags[] = {CFLAGS};
  assert(sizeof cflags / sizeof *cflags == CFLAGS_COUNT && "CFLAGS and CFLAGS_COUNT are out of sync");
  for (i = 0; i < CFLAGS_COUNT; i++)
    printf("cflags_extra_strict[%lu]: %s\n", i, cflags[i]);
}

VMT_DEF bool needs_rebuild(const char *program, const char *source) {
  return needs_rebuild_multi(program, &source, 1);
}

VMT_DEF bool needs_rebuild_multi(const char *program, const char **sources, u64 sources_count) {
  u64 i;
  time_t source_modified;
  time_t last_modified;
  time_t program_modified;
  struct stat source_statbuf;
  struct stat program_statbuf;

  source_modified = 0;
  memset(&source_statbuf, 0, sizeof source_statbuf);
  memset(&program_statbuf, 0, sizeof program_statbuf);

  for (i = 0; i < sources_count; i++) {
    if (!get_file_time(sources[i], &source_statbuf)) exit(1);
    last_modified = source_statbuf.st_mtime;
    if (last_modified > source_modified) source_modified = last_modified;
  }

  if (!get_file_time(program, &program_statbuf)) exit(1);
  if (errno == ENOENT) return true; /* Refer to the error check in get_file_time */
  program_modified = program_statbuf.st_mtime;
  return source_modified > program_modified;
}

VMT_DEF bool get_file_time(const char *path, struct stat *statbuf) {
  i32 result;
  result = stat(path, statbuf);
  if (result == -1) {
    fprintf(stderr, "ERROR: couldn't get time for %s\n", path);
    /* If the file cannot be found, this could mean the binary */
    /* executable doesn't exist when its last modified time is grabbed */
    /* for comparison with any of the source code files, so this */
    /* should return true since a missing binary file output should */
    /* mean recompilation is, in fact, necessary. */
    if (errno == ENOENT) return true;
    return false;
  }
  return true;
}

VMT_DEF bool compile(const char *source_path, const char *output_path, Cmd *cmd, Redirect redirect, bool display) {
  cmd_add(cmd, "gcc", CFLAGS, NULL);
  cmd_add(cmd, source_path, "-o", output_path, NULL);
  if (fast.value.on) cmd_add(cmd, "-O3", NULL);
  if (debug.value.on) cmd_add(cmd, "-ggdb", NULL);
  if (analyze.value.on) cmd_add(cmd, "-fanalyzer", NULL);
  if (sanitize_memory.value.on) cmd_add(cmd, "-fsanitize=address", NULL);
  return run_cmd(cmd, redirect, display);
}
