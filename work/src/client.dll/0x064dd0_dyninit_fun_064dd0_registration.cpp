// FUN_064dd0 (client.dll): file-scope dynamic initializer. Constructs one static
// registration object from a .data pointer value, two scalar arguments, two .text
// callbacks and the shared .rdata object (passed twice). The class has no
// destructor, so the initializer just returns.
// src: FUN_064dd0
//
//   constructor  FUN_00af5a50  (this, value, int a, bool b, callback, callback2, callback3,
//                               c, d, rdata, rdata, flag)

class FUN_00af5a50_Registration {
public:
    FUN_00af5a50_Registration(void* pValue, int nA, bool bB,
                              void (*pfn1)(), void (*pfn2)(), void (*pfn3)(),
                              const void* pC, const void* pD, const void* pE,
                              const void* pF, bool bFlag);
};

// .data pointer value, the .rdata object and the .text callbacks (types not recovered).
extern void* g_fun_064dd0_value;
extern const char g_fun_064dd0_rdata[];
void FUN_0b004a0();
void FUN_00c8100();

static FUN_00af5a50_Registration g_fun_064dd0_registration(
    g_fun_064dd0_value, 1, true, FUN_0b004a0, FUN_00c8100, nullptr,
    nullptr, nullptr, g_fun_064dd0_rdata, g_fun_064dd0_rdata, false);
