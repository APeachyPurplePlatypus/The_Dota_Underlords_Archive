// src: RTTI (.?AVCItemSocket_Empty@@);
//      server.dll:0x9bedf0 (241 B), client.dll:0x9173a0 (241 B).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/econ_item_socket_empty_g10.h"

void CItemSocket_Empty::GetLocalizedDesc( // src: server.dll:0x9bedf0, client.dll:0x9173a0 (241 B x2)
    SocketDescString* pOut, const char* pszToken, LocalizeWrapper* pLoc) const {
    if (!pLoc) {
        if (!g_pDefaultLocalizeWrapper) {
            g_pDefaultLocalizeWrapper = new LocalizeWrapper(g_pLocalizeView);
        }
        pLoc = g_pDefaultLocalizeWrapper;
    }
    const char* pszFound = pLoc->m_pLocalize->FindSafe(pszToken);
    pOut->Set(pszFound);
}
