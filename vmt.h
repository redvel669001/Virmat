#ifndef VMT_H_
#define VMT_H_

#define OPERANDS_COUNT 3

typedef enum {
  VIRMAT_INSTRUCTION_ORDER_NO_OPERANDS = 0,
  VIRMAT_INSTRUCTION_ORDER_NUM,
  VIRMAT_INSTRUCTION_ORDER_MEM,
  VIRMAT_INSTRUCTION_ORDER_MEM_NUM,
  VIRMAT_INSTRUCTION_ORDER_MEM_NUM_NUM,
  VIRMAT_INSTRUCTION_ORDER_MEM_NUM_MEM,
  VIRMAT_INSTRUCTION_ORDER_MEM_NUM_REG,
  VIRMAT_INSTRUCTION_ORDER_MEM_MEM,
  VIRMAT_INSTRUCTION_ORDER_MEM_MEM_NUM,
  VIRMAT_INSTRUCTION_ORDER_MEM_MEM_MEM,
  VIRMAT_INSTRUCTION_ORDER_MEM_MEM_REG,
  VIRMAT_INSTRUCTION_ORDER_MEM_REG,
  VIRMAT_INSTRUCTION_ORDER_MEM_REG_NUM,
  VIRMAT_INSTRUCTION_ORDER_MEM_REG_MEM,
  VIRMAT_INSTRUCTION_ORDER_MEM_REG_REG,
  VIRMAT_INSTRUCTION_ORDER_REG,
  VIRMAT_INSTRUCTION_ORDER_REG_NUM,
  VIRMAT_INSTRUCTION_ORDER_REG_NUM_NUM,
  VIRMAT_INSTRUCTION_ORDER_REG_NUM_MEM,
  VIRMAT_INSTRUCTION_ORDER_REG_NUM_REG,
  VIRMAT_INSTRUCTION_ORDER_REG_MEM,
  VIRMAT_INSTRUCTION_ORDER_REG_MEM_NUM,
  VIRMAT_INSTRUCTION_ORDER_REG_MEM_MEM,
  VIRMAT_INSTRUCTION_ORDER_REG_MEM_REG,
  VIRMAT_INSTRUCTION_ORDER_REG_REG,
  VIRMAT_INSTRUCTION_ORDER_REG_REG_NUM,
  VIRMAT_INSTRUCTION_ORDER_REG_REG_MEM,
  VIRMAT_INSTRUCTION_ORDER_REG_REG_REG,
  VIRMAT_INSTRUCTION_ORDER_COUNT
} InstructionOrder;

typedef enum {
  VIRMAT_INSTRUCTION_CONDITION_NO_CONDITION = 0,
  VIRMAT_INSTRUCTION_CONDITION_LESS,
  VIRMAT_INSTRUCTION_CONDITION_LESS_EQUAL,
  VIRMAT_INSTRUCTION_CONDITION_GREATER,
  VIRMAT_INSTRUCTION_CONDITION_GREATER_EQUAL,
  VIRMAT_INSTRUCTION_CONDITION_EQUAL,
  VIRMAT_INSTRUCTION_CONDITION_NOT_EQUAL,
  VIRMAT_INSTRUCTION_CONDITION_ZERO,
  VIRMAT_INSTRUCTION_CONDITION_NOT_ZERO,
  VIRMAT_INSTRUCTION_CONDITION_COUNT
} InstructionCondition;

typedef enum {
  VIRMAT_INSTRUCTION_NAME_NO_OPERATION = 0,
  VIRMAT_INSTRUCTION_NAME_PUSH,
  VIRMAT_INSTRUCTION_NAME_POP,
  VIRMAT_INSTRUCTION_NAME_MOV,
  VIRMAT_INSTRUCTION_NAME_ADD,
  VIRMAT_INSTRUCTION_NAME_SUB,
  VIRMAT_INSTRUCTION_NAME_MUL,
  VIRMAT_INSTRUCTION_NAME_DIV,
  VIRMAT_INSTRUCTION_NAME_MOD,
  VIRMAT_INSTRUCTION_NAME_SHL,
  VIRMAT_INSTRUCTION_NAME_SHR,
  VIRMAT_INSTRUCTION_NAME_OR,
  VIRMAT_INSTRUCTION_NAME_AND,
  VIRMAT_INSTRUCTION_NAME_XOR,
  VIRMAT_INSTRUCTION_NAME_CMP,
  VIRMAT_INSTRUCTION_NAME_JMP,
  VIRMAT_INSTRUCTION_NAME_CALL,
  VIRMAT_INSTRUCTION_NAME_RET,
  VIRMAT_INSTRUCTION_NAME_SYSCALL,
  VIRMAT_INSTRUCTION_NAME_COUNT
} InstructionName;

static const char *virmat_instruction_names[] =
  {
    "nop",
    "push", "pop",
    "mov",
    "add", "sub",
    "mul", "div", "mod",
    "shl", "shr",
    "or", "and", "xor",
    "cmp",
    "jmp",
    "call", "ret",
    "syscall"
  };

static const char *virmat_instruction_name_suffixes[] =
  {
    "",
    "_less", "_less_equal",
    "_greater", "_greater_equal",
    "_equal", "_not_equal",
    "_zero", "_not_zero"
  };

/* Temporary enum for testing. */
typedef enum {
  VIRMAT_REGISTER_NAME_REG0 = 0,
  VIRMAT_REGISTER_NAME_REG1,
  VIRMAT_REGISTER_NAME_REG2,
  VIRMAT_REGISTER_NAME_REG3,
  VIRMAT_REGISTER_NAME_REG4,
  VIRMAT_REGISTER_NAME_REG5,
  VIRMAT_REGISTER_NAME_REG6,
  VIRMAT_REGISTER_NAME_REG7,
  VIRMAT_REGISTER_NAME_REG8,
  VIRMAT_REGISTER_NAME_REG9,
  VIRMAT_REGISTER_NAME_REG10,
  VIRMAT_REGISTER_NAME_REG11,
  VIRMAT_REGISTER_NAME_REG12,
  VIRMAT_REGISTER_NAME_REG13,
  VIRMAT_REGISTER_NAME_REG14,
  VIRMAT_REGISTER_NAME_REG15,
  VIRMAT_REGISTER_NAME_COUNT
} RegisterName;

typedef u64 RegisterIn64Parts;
typedef struct RegisterIn32Parts {
  u32 parts[2];
} RegisterIn32Parts;
typedef struct RegisterIn16Parts {
  u16 parts[4];
} RegisterIn16Parts;
typedef struct RegisterIn8Parts {
  u8 parts[8];
} RegisterIn8Parts;

typedef union {
  RegisterIn64Parts r64;
  RegisterIn32Parts r32;
  RegisterIn16Parts r16;
  RegisterIn8Parts r8;
} Register;

typedef enum {
  VIRMAT_REGISTER_TYPE_8_BIT = 0,
  VIRMAT_REGISTER_TYPE_16_BIT,
  VIRMAT_REGISTER_TYPE_32_BIT,
  VIRMAT_REGISTER_TYPE_64_BIT,
  VIRMAT_REGISTER_TYPE_COUNT
} RegisterType;

/*
  Register operands are 8 bytes.
  First 4 bytes are the register type.
  The next two bytes are the register name.
  The remaining two bytes are the register index.
*/

typedef struct {
  RegisterType type;
  u16 name, index;
} RegisterOperand;

static const char *register_names[] = { "rb", "rw", "rdw", "rqw" };
static u16 max_indices[] = { 8, 4, 2, 1 };

typedef enum {
  VIRMAT_OPERAND_SIZE_0_BIT  = 0,
  VIRMAT_OPERAND_SIZE_8_BIT  = 8,
  VIRMAT_OPERAND_SIZE_16_BIT = 16,
  VIRMAT_OPERAND_SIZE_32_BIT = 32,
  VIRMAT_OPERAND_SIZE_64_BIT = 64,
  VIRMAT_OPERAND_SIZE_COUNT
} VirmatOperandSize;

typedef enum {
  VIRMAT_OPERAND_SIZE_0_BYTES = VIRMAT_OPERAND_SIZE_0_BIT / 8,
  VIRMAT_OPERAND_SIZE_1_BYTE  = VIRMAT_OPERAND_SIZE_8_BIT / 8,
  VIRMAT_OPERAND_SIZE_2_BYTES = VIRMAT_OPERAND_SIZE_16_BIT / 8,
  VIRMAT_OPERAND_SIZE_4_BYTES = VIRMAT_OPERAND_SIZE_32_BIT / 8,
  VIRMAT_OPERAND_SIZE_8_BYTES = VIRMAT_OPERAND_SIZE_64_BIT / 8,
  VIRMAT_OPERAND_SIZE_IN_BYTES_COUNT
} VirmatOperandSizeInBytes;

typedef enum {
  VIRMAT_OPERAND_TYPE_NONE = 0,
  VIRMAT_OPERAND_TYPE_NUM,
  VIRMAT_OPERAND_TYPE_MEM,
  VIRMAT_OPERAND_TYPE_REG,
  VIRMAT_OPERAND_TYPE_COUNT
} OperandType;

/*
  First 2 bytes are the instruction name.

  Next 2 bytes are the instruction condition - does the instruction
  run conditionally, and if so, what flag does it check to run?

  Next byte is the instruction order - how many operands are there,
  and what type is each of the operands.

  Next 3 bytes are headers for each operand - is the operand
  dereferenced (first bit) and what is the operand size (remaining 7
  bits);
*/

typedef struct {
  u16 name, condition;
  u8 order, headers[3];
} InstructionHeader;

typedef union {
  RegisterOperand reg;
  u64 num;
} Operand;

typedef struct {
  InstructionHeader header;
  Operand operands[OPERANDS_COUNT];
} Instruction;

#define VIRMAT_PROGRAM_HEADER_MAGIC "VMT"

typedef struct {
  u8 is_sandboxed;
  u8 is_compressed;
  u8 use_assertions;
  u8 use_validation;
} VirmatOptionsHeader;

typedef struct {
  u16 start;
  u16 count;
} VirmatNameHeader;

typedef struct {
  VirmatNameHeader input;
  VirmatNameHeader output;
  VirmatNameHeader syscall;
} VirmatSyscallHeader;

typedef struct {
  u16 register_name_count;
  u16 stack_pointer;
  VirmatSyscallHeader syscall_header;
} VirmatRegistersHeader;

typedef struct {
  u64 stack_size;
  u64 instructions_count;
  u64 virmat_entry_index;
} VirmatCodeHeader;

typedef struct {
  u8 magic[3];
  u8 program_header_size;
  VirmatOptionsHeader options_header;
  VirmatRegistersHeader registers_header;
  VirmatCodeHeader code_header;
  u64 memory_segment_header_count;
} VirmatProgramHeader;

#define VIRMAT_MEMORY_SEGMENT_HEADER_MAGIC "MSEGM"

typedef struct {
  u8 magic[5];
  u8 virmat_memory_segment_header_size;
  u8 read, write;
  u64 memory_segment_size;
  u64 memory_segment_start;
} VirmatMemorySegmentHeader;

darr_dynarr_make(VirmatMemorySegmentHeader, VirmatMemorySegmentHeaders);

typedef enum {
  /* VIRMAT_FLAG_LESS = 0, */
  /* VIRMAT_FLAG_GREATER, */
  /* VIRMAT_FLAG_EQUAL, */
  /* VIRMAT_FLAG_PAD, */
  /* VIRMAT_FLAG_EXIT, */
  /* VIRMAT_FLAG_TYPE_COUNT */

  VIRMAT_FLAG_LESS = 1,
  VIRMAT_FLAG_GREATER = VIRMAT_FLAG_LESS << 1,
  VIRMAT_FLAG_EQUAL = VIRMAT_FLAG_GREATER << 1,
  VIRMAT_FLAG_PAD = VIRMAT_FLAG_EQUAL << 1,
  VIRMAT_FLAG_EXIT = VIRMAT_FLAG_PAD << 1,
  VIRMAT_FLAG_TYPE_COUNT
} VirmatFlagType;

