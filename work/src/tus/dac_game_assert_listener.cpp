// src: RTTI (CDACGameAssertListener::OnAssert 2-DLL open pair = 246 B:
//            server.dll:0x1a2ce0 & client.dll:0x699420).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include).

#include "source2/dac_game_assert_listener.h"

int CDACGameAssertListener::OnAssert(const char* pszModule, const char* pszCond, const char* pszFile, int nLine, const char* pszExpr, const char* pszMsg) {
    if (g_pAssertCvar->m_nValue != 0) {
        AssertUtlString_t strExtra;
        g_AssertReporter.Report(pszFile, nLine, pszExpr, pszMsg, pszCond, strExtra.Get(), 1);
    }
    return 0;
}
