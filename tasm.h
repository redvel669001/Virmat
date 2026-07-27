#ifndef TASM_H_
#define TASM_H_

#include <ctype.h>

typedef struct {
  u64 row, col;
} Location;

darr_dynarr_make_iter(char, Lexer);

typedef enum {
  TASM_KEYWORD_TYPE_ENTRY = 0,
  TASM_KEYWORD_TYPE_MEMORY,
  TASM_KEYWORD_TYPE_READ,
  TASM_KEYWORD_TYPE_WRITE,
  TASM_KEYWORD_TYPE_REGISTERS,
  TASM_KEYWORD_TYPE_STACK_POINTER,
  TASM_KEYWORD_TYPE_STACK,
  TASM_KEYWORD_TYPE_LABEL,
  TASM_KEYWORD_TYPE_SANDBOX,
  TASM_KEYWORD_TYPE_COMPRESSION,
  TASM_KEYWORD_TYPE_ASSERTIONS,
  TASM_KEYWORD_TYPE_VALIDATION,
  TASM_KEYWORD_TYPE_SYSCALL_HEADER,
  TASM_KEYWORD_TYPE_INPUT_NAMES,
  TASM_KEYWORD_TYPE_OUTPUT_NAMES,
  TASM_KEYWORD_TYPE_SYSCALL_NAMES,
  TASM_KEYWORD_TYPE_CONST,
  TASM_KEYWORD_TYPE_COUNT
} KeywordType;

static const char *tasm_keywords[] =
  {
    "entry", "memory", "read", "write",
    "registers", "stack_pointer",
    "stack",
    "label",
    "sandbox", "compression", "assertions", "validation",
    "syscall_header", "input_names", "output_names", "syscall_names",
    "const"
  };

typedef enum {
  TASM_SPECIAL_TYPE_INDEX_ARGS_OPEN = 0,
  TASM_SPECIAL_TYPE_INDEX_ARGS_CLOSE,
  TASM_SPECIAL_TYPE_INDEX_MEM_OPEN,
  TASM_SPECIAL_TYPE_INDEX_MEM_CLOSE,
  TASM_SPECIAL_TYPE_INDEX_BLOCK_OPEN,
  TASM_SPECIAL_TYPE_INDEX_BLOCK_CLOSE,
  TASM_SPECIAL_TYPE_INDEX_ARGS_SEP,
  TASM_SPECIAL_TYPE_INDEX_ARGS_END,
  TASM_SPECIAL_TYPE_INDEX_ARGS_DEF,
  TASM_SPECIAL_TYPE_INDEX_COMMENT_SLASH,
  TASM_SPECIAL_TYPE_INDEX_COMMENT_STAR,
  TASM_SPECIAL_TYPE_INDEX_QUOTE,
  TASM_SPECIAL_TYPE_INDEX_COUNT
} SpecialTypeIndex;

typedef enum {
  TASM_SPECIAL_TYPE_ARGS_OPEN       = '(',  /* Opening parenthesis.       */
  TASM_SPECIAL_TYPE_ARGS_CLOSE      = ')',  /* Closing parenthesis.       */
  TASM_SPECIAL_TYPE_MEM_OPEN        = '[',  /* Opening parenthesis.       */
  TASM_SPECIAL_TYPE_MEM_CLOSE       = ']',  /* Closing parenthesis.       */
  TASM_SPECIAL_TYPE_BLOCK_OPEN      = '{',  /* Opening parenthesis.       */
  TASM_SPECIAL_TYPE_BLOCK_CLOSE     = '}',  /* Closing parenthesis.       */
  TASM_SPECIAL_TYPE_ARGS_SEP        = ',',  /* Comma.                     */
  TASM_SPECIAL_TYPE_ARGS_END        = ';',  /* Semicolon.                 */
  TASM_SPECIAL_TYPE_ARGS_DEF        = ':',  /* Colon.                     */
  TASM_SPECIAL_TYPE_COMMENT_SLASH   = '/',  /* A forward slash.           */
  TASM_SPECIAL_TYPE_COMMENT_STAR    = '*',  /* An asetersk.               */
  TASM_SPECIAL_TYPE_QUOTE           = '\'', /* Begin a character literal. */
  TASM_SPECIAL_TYPE_COUNT = 1 << 8
} SpecialType;

static char tasm_special_types[] =
  {
    TASM_SPECIAL_TYPE_ARGS_OPEN, TASM_SPECIAL_TYPE_ARGS_CLOSE,
    TASM_SPECIAL_TYPE_MEM_OPEN, TASM_SPECIAL_TYPE_MEM_CLOSE,
    TASM_SPECIAL_TYPE_BLOCK_OPEN, TASM_SPECIAL_TYPE_BLOCK_CLOSE,
    TASM_SPECIAL_TYPE_ARGS_SEP, TASM_SPECIAL_TYPE_ARGS_END,
    TASM_SPECIAL_TYPE_ARGS_DEF, TASM_SPECIAL_TYPE_COMMENT_SLASH,
    TASM_SPECIAL_TYPE_COMMENT_STAR,
    TASM_SPECIAL_TYPE_QUOTE
  };

static char tasm_specials[TASM_SPECIAL_TYPE_COUNT];

typedef enum {
  TASM_TYPE_NAME_TYPE_8_BIT = 0,
  TASM_TYPE_NAME_TYPE_16_BIT,
  TASM_TYPE_NAME_TYPE_32_BIT,
  TASM_TYPE_NAME_TYPE_64_BIT,
  TASM_TYPE_NAME_TYPE_COUNT
} TypeNameType;

static const char *tasm_type_names[] = { "u8", "u16", "u32", "u64" };
static u8 tasm_type_names_as_bits[] = { 8, 16, 32, 64 };

typedef enum {
  TASM_BOOLEAN_TYPE_FALSE = 0,
  TASM_BOOLEAN_TYPE_TRUE,
  TASM_BOOLEAN_TYPE_COUNT
} BooleanType;

static const char *tasm_boolean_names[] = { "false", "true" };

typedef enum {
  TASM_TOKEN_TYPE_NAME = 0,
  TASM_TOKEN_TYPE_SPECIAL,
  TASM_TOKEN_TYPE_KEYWORD,
  TASM_TOKEN_TYPE_INSTRUCTION_NAME,
  TASM_TOKEN_TYPE_REGISTER_NAME,
  TASM_TOKEN_TYPE_TYPE_NAME,
  TASM_TOKEN_TYPE_NUM,
  TASM_TOKEN_TYPE_BOOL,
  TASM_TOKEN_TYPE_LABEL,
  TASM_TOKEN_TYPE_CONSTANT_NAME,
  TASM_TOKEN_TYPE_CHAR,
  TASM_TOKEN_TYPE_MEMORY_REGION_NAME,
  TASM_TOKEN_TYPE_COUNT
} TokenType;

typedef struct {
  TokenType type;
  u32 index;
  const char *first;
  u64 length;
  union {
    InstructionHeader header;
    Operand operand;
    u64 label;
    u64 region_index;
    bool boolean;
  } extra;
} Token;

typedef struct {
  u64 index;
  const Token *definition;
  const Token *name;
} Label;

typedef struct {
  u64 size;
  u64 count;
  const Token *definition;
  const Token *name;
} MemoryRegion;

typedef enum {
  TASM_MEMORY_REGION_CONSTANT_TYPE_SIZE,
  TASM_MEMORY_REGION_CONSTANT_TYPE_ELEMENT_COUNT,
  TASM_MEMORY_REGION_CONSTANT_TYPE_FIRST,
  TASM_MEMORY_REGION_CONSTANT_TYPE_LAST,
  TASM_MEMORY_REGION_CONSTANT_TYPE_COUNT
} MemoryRegionConstantType;

const char *tasm_memory_region_constant_types[] =
  {
    "size", "count", "first", "last"
  };

typedef struct {
  darr_dynarr_make_inside(MemoryRegion);
  u64 size;
  const Token *read;
  const Token *write;
  const Token *name;
} MemorySegment;

darr_dynarr_make(MemorySegment, MemorySegments);

darr_dynarr_make(Label, Labels);

darr_dynarr_make(Token, Tokens);

typedef struct {
  Tokens input;
  Tokens output;
  Tokens syscall;
} TasmSyscalls;

darr_dynarr_make(u16, RegisterNames);

typedef struct {
  darr_dynarr_make_iter_inside(Token);
  Labels labels;
  MemorySegments segments;
  Lexer lexer;
  TasmSyscalls syscalls;
  Token register_name_count;
  Virmat *virmat;
  RegisterNames syscall_register_names;
  VirmatMemorySegmentHeaders segment_headers;
  const char *path;
} Tasm;

VMT_DEF bool tasm_lexer_read_file(Lexer *lexer, const char *path);
VMT_DEF void tasm_specials_setup(void);
VMT_DEF bool tasm_tokenize_file(Tasm *tasm, const char *path);

VMT_DEF bool tasm_tokens_patch_keywords(Tasm *tasm);
VMT_DEF bool tasm_tokens_patch_instruction_names(Tasm *tasm);
VMT_DEF bool tasm_tokens_patch_register_names(Tasm *tasm);
VMT_DEF bool tasm_parse_number(StringView *sv, u64 *num);
VMT_DEF bool tasm_token_patch_number(const Tasm *tasm, Token *token);
VMT_DEF bool tasm_tokens_patch_numbers(Tasm *tasm);
VMT_DEF bool tasm_tokens_patch_booleans(Tasm *tasm);
VMT_DEF bool tasm_tokens_patch_type_names(Tasm *tasm);

VMT_DEF bool tasm_patch_entry_keyword(Tasm *tasm, Token *result);
VMT_DEF bool tasm_memory_region_is_redefinition(Tasm *tasm, MemoryRegion *region, MemorySegment *fallback);
VMT_DEF bool tasm_memory_segment_parse(Tasm *tasm, MemorySegment *segment);
VMT_DEF bool tasm_patch_memory_keyword(Tasm *tasm, Token *result);
VMT_DEF bool tasm_patch_registers_keyword(Tasm *tasm, Token *result);
VMT_DEF bool tasm_patch_stack_pointer_keyword(Tasm *tasm, Token *result, Token register_name_count);
VMT_DEF bool tasm_patch_stack_keyword(Tasm *tasm, Token *result);
VMT_DEF bool tasm_patch_labels(Tasm *tasm);
VMT_DEF void tasm_patch_memory_region_names(Tasm *tasm, u64 region_index, MemoryRegion region);
VMT_DEF void tasm_patch_memory_segments_regions_names(Tasm *tasm);

VMT_DEF bool tasm_patch_option(Tasm *tasm, Token *result, KeywordType option_type, const char *redefinition);
VMT_DEF bool tasm_patch_virmat_options_header_with_keywords(Tasm *tasm, VirmatOptionsHeader *options_header);
VMT_DEF bool tasm_range_current_is_duplication(const Tasm *tasm, const Tokens *range, Token current, const char *duplication);
VMT_DEF bool tasm_parse_range(Tasm *tasm, Tokens *range, const char *duplication);
VMT_DEF bool tasm_patch_range(Tasm *tasm, Tokens *range, KeywordType range_type, const char *redefinition, const char *duplication);
VMT_DEF bool tasm_range_verify(const Tasm *tasm, Tokens range, Token register_name_count, const char *range_item_name);
VMT_DEF void tasm_patch_virmay_syscalls_array_views(Tasm *tasm);
VMT_DEF bool tasm_patch_virmat_syscall_header_with_keywords(Tasm *tasm, VirmatSyscallHeader *syscall_header, Token register_name_count);
VMT_DEF bool tasm_patch_virmat_registers_header_with_keywords(Tasm *tasm, VirmatRegistersHeader *registers_header);
VMT_DEF bool tasm_patch_virmat_code_header_with_keywords(Tasm *tasm, VirmatCodeHeader *code_header);
VMT_DEF bool tasm_patch_virmat_program_header_with_keywords(Tasm *tasm);
VMT_DEF u64 tasm_token_label_as_num(const Tasm *tasm, u64 label_index);
VMT_DEF u64 tasm_token_label_to_num(const Tasm *tasm, const Token *definition);
VMT_DEF u64 tasm_token_memory_region_name_as_num(const Tasm *tasm, u64 region_index);
VMT_DEF u64 tasm_token_memory_region_name_as_num_from_definition(const Tasm *tasm, const Token *definition);
VMT_DEF bool tasm_tokens_parse_instruction_operand(Tasm *tasm, Operand *operand, OperandType *operand_type, bool deref, u8 size, u8 *header);
VMT_DEF bool tasm_tokens_parse_instruction(Tasm *tasm);
VMT_DEF bool tasm_tokens_patch_instructions(Tasm *tasm);
VMT_DEF bool tasm_tokens_patch_constant_names(Tasm *tasm);
VMT_DEF bool tasm_tokens_patch_virmat_memory_segment_headers(Tasm *tasm);