typedef enum {
  VIRMAT_SYSCALL_READ = 0,
  VIRMAT_SYSCALL_WRITE,
  VIRMAT_SYSCALL_ALLOC,
  VIRMAT_SYSCALL_ARENA_ALLOC,
  VIRMAT_SYSCALL_FREE,
  VIRMAT_SYSCALL_EXIT,
  VIRMAT_SYSCALL_STDIN_GET,
  VIRMAT_SYSCALL_STDOUT_GET,
  VIRMAT_SYSCALL_STDERR_GET,
  VIRMAT_SYSCALL_FILE_OPEN,
  VIRMAT_SYSCALL_FILE_CLOSE,
  VIRMAT_SYSCALL_FILE_SIZE_GET,
  VIRMAT_SYSCALL_COUNT
} VirmatSyscallType;

typedef struct {
  u16 *start;
  u64 count;
} VirmatArrayView;

typedef struct {
  VirmatArrayView input;
  VirmatArrayView output;
  VirmatArrayView syscall;
} VirmatSyscalls;

typedef struct {
  darr_dynarr_make_iter_inside(Instruction);  /* Instruction array,
                                                also for iterationg. */
  Register *registers;                        /* Register array.     */
  Register flags;                             /* Flags register.     */
  Register result;                            /* Result register, to
                                                 assign to destination
                                                 operand.            */
  Register operands[OPERANDS_COUNT];          /* Registers for storing
                                                 operands to simplify
                                                 instructions        */
  u8 *memory;                                 /* Virmat byte code tape
                                                mapped memory.       */
  VirmatProgramHeader program_header;         /* Virmat byte code tape
                                                header.              */
  VirmatSyscalls syscalls;                    /* */
  VirmatMemorySegmentHeaders segment_headers; /* Memory segments.    */
  u64 virmat_memory_segments_total_size;      /* Size of memory
                                                 allocated for all
                                                 segments in total.  */
  String buf;                                 /* This is to allow for
                                                writing to a file and
                                                reading from a
                                                file.                */
  Arena arena;                                /* Internal memory.    */
  u64 exit_code;                              /* Virmat exit code for
                                                 when it halts.      */
} Virmat;

VMT_DEF void virmat_insert_instruction(Virmat *virmat, InstructionHeader header, Operand operands[OPERANDS_COUNT]);
VMT_DEF void print_instruction(const Virmat *virmat, Instruction instruction, String *buf);
VMT_DEF void print_virmat(const Virmat *virmat);

VMT_DEF bool virmat_registers_header_verify(VirmatRegistersHeader registers_header);
VMT_DEF bool virmat_program_header_registers_header_verify(const VirmatProgramHeader *program_header);
VMT_DEF VirmatOptionsHeader virmat_options_header_make(u8 is_sandboxed, u8 is_compressed, u8 use_assertions, u8 use_validation);
VMT_DEF VirmatNameHeader virmat_name_header_make(u16 start, u16 count);
VMT_DEF VirmatSyscallHeader virmat_syscall_header_make(VirmatNameHeader input, VirmatNameHeader output, VirmatNameHeader syscall);
VMT_DEF VirmatRegistersHeader virmat_registers_header_make(u64 register_name_count, u64 stack_pointer, VirmatSyscallHeader syscall_header);
VMT_DEF VirmatCodeHeader virmat_code_header_make(u64 stack_size, u64 instructions_count, u64 virmat_entry_index);
VMT_DEF VirmatProgramHeader virmat_program_header_make(VirmatOptionsHeader options_header, VirmatRegistersHeader registers_header, VirmatCodeHeader code_header, u64 memory_segment_header_count);

VMT_DEF void virmat_memory_segment_header_validate(VirmatMemorySegmentHeader virmat_memory_segment_header);
VMT_DEF u64 virmat_memory_segment_headers_get_memory_reserve(Virmat *virmat, VirmatMemorySegmentHeader *segment_headers, u64 count);

VMT_DEF VirmatArrayView virmat_array_view_make(u16 *start, u64 count);
VMT_DEF VirmatSyscalls virmat_syscalls_make(VirmatArrayView input, VirmatArrayView output, VirmatArrayView syscall);

VMT_DEF void virmat_init(Virmat *virmat, VirmatMemorySegmentHeader *virmat_memory_segment_headers, VirmatSyscalls syscalls);
VMT_DEF void virmat_free(Virmat *virmat);
VMT_DEF i32 virmat_run(Virmat *virmat);
VMT_DEF u64 virmat_get_index(const Virmat *virmat);

VMT_DEF OperandType virmat_instruction_operand_get_type(Instruction instruction, u8 operand_index);
VMT_DEF InstructionName virmat_instruction_get_name(Instruction instruction);
VMT_DEF InstructionCondition virmat_instruction_get_condition(Instruction instruction);
VMT_DEF InstructionOrder virmat_instruction_get_order(Instruction instruction);

VMT_DEF void virmat_push_by_register(Virmat *virmat, Register push, VirmatOperandSizeInBytes push_size);
VMT_DEF Register virmat_pop_by_register(Virmat *virmat, VirmatOperandSizeInBytes pop_size);
VMT_DEF void virmat_instruction_run_syscall(Virmat *virmat);

VMT_DEF bool virmat_flag_get(const Virmat *virmat, VirmatFlagType flag_type);
VMT_DEF Register virmat_flags_register_get(const Virmat *virmat);
VMT_DEF void virmat_flag_clear(Virmat *virmat);
VMT_DEF void virmat_flag_set(Virmat *virmat, VirmatFlagType flag_type);

VMT_DEF Register virmat_instruction_operand_register_get_as_register(Virmat *virmat, Instruction instruction, u8 operand_index);
VMT_DEF Register virmat_instruction_operand_number_get_as_register(Instruction instruction, u8 operand_index);
VMT_DEF Register virmat_instruction_operand_memory_get_as_register(Virmat *virmat, Instruction instruction, u8 operand_index);
VMT_DEF void virmat_instruction_operands_load(Virmat *virmat, Instruction instruction);
VMT_DEF void virmat_register_operand_set_result(Virmat *virmat, Instruction instruction, u8 operand_index);
VMT_DEF void virmat_memory_operand_set_result(Virmat *virmat, u64 index, VirmatOperandSize operand_size);
VMT_DEF void virmat_operand_set_result(Virmat *virmat, Instruction instruction, u8 operand_index);

VMT_DEF VirmatMemorySegmentHeader virmat_memory_segment_header_get(const Virmat *virmat, u64 index);

VMT_DEF bool virmat_is_sandboxed(const Virmat *virmat);

VMT_DEF bool virmat_memory_is_read(const Virmat *virmat, u64 index);
VMT_DEF bool virmat_memory_is_write(const Virmat *virmat, u64 index);
VMT_DEF u8 *virmat_memory_get_pointer(const Virmat *virmat, u64 index);

VMT_DEF u64 virmat_stack_start_get(const Virmat *virmat);
VMT_DEF u64 virmat_stack_end_get(const Virmat *virmat);

VMT_DEF Register virmat_register_get(const Virmat *virmat, u16 register_name);
VMT_DEF void virmat_register_set(Virmat *virmat, u16 register_name, Register reg);
VMT_DEF u16 virmat_syscall_register_name_get(const Virmat *virmat, u8 index);
VMT_DEF Register virmat_stack_pointer_get(const Virmat *virmat);
VMT_DEF void virmat_stack_pointer_set(Virmat *virmat, Register reg);

VMT_DEF u8 virmat_instruction_header_make(u8 deref, u8 size);
VMT_DEF bool virmat_instruction_header_is_deref(u8 header);

VMT_DEF VirmatOperandSize virmat_instruction_operand_size_get(Instruction instruction, u8 operand_index);
VMT_DEF VirmatOperandSizeInBytes virmat_instruction_operand_size_get_in_bytes(Instruction instruction, u8 operand_index);

VMT_DEF u8 virmat_instruction_header_size(u8 header);
VMT_DEF u8 virmat_instruction_header_size_in_bytes(u8 header);

VMT_DEF const char *virmat_memory_operand_to_cstr(const Virmat *virmat, u64 mem, u8 header, String *buf);
VMT_DEF const char *virmat_register_operand_to_cstr(const Virmat *virmat, RegisterOperand reg, u8 header, String *buf);

VMT_DEF bool virmat_write_vmt_to_file(Virmat *virmat, const char *output);
VMT_DEF bool virmat_read_vmt_from_file(Virmat *virmat, const char *input);
VMT_DEF void virmat_print_instruction_as_bytes(const Instruction *instruction);

#endif /* VMT_H_ */

#ifdef VMT_IMPLEMENTATION

VMT_DEF void virmat_insert_instruction(Virmat *virmat, InstructionHeader header, Operand operands[OPERANDS_COUNT]) {
  Instruction inst;
  u64 i;
  memset(&inst, 0, sizeof inst);
  inst.header = header;
  for (i = 0; i < OPERANDS_COUNT; i++) inst.operands[i] = operands[i];
  dynarr_insert(virmat, inst);
}

