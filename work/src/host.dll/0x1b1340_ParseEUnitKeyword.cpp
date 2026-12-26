// src: str "EUnitKeyword_%s" (host.dll:0x1b1340, 296 B)
// Reuses frozen source2/shared_exact_utils_g16.h (CFmtStrQuietN<256>) and protobuf-3.5.1 once.h.
#include <google/protobuf/stubs/once.h>
#include <stdint.h>
#include <string>

#include "source2/shared_exact_utils_g16.h"

extern "C" {
    __declspec(dllimport) int __cdecl V_stricmp_fast(const char* s1, const char* s2);

    void __cdecl AssignDescriptors_043bd0();
    extern ::google::protobuf::ProtobufOnceType g_once_EUnitKeyword_3b63f0;
    extern void* g_enumDesc_EUnitKeyword_3acd60;
    const std::string* __cdecl EnumValueName_1ffa80(void* pDesc, int nValue);
}

struct CFmtStrEUnitKeyword : public CFmtStrQuietN<256> {
    CFmtStrEUnitKeyword(const char* pszFormat, ...);
};

static inline bool EUnitKeyword_IsValid(int nValue) {
    switch (nValue) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
        case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23:
        case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31:
        case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 39:
        case 40: case 41: case 42: case 43: case 44: case 45: case 46: case 47:
        case 48: case 49: case 50: case 51: case 52: case 53: case 54: case 55:
            return true;
        default:
            return false;
    }
}

// src: str "EUnitKeyword_%s" (host.dll:0x1b1340, 296 B)
int __cdecl ParseEUnitKeyword(const char* pszKeyword) {
    CFmtStrEUnitKeyword str("EUnitKeyword_%s", pszKeyword);
    for (int i = 0; i <= 55; ++i) {
        if (EUnitKeyword_IsValid(i)) {
            ::google::protobuf::GoogleOnceInit(&g_once_EUnitKeyword_3b63f0, &AssignDescriptors_043bd0);
            const std::string& name = *EnumValueName_1ffa80(g_enumDesc_EUnitKeyword_3acd60, i);
            if (V_stricmp_fast(str.m_szBuf, name.c_str()) == 0) {
                return i;
            }
        }
    }
    return 0;
}