VMT_DEF bool tasm_skip_comment(Tasm *tasm, SpecialType special);
VMT_DEF SpecialType tasm_special_type_get(char c);

VMT_DEF Location tasm_location_get(const Tasm *tasm, const char *first);
VMT_DEF void tasm_location_print_to_stream(FILE *stream, const Tasm *tasm, const char *first);
VMT_DEF void tasm_report_generic_va_list(FILE *stream, const Tasm *tasm, const char *first, const char *report_type, const char *fmt, va_list args);
VMT_DEF void tasm_report_error(const Tasm *tasm, const char *first, const char *fmt, ...);
VMT_DEF void tasm_report_warning(const Tasm *tasm, const char *first, const char *fmt, ...);
VMT_DEF void tasm_report_note(const Tasm *tasm, const char *first, const char *fmt, ...);
VMT_DEF void tasm_report_error_redefinition(const Tasm *tasm, const char *redefinition, const char *original, const char *redefinition_type);
VMT_DEF void tasm_report_error_duplication(const Tasm *tasm, const char *duplication, const char *original, const char *duplication_type);
VMT_DEF bool tasm_check_bounds(const Tasm *tasm, Token max, Token item, const char *item_name, const char *max_name);
VMT_DEF void tasm_token_print(const Tasm *tasm, Token token);

VMT_DEF bool tasm_token_equal_token(Token t1, Token t2);
VMT_DEF bool tasm_token_equal_cstr(Token token, const char *cstr);
VMT_DEF bool tasm_token_starts_with_cstr(Token token, const char *cstr);

VMT_DEF SpecialType tasm_token_special_type_get(Token token);
VMT_DEF KeywordType tasm_token_keyword_type_get(Token token);
VMT_DEF TypeNameType tasm_token_type_name_type_get(Token token);

VMT_DEF const char *tasm_token_type_to_cstr(TokenType type);

VMT_DEF bool tasm_token_expect_token_type(Tasm *tasm, TokenType type);
VMT_DEF bool tasm_token_expect_token_type_two(Tasm *tasm, TokenType t1, TokenType t2);
VMT_DEF bool tasm_token_expect_special(Tasm *tasm, SpecialType special);
VMT_DEF bool tasm_token_expect_special_two(Tasm *tasm, SpecialType s1, SpecialType s2);
VMT_DEF bool tasm_token_expect_keyword(Tasm *tasm, KeywordType keyword);
VMT_DEF bool tasm_token_expect_keyword_two(Tasm *tasm, KeywordType k1, KeywordType k2);
VMT_DEF bool tasm_token_expect_keyword_or_special(Tasm *tasm, KeywordType keyword, SpecialType special);

VMT_DEF StringView tasm_token_to_sv(Token token);

VMT_DEF bool tasm_char_is_num(char c);

VMT_DEF bool tasm_assemble_to_vmt(const char *tasm_source_path, const char *vmt_output_path);

VMT_DEF u64 tasm_index_get(const Tasm *tasm);

#endif /* TASM_H_ */

#ifdef TASM_IMPLEMENTATION

VMT_DEF bool tasm_lexer_read_file(Lexer *lexer, const char *path) {
  String buf;
  memset(&buf, 0, sizeof buf);

  if (!read_from_file(path, &buf)) return false;
  lexer->array = buf.array;
  lexer->count = buf.count;
  lexer->reserved = buf.reserved;
  return true;
}

VMT_DEF void tasm_specials_setup(void) {
  SpecialTypeIndex i;
  u8 index;
  assert(sizeof(tasm_special_types) / sizeof(*tasm_special_types) == TASM_SPECIAL_TYPE_INDEX_COUNT && "update special types");
  memset(tasm_specials, 0, sizeof(tasm_specials));
  for (i = 0; i < TASM_SPECIAL_TYPE_INDEX_COUNT; i++) {
    index = (u8) tasm_special_types[i];
    tasm_specials[index] = (char) index;
  }
}

VMT_DEF bool tasm_skip_comment(Tasm *tasm, SpecialType special) {
  u64 comment_layer_count;
  char *peek;
  if (!darr_iter_next(&tasm->lexer)) {
    tasm_report_error(tasm, tasm->lexer.iter, "improper comment formatting.\n", NULL);
    return false;
  }

  special = tasm_special_type_get(*tasm->lexer.iter);
  if (special == TASM_SPECIAL_TYPE_COMMENT_SLASH) {
    while (darr_iter_next(&tasm->lexer)) {
      if (*tasm->lexer.iter == '\n') break;
    }
    return true;
  }

  if (special != TASM_SPECIAL_TYPE_COMMENT_STAR) {
    tasm_report_error(tasm, tasm->lexer.iter, "character `/` isn't supported outside of comments.\n", NULL);
    return false;
  }
  comment_layer_count = 1;
  while (darr_iter_next(&tasm->lexer)) {
    special = tasm_special_type_get(*tasm->lexer.iter);
    if (special == TASM_SPECIAL_TYPE_COMMENT_SLASH) {
      peek = darr_iter_peek_next(&tasm->lexer);
      assert(peek != NULL);
      special = tasm_special_type_get(*peek);
      if (special == TASM_SPECIAL_TYPE_COMMENT_STAR) {
        if (!darr_iter_next(&tasm->lexer)) {
          tasm_report_error(tasm, tasm->lexer.iter, "badly formatted multi-layered multi-line comment.\n", NULL);
          return false;
        }
        comment_layer_count++;
        continue;
      }
    } else if (special == TASM_SPECIAL_TYPE_COMMENT_STAR) {
      peek = darr_iter_peek_next(&tasm->lexer);
      assert(peek != NULL);
      special = tasm_special_type_get(*peek);
      if (special == TASM_SPECIAL_TYPE_COMMENT_SLASH) {
        if (!darr_iter_next(&tasm->lexer)) {
          tasm_report_error(tasm, tasm->lexer.iter, "end of file in the middle of a multi-line comment.\n", NULL);
          return false;
        }
        comment_layer_count--;
        continue;
      }
    }
    if (comment_layer_count == 0) break;
  }
  return true;
}

VMT_DEF bool tasm_tokenize_file(Tasm *tasm, const char *path) {
  Token token;
  char *peek;
  SpecialType special;
  tasm->path = path;
  if (!tasm_lexer_read_file(&tasm->lexer, path)) return false;
  tasm_specials_setup();
  if (!darr_iter_first(&tasm->lexer)) return false;
  do {
    if (isspace(*tasm->lexer.iter)) continue;
    memset(&token, 0, sizeof(token));
    token.first = tasm->lexer.iter;
    token.length = 1;
    special = tasm_special_type_get(*token.first);
    token.index = special;
    if (special == TASM_SPECIAL_TYPE_QUOTE) {
      if (!darr_iter_next(&tasm->lexer)) {
        tasm_report_error(tasm, tasm->lexer.iter, "character `'` is supposed to start a character literal.\n", NULL);
        return false;
      }
      token.first++;
      token.extra.operand.num = (u64) *token.first;
      if (*tasm->lexer.iter == '\\') {
        if (!darr_iter_next(&tasm->lexer)) {
          tasm_report_error(tasm, tasm->lexer.iter, "expected character literal after escape character `\\`, but got end of file instead.\n", NULL);
          return false;
        }
        token.first++;
        switch (*tasm->lexer.iter) {
        case 'n':
          token.extra.operand.num = '\n';
          break;
        default:
          tasm_report_error(tasm, tasm->lexer.iter, "escape sequence `\\%c` isn't supported.\n", *tasm->lexer.iter, NULL);
          return false;
        }
      }
      if (!darr_iter_next(&tasm->lexer)) {
        tasm_report_error(tasm, tasm->lexer.iter, "expected character `'` to end a character literal, but got end of file instead.\n", NULL);
        return false;
      }
      if (*tasm->lexer.iter != '\'') {
        tasm_report_error(tasm, tasm->lexer.iter, "expected character `'` to end a character literal, but got %c instead.\n", *tasm->lexer.iter, NULL);
        return false;
      }
      token.type = TASM_TOKEN_TYPE_CHAR;
      darr_dynarr_insert(tasm, token);
      continue;
    }
    if (special < TASM_SPECIAL_TYPE_COUNT) {
      /* skip comment here */
      if (special == TASM_SPECIAL_TYPE_COMMENT_SLASH) {
        if (!tasm_skip_comment(tasm, special)) return false;
        continue;
      } else if (special == TASM_SPECIAL_TYPE_COMMENT_STAR) {
        tasm_report_error(tasm, tasm->lexer.iter, "character `*` isn't supported outside of comments.\n", NULL);
        return false;
      }
      token.type = TASM_TOKEN_TYPE_SPECIAL;
      darr_dynarr_insert(tasm, token);
      continue;
    }
    while (darr_iter_next(&tasm->lexer)) {
      if (isspace(*tasm->lexer.iter)) break;
      special = tasm_special_type_get(*tasm->lexer.iter);
      if (special < TASM_SPECIAL_TYPE_COUNT) {
        if (!darr_iter_prev(&tasm->lexer)) {
          tasm_report_error(tasm, tasm->lexer.iter, "failed to go backwards after encountering a special character in the middle of a name.\n", NULL);
          return false;
        }
        break;
      }
      token.length++;
      peek = darr_iter_peek_next(&tasm->lexer);
      if (peek == NULL) break;
      special = tasm_special_type_get(*peek);
      if (special < TASM_SPECIAL_TYPE_COUNT) break;
    }
    darr_dynarr_insert(tasm, token);
  } while(darr_iter_next(&tasm->lexer));
  return true;
}

VMT_DEF bool tasm_tokens_patch_keywords(Tasm *tasm) {
  u64 i, j;
  Token *token;
  const char *keyword;
  for (i = 0; i < TASM_KEYWORD_TYPE_COUNT; i++) {
    keyword = tasm_keywords[i];
    for (j = 0; j < tasm->count; j++) {
      token = tasm->array + j;
      if (token->type != TASM_TOKEN_TYPE_NAME) continue;
      if (!tasm_token_equal_cstr(*token, keyword)) continue;
      token->type = TASM_TOKEN_TYPE_KEYWORD;
      token->index = (KeywordType) i;
      /* tasm_token_print(tasm, *token); */
    }
  }
  return true;
}

VMT_DEF bool tasm_tokens_patch_instruction_names(Tasm *tasm) {
  u64 i, j, k;
  Token *token;
  const char *instruction_name;
  const char *conditional_suffix;
  StringView token_sv;
  for (i = 0; i < VIRMAT_INSTRUCTION_NAME_COUNT; i++) {
    instruction_name = virmat_instruction_names[i];
    for (j = 0; j < tasm->count; j++) {
      token = tasm->array + j;
      token_sv = tasm_token_to_sv(*token);
      if (token->type != TASM_TOKEN_TYPE_NAME) continue;
      if (!sv_starts_with_cstr(token_sv, instruction_name)) continue;
      sv_cut(&token_sv, strlen(instruction_name));
      if (token_sv.length > 0) {
        for (k = 1; k < VIRMAT_INSTRUCTION_CONDITION_COUNT; k++) {
          conditional_suffix = virmat_instruction_name_suffixes[k];
          if (!sv_eq(token_sv, sv_from_cstr(conditional_suffix))) continue;
          token->extra.header.condition = (u8) k;
          break;
        }
        if (token->extra.header.condition != k) continue;
      }
      token->extra.header.name = (u16) i;
      token->type = TASM_TOKEN_TYPE_INSTRUCTION_NAME;
      token->index = (u32) i;
      /* tasm_token_print(tasm, *token); */
    }
  }
  return true;
}

VMT_DEF bool tasm_token_register_name_verify(const Tasm *tasm, Token register_name, u64 name) {
  Token item;
  memset(&item, 0, sizeof item);
  item = register_name;
  item.extra.operand.num = name;
  return tasm_check_bounds(tasm, tasm->register_name_count, item, "register", "register name");
}