VMT_DEF void print_instruction(const Virmat *virmat, Instruction instruction, String *buf) {
  InstructionName name;
  InstructionOrder order;
  InstructionCondition conditional;
  const char *reg0;
  const char *reg1;
  const char *reg2;
  const char *mem0;
  const char *mem1;
  const char *mem2;
  const char *instruction_name;
  const char *suffix;
  Operand first = instruction.operands[0];
  Operand second = instruction.operands[1];
  Operand third = instruction.operands[2];
  InstructionHeader header = instruction.header;
  assert(sizeof virmat_instruction_names / sizeof *virmat_instruction_names == VIRMAT_INSTRUCTION_NAME_COUNT && "update instruction names");
  assert(sizeof virmat_instruction_name_suffixes / sizeof *virmat_instruction_name_suffixes == VIRMAT_INSTRUCTION_CONDITION_COUNT && "update conditional suffixes");
  name = virmat_instruction_get_name(instruction);
  order = virmat_instruction_get_order(instruction);
  conditional = virmat_instruction_get_condition(instruction);
  instruction_name = virmat_instruction_names[name];
  buf->count = 0;
  suffix = virmat_instruction_name_suffixes[conditional];
  switch (order) {
  case VIRMAT_INSTRUCTION_ORDER_NO_OPERANDS:
    printf("%s%s();\n", instruction_name, suffix);
    break;
  case VIRMAT_INSTRUCTION_ORDER_NUM:
    printf("%s%s("U64_FMT");\n", instruction_name, suffix, first.num);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM:
    mem0 = virmat_memory_operand_to_cstr(virmat, first.num, header.headers[0], buf);
    printf("%s%s(%s);\n", instruction_name, suffix, mem0);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_NUM:
    mem0 = virmat_memory_operand_to_cstr(virmat, first.num, header.headers[0], buf);
    printf("%s%s(%s, "U64_FMT");\n", instruction_name, suffix, mem0, second.num);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_NUM_NUM:
    mem0 = virmat_memory_operand_to_cstr(virmat, first.num, header.headers[0], buf);
    printf("%s%s(%s, "U64_FMT", "U64_FMT");\n", instruction_name, suffix, mem0, second.num, third.num);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_NUM_MEM:
    mem0 = virmat_memory_operand_to_cstr(virmat, first.num, header.headers[0], buf);
    mem2 = virmat_memory_operand_to_cstr(virmat, third.num, header.headers[2], buf);
    printf("%s%s(%s, "U64_FMT", %s);\n", instruction_name, suffix, mem0, second.num, mem2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_NUM_REG:
    mem0 = virmat_memory_operand_to_cstr(virmat, first.num, header.headers[0], buf);
    reg2 = virmat_register_operand_to_cstr(virmat, third.reg, header.headers[2], buf);
    printf("%s%s(%s, "U64_FMT", %s);\n", instruction_name, suffix, mem0, second.num, reg2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_MEM:
    mem0 = virmat_memory_operand_to_cstr(virmat, first.num, header.headers[0], buf);
    mem1 = virmat_memory_operand_to_cstr(virmat, second.num, header.headers[1], buf);
    printf("%s%s(%s, %s);\n", instruction_name, suffix, mem0, mem1);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_MEM_NUM:
    mem0 = virmat_memory_operand_to_cstr(virmat, first.num, header.headers[0], buf);
    mem1 = virmat_memory_operand_to_cstr(virmat, second.num, header.headers[1], buf);
    printf("%s%s(%s, %s, "U64_FMT");\n", instruction_name, suffix, mem0, mem1, third.num);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_MEM_MEM:
    mem0 = virmat_memory_operand_to_cstr(virmat, first.num, header.headers[0], buf);
    mem1 = virmat_memory_operand_to_cstr(virmat, second.num, header.headers[1], buf);
    mem2 = virmat_memory_operand_to_cstr(virmat, third.num, header.headers[2], buf);
    printf("%s%s(%s, %s, %s);\n", instruction_name, suffix, mem0, mem1, mem2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_MEM_REG:
    mem0 = virmat_memory_operand_to_cstr(virmat, first.num, header.headers[0], buf);
    mem1 = virmat_memory_operand_to_cstr(virmat, second.num, header.headers[1], buf);
    reg2 = virmat_register_operand_to_cstr(virmat, third.reg, header.headers[2], buf);
    printf("%s%s(%s, %s, %s);\n", instruction_name, suffix, mem0, mem1, reg2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_REG:
    mem0 = virmat_memory_operand_to_cstr(virmat, first.num, header.headers[0], buf);
    reg1 = virmat_register_operand_to_cstr(virmat, second.reg, header.headers[1], buf);
    printf("%s%s(%s, %s);\n", instruction_name, suffix, mem0, reg1);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_REG_NUM:
    mem0 = virmat_memory_operand_to_cstr(virmat, first.num, header.headers[0], buf);
    reg1 = virmat_register_operand_to_cstr(virmat, second.reg, header.headers[1], buf);
    printf("%s%s(%s, %s, "U64_FMT");\n", instruction_name, suffix, mem0, reg1, third.num);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_REG_MEM:
    mem0 = virmat_memory_operand_to_cstr(virmat, first.num, header.headers[0], buf);
    reg1 = virmat_register_operand_to_cstr(virmat, second.reg, header.headers[1], buf);
    mem2 = virmat_memory_operand_to_cstr(virmat, third.num, header.headers[2], buf);
    printf("%s%s(%s, %s, %s);\n", instruction_name, suffix, mem0, reg1, mem2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_REG_REG:
    mem0 = virmat_memory_operand_to_cstr(virmat, first.num, header.headers[0], buf);
    reg1 = virmat_register_operand_to_cstr(virmat, second.reg, header.headers[1], buf);
    reg2 = virmat_register_operand_to_cstr(virmat, third.reg, header.headers[2], buf);
    printf("%s%s(%s, %s, %s);\n", instruction_name, suffix, mem0, reg1, reg2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG:
    reg0 = virmat_register_operand_to_cstr(virmat, first.reg, header.headers[0], buf);
    printf("%s%s(%s);\n", instruction_name, suffix, reg0);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_NUM:
    reg0 = virmat_register_operand_to_cstr(virmat, first.reg, header.headers[0], buf);
    printf("%s%s(%s, "U64_FMT");\n", instruction_name, suffix, reg0, second.num);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_NUM_NUM:
    reg0 = virmat_register_operand_to_cstr(virmat, first.reg, header.headers[0], buf);
    printf("%s%s(%s, "U64_FMT", "U64_FMT");\n", instruction_name, suffix, reg0, second.num, third.num);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_NUM_MEM:
    reg0 = virmat_register_operand_to_cstr(virmat, first.reg, header.headers[0], buf);
    mem2 = virmat_memory_operand_to_cstr(virmat, third.num, header.headers[2], buf);
    printf("%s%s(%s, "U64_FMT", %s);\n", instruction_name, suffix, reg0, second.num, mem2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_NUM_REG:
    reg0 = virmat_register_operand_to_cstr(virmat, first.reg, header.headers[0], buf);
    reg2 = virmat_register_operand_to_cstr(virmat, third.reg, header.headers[2], buf);
    printf("%s%s(%s, "U64_FMT", %s);\n", instruction_name, suffix, reg0, second.num, reg2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_MEM:
    reg0 = virmat_register_operand_to_cstr(virmat, first.reg, header.headers[0], buf);
    mem1 = virmat_memory_operand_to_cstr(virmat, second.num, header.headers[1], buf);
    printf("%s%s(%s, %s);\n", instruction_name, suffix, reg0, mem1);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_MEM_NUM:
    reg0 = virmat_register_operand_to_cstr(virmat, first.reg, header.headers[0], buf);
    mem1 = virmat_memory_operand_to_cstr(virmat, second.num, header.headers[1], buf);
    printf("%s%s(%s, %s, "U64_FMT");\n", instruction_name, suffix, reg0, mem1, third.num);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_MEM_MEM:
    reg0 = virmat_register_operand_to_cstr(virmat, first.reg, header.headers[0], buf);
    mem1 = virmat_memory_operand_to_cstr(virmat, second.num, header.headers[1], buf);
    mem2 = virmat_memory_operand_to_cstr(virmat, third.num, header.headers[2], buf);
    printf("%s%s(%s, %s, %s);\n", instruction_name, suffix, reg0, mem1, mem2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_MEM_REG:
    reg0 = virmat_register_operand_to_cstr(virmat, first.reg, header.headers[0], buf);
    mem1 = virmat_memory_operand_to_cstr(virmat, second.num, header.headers[1], buf);
    reg2 = virmat_register_operand_to_cstr(virmat, third.reg, header.headers[2], buf);
    printf("%s%s(%s, %s, %s);\n", instruction_name, suffix, reg0, mem1, reg2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_REG:
    reg0 = virmat_register_operand_to_cstr(virmat, first.reg, header.headers[0], buf);
    reg1 = virmat_register_operand_to_cstr(virmat, second.reg, header.headers[1], buf);
    printf("%s%s(%s, %s);\n", instruction_name, suffix, reg0, reg1);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_REG_NUM:
    reg0 = virmat_register_operand_to_cstr(virmat, first.reg, header.headers[0], buf);
    reg1 = virmat_register_operand_to_cstr(virmat, second.reg, header.headers[1], buf);
    printf("%s%s(%s, %s, "U64_FMT");\n", instruction_name, suffix, reg0, reg1, third.num);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_REG_MEM:
    reg0 = virmat_register_operand_to_cstr(virmat, first.reg, header.headers[0], buf);
    reg1 = virmat_register_operand_to_cstr(virmat, second.reg, header.headers[1], buf);
    mem2 = virmat_memory_operand_to_cstr(virmat, third.num, header.headers[2], buf);
    printf("%s%s(%s, %s, %s);\n", instruction_name, suffix, reg0, reg1, mem2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_REG_REG:
    reg0 = virmat_register_operand_to_cstr(virmat, first.reg, header.headers[0], buf);
    reg1 = virmat_register_operand_to_cstr(virmat, second.reg, header.headers[1], buf);
    reg2 = virmat_register_operand_to_cstr(virmat, third.reg, header.headers[2], buf);
    printf("%s%s(%s, %s, %s);\n", instruction_name, suffix, reg0, reg1, reg2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_COUNT: default:
    assert(false && "unreachable");
    break;
  }
}

VMT_DEF void print_virmat(const Virmat *virmat) {
  u64 i, end;
  Register stack_pointer = virmat_stack_pointer_get(virmat);
  end = virmat_stack_start_get(virmat);
  printf("Stack:\n");
  for (i = stack_pointer.r64; i < end; i += 8) {
    printf(""U64_FMT"\n", *((u64 *)i));
  }
  printf("------------------------------------------------------------\n");
  printf("Registers:\n");
  for (i = 0; i < virmat->program_header.registers_header.register_name_count; i++) {
    printf("REG"U64_FMT": "U64_FMT"\n", i, virmat->registers[i].r64);
  }
  printf("------------------------------------------------------------\n\n");
}

VMT_DEF VirmatMemorySegmentHeader virmat_memory_segment_make(u8 read, u8 write, u64 size, u64 start) {
  VirmatMemorySegmentHeader segment_header;
  assert(read < 2 && "read can only be 1 bit");
  assert(write < 2 && "write can only be 1 bit");
  memset(&segment_header, 0, sizeof segment_header);
  segment_header.magic[0] = 'M';
  segment_header.magic[1] = 'S';
  segment_header.magic[2] = 'E';
  segment_header.magic[3] = 'G';
  segment_header.magic[4] = 'M';
  segment_header.virmat_memory_segment_header_size = sizeof segment_header;
  segment_header.read = read;
  segment_header.write = write;
  segment_header.memory_segment_size = size;
  segment_header.memory_segment_start = start;
  return segment_header;
}

VMT_DEF bool virmat_registers_header_verify(VirmatRegistersHeader registers_header) {
  bool success;
  success = true;
  if (registers_header.syscall_header.input.count >= registers_header.register_name_count) {
    fprintf(stderr, "Error: syscall input register name count (%u) must be less than register name count (%u).\n", registers_header.syscall_header.input.count, registers_header.register_name_count);
    success = false;
  }
  if (registers_header.syscall_header.output.count >= registers_header.register_name_count) {
    fprintf(stderr, "Error: syscall output register name count (%u) must be less than register name count (%u).\n", registers_header.syscall_header.output.count, registers_header.register_name_count);
    success = false;
  }
  return success;
}

VMT_DEF bool virmat_program_header_registers_header_verify(const VirmatProgramHeader *program_header) {
  bool success;
  VirmatSyscallHeader syscall_header;
  u16 input_end, output_end;
  u64 instructions_start;
  success = true;
  memset(&syscall_header, 0, sizeof syscall_header);
  syscall_header = program_header->registers_header.syscall_header;
  instructions_start = sizeof *program_header + program_header->memory_segment_header_count * sizeof(VirmatMemorySegmentHeader);
  input_end = (u16) (syscall_header.input.start + syscall_header.input.count);
  output_end = (u16) (syscall_header.output.start + syscall_header.output.count);
  if (syscall_header.input.start == 0) input_end = 0;
  if (syscall_header.output.start == 0) output_end = 0;
  if (syscall_header.input.start < instructions_start && syscall_header.input.start != 0) {
    fprintf(stderr, "Error: syscall input register names start at %u, before the headers finish ("U64_FMT").\n", syscall_header.input.start, instructions_start);
    success = false;
  }
  if (syscall_header.output.start < instructions_start && syscall_header.output.start != 0) {
    fprintf(stderr, "Error: syscall output register names start at %u, before the headers finish ("U64_FMT").\n", syscall_header.output.start, instructions_start);
    success = false;
  }
  if (syscall_header.output.start < input_end) {
    fprintf(stderr, "Error: syscall output register names start at %u, before syscall input register names finish (%u).\n", syscall_header.output.start, input_end);
    success = false;
  }
  if (syscall_header.syscall.start < instructions_start && syscall_header.syscall.start != 0) {
    fprintf(stderr, "Error: syscall names start at %u, before the headers finish ("U64_FMT").\n", syscall_header.syscall.start, instructions_start);
    success = false;
  }
  if (syscall_header.syscall.start < output_end) {
    fprintf(stderr, "Error: syscall names start at %u, before syscall output register names finish (%u).\n", syscall_header.syscall.start, output_end);
    success = false;
  }
  return success;
}

VMT_DEF VirmatOptionsHeader virmat_options_header_make(u8 is_sandboxed, u8 is_compressed, u8 use_assertions, u8 use_validation) {
  VirmatOptionsHeader header;
  memset(&header, 0, sizeof header);
  assert(is_sandboxed < 2 && "is_sandboxed can only be 1 bit");
  assert(is_compressed < 2 && "is_compressed can only be 1 bit");
  assert(use_assertions < 2 && "use_assertions can only be 1 bit");
  assert(use_validation < 2 && "use_validation can only be 1 bit");
  header.is_sandboxed = is_sandboxed;
  header.is_compressed = is_compressed;
  header.use_assertions = use_assertions;
  header.use_validation = use_validation;
  return header;
}

VMT_DEF VirmatNameHeader virmat_name_header_make(u16 start, u16 count) {
  VirmatNameHeader header;
  memset(&header, 0, sizeof header);
  header.start = start;
  header.count = count;
  return header;
}

VMT_DEF VirmatSyscallHeader virmat_syscall_header_make(VirmatNameHeader input, VirmatNameHeader output, VirmatNameHeader syscall) {
  VirmatSyscallHeader header;
  memset(&header, 0, sizeof header);
  header.input = input;
  header.output = output;
  header.syscall = syscall;
  return header;
}

VMT_DEF VirmatRegistersHeader virmat_registers_header_make(u64 register_name_count, u64 stack_pointer, VirmatSyscallHeader syscall_header) {
  VirmatRegistersHeader header;
  u64 u16_max;
  u16_max = 1 << 16;
  assert(register_name_count < u16_max && "register name count too high");
  assert(stack_pointer < register_name_count && "stack pointer name must be less than register name count");
  memset(&header, 0, sizeof header);
  header.register_name_count = (u16) register_name_count;
  header.stack_pointer = (u16) stack_pointer;
  header.syscall_header = syscall_header;
  assert(virmat_registers_header_verify(header) && "invalid registers header");
  return header;
}

VMT_DEF VirmatCodeHeader virmat_code_header_make(u64 stack_size, u64 instructions_count, u64 virmat_entry_index) {
  VirmatCodeHeader header;
  memset(&header, 0, sizeof header);
  header.stack_size = stack_size;
  header.instructions_count = instructions_count;
  header.virmat_entry_index = virmat_entry_index;
  return header;
}

VMT_DEF VirmatProgramHeader virmat_program_header_make(VirmatOptionsHeader options_header, VirmatRegistersHeader registers_header, VirmatCodeHeader code_header, u64 memory_segment_header_count) {
  VirmatProgramHeader header;
  assert(sizeof header == 56);
  assert(sizeof header.magic == 3);
  memset(&header, 0, sizeof header);
  header.magic[0] = 'V';
  header.magic[1] = 'M';
  header.magic[2] = 'T';
  header.program_header_size = sizeof header;
  header.options_header = options_header;
  header.registers_header = registers_header;
  header.code_header = code_header;
  header.memory_segment_header_count = memory_segment_header_count;
  assert(virmat_program_header_registers_header_verify(&header) && "invalid registers header");
  return header;
}

VMT_DEF void virmat_memory_segment_header_validate(VirmatMemorySegmentHeader virmat_memory_segment_header) {
  assert(sizeof virmat_memory_segment_header == 24 && "update virmat_memory_segment_header_validate");
  assert(virmat_memory_segment_header.virmat_memory_segment_header_size == sizeof virmat_memory_segment_header && "unreachable");
/* #define VIRMAT_MEMORY_SEGMENT_HEADER_MAGIC "MSEGM" */
/* typedef struct { */
/*   u8 magic[5]; */
/*   u8 virmat_memory_segment_header_size; */
/*   u8 read, write; */
/*   u64 memory_segment_size; */
/*   u64 memory_segment_start; */
/* } VirmatMemorySegmentHeader; */
}

VMT_DEF u64 virmat_memory_segment_headers_get_memory_reserve(Virmat *virmat, VirmatMemorySegmentHeader *segment_headers, u64 count) {
  u64 memory_reserve, i;
  if (segment_headers == NULL) return 0;
  memory_reserve = 0;
  for (i = 0; i < count; i++) {
    virmat_memory_segment_header_validate(segment_headers[i]);
    darr_dynarr_insert(&virmat->segment_headers, segment_headers[i]);
    memory_reserve += segment_headers[i].memory_segment_size;
  }
  return memory_reserve;
}

VMT_DEF VirmatArrayView virmat_array_view_make(u16 *start, u64 count) {
  VirmatArrayView view;
  memset(&view, 0, sizeof view);
  view.start = start;
  view.count = count;
  return view;
}

VMT_DEF VirmatSyscalls virmat_syscalls_make(VirmatArrayView input, VirmatArrayView output, VirmatArrayView syscall) {
  VirmatSyscalls syscalls;
  memset(&syscalls, 0, sizeof syscalls);
  syscalls.input = input;
  syscalls.output = output;
  syscalls.syscall = syscall;
  return syscalls;
}

VMT_DEF void virmat_init(Virmat *virmat, VirmatMemorySegmentHeader *virmat_memory_segment_headers, VirmatSyscalls syscalls) {
  u64 registers_reserve;
  u64 stack_reserve;
  u64 memory_reserve;
  u64 total_reserve;
  RegisterOperand stack_register;
  Instruction set_stack_register;
  assert(virmat->program_header.program_header_size == sizeof virmat->program_header && "invalid virmat program header size");
  assert(virmat->program_header.registers_header.stack_pointer < virmat->program_header.registers_header.register_name_count && "stack pointer must be a valid register for regular use outside stack operations");
  registers_reserve = virmat->program_header.registers_header.register_name_count * sizeof *virmat->registers;
  stack_reserve = virmat->program_header.code_header.stack_size;
  memory_reserve = virmat_memory_segment_headers_get_memory_reserve(virmat, virmat_memory_segment_headers, virmat->program_header.memory_segment_header_count);
  total_reserve = memory_reserve + stack_reserve;

  stack_register.type = VIRMAT_REGISTER_TYPE_64_BIT;
  stack_register.name = virmat->program_header.registers_header.stack_pointer;
  stack_register.index = 0;

  virmat->registers = arena_alloc(&virmat->arena, registers_reserve);
  memset(virmat->registers, 0, registers_reserve);
  virmat->count = virmat->program_header.code_header.instructions_count;
  virmat->memory = arena_alloc(&virmat->arena, total_reserve);
  memset(virmat->memory, 0, total_reserve);
  virmat->virmat_memory_segments_total_size = memory_reserve;
  memset(&set_stack_register, 0, sizeof set_stack_register);
  set_stack_register.operands[0].reg = stack_register;
  set_stack_register.operands[1].num = total_reserve;
  set_stack_register.header.order = VIRMAT_INSTRUCTION_ORDER_REG_MEM;
  set_stack_register.header.headers[0] = virmat_instruction_header_make(false, 64);
  set_stack_register.header.headers[1] = virmat_instruction_header_make(false, 64);
  virmat_instruction_operands_load(virmat, set_stack_register);
  virmat->result.r64 = virmat->operands[0].r64 + virmat->operands[1].r64;
  virmat_register_operand_set_result(virmat, set_stack_register, 0);
  virmat->syscalls = syscalls;
}

VMT_DEF void virmat_free(Virmat *virmat) {
  if (virmat->buf.array) free(virmat->buf.array);
  else {
    if (virmat->array) free(virmat->array);
  }
  if (virmat->segment_headers.array) free(virmat->segment_headers.array);
  arena_free(&virmat->arena);
}

VMT_DEF i32 virmat_run(Virmat *virmat) {
  String buffer;
  u64 entry;
  VirmatOperandSizeInBytes push_size, pop_size;
  bool flag_equal, flag_zero, skip;
  bool jmp;
  bool debug;

  memset(&buffer, 0, sizeof buffer);
  entry = virmat->program_header.code_header.virmat_entry_index;
  if (!iter_to_index(virmat, entry)) {
    fprintf(stderr, "Error: no instructions found.\n");
    return 1;
  }

  debug = false;

  while (true) {
    if (debug) print_instruction(virmat, *virmat->iter, &buffer);
    if (debug) virmat_print_instruction_as_bytes(virmat->iter);
    flag_equal = virmat_flag_get(virmat, VIRMAT_FLAG_EQUAL);
    flag_zero = virmat_flags_register_get(virmat).r64 == 0;
    skip = false;
    jmp = false;
    switch (virmat_instruction_get_condition(*virmat->iter)) {
    case VIRMAT_INSTRUCTION_CONDITION_NO_CONDITION:
      break;
    case VIRMAT_INSTRUCTION_CONDITION_LESS:
      skip = !virmat_flag_get(virmat, VIRMAT_FLAG_LESS);
      break;
    case VIRMAT_INSTRUCTION_CONDITION_LESS_EQUAL:
      skip = !virmat_flag_get(virmat, VIRMAT_FLAG_LESS) && !flag_equal;
      break;
    case VIRMAT_INSTRUCTION_CONDITION_GREATER:
      skip = !virmat_flag_get(virmat, VIRMAT_FLAG_GREATER);
      break;
    case VIRMAT_INSTRUCTION_CONDITION_GREATER_EQUAL:
      skip = !virmat_flag_get(virmat, VIRMAT_FLAG_GREATER) && !flag_equal;
      break;
    case VIRMAT_INSTRUCTION_CONDITION_EQUAL:
      skip = !flag_equal;
      break;
    case VIRMAT_INSTRUCTION_CONDITION_NOT_EQUAL:
      skip = flag_equal;
      break;
    case VIRMAT_INSTRUCTION_CONDITION_ZERO:
      skip = !flag_zero;
      break;
    case VIRMAT_INSTRUCTION_CONDITION_NOT_ZERO:
      skip = flag_zero;
      break;
    case VIRMAT_INSTRUCTION_CONDITION_COUNT: default:
      assert(false && "unreachable");
      break;
    }
    if (skip) {
      if (debug) print_virmat(virmat);
      if (!iter_next(virmat)) break;
      continue;
    }
    virmat_instruction_operands_load(virmat, *virmat->iter);
    switch (virmat_instruction_get_name(*virmat->iter)) {
    case VIRMAT_INSTRUCTION_NAME_NO_OPERATION:
      break;
    case VIRMAT_INSTRUCTION_NAME_PUSH:
      push_size = virmat_instruction_operand_size_get_in_bytes(*virmat->iter, 0);
      virmat_push_by_register(virmat, virmat->operands[0], push_size);
      break;
    case VIRMAT_INSTRUCTION_NAME_POP:
      pop_size = virmat_instruction_operand_size_get_in_bytes(*virmat->iter, 0);
      virmat->result = virmat_pop_by_register(virmat, pop_size);
      virmat_operand_set_result(virmat, *virmat->iter, 0);
      break;
    case VIRMAT_INSTRUCTION_NAME_MOV:
      virmat->result = virmat->operands[1];
      virmat_operand_set_result(virmat, *virmat->iter, 0);
      break;
    case VIRMAT_INSTRUCTION_NAME_ADD:
      virmat->result.r64 = virmat->operands[1].r64 + virmat->operands[2].r64;
      virmat_operand_set_result(virmat, *virmat->iter, 0);
      break;
    case VIRMAT_INSTRUCTION_NAME_SUB:
      virmat->result.r64 = virmat->operands[1].r64 - virmat->operands[2].r64;
      virmat_operand_set_result(virmat, *virmat->iter, 0);
      break;
    case VIRMAT_INSTRUCTION_NAME_MUL:
      virmat->result.r64 = virmat->operands[1].r64 * virmat->operands[2].r64;
      virmat_operand_set_result(virmat, *virmat->iter, 0);
      break;
    case VIRMAT_INSTRUCTION_NAME_DIV:
      assert(virmat->operands[2].r64 != 0 && "illegal division (division by 0)");
      virmat->result.r64 = virmat->operands[1].r64 / virmat->operands[2].r64;
      virmat_operand_set_result(virmat, *virmat->iter, 0);
      break;
    case VIRMAT_INSTRUCTION_NAME_MOD:
      assert(virmat->operands[2].r64 != 0 && "illegal mod (mod 0)");
      virmat->result.r64 = virmat->operands[1].r64 % virmat->operands[2].r64;
      virmat_operand_set_result(virmat, *virmat->iter, 0);
      break;
    case VIRMAT_INSTRUCTION_NAME_SHL:
      virmat->result.r64 = virmat->operands[1].r64 << virmat->operands[2].r64;
      virmat_operand_set_result(virmat, *virmat->iter, 0);
      break;
    case VIRMAT_INSTRUCTION_NAME_SHR:
      virmat->result.r64 = virmat->operands[1].r64 >> virmat->operands[2].r64;
      virmat_operand_set_result(virmat, *virmat->iter, 0);
      break;
    case VIRMAT_INSTRUCTION_NAME_OR:
      virmat->result.r64 = virmat->operands[1].r64 | virmat->operands[2].r64;
      virmat_operand_set_result(virmat, *virmat->iter, 0);
      break;
    case VIRMAT_INSTRUCTION_NAME_AND:
      virmat->result.r64 = virmat->operands[1].r64 & virmat->operands[2].r64;
      virmat_operand_set_result(virmat, *virmat->iter, 0);
      break;
    case VIRMAT_INSTRUCTION_NAME_XOR:
      virmat->result.r64 = virmat->operands[1].r64 ^ virmat->operands[2].r64;
      virmat_operand_set_result(virmat, *virmat->iter, 0);
      break;
    case VIRMAT_INSTRUCTION_NAME_CMP:
      virmat_flag_clear(virmat);
      if (virmat->operands[0].r64 < virmat->operands[1].r64) {
        virmat_flag_set(virmat, VIRMAT_FLAG_LESS);
      } else if (virmat->operands[0].r64 > virmat->operands[1].r64) {
        virmat_flag_set(virmat, VIRMAT_FLAG_GREATER);
      } else if (virmat->operands[0].r64 ==virmat->operands[1].r64) {
        virmat_flag_set(virmat, VIRMAT_FLAG_EQUAL);
      }
      break;
    case VIRMAT_INSTRUCTION_NAME_JMP:
      jmp = true;
      assert(darr_iter_to_index(virmat, virmat->operands[0].r64) && "illegal address");
      break;
    case VIRMAT_INSTRUCTION_NAME_CALL:
      jmp = true;
      virmat->result.r64 = virmat_get_index(virmat);
      virmat_push_by_register(virmat, virmat->result, VIRMAT_OPERAND_SIZE_8_BYTES);
      assert(darr_iter_to_index(virmat, virmat->operands[0].r64) && "illegal address");
      break;
    case VIRMAT_INSTRUCTION_NAME_RET:
      virmat->result = virmat_pop_by_register(virmat, VIRMAT_OPERAND_SIZE_8_BYTES);
      assert(darr_iter_to_index(virmat, virmat->result.r64) && "illegal address");
      break;
    case VIRMAT_INSTRUCTION_NAME_SYSCALL:
      virmat_instruction_run_syscall(virmat);
      break;
    case VIRMAT_INSTRUCTION_NAME_COUNT: default:
      assert(false && "unreachable");
      break;
    }
    if (debug) print_virmat(virmat);
    if (virmat_flag_get(virmat, VIRMAT_FLAG_EXIT)) break;
    if (jmp) continue;
    if (!iter_next(virmat)) break;
  }
  if (buffer.array) free(buffer.array);

  return (i32) virmat->exit_code;
}

VMT_DEF u64 virmat_get_index(const Virmat *virmat) {
  return (u64) (virmat->iter - virmat->array);
}

VMT_DEF OperandType virmat_instruction_operand_get_type(Instruction instruction, u8 operand_index) {
  switch (virmat_instruction_get_order(instruction)) {
  case VIRMAT_INSTRUCTION_ORDER_NO_OPERANDS:
    return VIRMAT_OPERAND_TYPE_NONE;
    break;
  case VIRMAT_INSTRUCTION_ORDER_NUM:
    return VIRMAT_OPERAND_TYPE_NUM;
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM:
    return VIRMAT_OPERAND_TYPE_MEM;
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_NUM:
    if (operand_index == 0) return VIRMAT_OPERAND_TYPE_MEM;
    else if (operand_index == 1) return VIRMAT_OPERAND_TYPE_NUM;
    else assert(false && "unreachable");
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_NUM_NUM:
    if (operand_index == 0) return VIRMAT_OPERAND_TYPE_MEM;
    else if (operand_index == 1 || operand_index == 2) return VIRMAT_OPERAND_TYPE_NUM;
    else assert(false && "unreachable");
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_NUM_MEM:
    if (operand_index == 0 || operand_index == 2) return VIRMAT_OPERAND_TYPE_MEM;
    else if (operand_index == 1) return VIRMAT_OPERAND_TYPE_NUM;
    else assert(false && "unreachable");
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_NUM_REG:
    if (operand_index == 0) return VIRMAT_OPERAND_TYPE_MEM;
    else if (operand_index == 1) return VIRMAT_OPERAND_TYPE_NUM;
    else if (operand_index == 2) return VIRMAT_OPERAND_TYPE_REG;
    else assert(false && "unreachable");
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_MEM:
    return VIRMAT_OPERAND_TYPE_MEM;
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_MEM_NUM:
    if (operand_index == 0 || operand_index == 1) return VIRMAT_OPERAND_TYPE_MEM;
    else if (operand_index == 2) return VIRMAT_OPERAND_TYPE_NUM;
    else assert(false && "unreachable");
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_MEM_MEM:
    return VIRMAT_OPERAND_TYPE_MEM;
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_MEM_REG:
    if (operand_index == 0 || operand_index == 1) return VIRMAT_OPERAND_TYPE_MEM;
    else if (operand_index == 2) return VIRMAT_OPERAND_TYPE_REG;
    else assert(false && "unreachable");
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_REG:
    if (operand_index == 0) return VIRMAT_OPERAND_TYPE_MEM;
    else if (operand_index == 1) return VIRMAT_OPERAND_TYPE_REG;
    else assert(false && "unreachable");
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_REG_NUM:
    if (operand_index == 0) return VIRMAT_OPERAND_TYPE_MEM;
    else if (operand_index == 1) return VIRMAT_OPERAND_TYPE_REG;
    else if (operand_index == 2) return VIRMAT_OPERAND_TYPE_NUM;
    else assert(false && "unreachable");
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_REG_MEM:
    if (operand_index == 0 || operand_index == 2) return VIRMAT_OPERAND_TYPE_MEM;
    else if (operand_index == 1) return VIRMAT_OPERAND_TYPE_REG;
    else assert(false && "unreachable");
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_REG_REG:
    if (operand_index == 0) return VIRMAT_OPERAND_TYPE_MEM;
    else if (operand_index == 1 || operand_index == 2) return VIRMAT_OPERAND_TYPE_REG;
    else assert(false && "unreachable");
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG:
    return VIRMAT_OPERAND_TYPE_REG;
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_NUM:
    if (operand_index == 0) return VIRMAT_OPERAND_TYPE_REG;
    else if (operand_index == 1) return VIRMAT_OPERAND_TYPE_NUM;
    else assert(false && "unreachable");
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_NUM_NUM:
    if (operand_index == 0) return VIRMAT_OPERAND_TYPE_REG;
    else if (operand_index == 1 || operand_index == 2) return VIRMAT_OPERAND_TYPE_NUM;
    else assert(false && "unreachable");
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_NUM_MEM:
    if (operand_index == 0) return VIRMAT_OPERAND_TYPE_REG;
    else if (operand_index == 1) return VIRMAT_OPERAND_TYPE_NUM;
    else if (operand_index == 2) return VIRMAT_OPERAND_TYPE_MEM;
    else assert(false && "unreachable");
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_NUM_REG:
    if (operand_index == 0 || operand_index == 2) return VIRMAT_OPERAND_TYPE_REG;
    else if (operand_index == 1) return VIRMAT_OPERAND_TYPE_NUM;
    else assert(false && "unreachable");
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_MEM:
    if (operand_index == 0) return VIRMAT_OPERAND_TYPE_REG;
    else if (operand_index == 1) return VIRMAT_OPERAND_TYPE_MEM;
    else assert(false && "unreachable");
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_MEM_NUM:
    if (operand_index == 0) return VIRMAT_OPERAND_TYPE_REG;
    else if (operand_index == 1) return VIRMAT_OPERAND_TYPE_MEM;
    else if (operand_index == 2) return VIRMAT_OPERAND_TYPE_NUM;
    else assert(false && "unreachable");
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_MEM_MEM:
    if (operand_index == 0) return VIRMAT_OPERAND_TYPE_REG;
    else if (operand_index == 1 || operand_index == 2) return VIRMAT_OPERAND_TYPE_MEM;
    else assert(false && "unreachable");
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_MEM_REG:
    if (operand_index == 0 || operand_index == 2) return VIRMAT_OPERAND_TYPE_REG;
    else if (operand_index == 1) return VIRMAT_OPERAND_TYPE_MEM;
    else assert(false && "unreachable");
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_REG:
    return VIRMAT_OPERAND_TYPE_REG;
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_REG_NUM:
    if (operand_index == 0 || operand_index == 1) return VIRMAT_OPERAND_TYPE_REG;
    else if (operand_index == 2) return VIRMAT_OPERAND_TYPE_NUM;
    else assert(false && "unreachable");
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_REG_MEM:
    if (operand_index == 0 || operand_index == 1) return VIRMAT_OPERAND_TYPE_REG;
    else if (operand_index == 2) return VIRMAT_OPERAND_TYPE_MEM;
    else assert(false && "unreachable");
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_REG_REG:
    return VIRMAT_OPERAND_TYPE_REG;
    break;
  case VIRMAT_INSTRUCTION_ORDER_COUNT: default:
    assert(false && "unreachable");
    break;
  }
}

VMT_DEF InstructionName virmat_instruction_get_name(Instruction instruction) {
  return (InstructionName) instruction.header.name;
}

VMT_DEF InstructionCondition virmat_instruction_get_condition(Instruction instruction) {
  return (InstructionCondition) instruction.header.condition;
}

VMT_DEF InstructionOrder virmat_instruction_get_order(Instruction instruction) {
  return (InstructionOrder) instruction.header.order;
}

VMT_DEF void virmat_push_by_register(Virmat *virmat, Register push, VirmatOperandSizeInBytes push_size) {
  u8 *stack;
  u64 stack_start, stack_end;
  Register stack_pointer;
  stack_start = virmat_stack_start_get(virmat);
  stack_end = virmat_stack_end_get(virmat);
  stack_pointer = virmat_stack_pointer_get(virmat);

  /*
    stack pointer starts at the end
    decrements, then moves for push
    moves, then increments for pop
   */

  assert(stack_pointer.r64 > stack_end && "stack overflow");
  assert(stack_pointer.r64 <= stack_start && "stack underflow");
  stack_pointer.r64 -= push_size;

  stack = (u8 *) stack_pointer.r64;
  switch (push_size) {
  case VIRMAT_OPERAND_SIZE_0_BYTES:
    assert(false && "unreachable");
    break;
  case VIRMAT_OPERAND_SIZE_1_BYTE:
    *stack = push.r8.parts[0];
    break;
  case VIRMAT_OPERAND_SIZE_2_BYTES:
    *(u16 *) stack = push.r16.parts[0];
    break;
  case VIRMAT_OPERAND_SIZE_4_BYTES:
    *(u32 *) stack = push.r32.parts[0];
    break;
  case VIRMAT_OPERAND_SIZE_8_BYTES:
    *(u64 *) stack = push.r64;
    break;
  case VIRMAT_OPERAND_SIZE_IN_BYTES_COUNT: default:
    assert(false && "unreachable");
    break;
  }

  virmat_stack_pointer_set(virmat, stack_pointer);
}

VMT_DEF Register virmat_pop_by_register(Virmat *virmat, VirmatOperandSizeInBytes pop_size) {
  u8 *stack;
  u64 stack_start, stack_end;
  Register stack_pointer, pop;

  stack_start = virmat_stack_start_get(virmat);
  stack_end = virmat_stack_end_get(virmat);
  stack_pointer = virmat_stack_pointer_get(virmat);
  memset(&pop, 0, sizeof pop);

  /*
    stack pointer starts at the end
    decrements, then moves for push
    moves, then increments for pop
   */

  assert(stack_pointer.r64 > stack_end && "stack overflow");
  assert(stack_pointer.r64 <= stack_start && "stack underflow");
  stack = (u8 *) stack_pointer.r64;
  switch (pop_size) {
  case VIRMAT_OPERAND_SIZE_0_BYTES:
    assert(false && "unreachable");
    break;
  case VIRMAT_OPERAND_SIZE_1_BYTE:
    pop.r8.parts[0] = *stack;
    break;
  case VIRMAT_OPERAND_SIZE_2_BYTES:
    pop.r16.parts[0] = *(u16 *) stack;
    break;
  case VIRMAT_OPERAND_SIZE_4_BYTES:
    pop.r32.parts[0] = *(u32 *) stack;
    break;
  case VIRMAT_OPERAND_SIZE_8_BYTES:
    pop.r64 = *(u64 *) stack;
    break;
  case VIRMAT_OPERAND_SIZE_IN_BYTES_COUNT: default:
    assert(false && "unreachable");
    break;
  }
  stack_pointer.r64 += pop_size;
  virmat_stack_pointer_set(virmat, stack_pointer);
  return pop;
}

VMT_DEF void virmat_instruction_run_syscall(Virmat *virmat) {
  VirmatSyscalls syscalls;
  VirmatSyscallType syscall_index;
  u64 i;
  Register reg;
  /* for read and write syscalls */
  u64 read_write_result;
  Register buffer, elements_count, element_size, file;
  /* for alloc and arena_alloc syscalls */
  void *ptr;
  Register size;
  /* for free syscall */
  Register pointer;
  /* for exit syscall */
  Register exit_code;
  /* for file open syscall */
  Register file_name, mode;
  FILE *file_pointer;
  /* for file close syscall */
  Register file_handle;
  /* for file size get syscall */
  i64 file_size;

  syscalls = virmat->syscalls;
  assert(syscalls.input.count > 0 && "syscall input register name count must be positive to make any syscall");
  assert(syscalls.output.count > 0 && "syscall output register name count must be positive to make any syscall");
  assert(syscalls.syscall.count > 0 && "syscall name count must be positive to make any syscall");
  if (virmat_is_sandboxed(virmat)) {
    fprintf(stderr, "Error: sandboxed virmat isn't supported yet.\n");
    assert(false && "unreachable");
  }

  reg = virmat_register_get(virmat, *syscalls.input.start);
  for (i = 0; i < syscalls.syscall.count; i++) {
    if (reg.r64 == syscalls.syscall.start[i]) break;
  }

  if (i == syscalls.syscall.count) {
    fprintf(stderr, "Error: syscall index "U64_FMT" unimplemented.\n", reg.r64);
    assert(false && "unreachable");
  }

  syscall_index = (VirmatSyscallType) reg.r64;
  read_write_result = 0;

  switch (syscall_index) {
  case VIRMAT_SYSCALL_READ:
    /*
      Input: index, buffer, element_size, elements_count, file
      Output: element count read
    */
    assert(syscalls.input.count > 3 && "read syscall requires 4 input register names - index, file descriptor, buffer, and buffer size");
    buffer = virmat_register_get(virmat, syscalls.input.start[1]);
    elements_count = virmat_register_get(virmat, syscalls.input.start[2]);
    element_size = virmat_register_get(virmat, syscalls.input.start[3]);
    file = virmat_register_get(virmat, syscalls.input.start[4]);
    read_write_result = fread((void *) buffer.r64, element_size.r64, elements_count.r64, (FILE *) file.r64);
    if (read_write_result < elements_count.r64) {
      fprintf(stderr, "\nSyscall "U64_FMT" failed.\n", reg.r64);
      fprintf(stderr, "\nread_write_result = "U64_FMT"\n", read_write_result);
      fprintf(stderr, "\nelements_count.r64 = "U64_FMT"\n", elements_count.r64);
      perror("read");
    }
    virmat->result.r64 = read_write_result;
    break;
  case VIRMAT_SYSCALL_WRITE:
    /*
      Input: index, buffer, elements_count, elements_count, file
      Output: element count written
    */
    buffer = virmat_register_get(virmat, syscalls.input.start[1]);
    elements_count = virmat_register_get(virmat, syscalls.input.start[2]);
    element_size = virmat_register_get(virmat, syscalls.input.start[3]);
    file = virmat_register_get(virmat, syscalls.input.start[4]);
    read_write_result = fwrite((void *) buffer.r64, element_size.r64, elements_count.r64, (FILE *) file.r64);
    if (read_write_result < elements_count.r64) {
      fprintf(stderr, "\nSyscall "U64_FMT" failed.\n", reg.r64);
      fprintf(stderr, "\nread_write_result = "U64_FMT"\n", read_write_result);
      fprintf(stderr, "\nelements_count.r64 = "U64_FMT"\n", elements_count.r64);
      perror("write");
    }
    virmat->result.r64 = read_write_result;
    break;
  case VIRMAT_SYSCALL_ALLOC:
    /*
      Input: index, size
      Output: pointer to allocated memory
    */
    assert(syscalls.input.count > 1 && "alloc syscall requires 2 input register names - index and size");
    size = virmat_register_get(virmat, syscalls.input.start[1]);
    ptr = malloc(size.r64);
    virmat->result.r64 = (u64) ptr;
    break;
  case VIRMAT_SYSCALL_ARENA_ALLOC:
    /*
      Input: index, size
      Output: pointer to allocated memory
    */
    assert(syscalls.input.count > 1 && "arena alloc syscall requires 2 input register names - index and size");
    size = virmat_register_get(virmat, syscalls.input.start[1]);
    ptr = arena_alloc(&virmat->arena, size.r64);
    virmat->result.r64 = (u64) ptr;
    break;
  case VIRMAT_SYSCALL_FREE:
    /*
      Input: index, pointer
      Output: none
    */
    assert(syscalls.input.count > 1 && "arena alloc syscall requires 2 input register names - index and pointer");
    pointer = virmat_register_get(virmat, syscalls.input.start[1]);
    free((void *) pointer.r64);
    virmat->result = virmat_register_get(virmat, syscalls.input.start[0]);
    break;
  case VIRMAT_SYSCALL_EXIT:
    /*
      Input: index, exit_code
      Output: none
    */
    assert(syscalls.input.count > 1 && "exit syscall requires 2 input register names - index and exit code");
    exit_code = virmat_register_get(virmat, syscalls.input.start[1]);
    virmat->exit_code = exit_code.r64;
    break;
  case VIRMAT_SYSCALL_STDIN_GET:
    /*
      Input: index
      Output: stdin
    */
    file_pointer = stdin;
    virmat->result.r64 = (u64) file_pointer;
    break;
  case VIRMAT_SYSCALL_STDOUT_GET:
    /*
      Input: index
      Output: stdout
    */
    file_pointer = stdout;
    virmat->result.r64 = (u64) file_pointer;
    break;
  case VIRMAT_SYSCALL_STDERR_GET:
    /*
      Input: index
      Output: stderr
    */
    file_pointer = stderr;
    virmat->result.r64 = (u64) file_pointer;
    break;
  case VIRMAT_SYSCALL_FILE_OPEN:
    /*
      Input: index, file_name, mode
      Output: file_pointer
    */
    file_name = virmat_register_get(virmat, syscalls.input.start[1]);
    mode = virmat_register_get(virmat, syscalls.input.start[2]);
    /* virmat->result.r64 = (u64) fopen((const char *) file_name.r64, (const char *) mode.r64); */
    file_pointer = fopen((const char *) file_name.r64, (const char *) mode.r64);
    virmat->result.r64 = (u64) file_pointer;
    break;
  case VIRMAT_SYSCALL_FILE_CLOSE:
    /*
      Input: index, file_handle
      Output: none
    */
    file_handle = virmat_register_get(virmat, syscalls.input.start[1]);
    fclose((FILE *) file_handle.r64);
    virmat->result = virmat_register_get(virmat, syscalls.input.start[0]);
    break;
  case VIRMAT_SYSCALL_FILE_SIZE_GET:
    /*
      Input: index, file_handle
      Output: file_size
    */
    file_handle = virmat_register_get(virmat, syscalls.input.start[1]);
    if (fseek((FILE *) file_handle.r64, 0, SEEK_END) != 0) {
      fprintf(stderr, "Error: Could not seek to the end of file.\n");
    }
    file_size = ftell((FILE *) file_handle.r64);
    if (file_size == -1) {
      fprintf(stderr, "Error: Could not measure size of file.\n");
    }
    fseek((FILE *) file_handle.r64, 0, SEEK_SET);
    virmat->result.r64 = (u64) file_size;
    break;
  case VIRMAT_SYSCALL_COUNT: default:
    assert(false && "unreachable");
    break;
  }
  virmat_register_set(virmat, *syscalls.output.start, virmat->result);
}

VMT_DEF bool virmat_flag_get(const Virmat *virmat, VirmatFlagType flag_type) {
  assert(flag_type < VIRMAT_FLAG_TYPE_COUNT && "unreachable");
  /* return virmat->flags.r8.parts[flag_type]; */
  return virmat->flags.r64 & flag_type;
}

VMT_DEF Register virmat_flags_register_get(const Virmat *virmat) {
  return virmat->flags;
}

VMT_DEF void virmat_flag_clear(Virmat *virmat) {
  /* memset(&virmat->flags, 0, sizeof virmat->flags); */
  virmat->flags.r64 = 0;
}

VMT_DEF void virmat_flag_set(Virmat *virmat, VirmatFlagType flag_type) {
  assert(flag_type < VIRMAT_FLAG_TYPE_COUNT && "unreachable");
  /* assert(flag_value < 2 && "flag can only be 1 bit"); */
  /* virmat->flags.r8.parts[flag_type] = flag_value; */
  virmat->flags.r64 |= flag_type;
}

VMT_DEF Register virmat_instruction_operand_register_get_as_register(Virmat *virmat, Instruction instruction, u8 operand_index) {
  Register result, reg;
  Operand operand;
  u8 *memory;

  memset(&result, 0, sizeof result);
  memset(&operand, 0, sizeof operand);
  operand = instruction.operands[operand_index];
  assert(operand.reg.name < virmat->program_header.registers_header.register_name_count && "invalid register name");
  assert(sizeof max_indices / sizeof *max_indices == VIRMAT_REGISTER_TYPE_COUNT && "update max indices");
  assert(operand.reg.index < max_indices[operand.reg.type] && "invalid register index");

  reg = virmat->registers[instruction.operands[operand_index].reg.name];
  switch (instruction.operands[operand_index].reg.type) {
  case VIRMAT_REGISTER_TYPE_8_BIT:
    result.r8.parts[0] = reg.r8.parts[operand.reg.index];
    break;
  case VIRMAT_REGISTER_TYPE_16_BIT:
    result.r16.parts[0] = reg.r16.parts[operand.reg.index];
    break;
  case VIRMAT_REGISTER_TYPE_32_BIT:
    result.r32.parts[0] = reg.r32.parts[operand.reg.index];
    break;
  case VIRMAT_REGISTER_TYPE_64_BIT:
    result.r64 = reg.r64;
    break;
  case VIRMAT_REGISTER_TYPE_COUNT:
    assert(false && "unreachable");
    break;
  }

  if (virmat_instruction_header_is_deref(instruction.header.headers[operand_index])) {
    memory = (u8 *) result.r64;
    memset(&result, 0, sizeof result);
    switch (virmat_instruction_operand_size_get(instruction, operand_index)) {
    case VIRMAT_OPERAND_SIZE_0_BIT:
      assert(false && "unreachable");
      break;
    case VIRMAT_OPERAND_SIZE_8_BIT:
      result.r8.parts[0] = *memory;
      break;
    case VIRMAT_OPERAND_SIZE_16_BIT:
      result.r16.parts[0] = *(u16 *) memory;
      break;
    case VIRMAT_OPERAND_SIZE_32_BIT:
      result.r32.parts[0] = *(u32 *) memory;
      break;
    case VIRMAT_OPERAND_SIZE_64_BIT:
      result.r64 = *(u64 *) memory;
      break;
    case VIRMAT_OPERAND_SIZE_COUNT: default:
      assert(false && "unreachable");
      break;
    }
  }

  return result;
}

VMT_DEF Register virmat_instruction_operand_number_get_as_register(Instruction instruction, u8 operand_index) {
  Register result;
  memset(&result, 0, sizeof result);
  switch (virmat_instruction_operand_size_get(instruction, operand_index)) {
  case VIRMAT_OPERAND_SIZE_0_BIT:
    assert(false && "unreachable");
    break;
  case VIRMAT_OPERAND_SIZE_8_BIT:
    result.r8.parts[0] = (u8) instruction.operands[operand_index].num;
    break;
  case VIRMAT_OPERAND_SIZE_16_BIT:
    result.r16.parts[0] = (u16) instruction.operands[operand_index].num;
    break;
  case VIRMAT_OPERAND_SIZE_32_BIT:
    result.r32.parts[0] = (u32) instruction.operands[operand_index].num;
    break;
  case VIRMAT_OPERAND_SIZE_64_BIT:
    result.r64 = instruction.operands[operand_index].num;
    break;
  case VIRMAT_OPERAND_SIZE_COUNT: default:
    assert(false && "unreachable");
    break;
  }
  return result;
}

VMT_DEF Register virmat_instruction_operand_memory_get_as_register(Virmat *virmat, Instruction instruction, u8 operand_index) {
  Register result;
  u8 *memory;
  u64 memory_as_number;
  u64 index;
  memset(&result, 0, sizeof result);
  index = instruction.operands[operand_index].num;
  memory = virmat_memory_get_pointer(virmat, index);
  if (virmat_instruction_header_is_deref(instruction.header.headers[operand_index])) {
    assert(virmat_memory_is_read(virmat, index) && "invalid read");
    switch (virmat_instruction_operand_size_get(instruction, operand_index)) {
    case VIRMAT_OPERAND_SIZE_0_BIT:
      assert(false && "unreachable");
      break;
    case VIRMAT_OPERAND_SIZE_8_BIT:
      result.r8.parts[0] = *memory;
      break;
    case VIRMAT_OPERAND_SIZE_16_BIT:
      result.r16.parts[0] = *(u16 *) memory;
      break;
    case VIRMAT_OPERAND_SIZE_32_BIT:
      result.r32.parts[0] = *(u32 *) memory;
      break;
    case VIRMAT_OPERAND_SIZE_64_BIT:
      result.r64 = *(u64 *) memory;
      break;
    case VIRMAT_OPERAND_SIZE_COUNT: default:
      assert(false && "unreachable");
      break;
    }
  } else {
    memory_as_number = (u64) memory;
    switch (virmat_instruction_operand_size_get(instruction, operand_index)) {
    case VIRMAT_OPERAND_SIZE_0_BIT:
      assert(false && "unreachable");
      break;
    case VIRMAT_OPERAND_SIZE_8_BIT:
      result.r8.parts[0] = (u8) memory_as_number;
      break;
    case VIRMAT_OPERAND_SIZE_16_BIT:
      result.r16.parts[0] = (u16) memory_as_number;
      break;
    case VIRMAT_OPERAND_SIZE_32_BIT:
      result.r32.parts[0] = (u32) memory_as_number;
      break;
    case VIRMAT_OPERAND_SIZE_64_BIT:
      result.r64 = memory_as_number;
      break;
    case VIRMAT_OPERAND_SIZE_COUNT: default:
      assert(false && "unreachable");
      break;
    }
  }
  return result;
}

VMT_DEF void virmat_instruction_operands_load(Virmat *virmat, Instruction instruction) {
  memset(&virmat->result, 0, sizeof virmat->result);
  memset(&virmat->operands, 0, sizeof virmat->operands);
  switch (virmat_instruction_get_order(instruction)) {
  case VIRMAT_INSTRUCTION_ORDER_NO_OPERANDS:
    break;
  case VIRMAT_INSTRUCTION_ORDER_NUM:
    virmat->operands[0] = virmat_instruction_operand_number_get_as_register(instruction, 0);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM:
    virmat->operands[0] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 0);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_NUM:
    virmat->operands[0] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_number_get_as_register(instruction, 1);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_NUM_NUM:
    virmat->operands[0] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_number_get_as_register(instruction, 1);
    virmat->operands[2] = virmat_instruction_operand_number_get_as_register(instruction, 2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_NUM_MEM:
    virmat->operands[0] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_number_get_as_register(instruction, 1);
    virmat->operands[2] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_NUM_REG:
    virmat->operands[0] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_number_get_as_register(instruction, 1);
    virmat->operands[2] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_MEM:
    virmat->operands[0] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 1);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_MEM_NUM:
    virmat->operands[0] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 1);
    virmat->operands[2] = virmat_instruction_operand_number_get_as_register(instruction, 2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_MEM_MEM:
    virmat->operands[0] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 1);
    virmat->operands[2] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_MEM_REG:
    virmat->operands[0] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 1);
    virmat->operands[2] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_REG:
    virmat->operands[0] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 1);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_REG_NUM:
    virmat->operands[0] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 1);
    virmat->operands[2] = virmat_instruction_operand_number_get_as_register(instruction, 2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_REG_MEM:
    virmat->operands[0] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 1);
    virmat->operands[2] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_MEM_REG_REG:
    virmat->operands[0] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 1);
    virmat->operands[2] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG:
    virmat->operands[0] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 0);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_NUM:
    virmat->operands[0] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_number_get_as_register(instruction, 1);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_NUM_NUM:
    virmat->operands[0] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_number_get_as_register(instruction, 1);
    virmat->operands[2] = virmat_instruction_operand_number_get_as_register(instruction, 2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_NUM_MEM:
    virmat->operands[0] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_number_get_as_register(instruction, 1);
    virmat->operands[2] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_NUM_REG:
    virmat->operands[0] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_number_get_as_register(instruction, 1);
    virmat->operands[2] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_MEM:
    virmat->operands[0] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 1);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_MEM_NUM:
    virmat->operands[0] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 1);
    virmat->operands[2] = virmat_instruction_operand_number_get_as_register(instruction, 2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_MEM_MEM:
    virmat->operands[0] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 1);
    virmat->operands[2] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_MEM_REG:
    virmat->operands[0] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 1);
    virmat->operands[2] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_REG:
    virmat->operands[0] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 1);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_REG_NUM:
    virmat->operands[0] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 1);
    virmat->operands[2] = virmat_instruction_operand_number_get_as_register(instruction, 2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_REG_MEM:
    virmat->operands[0] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 1);
    virmat->operands[2] = virmat_instruction_operand_memory_get_as_register(virmat, instruction, 2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_REG_REG_REG:
    virmat->operands[0] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 0);
    virmat->operands[1] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 1);
    virmat->operands[2] = virmat_instruction_operand_register_get_as_register(virmat, instruction, 2);
    break;
  case VIRMAT_INSTRUCTION_ORDER_COUNT: default:
    assert(false && "unreachable");
    break;
  }
}

