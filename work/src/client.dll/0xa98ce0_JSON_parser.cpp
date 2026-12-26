// src: JSON_parser.c (JSON.org reference JSON parser by Jean Gressmann, public source), as built into client.dll
//      0xa98ce0..0xa99e8f. Struct layout verified from the binary (type +0x12, handle_floats_manually +0x16,
//      stack +0x30, parse_buffer +0x38, parse_buffer_count +0x48, static_stack[128] +0x50,
//      static_parse_buffer[3500] +0xd0, malloc/free +0xe80/+0xe88), str "%lld" (JSON_PARSER_INTEGER_SSCANF_TOKEN),
//      imp:tier0.dll!V_strtod / V_sscanf / V_localeconv / MemAlloc_AllocFunc / MemAlloc_FreeFunc (Valve routes the CRT
//      calls of this file to tier0). Deviations of this build from the public file, taken from the binary:
//      JSON_parser_reset tests parse_buffer (not stack) for first use, new_JSON_parser frees the parser without a
//      NULL test when the reset fails.
//      Matched here: add_char_to_parse_buffer 0xa98ce0, parse_parse_buffer 0xa99110, push 0xa991f0,
//      delete_JSON_parser 0xa99bf0, new_JSON_parser 0xa99c80 (inlines init_JSON_config, JSON_parser_reset, push).
//      push / parse_parse_buffer / add_char_to_parse_buffer are static in JSON_parser.c; they have external linkage
//      here only because their caller JSON_parser_char (client.dll:0xa99370, 2,128 B) is not reconstructed in this
//      TU yet. new_JSON_parser is provisional: with JSON_parser_char added, push gains call sites and its
//      inlining into new_JSON_parser must be re-verified.
// Canonical recipe: area=tier1 (14.29.30037, --profile valve, /fp:fast).
#include <stddef.h>
#include <string.h>
#include <locale.h>

extern "C" {
__declspec(dllimport) double V_strtod(const char* pStr, char** ppEnd);           // src: imp:tier0.dll!V_strtod
__declspec(dllimport) int V_sscanf(const char* pStr, const char* pFormat, ...);  // src: imp:tier0.dll!V_sscanf
__declspec(dllimport) struct lconv* V_localeconv(void);                          // src: imp:tier0.dll!V_localeconv
__declspec(dllimport) void* MemAlloc_AllocFunc(size_t nSize);                    // src: imp:tier0.dll!MemAlloc_AllocFunc
__declspec(dllimport) void MemAlloc_FreeFunc(void* pMem);                        // src: imp:tier0.dll!MemAlloc_FreeFunc
}

// ---- JSON_parser.h ----
typedef long long JSON_int_t;
#define JSON_PARSER_INTEGER_SSCANF_TOKEN "%lld"

typedef enum {
    JSON_E_NONE = 0,
    JSON_E_INVALID_CHAR,
    JSON_E_INVALID_KEYWORD,
    JSON_E_INVALID_ESCAPE_SEQUENCE,
    JSON_E_INVALID_UNICODE_SEQUENCE,
    JSON_E_INVALID_NUMBER,
    JSON_E_NESTING_DEPTH_REACHED,
    JSON_E_UNBALANCED_COLLECTION,
    JSON_E_EXPECTED_KEY,
    JSON_E_EXPECTED_COLON,
    JSON_E_OUT_OF_MEMORY
} JSON_error;

typedef enum {
    JSON_T_NONE = 0,
    JSON_T_ARRAY_BEGIN,
    JSON_T_ARRAY_END,
    JSON_T_OBJECT_BEGIN,
    JSON_T_OBJECT_END,
    JSON_T_INTEGER,
    JSON_T_FLOAT,
    JSON_T_NULL,
    JSON_T_TRUE,
    JSON_T_FALSE,
    JSON_T_STRING,
    JSON_T_KEY,
    JSON_T_MAX
} JSON_type;

typedef struct JSON_value_struct {
    union {
        JSON_int_t integer_value;
        double float_value;
        struct {
            const char* value;
            size_t length;
        } str;
    } vu;
} JSON_value;

typedef struct JSON_parser_struct* JSON_parser;

typedef int (*JSON_parser_callback)(void* ctx, int type, const JSON_value* value);
typedef void* (*JSON_malloc_t)(size_t n);
typedef void (*JSON_free_t)(void* mem);