VMT_DEF bool tasm_tokens_patch_register_names(Tasm *tasm) {
  u64 i, j, name, index, length, save;
  Token *token;
  const char *register_name;
  StringView token_sv;
  bool success;
  if (tasm->virmat == NULL) return false;
  success = true;
  for (i = 0; i < VIRMAT_REGISTER_TYPE_COUNT; i++) {
    register_name = register_names[i];
    for (j = 0; j < tasm->count; j++) {
      token = tasm->array + j;
      if (token->type != TASM_TOKEN_TYPE_NAME) continue;
      token_sv = tasm_token_to_sv(*token);
      if (!sv_starts_with_cstr(token_sv, register_name)) continue;
      sv_cut(&token_sv, strlen(register_name));
      length = sv_contains(token_sv, '_');
      if (length == 0) continue;
      else if (length < token_sv.length) {
        save = token_sv.length;
        token_sv.length = sv_contains(token_sv, '_');
        length = token_sv.length;
        if (!tasm_parse_number(&token_sv, &name)) continue;
        if (!tasm_token_register_name_verify(tasm, *token, name)) {
          success = false;
          continue;
        }
        token_sv.length = save - length;
        sv_cut_once(&token_sv);
        if (!tasm_parse_number(&token_sv, &index)) continue;
        if (max_indices[i] < index) {
          tasm_report_error(tasm, token->first, "register has index "U64_FMT", but the maximum index for %s type registers is %u.\n", index, register_name, max_indices[i], NULL);
          success = false;
          continue;
        }
      } else {
        if (!tasm_parse_number(&token_sv, &name)) continue;
        if (!tasm_token_register_name_verify(tasm, *token, name)) {
          success = false;
          continue;
        }
        index = 0;
        if (i != VIRMAT_REGISTER_TYPE_64_BIT) {
          tasm_report_error(tasm, token->first, "register index for %s register type must be specified.\n", register_name, NULL);
        }
      }
      if (token_sv.length > 0) continue;

      token->type = TASM_TOKEN_TYPE_REGISTER_NAME;
      token->index = (u32) i;
      token->extra.operand.reg.type = i;
      token->extra.operand.reg.name = (u16) name;
      token->extra.operand.reg.index = (u16) index;
      /* tasm_token_print(tasm, *token); */
    }
  }
  return success;
}

VMT_DEF bool tasm_parse_number(StringView *sv, u64 *num) {
  u64 i, length;
  u64 digit;
  if (!tasm_char_is_num(*sv->first)) return false;
  *num = 0;
  length = 0;
  for (i = 0; i < sv->length; i++) {
    if (!tasm_char_is_num(sv->first[i])) return false;
    digit = (u64) sv->first[i] - '0';
    length++;
    *num *= 10;
    *num += digit;
  }
  sv_cut(sv, length);
  return true;
}

VMT_DEF bool tasm_token_patch_number(const Tasm *tasm, Token *token) {
  u64 i, num, digit, carry;
  if (!tasm_char_is_num(*token->first)) return true;
  num = 0;
  for (i = 0; i < token->length; i++) {
    if (!tasm_char_is_num(token->first[i])) return true;
    digit = (u64) token->first[i] - '0';
    carry = num;
    num *= 10;
    num += digit;
    if (num < carry) {
      tasm_report_error(tasm, token->first, "tasm only handles 64-bit numbers (0-"U64_FMT"). The number %.*s doesn't fit in that size, and tasm has therefore errored out on parsing it.\n", (u64)(-1), (i32) token->length, token->first, NULL);
      return false;
    }
  }
  token->type = TASM_TOKEN_TYPE_NUM;
  token->extra.operand.num = num;
  return true;
}

VMT_DEF bool tasm_tokens_patch_numbers(Tasm *tasm) {
  u64 i;
  Token *token;
  for (i = 0; i < tasm->count; i++) {
    token = tasm->array + i;
    if (token->type != TASM_TOKEN_TYPE_NAME) continue;
    if (!tasm_token_patch_number(tasm, token)) return false;
  }
  return true;
}

VMT_DEF bool tasm_tokens_patch_booleans(Tasm *tasm) {
  u64 i, j;
  Token *token;
  const char *boolean_name;
  assert(sizeof tasm_boolean_names / sizeof *tasm_boolean_names == TASM_BOOLEAN_TYPE_COUNT && "update boolean names");
  for (i = 0; i < TASM_BOOLEAN_TYPE_COUNT; i++) {
    assert(i < 2 && "booleans should be 1 bit");
    boolean_name = tasm_boolean_names[i];
    for (j = 0; j < tasm->count; j++) {
      token = tasm->array + j;
      if (token->type != TASM_TOKEN_TYPE_NAME) continue;
      if (!tasm_token_equal_cstr(*token, boolean_name)) continue;
      token->type = TASM_TOKEN_TYPE_BOOL;
      /* token->extra.boolean = i; */
      token->extra.operand.num = i;
      /* tasm_token_print(tasm, *token); */
    }
  }
  return true;
}

VMT_DEF bool tasm_tokens_patch_type_names(Tasm *tasm) {
  u64 i, j;
  Token *token;
  const char *type_name;
  for (i = 0; i < TASM_TYPE_NAME_TYPE_COUNT; i++) {
    type_name = tasm_type_names[i];
    for (j = 0; j < tasm->count; j++) {
      token = tasm->array + j;
      if (token->type != TASM_TOKEN_TYPE_NAME) continue;
      if (!tasm_token_equal_cstr(*token, type_name)) continue;
      token->type = TASM_TOKEN_TYPE_TYPE_NAME;
      token->index = (u32) i;
      /* tasm_token_print(tasm, *token); */
    }
  }
  return true;
}

VMT_DEF bool tasm_patch_entry_keyword(Tasm *tasm, Token *result) {
  u64 point;
  Token entry;
  bool success;
  point = tasm_index_get(tasm);
  if (!darr_iter_first(tasm)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get the first token.\n", tasm->path);
    return false;
  }
  memset(&entry, 0, sizeof entry);
  success = true;
  do {
    if (tasm->iter->type != TASM_TOKEN_TYPE_KEYWORD) continue;
    if (tasm->iter->index != TASM_KEYWORD_TYPE_ENTRY) continue;
    if (entry.length != 0) {
      tasm_report_error_redefinition(tasm, tasm->iter->first, entry.first, "entry label");
      success = false;
      continue;
    }
    entry = *tasm->iter;
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_DEF)) {
      success = false;
      continue;
    }
    if (!tasm_token_expect_token_type(tasm, TASM_TOKEN_TYPE_LABEL)) {
      success = false;
      continue;
    }
    /* entry.extra.operand.num = tasm_token_label_as_num(tasm, tasm->iter->extra.label); */
    entry.extra.operand.num = tasm->iter->extra.operand.num;
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_END)) continue;
  } while (darr_iter_next(tasm));
  if (!darr_iter_to_index(tasm, point)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get its token to the correct spot.\n", tasm->path);
    return false;
  }
  *result = entry;
  return success;
}

VMT_DEF bool tasm_memory_region_is_redefinition(Tasm *tasm, MemoryRegion *region, MemorySegment *fallback) {
  u64 i, j;
  MemoryRegion *comparison;
  MemorySegment *segment;
  if (tasm->segments.count == 0) {
    for (j = 0; j < fallback->count; j++) {
      comparison = fallback->array + j;
      if (tasm_token_equal_token(*region->name, *comparison->name)) {
        tasm_report_error_redefinition(tasm, region->name->first, comparison->name->first, "memory region");
        return true;
      }
    }
    return false;
  }
  for (i = 0; i < tasm->segments.count; i++) {
    segment = tasm->segments.array + i;
    for (j = 0; j < segment->count; j++) {
      comparison = segment->array + j;
      if (tasm_token_equal_token(*region->name, *comparison->name)) {
        tasm_report_error_redefinition(tasm, region->name->first, comparison->name->first, "memory region");
        return true;
      }
    }
  }
  return false;
}

VMT_DEF bool tasm_memory_segment_parse(Tasm *tasm, MemorySegment *segment) {
  MemoryRegion region;
  Token *peek;
  bool success;
  success = true;
  while (darr_iter_peek_next(tasm) != NULL) {
    memset(&region, 0, sizeof region);
    if (!tasm_token_expect_token_type(tasm, TASM_TOKEN_TYPE_NAME)) {
      success = false;
      continue;
    }
    region.name = tasm->iter;
    if (tasm_memory_region_is_redefinition(tasm, &region, segment)) success = false;
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_DEF)) {
      success = false;
      continue;
    }
    if (!tasm_token_expect_token_type(tasm, TASM_TOKEN_TYPE_TYPE_NAME)) {
      success = false;
      continue;
    }
    switch (tasm_token_type_name_type_get(*tasm->iter)) {
    case TASM_TYPE_NAME_TYPE_8_BIT:
      region.size = 1;
      break;
    case TASM_TYPE_NAME_TYPE_16_BIT:
      region.size = 2;
      break;
    case TASM_TYPE_NAME_TYPE_32_BIT:
      region.size = 4;
      break;
    case TASM_TYPE_NAME_TYPE_64_BIT:
      region.size = 8;
      break;
    case TASM_TYPE_NAME_TYPE_COUNT: default:
      assert(false && "unreachable");
      break;
    }
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_SEP)) {
      success = false;
      continue;
    }
    if (!tasm_token_expect_token_type(tasm, TASM_TOKEN_TYPE_NUM)) {
      success = false;
      continue;
    }
    region.count = tasm->iter->extra.operand.num;
    region.definition = tasm->iter;
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_END)) {
      success = false;
      continue;
    }
    darr_dynarr_insert(segment, region);
    segment->size += region.size * region.count;
    peek = darr_iter_peek_next(tasm);
    if (peek == NULL) {
      tasm_report_error(tasm, tasm->iter->first, "expected more regions or end of segment, but got end of file instead.\n", NULL);
      return false;
    }
    if (peek->type == TASM_TOKEN_TYPE_NAME) continue;
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_BLOCK_CLOSE)) {
      success = false;
      continue;
    }
    break;
  }
  return success;
}

VMT_DEF bool tasm_patch_memory_segment_attributes(Tasm *tasm, MemorySegment *segment) {
  Token *peek;
  while (true) {
    peek = darr_iter_peek_next(tasm);
    if (peek == NULL) {
      tasm_report_error(tasm, tasm->iter->first, "expected names or attributes but got end of file instead.\n", NULL);
      return false;
    }
    if (peek->type == TASM_TOKEN_TYPE_SPECIAL) {
      if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_CLOSE)) return false;
      break;
    } else if (peek->type == TASM_TOKEN_TYPE_KEYWORD) {
      if (!tasm_token_expect_keyword_two(tasm, TASM_KEYWORD_TYPE_READ, TASM_KEYWORD_TYPE_WRITE)) return false;
      if (tasm->iter->index == TASM_KEYWORD_TYPE_READ) {
        if (segment->read) {
          tasm_report_error_duplication(tasm, tasm->iter->first, segment->read->first, "memory segment read attribute");
          return false;
        }
        segment->read = tasm->iter;
      } else if (tasm->iter->index == TASM_KEYWORD_TYPE_WRITE) {
        if (segment->write) {
          tasm_report_error_duplication(tasm, tasm->iter->first, segment->write->first, "memory segment write attribute");
          return false;
        }
        segment->write = tasm->iter;
      }
      if (!tasm_token_expect_special_two(tasm, TASM_SPECIAL_TYPE_ARGS_SEP, TASM_SPECIAL_TYPE_ARGS_CLOSE)) return false;
      if (tasm->iter->index == TASM_SPECIAL_TYPE_ARGS_CLOSE) break;
      peek = darr_iter_peek_next(tasm);
      if (peek == NULL) {
        tasm_report_error(tasm, tasm->iter->first, "expected names or attributes but got end of file instead.\n", NULL);
        return false;
      }
      if (peek->type == TASM_TOKEN_TYPE_SPECIAL) {
        if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_CLOSE)) return false;
        break;
      } else continue;
    } else {
      tasm_report_error(tasm, peek->first, "expected names or attributes but got %s token instead.\n", tasm_token_type_to_cstr(peek->type), NULL);
      return false;
    }
    if (!darr_iter_next(tasm)) break;
  }
  return true;
}

VMT_DEF bool tasm_patch_memory_keyword(Tasm *tasm, Token *result) {
  u64 point;
  Token memory_size;
  MemorySegment segment;
  bool success;
  point = tasm_index_get(tasm);
  if (!darr_iter_first(tasm)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get the first token.\n", tasm->path);
    return false;
  }
  memset(&memory_size, 0, sizeof memory_size);
  success = true;
  do {
    if (tasm->iter->type != TASM_TOKEN_TYPE_KEYWORD) continue;
    if (tasm->iter->index != TASM_KEYWORD_TYPE_MEMORY) continue;
    memset(&segment, 0, sizeof segment);
    segment.name = tasm->iter;
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_OPEN)) {
      success = false;
      continue;
    }
    if (!tasm_patch_memory_segment_attributes(tasm, &segment)) {
      success = false;
      continue;
    }
    if (segment.read == NULL && segment.write == NULL) {
      tasm_report_warning(tasm, tasm->iter->first, "no memory segment attributes found, assuming default attributes: read AND write.\n", NULL);
      segment.read = segment.name;
      segment.write = segment.name;
    }
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_DEF)) {
      success = false;
      continue;
    }
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_BLOCK_OPEN)) {
      success = false;
      continue;
    }
    if (!tasm_memory_segment_parse(tasm, &segment)) {
      success = false;
      continue;
    }
    darr_dynarr_insert(&tasm->segments, segment);
    memory_size.extra.operand.num += segment.size;
  } while (darr_iter_next(tasm));
  if (!darr_iter_to_index(tasm, point)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get its token to the correct spot.\n", tasm->path);
    return false;
  }
  *result = memory_size;
  return success;
}