VMT_DEF void virmat_register_operand_set_result(Virmat *virmat, Instruction instruction, u8 operand_index) {
  u8 *memory;
  u64 memory_as_number;
  Register operand;
  RegisterOperand reg;
  memset(&reg, 0, sizeof reg);
  reg = instruction.operands[operand_index].reg;
  assert(reg.name < virmat->program_header.registers_header.register_name_count && "invalid register name");
  assert(sizeof max_indices / sizeof *max_indices == VIRMAT_REGISTER_TYPE_COUNT && "update max indices");
  assert(reg.index < max_indices[reg.type] && "invalid register index");

  if (virmat_instruction_header_is_deref(instruction.header.headers[operand_index])) {
    memset(&operand, 0, sizeof operand);
    operand = virmat->registers[reg.name];
    memory_as_number = 0;
    switch (instruction.operands[operand_index].reg.type) {
    case VIRMAT_REGISTER_TYPE_8_BIT:
      memory_as_number = operand.r8.parts[reg.index];
      break;
    case VIRMAT_REGISTER_TYPE_16_BIT:
      memory_as_number = operand.r16.parts[reg.index];
      break;
    case VIRMAT_REGISTER_TYPE_32_BIT:
      memory_as_number = operand.r32.parts[reg.index];
      break;
    case VIRMAT_REGISTER_TYPE_64_BIT:
      memory_as_number = operand.r64;
      break;
    case VIRMAT_REGISTER_TYPE_COUNT:
      assert(false && "unreachable");
      break;
    }
    memory = (u8 *) memory_as_number;
    switch (virmat_instruction_operand_size_get(instruction, operand_index)) {
    case VIRMAT_OPERAND_SIZE_0_BIT:
      assert(false && "unreachable");
      break;
    case VIRMAT_OPERAND_SIZE_8_BIT:
      *memory = virmat->result.r8.parts[reg.index];
      break;
    case VIRMAT_OPERAND_SIZE_16_BIT:
      *(u16 *) memory = virmat->result.r16.parts[reg.index];
      break;
    case VIRMAT_OPERAND_SIZE_32_BIT:
      *(u32 *) memory = virmat->result.r32.parts[reg.index];
      break;
    case VIRMAT_OPERAND_SIZE_64_BIT:
      *(u64 *) memory = virmat->result.r64;
      break;
    case VIRMAT_OPERAND_SIZE_COUNT: default:
      assert(false && "unreachable");
      break;
    }
    return;
  }
  switch (reg.type) {
  case VIRMAT_REGISTER_TYPE_8_BIT:
    virmat->registers[reg.name].r8.parts[reg.index] = virmat->result.r8.parts[0];
    break;
  case VIRMAT_REGISTER_TYPE_16_BIT:
    virmat->registers[reg.name].r16.parts[reg.index] = virmat->result.r16.parts[0];
    break;
  case VIRMAT_REGISTER_TYPE_32_BIT:
    virmat->registers[reg.name].r32.parts[reg.index] = virmat->result.r32.parts[0];
    break;
  case VIRMAT_REGISTER_TYPE_64_BIT:
    virmat->registers[reg.name].r64 = virmat->result.r64;
    break;
  case VIRMAT_REGISTER_TYPE_COUNT: default:
    assert(false && "unreachable");
    break;
  }
}

