#ifndef FLAGS_H_
#define FLAGS_H_

#include <string.h>

/* TODO: add support for mandatory flags. */
/* TODO: add support for more flag types. */

typedef enum {
  FLAG_TYPE_BOOL = 0,
  FLAG_TYPE_U64,
  FLAG_TYPE_STR,
  FLAG_TYPES
} FlagValueType;

typedef union {
  bool on;
  u64 number;
  const char *str;
} FlagValue;

typedef struct {
  const char *name_short;
  const char *name_long;
  const char *description;
  FlagValueType type;
  bool parsed;
  u8 pad[3];
  FlagValue value;
  FlagValue default_value;
} Flag;

typedef struct {
  Flag **array;
  u64 count;
} Flags;

typedef struct {
  const char **array;
  u64 count;
  u64 index;
  const char *iter;
} Args;

VMT_DEF bool to_arg(Args *args, u64 index);
VMT_DEF bool first_arg(Args *args);
VMT_DEF bool next_arg(Args *args);

VMT_DEF bool arg_to_u64(const char *arg, u64 *number);
VMT_DEF bool parse_flags(Args *args, Flags *flags);

VMT_DEF void print_flag(Flag flag);
VMT_DEF u64 max_pad_from_max_length(u64 max_length);
VMT_DEF void print_usage(FILE *out, const char *program, Flags flags);

#endif /* FLAGS_H_ */

#ifdef FLAGS_IMPLEMENTATION

VMT_DEF bool to_arg(Args *args, u64 index) {
  if (index >= args->count) return false;
  args->index = index;
  args->iter = args->array[args->index];
  return true;
}

VMT_DEF bool first_arg(Args *args) {
  return to_arg(args, 0);
}

VMT_DEF bool next_arg(Args *args) {
  return to_arg(args, args->index + 1);
}

VMT_DEF bool arg_to_u64(const char *arg, u64 *number) {
  u64 i;
  u64 length;
  char c;

  length = strlen(arg);
  *number = 0;

  for (i = 0; i < length; i++) {
    c = arg[i];
    if (c < '0' || c > '9') return false;
    *number = *number * 10 + (u64) (c - '0');
  }
  return true;
}

VMT_DEF bool parse_flags(Args *args, Flags *flags) {
  u64 i;
  Flag *flag;

  if (!first_arg(args)) return false;
  do {
    for (i = 0; i < flags->count; i++) {
      flag = flags->array[i];
      assert(args->iter != NULL && "unreachable");
      if (strcmp(args->iter, flag->name_short) != 0 &&
          strcmp(args->iter, flag->name_long) != 0) continue;
      flag->parsed = true;
      switch (flag->type) {
      case FLAG_TYPE_BOOL: flag->value.on = true; break;
      case FLAG_TYPE_U64:
        if (!next_arg(args)) return false;
        if (!arg_to_u64(args->iter, &flag->value.number)) return false;
        break;
      case FLAG_TYPE_STR:
        if (!next_arg(args)) return false;
        flag->value.str = args->iter;
        break;
      case FLAG_TYPES: default: assert(false && "unreachable");
      }
      break;
    }
  } while (next_arg(args));

  for (i = 0; i < flags->count; i++) {
    flag = flags->array[i];
    if (flag->parsed) continue;
    flag->value = flag->default_value;
  }
  return true;
}

VMT_DEF void print_flag(Flag flag) {
  printf("--------------------------------------------------\n");
  printf("{\n");
  printf("  .name_short = %s,\n", flag.name_short);
  printf("  .name_long = %s,\n", flag.name_long);
  switch (flag.type) {
  case FLAG_TYPE_BOOL:
    printf("  .on = %s\n", flag.value.on ? "true" : "false"); break;
  case FLAG_TYPE_U64: printf("  .u64 = "U64_FMT"\n", flag.value.number); break;
  case FLAG_TYPE_STR: printf("  .str = %s\n", flag.value.str); break;
  case FLAG_TYPES: default: assert(false && "unreachable");
  }
  printf("}\n");
  printf("--------------------------------------------------\n");
}