VMT_DEF bool tasm_patch_registers_keyword(Tasm *tasm, Token *result) {
  u64 u16_min, u16_max, point;
  Token register_name_count;
  bool success;
  point = tasm_index_get(tasm);
  if (!darr_iter_first(tasm)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get the first token.\n", tasm->path);
    return false;
  }
  memset(&register_name_count, 0, sizeof register_name_count);
  success = true;
  u16_min = 1;
  u16_max = u16_min << 16;
  do {
    if (tasm->iter->type != TASM_TOKEN_TYPE_KEYWORD) continue;
    if (tasm->iter->index != TASM_KEYWORD_TYPE_REGISTERS) continue;
    if (register_name_count.length != 0) {
      tasm_report_error_redefinition(tasm, tasm->iter->first, register_name_count.first, "register name count");
      success = false;
      continue;
    }
    register_name_count = *tasm->iter;
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_DEF)) {
      success = false;
      continue;
    }
    if (!tasm_token_expect_token_type(tasm, TASM_TOKEN_TYPE_NUM)) {
      success = false;
      continue;
    }
    register_name_count.extra.operand.num = tasm->iter->extra.operand.num;
    if (register_name_count.extra.operand.num <= u16_min || register_name_count.extra.operand.num > u16_max) {
      tasm_report_error(tasm, tasm->iter->first, "register name count must be greater than "U64_FMT" and no more than "U64_FMT".\n", u16_min, u16_max, NULL);
      success = false;
      continue;
    }
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_END)) continue;
  } while (darr_iter_next(tasm));
  if (!darr_iter_to_index(tasm, point)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get its token to the correct spot.\n", tasm->path);
    return false;
  }
  *result = register_name_count;
  return success;
}

VMT_DEF bool tasm_patch_stack_pointer_keyword(Tasm *tasm, Token *result, Token register_name_count) {
  u64 u16_min, u16_max, point, register_name_max;
  Token stack_pointer;
  bool success;
  point = tasm_index_get(tasm);
  if (!darr_iter_first(tasm)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get the first token.\n", tasm->path);
    return false;
  }
  memset(&stack_pointer, 0, sizeof stack_pointer);
  success = true;
  u16_min = 1;
  u16_max = u16_min << 16;
  register_name_max = register_name_count.extra.operand.num;
  do {
    if (tasm->iter->type != TASM_TOKEN_TYPE_KEYWORD) continue;
    if (tasm->iter->index != TASM_KEYWORD_TYPE_STACK_POINTER) continue;
    if (stack_pointer.length != 0) {
      tasm_report_error_redefinition(tasm, tasm->iter->first, stack_pointer.first, "stack pointer name");
      success = false;
      continue;
    }
    stack_pointer = *tasm->iter;
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_DEF)) {
      success = false;
      continue;
    }
    if (!tasm_token_expect_token_type(tasm, TASM_TOKEN_TYPE_NUM)) {
      success = false;
      continue;
    }
    stack_pointer.extra.operand.num = tasm->iter->extra.operand.num;
    if (stack_pointer.extra.operand.num > u16_max) {
      tasm_report_error(tasm, tasm->iter->first, "stack pointer name must be less than "U64_FMT".\n", u16_max, NULL);
      success = false;
      continue;
    }
    if (stack_pointer.extra.operand.num > register_name_max) {
      tasm_report_error(tasm, tasm->iter->first, "stack pointer name must be less than register name count ("U64_FMT").\n", register_name_max, NULL);
      if (register_name_count.first != NULL) {
        tasm_report_note(tasm, register_name_count.first, "register name count defined here. You may change the quantity defined there, or change the stack pointer name.\n", NULL);
      } else {
        tasm_report_note(tasm, tasm->iter->first, "register name count wasn't defined. You may define a greater quantity than the default ("U64_FMT"), or change the stack pointer name.\n", register_name_count.extra.operand.num, NULL);
      }
      success = false;
      continue;
    }
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_END)) {
      success = false;
      continue;
    }
  } while (darr_iter_next(tasm));
  if (!darr_iter_to_index(tasm, point)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get its token to the correct spot.\n", tasm->path);
    return false;
  }
  *result = stack_pointer;
  return success;
}

VMT_DEF bool tasm_patch_stack_keyword(Tasm *tasm, Token *result) {
  u64 point;
  Token stack_size;
  bool success;
  point = tasm_index_get(tasm);
  if (!darr_iter_first(tasm)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get the first token.\n", tasm->path);
    return false;
  }
  memset(&stack_size, 0, sizeof stack_size);
  success = true;
  do {
    if (tasm->iter->type != TASM_TOKEN_TYPE_KEYWORD) continue;
    if (tasm->iter->index != TASM_KEYWORD_TYPE_STACK) continue;
    if (stack_size.length != 0) {
      tasm_report_error_redefinition(tasm, tasm->iter->first, stack_size.first, "stack size");
      success = false;
      continue;
    }
    stack_size = *tasm->iter;
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_DEF)) {
      success = false;
      continue;
    }
    if (!tasm_token_expect_token_type(tasm, TASM_TOKEN_TYPE_NUM)) {
      success = false;
      continue;
    }
    stack_size.extra.operand.num = tasm->iter->extra.operand.num;
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_END)) {
      success = false;
      continue;
    }
  } while (darr_iter_next(tasm));
  if (!darr_iter_to_index(tasm, point)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get its token to the correct spot.\n", tasm->path);
    return false;
  }
  *result = stack_size;
  return success;
}

VMT_DEF bool tasm_patch_labels(Tasm *tasm) {
  u64 point, i;
  Token *token;
  Label label;
  bool success;
  point = tasm_index_get(tasm);
  if (!darr_iter_first(tasm)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get the first token.\n", tasm->path);
    return false;
  }
  success = true;
  do {
    if (tasm->iter->type != TASM_TOKEN_TYPE_KEYWORD) continue;
    if (tasm->iter->index != TASM_KEYWORD_TYPE_LABEL) continue;
    memset(&label, 0, sizeof label);
    label.index = tasm->labels.count;
    label.definition = tasm->iter;
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_DEF)) {
      success = false;
      continue;
    }
    if (!tasm_token_expect_token_type(tasm, TASM_TOKEN_TYPE_NAME)) {
      if (tasm->iter->type == TASM_TOKEN_TYPE_LABEL) {
        for (i = 0; i < tasm->labels.count; i++) {
          label = tasm->labels.array[i];
          if (label.index == tasm->iter->extra.label) break;
        }
        tasm_report_error_redefinition(tasm, tasm->iter->first, label.definition->first, "label");
      }
      success = false;
      continue;
    }
    label.name = tasm->iter;
    for (i = 0; i < tasm->count; i++) {
      token = tasm->array + i;
      if (token->type != TASM_TOKEN_TYPE_NAME) continue;
      if (!tasm_token_equal_token(*token, *label.name)) continue;
      token->type = TASM_TOKEN_TYPE_LABEL;
      /* token->extra.label = label.index; */
      /* token->extra.operand.num = tasm_token_label_as_num(tasm, label.index); */
      token->extra.operand.num = tasm_token_label_to_num(tasm, label.definition);

    }
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_END)) {
      success = false;
      continue;
    }
    darr_dynarr_insert(&tasm->labels, label);
  } while (darr_iter_next(tasm));
  if (!darr_iter_to_index(tasm, point)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get its token to the correct spot.\n", tasm->path);
    return false;
  }
  return success;
}

VMT_DEF void tasm_patch_memory_region_names(Tasm *tasm, u64 region_index, MemoryRegion region) {
  u64 i;
  StringView region_sv;
  StringView token_sv;
  Token *token;
  MemoryRegionConstantType j;
  const char *memory_region_constant_type;
  assert(sizeof tasm_memory_region_constant_types / sizeof *tasm_memory_region_constant_types == TASM_MEMORY_REGION_CONSTANT_TYPE_COUNT && "update tasm memory region constant types");
  memset(&region_sv, 0, sizeof region_sv);
  region_sv = tasm_token_to_sv(*region.name);
  for (i = 0; i < tasm->count; i++) {
    token = tasm->array + i;
    if (token->type != TASM_TOKEN_TYPE_NAME) continue;
    memset(&token_sv, 0, sizeof token_sv);
    token_sv = tasm_token_to_sv(*token);
    if (!sv_starts_with_sv(token_sv, region_sv)) continue;
    sv_cut(&token_sv, region_sv.length);
    if (token_sv.length == 0) {
      token->type = TASM_TOKEN_TYPE_MEMORY_REGION_NAME;
      token->extra.operand.num = tasm_token_memory_region_name_as_num(tasm, region_index);
      continue;
    }
    if (*token_sv.first != '.') continue;
    sv_cut(&token_sv, 1);
    for (j = 0; j < TASM_MEMORY_REGION_CONSTANT_TYPE_COUNT; j++) {
      memory_region_constant_type = tasm_memory_region_constant_types[j];
      if (!sv_starts_with_cstr(token_sv, memory_region_constant_type)) continue;
      sv_cut(&token_sv, strlen(memory_region_constant_type));
      if (token_sv.length > 0) continue;
      token->type = TASM_TOKEN_TYPE_CONSTANT_NAME;
      switch (j) {
      case TASM_MEMORY_REGION_CONSTANT_TYPE_SIZE:
        token->extra.operand.num = region.size * region.count;
        break;
      case TASM_MEMORY_REGION_CONSTANT_TYPE_ELEMENT_COUNT:
        token->extra.operand.num = region.count;
        break;
      case TASM_MEMORY_REGION_CONSTANT_TYPE_FIRST:
        token->extra.operand.num = tasm_token_memory_region_name_as_num(tasm, region_index);
        token->type = TASM_TOKEN_TYPE_MEMORY_REGION_NAME;
        break;
      case TASM_MEMORY_REGION_CONSTANT_TYPE_LAST:
        token->extra.operand.num = tasm_token_memory_region_name_as_num(tasm, region_index)+ region.size * region.count;
        token->type = TASM_TOKEN_TYPE_MEMORY_REGION_NAME;
        break;
      case TASM_MEMORY_REGION_CONSTANT_TYPE_COUNT: default:
        assert(false && "unreachable");
        break;
      }
    }
  }
}

VMT_DEF void tasm_patch_memory_segments_regions_names(Tasm *tasm) {
  u64 i, j, region_index;
  const MemorySegment *segment;
  MemoryRegion region;
  memset(&region, 0, sizeof region);
  region_index = 0;
  for (i = 0; i < tasm->segments.count; i++) {
    segment = tasm->segments.array + i;
    for (j = 0; j < segment->count; j++) {
      region = segment->array[j];
      tasm_patch_memory_region_names(tasm, region_index, region);
      region_index++;
    }
  }
}

VMT_DEF bool tasm_patch_option(Tasm *tasm, Token *result, KeywordType option_type, const char *redefinition) {
  u64 point;
  Token option;
  bool success;
  point = tasm_index_get(tasm);
  if (!darr_iter_first(tasm)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get the first token.\n", tasm->path);
    return false;
  }
  memset(&option, 0, sizeof option);
  success = true;
  do {
    if (tasm->iter->type != TASM_TOKEN_TYPE_KEYWORD) continue;
    if (tasm->iter->index != option_type) continue;
    if (option.length != 0) {
      tasm_report_error_redefinition(tasm, tasm->iter->first, option.first, redefinition);
      success = false;
      continue;
    }
    option = *tasm->iter;
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_DEF)) {
      success = false;
      continue;
    }
    if (!tasm_token_expect_token_type(tasm, TASM_TOKEN_TYPE_BOOL)) {
      success = false;
      continue;
    }
    option.extra.boolean = tasm->iter->extra.boolean;
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_END)) {
      success = false;
      continue;
    }
  } while (darr_iter_next(tasm));
  if (!darr_iter_to_index(tasm, point)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get its token to the correct spot.\n", tasm->path);
    return false;
  }
  *result = option;
  return success;
}