VMT_DEF void virmat_memory_operand_set_result(Virmat *virmat, u64 index, VirmatOperandSize operand_size) {
  u8 *memory;
  assert(virmat_memory_is_write(virmat, index) && "invalid write");
  memory = virmat_memory_get_pointer(virmat, index);

  switch (operand_size) {
  case VIRMAT_OPERAND_SIZE_0_BIT:
    assert(false && "unreachable");
    break;
  case VIRMAT_OPERAND_SIZE_8_BIT:
    *memory = virmat->result.r8.parts[0];
    break;
  case VIRMAT_OPERAND_SIZE_16_BIT:
    *(u16 *) memory = virmat->result.r16.parts[0];
    break;
  case VIRMAT_OPERAND_SIZE_32_BIT:
    *(u32 *) memory = virmat->result.r32.parts[0];
    break;
  case VIRMAT_OPERAND_SIZE_64_BIT:
    *(u64 *) memory = virmat->result.r64;
    break;
  case VIRMAT_OPERAND_SIZE_COUNT: default:
    assert(false && "unreachable");
    break;
  }
}

VMT_DEF void virmat_operand_set_result(Virmat *virmat, Instruction instruction, u8 operand_index) {
  VirmatOperandSize operand_size;
  switch (virmat_instruction_operand_get_type(instruction, operand_index)) {
  case VIRMAT_OPERAND_TYPE_NONE:
  case VIRMAT_OPERAND_TYPE_NUM:
    assert(false && "unreachable");
    break;
  case VIRMAT_OPERAND_TYPE_MEM:
    operand_size = virmat_instruction_operand_size_get(instruction, operand_index);
    virmat_memory_operand_set_result(virmat, instruction.operands[operand_index].num, operand_size);
    break;
  case VIRMAT_OPERAND_TYPE_REG:
    virmat_register_operand_set_result(virmat, instruction, operand_index);
    break;
  case VIRMAT_OPERAND_TYPE_COUNT: default:
    assert(false && "unreachable");
    break;
  }
}