typedef struct {
    JSON_parser_callback callback;
    void* callback_ctx;
    int depth;
    int allow_comments;
    int handle_floats_manually;
    JSON_malloc_t malloc;
    JSON_free_t free;
} JSON_config;

// ---- JSON_parser.c ----
#define true 1
#define false 0

#define JSON_PARSER_STACK_SIZE 128
#define JSON_PARSER_PARSE_BUFFER_SIZE 3500

#define JSON_parser_malloc(func, bytes, reason) func(bytes)

typedef unsigned short UTF16;

struct JSON_parser_struct {
    JSON_parser_callback callback;
    void* ctx;
    signed char state, before_comment_state, type, escaped, comment, allow_comments, handle_floats_manually, error;
    char decimal_point;
    UTF16 utf16_high_surrogate;
    int current_char;
    int depth;
    int top;
    int stack_capacity;
    signed char* stack;
    char* parse_buffer;
    size_t parse_buffer_capacity;
    size_t parse_buffer_count;
    signed char static_stack[JSON_PARSER_STACK_SIZE];
    char static_parse_buffer[JSON_PARSER_PARSE_BUFFER_SIZE];
    JSON_malloc_t malloc;
    JSON_free_t free;
};
static_assert(offsetof(JSON_parser_struct, stack) == 0x30, "stack");
static_assert(offsetof(JSON_parser_struct, static_parse_buffer) == 0xd0, "static_parse_buffer");
static_assert(offsetof(JSON_parser_struct, free) == 0xe88, "free");

enum classes {
    C_SPACE, /* space */
    C_WHITE, /* other whitespace */
    C_LCURB, /* {  */
    C_RCURB, /* } */
    C_LSQRB, /* [ */
    C_RSQRB, /* ] */
    C_COLON, /* : */
    C_COMMA, /* , */
    C_QUOTE, /* " */
    C_BACKS, /* \ */
    C_SLASH, /* / */
    C_PLUS,  /* + */
    C_MINUS, /* - */
    C_POINT, /* . */
    C_ZERO,  /* 0 */
    C_DIGIT, /* 123456789 */
    C_LOW_A, /* a */
    C_LOW_B, /* b */
    C_LOW_C, /* c */
    C_LOW_D, /* d */
    C_LOW_E, /* e */
    C_LOW_F, /* f */
    C_LOW_L, /* l */
    C_LOW_N, /* n */
    C_LOW_R, /* r */
    C_LOW_S, /* s */
    C_LOW_T, /* t */
    C_LOW_U, /* u */
    C_ABCDF, /* ABCDF */
    C_E,     /* E */
    C_ETC,   /* everything else */
    C_STAR,  /* * */
    NR_CLASSES
};

#define parse_buffer_clear(jc) \
    do { \
        jc->parse_buffer_count = 0; \
        jc->parse_buffer[0] = 0; \
    } while (0)

int push(JSON_parser jc, int mode) { // src: client.dll:0xa991f0
    /*
        Push a mode onto the stack. Return false if there is overflow.
    */
    if (jc->depth < 0) {
        if (jc->top == jc->stack_capacity) {
            const size_t bytes_to_copy = jc->stack_capacity * sizeof(jc->stack[0]);
            const size_t new_capacity = jc->stack_capacity * 2;
            const size_t bytes_to_allocate = new_capacity * sizeof(jc->stack[0]);
            void* mem = JSON_parser_malloc(jc->malloc, bytes_to_allocate, "stack");
            if (!mem) {
                jc->error = JSON_E_OUT_OF_MEMORY;
                return false;
            }
            jc->stack_capacity = (int)new_capacity;
            memcpy(mem, jc->stack, bytes_to_copy);
            if (jc->stack != &jc->static_stack[0]) {
                jc->free(jc->stack);
            }
            jc->stack = (signed char*)mem;
        }
    } else {
        if (jc->top == jc->depth) {
            jc->error = JSON_E_NESTING_DEPTH_REACHED;
            return false;
        }
    }
    jc->stack[++jc->top] = (signed char)mode;
    return true;
}

void delete_JSON_parser(JSON_parser jc) { // src: client.dll:0xa99bf0
    if (jc) {
        if (jc->stack != &jc->static_stack[0]) {
            jc->free((void*)jc->stack);
        }
        if (jc->parse_buffer != &jc->static_parse_buffer[0]) {
            jc->free((void*)jc->parse_buffer);
        }
        jc->free((void*)jc);
    }
}