VMT_DEF bool tasm_patch_virmat_options_header_with_keywords(Tasm *tasm, VirmatOptionsHeader *options_header) {
  u64 point;
  Token is_sandboxed, is_compressed, use_assertions, use_validation;
  bool is_sandboxed_default, is_compressed_default;
  bool use_assertions_default, use_validation_default;
  bool success;
  point = tasm_index_get(tasm);
  if (!darr_iter_first(tasm)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get the first token.\n", tasm->path);
    return false;
  }
  memset(&is_sandboxed, 0, sizeof is_sandboxed);
  memset(&is_compressed, 0, sizeof is_compressed);
  memset(&use_assertions, 0, sizeof use_assertions);
  memset(&use_validation, 0, sizeof use_validation);
  success = true;
  is_sandboxed_default = false;
  is_compressed_default = false;
  use_assertions_default = true;
  use_validation_default = true;
  if (!tasm_patch_option(tasm, &is_sandboxed, TASM_KEYWORD_TYPE_SANDBOX, "sandbox option")) success = false;
  if (is_sandboxed.length == 0) {
    tasm_report_warning(tasm, tasm->iter->first, "no sandbox option found, assuming default value: %s.\n", tasm_boolean_names[is_sandboxed_default], NULL);
    is_sandboxed.extra.operand.num = is_sandboxed_default;
  }
  if (!tasm_patch_option(tasm, &is_compressed, TASM_KEYWORD_TYPE_COMPRESSION, "compression option")) success = false;
  if (is_compressed.length == 0) {
    tasm_report_warning(tasm, tasm->iter->first, "no compression option found, assuming default value: %s.\n", tasm_boolean_names[is_compressed_default], NULL);
    is_compressed.extra.operand.num = is_compressed_default;
  }
  if (!tasm_patch_option(tasm, &use_assertions, TASM_KEYWORD_TYPE_ASSERTIONS, "assertions option")) success = false;
  if (use_assertions.length == 0) {
    tasm_report_warning(tasm, tasm->iter->first, "no assertions option found, assuming default value: %s.\n", tasm_boolean_names[use_assertions_default], NULL);
    use_assertions.extra.operand.num = use_assertions_default;
  }
  if (!tasm_patch_option(tasm, &use_validation, TASM_KEYWORD_TYPE_VALIDATION, "assertions option")) success = false;
  if (use_validation.length == 0) {
    tasm_report_warning(tasm, tasm->iter->first, "no validation option found, assuming default value: %s.\n", tasm_boolean_names[use_validation_default], NULL);
    use_validation.extra.operand.num = use_validation_default;
  }
  if (!darr_iter_to_index(tasm, point)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get its token to the correct spot.\n", tasm->path);
    return false;
  }
  *options_header = virmat_options_header_make(is_sandboxed.extra.boolean, is_compressed.extra.boolean, use_assertions.extra.boolean, use_validation.extra.boolean);
  return success;
}

VMT_DEF bool tasm_range_current_is_duplication(const Tasm *tasm, const Tokens *range, Token current, const char *duplication) {
  u64 i;
  Token comparison;
  for (i = 0; i < range->count; i++) {
    memset(&comparison, 0, sizeof comparison);
    comparison = range->array[i];
    if (tasm_token_equal_token(comparison, current)) {
      tasm_report_error_duplication(tasm, current.first, comparison.first, duplication);
      return false;
    }
  }
  return true;
}

VMT_DEF bool tasm_parse_range(Tasm *tasm, Tokens *range, const char *duplication) {
  Token current;
  Token *peek;
  bool success;
  success = true;
  while (true) {
    memset(&current, 0, sizeof current);
    if (!tasm_token_expect_token_type(tasm, TASM_TOKEN_TYPE_NUM)) return false;
    current = *tasm->iter;
    if (tasm_range_current_is_duplication(tasm, range, current, duplication)) {
      success = false;
    }
    darr_dynarr_insert(range, current);
    if (!tasm_token_expect_special_two(tasm, TASM_SPECIAL_TYPE_ARGS_SEP, TASM_SPECIAL_TYPE_MEM_CLOSE)) return false;
    if (tasm->iter->index == TASM_SPECIAL_TYPE_ARGS_SEP) {
      peek = darr_iter_peek_next(tasm);
      if (peek == NULL) continue;
      if (peek->type == TASM_TOKEN_TYPE_SPECIAL) {
        if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_MEM_CLOSE)) return false;
        break;
      }
    } else if (tasm->iter->index == TASM_SPECIAL_TYPE_MEM_CLOSE) break;
    else assert(false && "unreachable");
  }
  return success;
}

VMT_DEF bool tasm_patch_range(Tasm *tasm, Tokens *range, KeywordType range_type, const char *redefinition, const char *duplication) {
  u64 point;
  Token range_token;
  bool success;
  point = tasm_index_get(tasm);
  if (!darr_iter_first(tasm)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get the first token.\n", tasm->path);
    return false;
  }
  memset(&range_token, 0, sizeof range_token);
  success = true;
  do {
    if (tasm->iter->type != TASM_TOKEN_TYPE_KEYWORD) continue;
    if (tasm->iter->index != range_type) continue;
    if (range_token.length != 0) {
      tasm_report_error_redefinition(tasm, tasm->iter->first, range_token.first, redefinition);
      success = false;
      continue;
    }
    range_token = *tasm->iter;
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_DEF)) {
      success = false;
      continue;
    }
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_MEM_OPEN)) {
      success = false;
      continue;
    }
    if (!tasm_parse_range(tasm, range, duplication)) {
      success = false;
      continue;
    }
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_END)) {
      success = false;
      continue;
    }
  } while (darr_iter_next(tasm));
  if (!darr_iter_to_index(tasm, point)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get its token to the correct spot.\n", tasm->path);
    return false;
  }
  return success;
}

VMT_DEF bool tasm_range_verify(const Tasm *tasm, Tokens range, Token register_name_count, const char *range_item_name) {
  u64 i;
  bool success;
  Token current;
  success = true;
  for (i = 0; i < range.count; i++) {
    memset(&current, 0, sizeof current);
    current = range.array[i];
    if (!tasm_check_bounds(tasm, register_name_count, current, range_item_name, "register name")) success = false;
  }
  return success;
}

VMT_DEF void tasm_patch_virmay_syscalls_array_views(Tasm *tasm) {
  VirmatArrayView input, output, syscall;
  Token current;
  u64 i, u16_max, register_max, syscall_max;
  u16 name;
  u16 *cursor;
  memset(&input, 0, sizeof input);
  memset(&output, 0, sizeof output);
  memset(&syscall, 0, sizeof syscall);
  u16_max = 1 << 16;
  register_max = tasm->register_name_count.extra.operand.num;
  assert(register_max < u16_max && "unreachable");
  syscall_max = 0;
  for (i = 0; i < tasm->syscalls.syscall.count; i++) {
    current = tasm->syscalls.syscall.array[i];
    if (current.extra.operand.num > syscall_max) syscall_max = current.extra.operand.num;
  }
  assert(syscall_max < u16_max && "unreachable");
  input.count = tasm->syscalls.input.count;
  output.count = tasm->syscalls.output.count;
  syscall.count = tasm->syscalls.syscall.count;
  darr_dynarr_reserve(&tasm->syscall_register_names, input.count + output.count + syscall.count);
  cursor = tasm->syscall_register_names.array;
  input.start = cursor;
  if (input.count == 0) input.start = NULL;
  cursor += input.count;
  output.start = cursor;
  if (output.count == 0) output.start = NULL;
  cursor += output.count;
  syscall.start = cursor;
  if (syscall.count == 0) syscall.start = NULL;

  for (i = 0; i < tasm->syscalls.input.count; i++) {
    memset(&current, 0, sizeof current);
    current = tasm->syscalls.input.array[i];
    assert(current.extra.operand.num < register_max && "unreachable");
    name = (u16) current.extra.operand.num;
    darr_dynarr_insert(&tasm->syscall_register_names, name);
  }

  for (i = 0; i < tasm->syscalls.output.count; i++) {
    memset(&current, 0, sizeof current);
    current = tasm->syscalls.output.array[i];
    assert(current.extra.operand.num < register_max && "unreachable");
    name = (u16) current.extra.operand.num;
    darr_dynarr_insert(&tasm->syscall_register_names, name);
  }

  for (i = 0; i < tasm->syscalls.syscall.count; i++) {
    memset(&current, 0, sizeof current);
    current = tasm->syscalls.syscall.array[i];
    assert(current.extra.operand.num < register_max && "unreachable");
    name = (u16) current.extra.operand.num;
    darr_dynarr_insert(&tasm->syscall_register_names, name);
  }

  tasm->virmat->syscalls = virmat_syscalls_make(input, output, syscall);
}

VMT_DEF bool tasm_patch_virmat_syscall_header_with_keywords(Tasm *tasm, VirmatSyscallHeader *syscall_header, Token register_name_count) {
  u64 point;
  VirmatNameHeader input, output, syscall;
  bool success;
  u64 program_header_size, segment_headers_size, headers_total, start;
  point = tasm_index_get(tasm);
  if (!darr_iter_first(tasm)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get the first token.\n", tasm->path);
    return false;
  }
  memset(&input, 0, sizeof input);
  memset(&output, 0, sizeof output);
  memset(&syscall, 0, sizeof syscall);
  success = true;

  tasm_patch_range(tasm, &tasm->syscalls.input, TASM_KEYWORD_TYPE_INPUT_NAMES, "syscall input names", "syscall input name");
  tasm_patch_range(tasm, &tasm->syscalls.output, TASM_KEYWORD_TYPE_OUTPUT_NAMES, "syscall output names", "syscall output name");
  tasm_patch_range(tasm, &tasm->syscalls.syscall, TASM_KEYWORD_TYPE_SYSCALL_NAMES, "syscall names", "syscall name");
  if (!darr_iter_to_index(tasm, point)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get its token to the correct spot.\n", tasm->path);
    return false;
  }
  if (!tasm_range_verify(tasm, tasm->syscalls.input, register_name_count, "syscalll input")) success = false;
  if (!tasm_range_verify(tasm, tasm->syscalls.output, register_name_count, "syscalll output")) success = false;
  if (!tasm_range_verify(tasm, tasm->syscalls.syscall, register_name_count, "syscalll")) success = false;

  program_header_size = sizeof tasm->virmat->program_header;
  segment_headers_size = sizeof *tasm->virmat->segment_headers.array * tasm->segments.count;
  headers_total = program_header_size + segment_headers_size;
  start = headers_total;
  input = virmat_name_header_make((u16) start, (u16) tasm->syscalls.input.count);
  start += tasm->syscalls.input.count * sizeof *tasm->virmat->syscalls.input.start;
  output = virmat_name_header_make((u16) start, (u16) tasm->syscalls.output.count);
  start += tasm->syscalls.output.count * sizeof *tasm->virmat->syscalls.output.start;
  syscall = virmat_name_header_make((u16) start, (u16) tasm->syscalls.syscall.count);
  start += tasm->syscalls.syscall.count * sizeof *tasm->virmat->syscalls.syscall.start;
  *syscall_header = virmat_syscall_header_make(input, output, syscall);
  tasm_patch_virmay_syscalls_array_views(tasm);
  return success;
}

VMT_DEF bool tasm_patch_virmat_registers_header_with_keywords(Tasm *tasm, VirmatRegistersHeader *registers_header) {
  u16 register_name_count_default, stack_pointer_name_default;
  Token register_name_count, stack_pointer_name;
  u64 point;
  VirmatSyscallHeader syscall_header;
  bool success;
  point = tasm_index_get(tasm);
  if (!darr_iter_first(tasm)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get the first token.\n", tasm->path);
    return false;
  }
  memset(&register_name_count, 0, sizeof register_name_count);
  memset(&stack_pointer_name, 0, sizeof stack_pointer_name);
  memset(&syscall_header, 0, sizeof syscall_header);
  success = true;
  register_name_count_default = 16;
  stack_pointer_name_default = 0;
  if (!tasm_patch_registers_keyword(tasm, &register_name_count)) success = false;
  if (register_name_count.length == 0) {
    tasm_report_warning(tasm, tasm->iter->first, "no register name count found, assuming default value: %u.\n", register_name_count_default, NULL);
    register_name_count.extra.operand.num = register_name_count_default;
    register_name_count.first = tasm->iter->first;
    register_name_count.length = 0;
  }
  tasm->register_name_count = register_name_count;
  if (!tasm_patch_stack_pointer_keyword(tasm, &stack_pointer_name, register_name_count)) success = false;
  if (stack_pointer_name.length == 0) {
    tasm_report_warning(tasm, tasm->iter->first, "no stack pointer name found, assuming default value: %u.\n", stack_pointer_name_default, NULL);
    stack_pointer_name.extra.operand.num = stack_pointer_name_default;
  }
  if (!darr_iter_to_index(tasm, point)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get its token to the correct spot.\n", tasm->path);
    return false;
  }
  if (!tasm_patch_virmat_syscall_header_with_keywords(tasm, &syscall_header, register_name_count)) success = false;
  *registers_header = virmat_registers_header_make(register_name_count.extra.operand.num, stack_pointer_name.extra.operand.num, syscall_header);
  return success;
}