VMT_DEF VirmatMemorySegmentHeader virmat_memory_segment_header_get(const Virmat *virmat, u64 index) {
  VirmatMemorySegmentHeader result;
  u64 i;
  memset(&result, 0, sizeof result);
  for (i = 0; i < virmat->segment_headers.count; i++) {
    result = virmat->segment_headers.array[i];
    if (result.memory_segment_start > index) continue;
    if (result.memory_segment_start + result.memory_segment_size <= index) continue;
    break;
  }
  return result;
}

VMT_DEF bool virmat_is_sandboxed(const Virmat *virmat) {
  return virmat->program_header.options_header.is_sandboxed;
}

VMT_DEF bool virmat_memory_is_read(const Virmat *virmat, u64 index) {
  return virmat_memory_segment_header_get(virmat, index).read;
}

VMT_DEF bool virmat_memory_is_write(const Virmat *virmat, u64 index) {
  return virmat_memory_segment_header_get(virmat, index).write;
}

VMT_DEF u8 *virmat_memory_get_pointer(const Virmat *virmat, u64 index) {
  return virmat->memory + index;
}

VMT_DEF u64 virmat_stack_start_get(const Virmat *virmat) {
  return virmat_stack_end_get(virmat) + virmat->program_header.code_header.stack_size;
}