int parse_parse_buffer(JSON_parser jc) { // src: client.dll:0xa99110
    if (jc->callback) {
        JSON_value value, *arg = NULL;

        if (jc->type != JSON_T_NONE) {
            switch (jc->type) {
            case JSON_T_FLOAT:
                arg = &value;
                if (jc->handle_floats_manually) {
                    value.vu.str.value = jc->parse_buffer;
                    value.vu.str.length = jc->parse_buffer_count;
                } else {
                    /* not checking with end pointer b/c there may be trailing ws */
                    value.vu.float_value = V_strtod(jc->parse_buffer, NULL);
                }
                break;
            case JSON_T_INTEGER:
                arg = &value;
                V_sscanf(jc->parse_buffer, JSON_PARSER_INTEGER_SSCANF_TOKEN, &value.vu.integer_value);
                break;
            case JSON_T_STRING:
                arg = &value;
                value.vu.str.value = jc->parse_buffer;
                value.vu.str.length = jc->parse_buffer_count;
                break;
            }

            if (!(*jc->callback)(jc->ctx, jc->type, arg)) {
                return false;
            }
        }
    }

    parse_buffer_clear(jc);

    return true;
}


static int parse_buffer_grow(JSON_parser jc) {
    const size_t bytes_to_copy = jc->parse_buffer_count * sizeof(jc->parse_buffer[0]);
    const size_t new_capacity = jc->parse_buffer_capacity * 2;
    const size_t bytes_to_allocate = new_capacity * sizeof(jc->parse_buffer[0]);
    void* mem = JSON_parser_malloc(jc->malloc, bytes_to_allocate, "parse buffer");

    if (mem == NULL) {
        jc->error = JSON_E_OUT_OF_MEMORY;
        return false;
    }

    memcpy(mem, jc->parse_buffer, bytes_to_copy);

    if (jc->parse_buffer != &jc->static_parse_buffer[0]) {
        jc->free(jc->parse_buffer);
    }

    jc->parse_buffer = (char*)mem;
    jc->parse_buffer_capacity = new_capacity;

    return true;
}

static int parse_buffer_reserve_for(JSON_parser jc, unsigned chars) {
    while (jc->parse_buffer_count + chars + 1 > jc->parse_buffer_capacity) {
        if (!parse_buffer_grow(jc)) {
            return false;
        }
    }

    return true;
}

#define parse_buffer_pop_back_char(jc) \
    do { \
        --jc->parse_buffer_count; \
        jc->parse_buffer[jc->parse_buffer_count] = 0; \
    } while (0)

#define parse_buffer_push_back_char(jc, c) \
    do { \
        jc->parse_buffer[jc->parse_buffer_count++] = c; \
        jc->parse_buffer[jc->parse_buffer_count] = 0; \
    } while (0)

static int add_escaped_char_to_parse_buffer(JSON_parser jc, int next_char) {
    jc->escaped = 0;
    /* remove the backslash */
    parse_buffer_pop_back_char(jc);
    switch (next_char) {
    case 'b':
        parse_buffer_push_back_char(jc, '\b');
        break;
    case 'f':
        parse_buffer_push_back_char(jc, '\f');
        break;
    case 'n':
        parse_buffer_push_back_char(jc, '\n');
        break;
    case 'r':
        parse_buffer_push_back_char(jc, '\r');
        break;
    case 't':
        parse_buffer_push_back_char(jc, '\t');
        break;
    case '"':
        parse_buffer_push_back_char(jc, '"');
        break;
    case '\\':
        parse_buffer_push_back_char(jc, '\\');
        break;
    case '/':
        parse_buffer_push_back_char(jc, '/');
        break;
    case 'u':
        parse_buffer_push_back_char(jc, '\\');
        parse_buffer_push_back_char(jc, 'u');
        break;
    default:
        return false;
    }

    return true;
}

int add_char_to_parse_buffer(JSON_parser jc, int next_char, int next_class) { // src: client.dll:0xa98ce0
    if (!parse_buffer_reserve_for(jc, 1)) {
        return false;
    }

    if (jc->escaped) {
        if (!add_escaped_char_to_parse_buffer(jc, next_char)) {
            jc->error = JSON_E_INVALID_ESCAPE_SEQUENCE;
            return false;
        }
    } else if (!jc->comment) {
        if ((jc->type != JSON_T_NONE) | !((next_class == C_SPACE) | (next_class == C_WHITE)) /* non-white-space */) {
            parse_buffer_push_back_char(jc, (char)next_char);
        }
    }

    return true;
}