VMT_DEF u64 max_pad_from_max_length(u64 max_length) {
  u64 max_pad;
  u64 max_pad_rem;
  max_pad = max_length;
  max_pad_rem = max_pad % 4;
  if (max_pad_rem != 0) max_pad += (4 - max_pad_rem);
  if (max_pad <= max_length + 1) max_pad += 2;
  return max_pad;
}

VMT_DEF void print_usage(FILE *out, const char *program, Flags flags) {
  u64 i, length;
  u64 name_short_max_length, name_long_max_length, description_max_length;
  u64 name_short_max_pad, name_long_max_pad, description_max_pad;
  u64 name_short_pad, name_long_pad, description_pad;
  Flag *flag;

  length = 0;
  name_short_max_length = 0;
  name_long_max_length = 0;
  description_max_length = 0;

  fprintf(out, "Usage: %s [FLAGS]\n\n", program);
  fprintf(out, "FLAGS:\n");

  for (i = 0; i < flags.count; i++) {
    flag = flags.array[i];
    switch (flag->type) {
    case FLAG_TYPE_BOOL:
      length = strlen(flag->name_short);
      if (length > name_short_max_length) name_short_max_length = length;
      length = strlen(flag->name_long);
      if (length > name_long_max_length) name_long_max_length = length;
      break;
    case FLAG_TYPE_U64:
      length = strlen(flag->name_short) + strlen(" <size>");
      if (length > name_short_max_length) name_short_max_length = length;
      length = strlen(flag->name_long) + strlen(" <size>");
      if (length > name_long_max_length) name_long_max_length = length;
      break;
    case FLAG_TYPE_STR:
      length = strlen(flag->name_short) + strlen(" <str>");
      if (length > name_short_max_length) name_short_max_length = length;
      length = strlen(flag->name_long) + strlen(" <str>");
      if (length > name_long_max_length) name_long_max_length = length;
      break;
    case FLAG_TYPES: default: assert(false && "unreachable");
    }
    length = strlen(flag->description);
    if (length > description_max_length) description_max_length = length;
  }

  name_short_max_pad = max_pad_from_max_length(name_short_max_length);
  name_long_max_pad = max_pad_from_max_length(name_long_max_length);
  description_max_pad = max_pad_from_max_length(description_max_length);

  for (i = 0; i < flags.count; i++) {
    flag = flags.array[i];
    name_short_pad = name_short_max_pad - strlen(flag->name_short);
    name_long_pad = name_long_max_pad - strlen(flag->name_long);
    description_pad = description_max_pad - strlen(flag->description);
    switch (flag->type) {
    case FLAG_TYPE_BOOL:
      fprintf(out, "  %s%*s|  %s%*s:  %s%*s|  Default value: %s\n",
              flag->name_short, (i32) name_short_pad, "",
              flag->name_long, (i32) name_long_pad, "",
              flag->description, (i32) description_pad, "",
              flag->default_value.on ? "true" : "false");
      break;
    case FLAG_TYPE_U64:
      name_short_pad -= strlen(" <size>");
      name_long_pad -= strlen(" <size>");
      fprintf(out, "  %s <size>%*s|  %s <size>%*s:  %s%*s|  Default value: "U64_FMT"\n",
              flag->name_short, (i32) name_short_pad, "",
              flag->name_long, (i32) name_long_pad, "",
              flag->description, (i32) description_pad, "",
              flag->default_value.number);
      break;
    case FLAG_TYPE_STR:
      name_short_pad -= strlen(" <str>");
      name_long_pad -= strlen(" <str>");
      fprintf(out, "  %s <str>%*s|  %s <str>%*s:  %s%*s|  Default value: %s\n",
              flag->name_short, (i32) name_short_pad, "",
              flag->name_long, (i32) name_long_pad, "",
              flag->description, (i32) description_pad, "",
              flag->default_value.str);
      break;
    case FLAG_TYPES: default: assert(false && "unreachable");
    }
  }
  putchar(10);
}

#endif /* FLAGS_IMPLEMENTATION */
