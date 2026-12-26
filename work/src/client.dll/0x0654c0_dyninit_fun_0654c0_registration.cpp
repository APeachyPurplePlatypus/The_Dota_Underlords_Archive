// FUN_0654c0 (client.dll): file-scope dynamic initializer. Variant of FUN_065040 with
// the same 11-argument registration, but the fourth argument is bool true. Constructs
// one static registration object from a .data pointer value, a .rdata object and three
// .text callbacks. The class has no destructor, so the initializer just returns.
//
//   constructor  FUN_00af5a50  (this, value, a, flag, callback, callback2, callback3,
//                               c, d, rdata, rdata, flag)

class FUN_00af5a50_Registration {
public:
    FUN_00af5a50_Registration(void* pValue, const void* pA, bool bB,
                              void (*pfn1)(), void (*pfn2)(), void (*pfn3)(),
                              const void* pC, const void* pD, const void* pE,
                              const void* pF, bool bFlag);
};

// .data pointer value, the .rdata object (same object as FUN_065040) and the .text
// callbacks (types not recovered).
extern void* g_fun_0654c0_value;
extern const char g_fun_065040_rdata[];
void FUN_0b07290();
void FUN_092100();
void FUN_0b07b80();

static FUN_00af5a50_Registration g_fun_0654c0_registration(
    g_fun_0654c0_value, nullptr, true, FUN_0b07290, FUN_092100, FUN_0b07b80,
    nullptr, nullptr, g_fun_065040_rdata, g_fun_065040_rdata, false);