#define COUNTOF(x) (sizeof(x) / sizeof(x[0]))

enum modes {
    MODE_ARRAY = 1,
    MODE_DONE = 2,
    MODE_KEY = 3,
    MODE_OBJECT = 4
};

enum states {
    GO, /* start    */
    OK, /* ok       */
    OB, /* object   */
    KE, /* key      */
    CO, /* colon    */
    VA, /* value    */
    AR, /* array    */
    ST, /* string   */
    ES, /* escape   */
    U1, /* u1       */
    U2, /* u2       */
    U3, /* u3       */
    U4, /* u4       */
    MI, /* minus    */
    ZE, /* zero     */
    IN, /* integer  */
    FR, /* fraction */
    E1, /* e        */
    E2, /* ex       */
    E3, /* exp      */
    T1, /* tr       */
    T2, /* tru      */
    T3, /* true     */
    F1, /* fa       */
    F2, /* fal      */
    F3, /* fals     */
    F4, /* false    */
    N1, /* nu       */
    N2, /* nul      */
    N3, /* null     */
    C1, /* /        */
    C2, /* / *     */
    C3, /* *        */
    FX, /* *.* *eE* */
    D1, /* second UTF-16 character decoding started by \ */
    D2, /* second UTF-16 character proceeded by u */
    NR_STATES
};

void init_JSON_config(JSON_config* config) {
    if (config) {
        memset(config, 0, sizeof(*config));

        config->depth = JSON_PARSER_STACK_SIZE - 1;
        config->malloc = MemAlloc_AllocFunc;
        config->free = MemAlloc_FreeFunc;
    }
}

int JSON_parser_reset(JSON_parser jc) {
    if (NULL == jc) {
        return false;
    }

    jc->state = GO;
    jc->top = -1;

    /* parser has been used previously? */
    if (NULL == jc->parse_buffer) {
        /* Do we want non-bound stack? */
        if (jc->depth > 0) {
            jc->stack_capacity = jc->depth;
            if (jc->depth <= (int)COUNTOF(jc->static_stack)) {
                jc->stack = &jc->static_stack[0];
            } else {
                const size_t bytes_to_alloc = jc->stack_capacity * sizeof(jc->stack[0]);
                jc->stack = (signed char*)JSON_parser_malloc(jc->malloc, bytes_to_alloc, "stack");
                if (jc->stack == NULL) {
                    return false;
                }
            }
        } else {
            jc->stack_capacity = (int)COUNTOF(jc->static_stack);
            jc->depth = -1;
            jc->stack = &jc->static_stack[0];
        }

        /* set up the parse buffer */
        jc->parse_buffer = &jc->static_parse_buffer[0];
        jc->parse_buffer_capacity = COUNTOF(jc->static_parse_buffer);
    }

    /* set parser to start */
    push(jc, MODE_DONE);
    parse_buffer_clear(jc);

    return true;
}

JSON_parser new_JSON_parser(JSON_config const* config) { // src: client.dll:0xa99c80
    int use_std_malloc = false;
    JSON_config default_config;
    JSON_parser jc;
    JSON_malloc_t alloc;

    /* set to default configuration if none was provided */
    if (NULL == config) {
        /* initialize configuration */
        init_JSON_config(&default_config);
        config = &default_config;
    }

    /* use std malloc if either the allocator or deallocator function isn't set */
    use_std_malloc = NULL == config->malloc || NULL == config->free;

    alloc = use_std_malloc ? MemAlloc_AllocFunc : config->malloc;

    jc = (JSON_parser)JSON_parser_malloc(alloc, sizeof(*jc), "parser");

    if (NULL == jc) {
        return NULL;
    }

    /* configure the parser */
    memset(jc, 0, sizeof(*jc));
    jc->malloc = alloc;
    jc->free = use_std_malloc ? MemAlloc_FreeFunc : config->free;
    jc->callback = config->callback;
    jc->ctx = config->callback_ctx;
    jc->allow_comments = (signed char)(config->allow_comments != 0);
    jc->handle_floats_manually = (signed char)(config->handle_floats_manually != 0);
    jc->decimal_point = *V_localeconv()->decimal_point;
    /* We need to be able to push at least one object */
    jc->depth = config->depth == 0 ? 1 : config->depth;

    /* reset the parser */
    if (!JSON_parser_reset(jc)) {
        jc->free(jc);
        return NULL;
    }

    return jc;
}
