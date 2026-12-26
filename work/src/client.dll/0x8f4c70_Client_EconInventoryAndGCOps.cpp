// src: RTTI (.?AVCSkinChangeModifier@@, .?AVCSpeechModifier@@ in client.dll)
//      imp (tier0.dll!V_stricmp_fast)
//      disasm client.dll:0x8d97f0, 0x8d9390 (2 unchained fns, 79 B)
// Canonical recipe: MSVC 14.29.30037 --profile valve (/Iwork/include, 0 /d2*).

#include "source2/client_econ_inventory_gc_ops.h"

// client.dll:0x8d97f0 (41 B, exact-refs)
bool CSkinChangeModifierClientOps::MatchesSkinName(const char* pszName) const {
    if (!m_pszSkinName || !m_pszSkinName[0]) {
        return true;
    }
    return V_stricmp_fast(m_pszSkinName, pszName) == 0;
}

// client.dll:0x8d9390 (38 B, exact-refs)
bool CSpeechModifier::MatchesRuleName(const char* pszName) const {
    return V_stricmp_fast(m_pszRuleName ? m_pszRuleName : "", pszName) == 0;
}