VMT_DEF u64 virmat_stack_end_get(const Virmat *virmat) {
  return (u64) virmat->memory + virmat->virmat_memory_segments_total_size;
}

VMT_DEF Register virmat_register_get(const Virmat *virmat, u16 register_name) {
  return virmat->registers[register_name];
}

VMT_DEF void virmat_register_set(Virmat *virmat, u16 register_name, Register reg) {
  virmat->registers[register_name] = reg;
}

VMT_DEF u16 virmat_syscall_register_name_get(const Virmat *virmat, u8 index) {
  assert(false && "unimplemented");
  (void)virmat;
  (void)index;
  /* return virmat->program_header.registers_header.syscall_register_names[index]; */
}

VMT_DEF Register virmat_stack_pointer_get(const Virmat *virmat) {
  return virmat->registers[virmat->program_header.registers_header.stack_pointer];
}

VMT_DEF void virmat_stack_pointer_set(Virmat *virmat, Register reg) {
  virmat->registers[virmat->program_header.registers_header.stack_pointer] = reg;
}

VMT_DEF u8 virmat_instruction_header_make(u8 deref, u8 size) {
  assert(deref < 2 && "deref can only be 1 bit");
  assert((size == 8 || size == 16 || size == 32 || size == 64) && "invalid size");
  return (u8) (deref << 7) | size;
}

