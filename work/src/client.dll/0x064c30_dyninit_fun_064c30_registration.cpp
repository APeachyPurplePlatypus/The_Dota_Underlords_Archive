// FUN_064c30 (client.dll): file-scope dynamic initializer. Constructs one static
// registration object from a .data pointer value, two scalar arguments, two .text
// callbacks and the shared .rdata object (passed twice). The class has no
// destructor, so the initializer just returns.
// src: FUN_064c30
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
extern void* g_fun_064c30_value;
extern const char g_fun_064c30_rdata[];
void FUN_0742a0();
void FUN_0af50c0();

static FUN_00af5a50_Registration g_fun_064c30_registration(
    g_fun_064c30_value, 1, false, FUN_0742a0, FUN_0af50c0, nullptr,
    nullptr, nullptr, g_fun_064c30_rdata, g_fun_064c30_rdata, false);