VMT_DEF bool tasm_patch_virmat_code_header_with_keywords(Tasm *tasm, VirmatCodeHeader *code_header) {
  u64 point, stack_size_default, entry_default_value, i, instructions_count;
  Token stack_size, entry;
  Token token;
  bool success;
  point = tasm_index_get(tasm);
  if (!darr_iter_first(tasm)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get the first token.\n", tasm->path);
    return false;
  }
  memset(&stack_size, 0, sizeof stack_size);
  memset(&entry, 0, sizeof entry);
  success = true;
  stack_size_default = 1024;
  entry_default_value = 0;
  instructions_count = 0;
  if (!tasm_patch_entry_keyword(tasm, &entry)) success = false;
  if (entry.length == 0) {
    tasm_report_warning(tasm, tasm->iter->first, "no entry label found, assuming default value: instruction index "U64_FMT".\n", entry_default_value, NULL);
    entry.extra.operand.num = entry_default_value;
  }
  if (!tasm_patch_stack_keyword(tasm, &stack_size)) success = false;
  if (stack_size.length == 0) {
    tasm_report_warning(tasm, tasm->iter->first, "no stack size found, assuming default value: "U64_FMT".\n", stack_size_default, NULL);
    stack_size.extra.operand.num = stack_size_default;
  }
  if (!darr_iter_to_index(tasm, point)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get its token to the correct spot.\n", tasm->path);
    return false;
  }
  for (i = 0; i < tasm->count; i++) {
    token = tasm->array[i];
    if (token.type != TASM_TOKEN_TYPE_INSTRUCTION_NAME) continue;
    instructions_count++;
  }
  *code_header = virmat_code_header_make(stack_size.extra.operand.num, instructions_count, entry.extra.operand.num);
  return success;
}

VMT_DEF bool tasm_patch_virmat_program_header_with_keywords(Tasm *tasm) {
  u64 point;
  Token memory_size;
  VirmatOptionsHeader options_header;
  VirmatRegistersHeader registers_header;
  VirmatCodeHeader code_header;
  bool success;
  point = tasm_index_get(tasm);
  if (!darr_iter_first(tasm)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get the first token.\n", tasm->path);
    return false;
  }
  memset(&memory_size, 0, sizeof memory_size);
  memset(&options_header, 0, sizeof options_header);
  memset(&registers_header, 0, sizeof registers_header);
  memset(&code_header, 0, sizeof code_header);
  success = true;
  if (!tasm_patch_virmat_options_header_with_keywords(tasm, &options_header)) success = false;
  if (!tasm_patch_labels(tasm)) success = false;
  if (!tasm_patch_virmat_code_header_with_keywords(tasm, &code_header)) success = false;
  if (!tasm_patch_memory_keyword(tasm, &memory_size)) success = false;
  tasm_patch_memory_segments_regions_names(tasm);
  if (!tasm_patch_virmat_registers_header_with_keywords(tasm, &registers_header)) success = false;
  if (!darr_iter_to_index(tasm, point)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get its token to the correct spot.\n", tasm->path);
    return false;
  }
  tasm->virmat->program_header = virmat_program_header_make(options_header, registers_header, code_header, tasm->segments.count);
  return success;
}

VMT_DEF u64 tasm_token_label_as_num(const Tasm *tasm, u64 label_index) {
  Token *token;
  Label label;
  u64 result;
  assert(label_index < tasm->labels.count && "invalid label: label index is out of bounds");
  memset(&label, 0, sizeof label);
  label = tasm->labels.array[label_index];
  assert(label.definition < tasm->array + tasm->count && "invalid label: label definition is out of bounds");
  result = 0;
  for (token = tasm->array; token < label.definition; token++) {
    if (token->type != TASM_TOKEN_TYPE_INSTRUCTION_NAME) continue;
    result++;
  }
  return result;
}

VMT_DEF u64 tasm_token_label_to_num(const Tasm *tasm, const Token *definition) {
  Token *token;
  u64 result;
  assert(definition < tasm->array + tasm->count && "invalid label: label definition is out of bounds");
  result = 0;
  for (token = tasm->array; token < definition; token++) {
    if (token->type != TASM_TOKEN_TYPE_INSTRUCTION_NAME) continue;
    result++;
  }
  return result;
}

VMT_DEF u64 tasm_token_memory_region_name_as_num(const Tasm *tasm, u64 region_index) {
  u64 i, j, result;
  MemorySegment segment;
  MemoryRegion region;
  result = 0;
  for (i = 0; i < tasm->segments.count; i++) {
    memset(&segment, 0, sizeof segment);
    segment = tasm->segments.array[i];
    if (region_index >= segment.count) {
      region_index -= segment.count;
      result += segment.size;
      continue;
    }
    assert(region_index < segment.count && "invalid region index");
    for (j = 0; j < region_index; j++) {
      memset(&region, 0, sizeof region);
      region = segment.array[i];
      result += region.size * region.count;
    }
    break;
  }
  return result;
}

VMT_DEF u64 tasm_token_memory_region_name_as_num_from_definition(const Tasm *tasm, const Token *definition) {
  u64 i, j, result;
  MemorySegment segment;
  MemoryRegion region;
  result = 0;
  for (i = 0; i < tasm->segments.count; i++) {
    memset(&segment, 0, sizeof segment);
    segment = tasm->segments.array[i];
    for (j = 0; j < segment.count; j++) {
      memset(&region, 0, sizeof region);
      region = segment.array[i];
      if (region.definition == definition) return result;
      result += region.size * region.count;
    }
  }

  assert(false && "unreachable");
}

VMT_DEF bool tasm_tokens_parse_instruction_operand(Tasm *tasm, Operand *operand, OperandType *operand_type, bool deref, u8 size, u8 *header) {
  switch (tasm->iter->type) {
  case TASM_TOKEN_TYPE_NAME:
  case TASM_TOKEN_TYPE_SPECIAL:
  case TASM_TOKEN_TYPE_KEYWORD:
  case TASM_TOKEN_TYPE_INSTRUCTION_NAME:
    tasm_report_error(tasm, tasm->iter->first, "%s type token cannot be used as an operand.\n", tasm_token_type_to_cstr(tasm->iter->type), NULL);
    return false;
  case TASM_TOKEN_TYPE_REGISTER_NAME:
    *operand = tasm->iter->extra.operand;
    *operand_type = VIRMAT_OPERAND_TYPE_REG;
    break;
  case TASM_TOKEN_TYPE_TYPE_NAME:
    assert(false && "unreachable");
    break;
  case TASM_TOKEN_TYPE_NUM:
  case TASM_TOKEN_TYPE_BOOL:
  case TASM_TOKEN_TYPE_LABEL:
  case TASM_TOKEN_TYPE_CONSTANT_NAME:
  case TASM_TOKEN_TYPE_CHAR:
    if (deref) {
      tasm_report_error(tasm, tasm->iter->first, "%s type operand cannot be dereferenced", tasm_token_type_to_cstr(tasm->iter->type), NULL);
      return false;
    }
    *operand = tasm->iter->extra.operand;
    *operand_type = VIRMAT_OPERAND_TYPE_NUM;
    break;
  case TASM_TOKEN_TYPE_MEMORY_REGION_NAME:
    *operand = tasm->iter->extra.operand;
    *operand_type = VIRMAT_OPERAND_TYPE_MEM;
    break;
  case TASM_TOKEN_TYPE_COUNT: default:
    assert(false && "unreachable");
    break;
  }
  *header = virmat_instruction_header_make(deref, size);
  return true;
}

VMT_DEF bool tasm_tokens_parse_instruction(Tasm *tasm) {
  Token *peek;
  Token instruction;
  Operand operands[OPERANDS_COUNT];
  OperandType operand_types[OPERANDS_COUNT];
  u64 i, operands_count;
  bool deref;
  u8 size;
  assert(sizeof tasm_type_names_as_bits / sizeof *tasm_type_names_as_bits == TASM_TYPE_NAME_TYPE_COUNT && "update type names as bits");
  if (tasm->iter->type != TASM_TOKEN_TYPE_INSTRUCTION_NAME) return false;
  memset(&instruction, 0, sizeof instruction);
  instruction = *tasm->iter;
  if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_OPEN)) return false;
  memset(operands, 0, sizeof operands);
  memset(operand_types, 0, sizeof operand_types);
  operands_count = 0;
  for (i = 0; i < OPERANDS_COUNT; i++) {
    deref = false;
    size = 64;
    peek = darr_iter_peek_next(tasm);
    if (peek == NULL) return false;
    if (peek->type == TASM_TOKEN_TYPE_SPECIAL) {
      if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_CLOSE)) return false;
      if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_END)) return false;
      break;
    } else if (peek->type == TASM_TOKEN_TYPE_TYPE_NAME) {
      if (!darr_iter_next(tasm)) return false;
      size = tasm_type_names_as_bits[tasm->iter->index];
      deref = true;
      if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_MEM_OPEN)) return false;
    }
    if (!darr_iter_next(tasm)) return false;
    if (!tasm_tokens_parse_instruction_operand(tasm, operands + i, operand_types + i, deref, size, instruction.extra.header.headers + i)) return false;
    if (deref) {
      if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_MEM_CLOSE)) return false;
    }
    operands_count++;
    if (!tasm_token_expect_special_two(tasm, TASM_SPECIAL_TYPE_ARGS_SEP, TASM_SPECIAL_TYPE_ARGS_CLOSE)) return false;
    if (tasm->iter->index == TASM_SPECIAL_TYPE_ARGS_CLOSE) {
      if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_END)) return false;
      break;
    }
  }

  if (operands_count == 0) {
    instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_NO_OPERANDS;
    virmat_insert_instruction(tasm->virmat, instruction.extra.header, operands);
    return true;
  }

  assert(OPERANDS_COUNT == 3 && "operands count out of sync");

  switch (operand_types[0]) {
  case VIRMAT_OPERAND_TYPE_NONE:
    assert(false && "unreachable");
    break;
  case VIRMAT_OPERAND_TYPE_NUM:
    if (operands_count > 1) {
      tasm_report_error(tasm, instruction.first, "a number can be a source, but not a destination.\n", NULL);
      return false;
    }
    instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_NUM;
    break;
  case VIRMAT_OPERAND_TYPE_MEM:
    if (operands_count == 1) {
      instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_MEM;
    } else if (operands_count == 2) {
      switch (operand_types[1]) {
      case VIRMAT_OPERAND_TYPE_NONE:
        assert(false && "unreachable");
        break;
      case VIRMAT_OPERAND_TYPE_NUM:
        instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_MEM_NUM;
        break;
      case VIRMAT_OPERAND_TYPE_MEM:
        instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_MEM_MEM;
        break;
      case VIRMAT_OPERAND_TYPE_REG:
        instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_MEM_REG;
        break;
      case VIRMAT_OPERAND_TYPE_COUNT: default:
        assert(false && "unreachable");
        break;
      }
    } else if (operands_count == 3) {
      switch (operand_types[1]) {
      case VIRMAT_OPERAND_TYPE_NONE:
        assert(false && "unreachable");
        break;
      case VIRMAT_OPERAND_TYPE_NUM:
        switch (operand_types[2]) {
        case VIRMAT_OPERAND_TYPE_NONE:
          assert(false && "unreachable");
          break;
        case VIRMAT_OPERAND_TYPE_NUM:
          instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_MEM_NUM_NUM;
          break;
        case VIRMAT_OPERAND_TYPE_MEM:
          instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_MEM_NUM_MEM;
          break;
        case VIRMAT_OPERAND_TYPE_REG:
          instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_MEM_NUM_REG;
          break;
        case VIRMAT_OPERAND_TYPE_COUNT: default:
          assert(false && "unreachable");
          break;
        }
        break;
      case VIRMAT_OPERAND_TYPE_MEM:
        switch (operand_types[2]) {
        case VIRMAT_OPERAND_TYPE_NONE:
          assert(false && "unreachable");
          break;
        case VIRMAT_OPERAND_TYPE_NUM:
          instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_MEM_MEM_NUM;
          break;
        case VIRMAT_OPERAND_TYPE_MEM:
          instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_MEM_MEM_MEM;
          break;
        case VIRMAT_OPERAND_TYPE_REG:
          instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_MEM_MEM_REG;
          break;
        case VIRMAT_OPERAND_TYPE_COUNT: default:
          assert(false && "unreachable");
          break;
        }
        break;
      case VIRMAT_OPERAND_TYPE_REG:
        switch (operand_types[2]) {
        case VIRMAT_OPERAND_TYPE_NONE:
          assert(false && "unreachable");
          break;
        case VIRMAT_OPERAND_TYPE_NUM:
          instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_MEM_REG_NUM;
          break;
        case VIRMAT_OPERAND_TYPE_MEM:
          instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_MEM_REG_MEM;
          break;
        case VIRMAT_OPERAND_TYPE_REG:
          instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_MEM_REG_REG;
          break;
        case VIRMAT_OPERAND_TYPE_COUNT: default:
          assert(false && "unreachable");
          break;
        }
        break;
      case VIRMAT_OPERAND_TYPE_COUNT: default:
        assert(false && "unreachable");
        break;
      }
    } else assert(false && "unreachable");
    break;
  case VIRMAT_OPERAND_TYPE_REG:
    if (operands_count == 1) {
      instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_REG;
    } else if (operands_count == 2) {
      switch (operand_types[1]) {
      case VIRMAT_OPERAND_TYPE_NONE:
        assert(false && "unreachable");
        break;
      case VIRMAT_OPERAND_TYPE_NUM:
        instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_REG_NUM;
        break;
      case VIRMAT_OPERAND_TYPE_MEM:
        instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_REG_MEM;
        break;
      case VIRMAT_OPERAND_TYPE_REG:
        instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_REG_REG;
        break;
      case VIRMAT_OPERAND_TYPE_COUNT: default:
        assert(false && "unreachable");
        break;
      }
    } else if (operands_count == 3) {
      switch (operand_types[1]) {
      case VIRMAT_OPERAND_TYPE_NONE:
        assert(false && "unreachable");
        break;
      case VIRMAT_OPERAND_TYPE_NUM:
        switch (operand_types[2]) {
          case VIRMAT_OPERAND_TYPE_NONE:
            assert(false && "unreachable");
            break;
        case VIRMAT_OPERAND_TYPE_NUM:
          instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_REG_NUM_NUM;
          break;
        case VIRMAT_OPERAND_TYPE_MEM:
          instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_REG_NUM_MEM;
          break;
        case VIRMAT_OPERAND_TYPE_REG:
          instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_REG_NUM_REG;
          break;
        case VIRMAT_OPERAND_TYPE_COUNT: default:
          assert(false && "unreachable");
          break;
        }
        break;
      case VIRMAT_OPERAND_TYPE_MEM:
        switch (operand_types[2]) {
          case VIRMAT_OPERAND_TYPE_NONE:
            assert(false && "unreachable");
            break;
        case VIRMAT_OPERAND_TYPE_NUM:
          instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_REG_MEM_NUM;
          break;
        case VIRMAT_OPERAND_TYPE_MEM:
          instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_REG_MEM_MEM;
          break;
        case VIRMAT_OPERAND_TYPE_REG:
          instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_REG_MEM_REG;
          break;
        case VIRMAT_OPERAND_TYPE_COUNT: default:
          assert(false && "unreachable");
          break;
        }
        break;
      case VIRMAT_OPERAND_TYPE_REG:
        switch (operand_types[2]) {
          case VIRMAT_OPERAND_TYPE_NONE:
            assert(false && "unreachable");
            break;
        case VIRMAT_OPERAND_TYPE_NUM:
          instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_REG_REG_NUM;
          break;
        case VIRMAT_OPERAND_TYPE_MEM:
          instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_REG_REG_MEM;
          break;
        case VIRMAT_OPERAND_TYPE_REG:
          instruction.extra.header.order = VIRMAT_INSTRUCTION_ORDER_REG_REG_REG;
          break;
        case VIRMAT_OPERAND_TYPE_COUNT: default:
          assert(false && "unreachable");
          break;
        }
        break;
      case VIRMAT_OPERAND_TYPE_COUNT: default:
        assert(false && "unreachable");
        break;
      }
    } else assert(false && "unreachable");
    break;
  case VIRMAT_OPERAND_TYPE_COUNT: default:
    assert(false && "unreachable");
    break;
  }
  virmat_insert_instruction(tasm->virmat, instruction.extra.header, operands);
  return true;
}