VMT_DEF bool virmat_instruction_header_is_deref(u8 header) {
  return header & 0x80;
}

VMT_DEF VirmatOperandSize virmat_instruction_operand_size_get(Instruction instruction, u8 operand_index) {
  u8 result;
  result = virmat_instruction_header_size(instruction.header.headers[operand_index]);
  return (VirmatOperandSize) result;
}

VMT_DEF VirmatOperandSizeInBytes virmat_instruction_operand_size_get_in_bytes(Instruction instruction, u8 operand_index) {
  u8 result;
  result = virmat_instruction_header_size(instruction.header.headers[operand_index]) / 8;
  return (VirmatOperandSizeInBytes) result;
}

VMT_DEF u8 virmat_instruction_header_size(u8 header) {
  return header & 0x7f;
}

VMT_DEF u8 virmat_instruction_header_size_in_bytes(u8 header) {
  return virmat_instruction_header_size(header) / 8;
}

VMT_DEF const char *virmat_memory_operand_to_cstr(const Virmat *virmat, u64 mem, u8 header, String *buf) {
  const char *cstr;
  u8* memory;
  darr_dynarr_reserve(buf, buf->count + 160);
  cstr = buf->array + buf->count;
  if (virmat_instruction_header_is_deref(header)) {
    darr_dynarr_insert(buf, 'u');
    append_num_to_string(buf, virmat_instruction_header_size(header));
    darr_dynarr_insert(buf, ' ');
    darr_dynarr_insert(buf, '[');
  }
  memory = virmat_memory_get_pointer(virmat, mem);
  append_num_to_string(buf, (u64) memory);
  if (virmat_instruction_header_is_deref(header)) {
    darr_dynarr_insert(buf, ']');
  }
  darr_dynarr_insert(buf, '\0');
  return cstr;
}

VMT_DEF const char *virmat_register_operand_to_cstr(const Virmat *virmat, RegisterOperand reg, u8 header, String *buf) {
  const char *cstr;
  const char *register_name;
  bool append_index;
  assert(sizeof register_names / sizeof *register_names == VIRMAT_REGISTER_TYPE_COUNT && "update register names");
  assert(sizeof max_indices / sizeof *max_indices == VIRMAT_REGISTER_TYPE_COUNT && "update max indices");
  assert(reg.type < VIRMAT_REGISTER_TYPE_COUNT && "unreachable");
  darr_dynarr_reserve(buf, buf->count + 160);
  cstr = buf->array + buf->count;
  register_name = register_names[reg.type];
  if (virmat_instruction_header_is_deref(header)) {
    darr_dynarr_insert(buf, 'u');
    append_num_to_string(buf, virmat_instruction_header_size(header));
    darr_dynarr_insert(buf, ' ');
    darr_dynarr_insert(buf, '[');
  }
  assert(reg.name < virmat->program_header.registers_header.register_name_count && "invalid register name");
  assert(reg.index < max_indices[reg.type] && "invalid register index");
  append_index = reg.type != VIRMAT_REGISTER_TYPE_64_BIT;
  append_cstr_to_string(buf, register_name);
  append_num_to_string(buf, reg.name);
  if (append_index) {
    darr_dynarr_insert(buf, '_');
    append_num_to_string(buf, reg.index);
  }
  if (virmat_instruction_header_is_deref(header)) darr_dynarr_insert(buf, ']');
  darr_dynarr_insert(buf, '\0');
  return cstr;
}

VMT_DEF bool virmat_write_vmt_to_file(Virmat *virmat, const char *output) {
  u64 i, total_size, inst_size;
  u64 input_byte_count, output_byte_count, syscall_byte_count;
  VirmatSyscalls syscalls;
  if (output == NULL) {
    fprintf(stderr, "Error: Invalid file name (null pointer).\n");
    return false;
  }
  if (virmat->count == 0 || virmat->array == NULL) {
    fprintf(stderr, "Error: No instructions found.\n");
    return false;
  }
  memset(&syscalls, 0, sizeof syscalls);
  syscalls = virmat->syscalls;
  input_byte_count = sizeof *syscalls.input.start * syscalls.input.count;
  output_byte_count = sizeof *syscalls.output.start * syscalls.output.count;
  syscall_byte_count = sizeof *syscalls.syscall.start * syscalls.syscall.count;
  inst_size = sizeof *virmat->array;
  total_size = inst_size * virmat->count;
  total_size += sizeof virmat->program_header;
  total_size += virmat->segment_headers.count * sizeof *virmat->segment_headers.array;
  total_size += input_byte_count;
  total_size += output_byte_count;
  total_size += syscall_byte_count;
  for (i = 0; i < virmat->segment_headers.count; i++) {
    total_size += virmat->segment_headers.array[i].memory_segment_size;
  }
  total_size += virmat->program_header.code_header.stack_size;
  virmat->buf.count = 0;
  if (virmat->buf.count == 0) {
    darr_dynarr_reserve(&virmat->buf, total_size);
    memset(virmat->buf.array, 0, virmat->buf.count);
    append_to_string(&virmat->buf, (const char *) &virmat->program_header, sizeof virmat->program_header);
    for (i = 0; i < virmat->segment_headers.count; i++) {
      append_to_string(&virmat->buf, (const char *) (virmat->segment_headers.array + i), sizeof *virmat->segment_headers.array);
    }
    if (syscalls.input.start != NULL) {
      append_to_string(&virmat->buf, (const char *) syscalls.input.start, input_byte_count);
    } else {
      for (i = 0; i < input_byte_count; i++) {
        darr_dynarr_insert(&virmat->buf, 0);
      }
    }
    if (syscalls.output.start != NULL) {
      append_to_string(&virmat->buf, (const char *) syscalls.output.start, output_byte_count);
    } else {
      for (i = 0; i < output_byte_count; i++) {
        darr_dynarr_insert(&virmat->buf, 0);
      }
    }
    if (syscalls.syscall.start != NULL) {
      append_to_string(&virmat->buf, (const char *) syscalls.syscall.start, syscall_byte_count);
    } else {
      for (i = 0; i < syscall_byte_count; i++) {
        darr_dynarr_insert(&virmat->buf, 0);
      }
    }
    for (i = 0; i < virmat->count; i++) {
      Instruction *instruction = virmat->array + i;
      append_to_string(&virmat->buf, (const char *) instruction, inst_size);
    }

    for (i = 0; i < virmat->segment_headers.count; i++) {
      append_to_string(&virmat->buf, (const char *) virmat_memory_get_pointer(virmat, virmat->segment_headers.array[i].memory_segment_start), virmat->segment_headers.array[i].memory_segment_size);
    }

    append_to_string(&virmat->buf, (const char *) virmat_memory_get_pointer(virmat, virmat_memory_segment_headers_get_memory_reserve(virmat, virmat->segment_headers.array, virmat->segment_headers.count)), virmat->program_header.code_header.stack_size);
  }
  assert(total_size == virmat->buf.count && "size mismatch");
  if (!write_to_file(output, &virmat->buf)) return false;
  if (virmat->buf.array) free(virmat->buf.array);
  if (virmat->array) free(virmat->array);
  if (virmat->segment_headers.array) free(virmat->segment_headers.array);
  return true;
}

VMT_DEF bool virmat_read_vmt_from_file(Virmat *virmat, const char *input) {
  u64 inst_size, header_sizes_total, memory_size, stack_size;
  VirmatProgramHeader *program_header;
  VirmatMemorySegmentHeader *memory_segment_headers;
  VirmatArrayView syscalls_input, syscalls_output, syscalls_syscall;
  VirmatNameHeader input_header, output_header, syscall_header;
  VirmatSyscalls syscalls;
  char *current;
  if (!read_from_file(input, &virmat->buf)) return false;
  if (strncmp(virmat->buf.array, VIRMAT_PROGRAM_HEADER_MAGIC, sizeof virmat->program_header.magic) != 0) {
    fprintf(stderr, "Error: virmat header magic is invalid.\n");
    fprintf(stderr, "Note: virmat header magic is VMT.\n");
    return false;
  }
  assert(virmat->buf.count >= sizeof virmat->program_header);
  current = virmat->buf.array;
  memset(&syscalls, 0, sizeof syscalls);
  memset(&syscalls_input, 0, sizeof syscalls_input);
  memset(&syscalls_output, 0, sizeof syscalls_output);
  memset(&syscalls_syscall, 0, sizeof syscalls_syscall);
  memset(&input_header, 0, sizeof input_header);
  memset(&output_header, 0, sizeof output_header);
  memset(&syscall_header, 0, sizeof syscall_header);
  program_header = (VirmatProgramHeader *) current;
  virmat->program_header = *program_header;
  current += sizeof virmat->program_header;
  input_header = virmat->program_header.registers_header.syscall_header.input;
  output_header = virmat->program_header.registers_header.syscall_header.output;
  syscall_header = virmat->program_header.registers_header.syscall_header.syscall;
  memory_segment_headers = (VirmatMemorySegmentHeader *) current;
  current += virmat->program_header.memory_segment_header_count * sizeof *memory_segment_headers;
  if (virmat->program_header.memory_segment_header_count == 0) memory_segment_headers = NULL;
  inst_size = sizeof *virmat->array;
  syscalls_input = virmat_array_view_make((u16 *) current, input_header.count);
  if (input_header.start == 0) syscalls_input.start = NULL;
  current += input_header.count * sizeof *syscalls_input.start;
  syscalls_output = virmat_array_view_make((u16 *) current, output_header.count);
  if (output_header.start == 0) syscalls_output.start = NULL;
  current += output_header.count * sizeof *syscalls_output.start;
  syscalls_syscall = virmat_array_view_make((u16 *) current, syscall_header.count);
  if (syscall_header.start == 0) syscalls_syscall.start = NULL;
  current += syscall_header.count * sizeof *syscalls_syscall.start;
  virmat->array = (Instruction *) current;
  syscalls = virmat_syscalls_make(syscalls_input, syscalls_output, syscalls_syscall);
  virmat_init(virmat, memory_segment_headers, syscalls);
  header_sizes_total = (u64) (current - virmat->buf.array);
  memory_size = virmat_memory_segment_headers_get_memory_reserve(virmat, virmat->segment_headers.array, virmat->segment_headers.count);
  stack_size = virmat->program_header.code_header.stack_size;
  virmat->count = (virmat->buf.count - header_sizes_total - memory_size - stack_size) / inst_size;
  virmat->reserved = virmat->count;
  current += sizeof *virmat->array * virmat->count;
  if (current < virmat->buf.array + virmat->buf.count) {
    memcpy(virmat->memory, current, memory_size + stack_size);
  }
  return virmat->count == virmat->program_header.code_header.instructions_count;
}

VMT_DEF void virmat_print_instruction_as_bytes(const Instruction *instruction) {
  u64 i;
  u8 *inst = (u8 *) instruction;
  /*
    First 2 bytes are the instruction type, the index of the instruction.

    Next 2 bytes are the instruction conditional - does the instruction
    run conditionall, and if so, what flag does it check to run?

    Next byte is the instruction order - how many operands are there,
    and what type is each of the operands.

    Next 3 bytes are headers for each operand - is the operand
    dereferenced (first bit) and what is the operand size (remaining 7
    bits);
   */
  for (i = 0; i < sizeof *instruction; i++) {
    printf("%02x ", inst[i]);
  }
  putchar(10);
}

#endif /* VMT_IMPLEMENTATION */
