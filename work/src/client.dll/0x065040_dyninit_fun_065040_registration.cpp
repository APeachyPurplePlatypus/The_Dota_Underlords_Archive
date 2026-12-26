// FUN_065040 (client.dll): file-scope dynamic initializer. Constructs one static
// registration object from a .data pointer value, a .rdata object and three .text
// callbacks, with 11 arguments. The class has no destructor, so the initializer just
// returns.
//
//   constructor  FUN_00af5a50  (this, value, a, b, callback, callback2, callback3,
//                               c, d, rdata, rdata, flag)

class FUN_00af5a50_Registration {
public:
    FUN_00af5a50_Registration(void* pValue, const void* pA, const void* pB,
                              void (*pfn1)(), void (*pfn2)(), void (*pfn3)(),
                              const void* pC, const void* pD, const void* pE,
                              const void* pF, bool bFlag);
};

// .data pointer value, the .rdata object and the .text callbacks (types not recovered).
extern void* g_fun_065040_value;
extern const char g_fun_065040_rdata[];
void FUN_0b02870();
void FUN_092100();
void FUN_0b03830();

static FUN_00af5a50_Registration g_fun_065040_registration(
    g_fun_065040_value, nullptr, nullptr, FUN_0b02870, FUN_092100, FUN_0b03830,
    nullptr, nullptr, g_fun_065040_rdata, g_fun_065040_rdata, false);
