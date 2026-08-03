#define VMT_DEF static __inline__

#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <time.h>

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

#if defined(__WIN32)
#define U64_FMT "%llu"
#endif /* __WIN32 */

#if defined(__linux__)
#define U64_FMT "%lu"
#endif /* __linux__ */

#include "darr.h"

VMT_DEF u64 get_current_time(void);
VMT_DEF void print_elapsed_time(u64 start, u64 end, const char *subject);

#define FLAGS_IMPLEMENTATION
#include "flags.h"

#define ARENA_IMPLEMENTATION
#include "arena.h"

#define STR_IMPLEMENTATION
#include "str.h"

#define VMT_IMPLEMENTATION
#include "vmt.h"

#define TASM_IMPLEMENTATION
#include "tasm.h"

enum {
  FLAG_INPUT = 0,
  FLAG_OUTPUT,
  FLAG_TASM,
  FLAG_VIRMAT,
  FLAG_HELP,
  FLAGS_COUNT
};

Flag input = {
  "-i",                                                      /* name_short    */
  "--input",                                                 /* name_long     */
  "input file for Virmat or for Tasm.",                      /* description   */
  FLAG_TYPE_STR,                                             /* type          */
  false,                                                     /* parsed        */
  {0},                                                       /* pad           */
  {0},                                                       /* value         */
  {0},                                                       /* default_value */
};

Flag output = {
  "-o",                                                      /* name_short    */
  "--output",                                                /* name_long     */
  "output file for Tasm or input file for Virmat.",          /* description   */
  FLAG_TYPE_STR,                                             /* type          */
  false,                                                     /* parsed        */
  {0},                                                       /* pad           */
  {0},                                                       /* value         */
  {0},                                                       /* default_value */
};

Flag time_tasm = {
  "-tt",                                                     /* name_short    */
  "--time-tasm",                                             /* name_long     */
  "time the assembler (Tasm).",                              /* description   */
  FLAG_TYPE_BOOL,                                            /* type          */
  false,                                                     /* parsed        */
  {0},                                                       /* pad           */
  {0},                                                       /* value         */
  {0},                                                       /* default_value */
};

Flag time_virmat = {
  "-tv",                                                     /* name_short    */
  "--time-virmat",                                           /* name_long     */
  "time the virtual machine (Virmat).",                      /* description   */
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
  &input,
  &output,
  &time_tasm,
  &time_virmat,
  &help
};

Flags flags = {
  flag_array,  /* array */
  FLAGS_COUNT, /* count */
};

int main(int argc, char **argv) {
  Virmat virmat;
  Args args;
  u64 start, end;
  i32 ret;
  const char *path;

  memset(&virmat, 0, sizeof virmat);
  memset(&args, 0, sizeof args);

  args.array = (const char**) argv;
  args.count = (u64) argc;

  path = "./test.vmt";
  ret = 1;

  if (!parse_flags(&args, &flags)) {
    if (args.iter != NULL)
      fprintf(stderr, "Error: Incorrect usage of `%s` flag!\n", args.iter);
    print_usage(stderr, *argv, flags);
    return 1;
  }

  if (help.value.on) {
    print_usage(stdout, *argv, flags);
    return 0;
  }

  if (!input.value.str) {
    fprintf(stderr, "Error: no input file provided!\n");
    print_usage(stderr, *argv, flags);
    return 1;
  }

  if (output.value.str) {
    start = get_current_time();
    if (!tasm_assemble_to_vmt(input.value.str, output.value.str)) goto fail;
    end = get_current_time();
    if (time_tasm.value.on) print_elapsed_time(start, end, "Tasm");
    path = output.value.str;
  } else path = input.value.str;

  start = get_current_time();
  if (!virmat_read_vmt_from_file(&virmat, path)) goto fail;
  ret = virmat_run(&virmat);
  virmat_free(&virmat);
  end = get_current_time();
  if (time_virmat.value.on) print_elapsed_time(start, end, "Virmat");
 fail:
  return ret;
}

VMT_DEF u64 get_current_time(void) {
  return (u64) clock();
}

VMT_DEF void print_elapsed_time(u64 start, u64 end, const char *subject) {
  printf("\n%s: %.10f\n", subject, ((double) end - (double) start) / CLOCKS_PER_SEC);
}