VMT_DEF bool tasm_tokens_patch_instructions(Tasm *tasm) {
  u64 point;
  bool success;
  point = tasm_index_get(tasm);
  if (!darr_iter_first(tasm)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get the first token.\n", tasm->path);
    return false;
  }
  success = true;
  do {
    if (tasm->iter->type != TASM_TOKEN_TYPE_INSTRUCTION_NAME) continue;
    if (!tasm_tokens_parse_instruction(tasm)) success = false;
  } while (darr_iter_next(tasm));
  if (!darr_iter_to_index(tasm, point)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get its token to the correct spot.\n", tasm->path);
    return false;
  }
  return success;
}

VMT_DEF bool tasm_tokens_patch_constant_names(Tasm *tasm) {
  u64 point, i;
  Token constant_name, *compare;
  bool success;
  point = tasm_index_get(tasm);
  if (!darr_iter_first(tasm)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get the first token.\n", tasm->path);
    return false;
  }
  memset(&constant_name, 0, sizeof constant_name);
  success = true;
  do {
    if (tasm->iter->type != TASM_TOKEN_TYPE_KEYWORD) continue;
    if (tasm->iter->index != TASM_KEYWORD_TYPE_CONST) continue;
    if (!tasm_token_expect_token_type(tasm, TASM_TOKEN_TYPE_NAME)) {
      success = false;
      continue;
    }
    constant_name = *tasm->iter;
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_DEF)) {
      success = false;
      continue;
    }
    if (!tasm_token_expect_token_type(tasm, TASM_TOKEN_TYPE_NUM)) {
      success = false;
      continue;
    }
    constant_name.extra.operand.num = tasm->iter->extra.operand.num;
    if (!tasm_token_expect_special(tasm, TASM_SPECIAL_TYPE_ARGS_END)) {
      success = false;
      continue;
    }
    for (i = 0; i < tasm->count; i++) {
      compare = tasm->array + i;
      if (compare->type != TASM_TOKEN_TYPE_NAME) continue;
      if (!tasm_token_equal_token(constant_name, *compare)) continue;
      compare->type = TASM_TOKEN_TYPE_CONSTANT_NAME;
      compare->extra.operand.num = constant_name.extra.operand.num;
    }
  } while (darr_iter_next(tasm));
  if (!darr_iter_to_index(tasm, point)) {
    fprintf(stderr, "%s: error: critical lexer error - tasm failed to get its token to the correct spot.\n", tasm->path);
    return false;
  }
  return success;
}

VMT_DEF bool tasm_tokens_patch_virmat_memory_segment_headers(Tasm *tasm) {
  VirmatMemorySegmentHeader header;
  MemorySegment segment;
  u64 i, size, start;
  u8 read, write;
  start = 0;
  for (i = 0; i < tasm->segments.count; i++) {
    memset(&header, 0, sizeof header);
    memset(&segment, 0, sizeof segment);
    read = false;
    write = false;
    segment = tasm->segments.array[i];
    if (segment.read) read = true;
    if (segment.write) write = true;
    size = segment.size;
    header = virmat_memory_segment_make(read, write, size, start);
    darr_dynarr_insert(&tasm->segment_headers, header);
    start += size;
    start += sizeof header;
    virmat_memory_segment_header_validate(header);
  }

  return true;
}

VMT_DEF SpecialType tasm_special_type_get(char c) {
  if (tasm_specials[(u8) c] == 0) return TASM_SPECIAL_TYPE_COUNT;
  return tasm_specials[(u8) c];
}

VMT_DEF Location tasm_location_get(const Tasm *tasm, const char *first) {
  Location location;
  u64 i;
  memset(&location, 0, sizeof(location));
  for (i = 0; i < tasm->lexer.count; i++) {
    if (tasm->lexer.array + i == first) break;
    location.col++;
    if (tasm->lexer.array[i] == '\n') {
      location.row++;
      location.col = 0;
    }
  }
  return location;
}

VMT_DEF void tasm_location_print_to_stream(FILE *stream, const Tasm *tasm, const char *first) {
  Location loc;
  loc = tasm_location_get(tasm, first);
  fprintf(stream, "%s:"U64_FMT":"U64_FMT": ", tasm->path, loc.row + 1, loc.col + 1);
}

VMT_DEF void tasm_report_generic_va_list(FILE *stream, const Tasm *tasm, const char *first, const char *report_type, const char *fmt, va_list args) {
  tasm_location_print_to_stream(stream, tasm, first);
  fprintf(stream, "%s: ", report_type);
  vfprintf(stream, fmt, args);
}

VMT_DEF void tasm_report_error(const Tasm *tasm, const char *first, const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);
  tasm_report_generic_va_list(stderr, tasm, first, "error", fmt, args);
  va_end(args);
}

VMT_DEF void tasm_report_warning(const Tasm *tasm, const char *first, const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);
  tasm_report_generic_va_list(stderr, tasm, first, "warning", fmt, args);
  va_end(args);
}

VMT_DEF void tasm_report_note(const Tasm *tasm, const char *first, const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);
  tasm_report_generic_va_list(stdout, tasm, first, "note", fmt, args);
  va_end(args);
}

VMT_DEF void tasm_report_error_redefinition(const Tasm *tasm, const char *redefinition, const char *original, const char *redefinition_type) {
  tasm_report_error(tasm, redefinition, "%s redefinition encountered.\n", redefinition_type, NULL);
  tasm_report_note(tasm, original, "first definition here.\n", NULL);
}

VMT_DEF void tasm_report_error_duplication(const Tasm *tasm, const char *duplication, const char *original, const char *duplication_type) {
  tasm_report_error(tasm, duplication, "%s duplication encountered.\n", duplication_type, NULL);
  tasm_report_note(tasm, original, "first definition here.\n", NULL);
}

VMT_DEF bool tasm_check_bounds(const Tasm *tasm, Token max, Token item, const char *item_name, const char *max_name) {
  if (item.extra.operand.num < max.extra.operand.num) return true;
  tasm_report_error(tasm, item.first, "%s name must be less than register name count ("U64_FMT").\n", item_name, max.extra.operand.num, NULL);
  if (max.first != NULL) {
    tasm_report_note(tasm, max.first, "%s count defined here. You may change the quantity defined there, or change the stack pointer name.\n", max_name, NULL);
  } else {
    tasm_report_note(tasm, tasm->iter->first, "%s count wasn't defined. You may define a greater quantity than the default ("U64_FMT"), or change the stack pointer name.\n", max_name, max.extra.operand.num, NULL);
  }
  return false;
}

VMT_DEF void tasm_token_print(const Tasm *tasm, Token token) {
  tasm_location_print_to_stream(stdout, tasm, token.first);
  switch (token.type) {
  case TASM_TOKEN_TYPE_NAME:
    printf("|name| ");
    break;
  case TASM_TOKEN_TYPE_SPECIAL:
    printf("|special %u| ", token.index);
    break;
  case TASM_TOKEN_TYPE_KEYWORD:
    printf("|keyword %u| ", token.index);
    break;
  case TASM_TOKEN_TYPE_INSTRUCTION_NAME:
    printf("|inst name %u cond %u ord %u h0 %u h1 %u h2 %u| ", token.extra.header.name, token.extra.header.condition, token.extra.header.order, token.extra.header.headers[0], token.extra.header.headers[1], token.extra.header.headers[2]);
    break;
  case TASM_TOKEN_TYPE_REGISTER_NAME:
    printf("|register type %u name %u index %u| ", token.extra.operand.reg.type, token.extra.operand.reg.name, token.extra.operand.reg.index);
    break;
  case TASM_TOKEN_TYPE_TYPE_NAME:
    printf("|type name %u| ", token.index);
    break;
  case TASM_TOKEN_TYPE_NUM:
    printf("|num "U64_FMT"| ", token.extra.operand.num);
    break;
  case TASM_TOKEN_TYPE_BOOL:
    printf("|bool %d| ", token.extra.boolean);
    break;
  case TASM_TOKEN_TYPE_LABEL:
    printf("|label "U64_FMT"| ", token.extra.label);
    break;
  case TASM_TOKEN_TYPE_CONSTANT_NAME:
    printf("|constant name "U64_FMT"| ", token.extra.operand.num);
    break;
  case TASM_TOKEN_TYPE_CHAR:
    printf("|char literal "U64_FMT"| ", token.extra.operand.num);
    break;
  case TASM_TOKEN_TYPE_MEMORY_REGION_NAME:
    printf("|region "U64_FMT"| ", token.extra.region_index);
    break;
  case TASM_TOKEN_TYPE_COUNT: default:
    assert(false && "unreachable");
    break;
  }
  printf("%.*s\n", (i32) token.length, token.first);
}

