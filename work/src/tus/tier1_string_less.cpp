// src: public/tier1/utlrbtree.h & public/tier1/strtools.h; imp:tier0.dll!V_stricmp_fast;
//      host.dll:0x1e3e60, server.dll:0x209ba0, client.dll:0x2f70e0 (50B, 3-DLL shared, exact-refs).
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`).

#include "source2/tier1/tier1_string_less.h"

bool CaseInsensitiveStringLessFunc(const char* const& lhs, const char* const& rhs) {
    if (!lhs) {
        return false;
    }
    if (!rhs) {
        return true;
    }
    return V_stricmp_fast(lhs, rhs) < 0;
}
