#ifndef STR_H_
#define STR_H_

#define SV_ARG(sv) (int) (sv).length, (sv).first
#define STR_ARG(str) (int) (str).count, (str).array
#define SV_MAKE(string)                         \
  {                                             \
    #string,              /* string */          \
    sizeof((#string)) - 1 /* length */          \
  }

typedef struct {
  const char *first; /* Pointer to first character */
  size_t length;     /* Length                     */
} StringView;

darr_dynarr_make(char, String);

VMT_DEF bool read_from_file(const char *path, String *buf);
VMT_DEF bool write_to_file(const char *path, const String *buf);

VMT_DEF void append_to_string(String *str, const char *string, u64 len);
VMT_DEF void append_sv_to_string(String *str, StringView sv);
VMT_DEF void append_cstr_to_string(String *str, const char *cstr);

VMT_DEF void append_num_to_string(String *str, u64 num);

VMT_DEF bool sv_starts_with(StringView sv, const char *start, u64 len);
VMT_DEF bool sv_starts_with_cstr(StringView sv, const char *start);
VMT_DEF bool sv_starts_with_sv(StringView sv, StringView start);
VMT_DEF void sv_cut_once(StringView *sv);
VMT_DEF void sv_cut(StringView *sv, u64 count);
VMT_DEF u64 sv_contains(StringView sv, char c);
VMT_DEF bool sv_eq(StringView sv1, StringView sv2);
VMT_DEF StringView sv_from_cstr(const char *s);

#endif /* STR_H_ */

#ifdef STR_IMPLEMENTATION
VMT_DEF bool read_from_file(const char *path, String *buf) {
  long file_size;
  FILE *f;
  f = fopen(path, "rb");

  if (f == NULL) {
    fprintf(stderr, "Error: Could not open file `%s`.\n", path);
    return false;
  }

  if (fseek(f, 0, SEEK_END) != 0) {
    fprintf(stderr, "Error: Could not seek to the end of file `%s`.\n", path);
    fclose(f);
    return false;
  }

  file_size = ftell(f);
  if (file_size == -1) {
    fprintf(stderr, "Error: Could not measure size of file `%s`.\n", path);
    fclose(f);
    return false;
  }

  buf->array = malloc((u64) file_size);
  if (buf->array == NULL) {
    fprintf(stderr, "Error: Malloc failed!\n");
    fclose(f);
    return false;
  }

  buf->reserved = (u64) file_size;
  fseek(f, 0, SEEK_SET);
  if (fread(buf->array, (u64) file_size, 1, f) == 0) {
    fprintf(stderr, "Error: Could not read file `%s`. Either was an error, or the file was empty.\n", path);
    fclose(f);
    return false;
  }

  buf->count = buf->reserved;

  fclose(f);
  return true;
}

VMT_DEF bool write_to_file(const char *path, const String *buf) {
  FILE *f;
  f = fopen(path, "wb");

  if (f == NULL) {
    fprintf(stderr, "Error: Could not open file `%s`.\n", path);
    return false;
  }

  if (buf->count == 0 || buf->array == NULL) {
    fprintf(stderr, "Error: Invalid buffer.\n");
    fclose(f);
    return false;
  }


  fseek(f, 0, SEEK_SET);

  if (fwrite(buf->array, 1, buf->count, f) != buf->count) {
    fprintf(stderr, "Error: Could not write to file `%s`.\n", path);
    perror("fwrite");
    return false;
  }

  fclose(f);
  return true;
}

VMT_DEF void append_to_string(String *str, const char *string, u64 len) {
  darr_dynarr_reserve(str, str->count + len);
  memcpy(str->array + str->count, string, len);
  str->count += len;
}

VMT_DEF void append_sv_to_string(String *str, StringView sv) {
  append_to_string(str, sv.first, sv.length);
}

VMT_DEF void append_cstr_to_string(String *str, const char *cstr) {
  append_to_string(str, cstr, strlen(cstr));
}

VMT_DEF void append_num_to_string(String *str, u64 num) {
#define NUMBER_BUFFER_LENGTH 20
  char buf[NUMBER_BUFFER_LENGTH];
  i32 count;
  char digit;
  memset(buf, 0, NUMBER_BUFFER_LENGTH);
  count = NUMBER_BUFFER_LENGTH;
  do {
    assert(count > -1 && "invalid memory access");
    digit = ((char) num % 10);
    buf[--count] = (char) (digit + '0');
    num /= 10;
  } while (num);
  append_to_string(str, buf + count, NUMBER_BUFFER_LENGTH - (u64) count);
}

VMT_DEF bool sv_starts_with(StringView sv, const char *start, u64 len) {
  const char *save = sv.first;
  if (sv.length < len) return false;
  while (sv.first < save + len) {
    if (*sv.first++ != *start++) return false;
  }
  return true;
}

VMT_DEF bool sv_starts_with_cstr(StringView sv, const char *start) {
  return sv_starts_with(sv, start, strlen(start));
}

VMT_DEF bool sv_starts_with_sv(StringView sv, StringView start) {
  return sv_starts_with(sv, start.first, start.length);
}

VMT_DEF void sv_cut_once(StringView *sv) {
  sv->first++;
  sv->length--;
}

VMT_DEF void sv_cut(StringView *sv, u64 count) {
  sv->first += count;
  sv->length -= count;
}

VMT_DEF u64 sv_contains(StringView sv, char c) {
  u64 i;
  for (i = 0; i < sv.length; i++) {
    if (sv.first[i] == c) break;
  }
  return i;
}

VMT_DEF bool sv_eq(StringView sv1, StringView sv2) {
  if (sv1.length != sv2.length) return false;
  return strncmp(sv1.first, sv2.first, sv1.length) == 0;
}

VMT_DEF StringView sv_from_cstr(const char *s) {
  StringView sv = {0};
  sv.first = s, sv.length = strlen(s);
  return sv;
}

#endif /* STR_IMPLEMENTATION */