VMT_DEF bool tasm_token_equal_token(Token t1, Token t2) {
  if (t1.length != t2.length) return false;
  return strncmp(t1.first, t2.first, t1.length) == 0;
}

VMT_DEF bool tasm_token_equal_cstr(Token token, const char *cstr) {
  u64 length;
  length = strlen(cstr);
  if (token.length != length) return false;
  return strncmp(token.first, cstr, token.length) == 0;
}

VMT_DEF bool tasm_token_starts_with_cstr(Token token, const char *cstr) {
  StringView token_sv;
  token_sv.first = token.first;
  token_sv.length = token.length;
  return sv_starts_with_cstr(token_sv, cstr);
}

VMT_DEF StringView tasm_token_to_sv(Token token) {
  StringView result;
  result.first = token.first;
  result.length = token.length;
  return result;
}

VMT_DEF SpecialType tasm_token_special_type_get(Token token) {
  return (SpecialType) token.index;
}

VMT_DEF KeywordType tasm_token_keyword_type_get(Token token) {
  return (KeywordType) token.index;
}

VMT_DEF TypeNameType tasm_token_type_name_type_get(Token token) {
  return (TypeNameType) token.index;
}

VMT_DEF const char *tasm_token_type_to_cstr(TokenType type) {
  const char *result;
  switch (type) {
  case TASM_TOKEN_TYPE_NAME: result = "name"; break;
  case TASM_TOKEN_TYPE_SPECIAL: result = "special"; break;
  case TASM_TOKEN_TYPE_KEYWORD: result = "keyword"; break;
  case TASM_TOKEN_TYPE_INSTRUCTION_NAME: result = "instruction name"; break;
  case TASM_TOKEN_TYPE_REGISTER_NAME: result = "register name"; break;
  case TASM_TOKEN_TYPE_TYPE_NAME: result = "type name"; break;
  case TASM_TOKEN_TYPE_NUM: result = "number"; break;
  case TASM_TOKEN_TYPE_BOOL: result = "boolean"; break;
  case TASM_TOKEN_TYPE_LABEL: result = "label"; break;
  case TASM_TOKEN_TYPE_CONSTANT_NAME: result = "constant name"; break;
  case TASM_TOKEN_TYPE_CHAR: result = "character lit"; break;
  case TASM_TOKEN_TYPE_MEMORY_REGION_NAME: result = "region name"; break;
  case TASM_TOKEN_TYPE_COUNT: default:
    assert(false && "unreachable");
    break;
  }
  return result;
}

VMT_DEF bool tasm_token_expect_token_type(Tasm *tasm, TokenType type) {
  if (!darr_iter_next(tasm)) {
    if (tasm->iter == NULL) {
      fprintf(stderr, "%s: error: critical lexer error - tasm points its iterator to NULL.\n", tasm->path);
      return false;
    }
    if (!darr_iter_prev(tasm)) {
      tasm_report_error(tasm, tasm->iter->first, "critical lexer error - tasm failed to go back one token.\n", NULL);
      return false;
    }
    tasm_report_error(tasm, tasm->iter->first, "expected %s but got end of file instead.\n", tasm_token_type_to_cstr(type), NULL);
    return false;
  }
  if (tasm->iter->type != type) {
    tasm_report_error(tasm, tasm->iter->first, "expected %s but got %s instead.\n", tasm_token_type_to_cstr(type), tasm_token_type_to_cstr(tasm->iter->type), NULL);
    return false;
  }
  return true;
}

VMT_DEF bool tasm_token_expect_token_type_two(Tasm *tasm, TokenType t1, TokenType t2) {
  if (!darr_iter_next(tasm)) {
    if (tasm->iter == NULL) {
      fprintf(stderr, "%s: error: critical lexer error - tasm points its iterator to NULL.\n", tasm->path);
      return false;
    }
    if (!darr_iter_prev(tasm)) {
      tasm_report_error(tasm, tasm->iter->first, "critical lexer error - tasm failed to go back one token.\n", NULL);
      return false;
    }
    tasm_report_error(tasm, tasm->iter->first, "expected %s or %s but got end of file instead.\n", tasm_token_type_to_cstr(t1), tasm_token_type_to_cstr(t2), NULL);
    return false;
  }
  if (tasm->iter->type != t1 && tasm->iter->type != t2) {
    tasm_report_error(tasm, tasm->iter->first, "expected %s or %s but got %s instead.\n", tasm_token_type_to_cstr(t1), tasm_token_type_to_cstr(t2), tasm_token_type_to_cstr(tasm->iter->type), NULL);
    return false;
  }
  return true;
}

VMT_DEF bool tasm_token_expect_special(Tasm *tasm, SpecialType special) {
  if (!tasm_token_expect_token_type(tasm, TASM_TOKEN_TYPE_SPECIAL)) {
    tasm_report_error(tasm, tasm->iter->first, "expected `%c` but got `%.*s` instead.\n", tasm_specials[special], (i32) tasm->iter->length, tasm->iter->first, NULL);
    return false;
  }
  if (tasm->iter->index != special) {
    tasm_report_error(tasm, tasm->iter->first, "expected `%c` but got `%.*s` instead.\n", tasm_specials[special], (i32) tasm->iter->length, tasm->iter->first, NULL);
    return false;
  }
  return true;
}

VMT_DEF bool tasm_token_expect_special_two(Tasm *tasm, SpecialType s1, SpecialType s2) {
  if (!tasm_token_expect_token_type(tasm, TASM_TOKEN_TYPE_SPECIAL)) {
    tasm_report_error(tasm, tasm->iter->first, "expected `%c` or `%c` but got `%.*s` instead.\n", tasm_specials[s1], tasm_specials[s2], (i32) tasm->iter->length, tasm->iter->first, NULL);
    return false;
  }
  if (tasm->iter->index != s1 && tasm->iter->index != s2) {
    tasm_report_error(tasm, tasm->iter->first, "expected `%c` or `%c` but got `%.*s` instead.\n", tasm_specials[s1], tasm_specials[s2], (i32) tasm->iter->length, tasm->iter->first, NULL);
    return false;
  }
  return true;
}

VMT_DEF bool tasm_token_expect_keyword(Tasm *tasm, KeywordType keyword) {
  if (!tasm_token_expect_token_type(tasm, TASM_TOKEN_TYPE_KEYWORD)) {
    tasm_report_error(tasm, tasm->iter->first, "expected `%s` but got `%.*s` instead.\n", tasm_keywords[keyword], (i32) tasm->iter->length, tasm->iter->first, NULL);
    return false;
  }
  if (tasm->iter->index != keyword) {
    tasm_report_error(tasm, tasm->iter->first, "expected `%s` but got `%.*s` instead.\n", tasm_keywords[keyword], (i32) tasm->iter->length, tasm->iter->first, NULL);
    return false;
  }
  return true;
}

VMT_DEF bool tasm_token_expect_keyword_two(Tasm *tasm, KeywordType k1, KeywordType k2) {
  if (!tasm_token_expect_token_type(tasm, TASM_TOKEN_TYPE_KEYWORD)) {
    tasm_report_error(tasm, tasm->iter->first, "expected `%s` or `%s` but got `%.*s` instead.\n", tasm_keywords[k1], tasm_keywords[k2], (i32) tasm->iter->length, tasm->iter->first, NULL);
    return false;
  }
  if (tasm->iter->index != k1 && tasm->iter->index != k2) {
    tasm_report_error(tasm, tasm->iter->first, "expected `%s` or `%s` but got `%.*s` instead.\n", tasm_keywords[k1], tasm_keywords[k2], (i32) tasm->iter->length, tasm->iter->first, NULL);
    return false;
  }
  return true;
}

VMT_DEF bool tasm_token_expect_keyword_or_special(Tasm *tasm, KeywordType keyword, SpecialType special) {
  if (!tasm_token_expect_token_type_two(tasm, TASM_TOKEN_TYPE_KEYWORD, TASM_TOKEN_TYPE_SPECIAL)) {
    tasm_report_error(tasm, tasm->iter->first, "expected `%s` or `%c` but got `%.*s` instead.\n", tasm_keywords[keyword], tasm_specials[special], (i32) tasm->iter->length, tasm->iter->first, NULL);
    return false;
  }
  if (tasm->iter->type == TASM_TOKEN_TYPE_KEYWORD) {
    if (tasm->iter->index != keyword) {
      tasm_report_error(tasm, tasm->iter->first, "expected `%s` or `%c` but got `%.*s` instead.\n", tasm_keywords[keyword], tasm_specials[special], (i32) tasm->iter->length, tasm->iter->first, NULL);
      return false;
    }
  } else if (tasm->iter->type == TASM_TOKEN_TYPE_SPECIAL) {
    if (tasm->iter->index != special) {
      tasm_report_error(tasm, tasm->iter->first, "expected `%s` or `%c` but got `%.*s` instead.\n", tasm_keywords[keyword], tasm_specials[special], (i32) tasm->iter->length, tasm->iter->first, NULL);
      return false;
    }
  } else assert(false && "unreachable");
  return true;
}

VMT_DEF bool tasm_char_is_num(char c) {
  return '0' <= c  && c <= '9';
}

VMT_DEF bool tasm_assemble_to_vmt(const char *tasm_source_path, const char *vmt_output_path) {
  Tasm tasm;
  Virmat virmat;
  u64 i;
  assert(sizeof(virmat_instruction_names) / sizeof(*virmat_instruction_names) == VIRMAT_INSTRUCTION_NAME_COUNT && "update instruction names");
  assert(sizeof(virmat_instruction_name_suffixes) / sizeof(*virmat_instruction_name_suffixes) == VIRMAT_INSTRUCTION_CONDITION_COUNT && "update conditional suffixes");
  assert(sizeof(tasm_keywords) / sizeof(*tasm_keywords) == TASM_KEYWORD_TYPE_COUNT && "update keywords");
  assert(sizeof(tasm_type_names) / sizeof(*tasm_type_names) == TASM_TYPE_NAME_TYPE_COUNT && "update type names");
  memset(&tasm, 0, sizeof tasm);
  memset(&virmat, 0, sizeof virmat);
  tasm.virmat = &virmat;
  if (!tasm_tokenize_file(&tasm, tasm_source_path)) return false;
  if (!tasm_tokens_patch_keywords(&tasm)) return false;
  if (!tasm_tokens_patch_booleans(&tasm)) return false;
  if (!tasm_tokens_patch_numbers(&tasm)) return false;
  if (!tasm_tokens_patch_instruction_names(&tasm)) return false;
  if (!tasm_tokens_patch_type_names(&tasm)) return false;
  if (!tasm_patch_virmat_program_header_with_keywords(&tasm)) return false;
  if (!tasm_tokens_patch_register_names(&tasm)) return false;
  if (!tasm_tokens_patch_constant_names(&tasm)) return false;
  if (!tasm_tokens_patch_virmat_memory_segment_headers(&tasm)) return false;
  if (!tasm_tokens_patch_instructions(&tasm)) return false;
  virmat_init(tasm.virmat, tasm.segment_headers.array, tasm.virmat->syscalls);
  tasm.virmat->program_header.code_header.instructions_count = tasm.virmat->count;
  if (!virmat_write_vmt_to_file(tasm.virmat, vmt_output_path)) return false;
  if (tasm.syscalls.input.array) free(tasm.syscalls.input.array);
  if (tasm.syscalls.output.array) free(tasm.syscalls.output.array);
  if (tasm.syscalls.syscall.array) free(tasm.syscalls.syscall.array);
  if (tasm.syscall_register_names.array) free(tasm.syscall_register_names.array);
  if (tasm.segment_headers.array) free(tasm.segment_headers.array);
  for (i = 0; i < tasm.segments.count; i++) {
    if (tasm.segments.array[i].array) free(tasm.segments.array[i].array);
  }
  if (tasm.segments.array) free(tasm.segments.array);
  if (tasm.labels.array) free(tasm.labels.array);
  if (tasm.array) free(tasm.array);
  if (tasm.lexer.array) free(tasm.lexer.array);
  arena_free(&tasm.virmat->arena);
  return true;
}

VMT_DEF u64 tasm_index_get(const Tasm *tasm) {
  if (tasm->iter == NULL) return 0;
  return (u64) (tasm->iter - tasm->array);
}

#endif /* TASM_IMPLEMENTATION */
