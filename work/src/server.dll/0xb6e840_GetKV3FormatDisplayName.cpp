// src: str `C:\buildworker\dac_rel_win64\build\src\kv3lib\kv3format_manager.cpp` (owning TU);
//      str "00000000-0000-0000-0000-000000000000"; imp:tier0.dll!Plat_UUIDToString;
//      server.dll:0xb6e840, host.dll:0x28c470, client.dll:0xabb660 (78 B x3; called twice by
//      CKV3FormatManager::RegisterFormatConversion and inlined twice into the format conversion entry 0xb6e0c0).
// GetKV3FormatDisplayName: a format's human-readable name, or its GUID rendered as text when it has none.
// Area: tier1 (kv3lib static library) | recipe 14.29.30037 --profile valve -- /fp:fast /Iwork/include.
// CUtlString is the canonical tier1/utlstring.h class (kv3.h includes it); the call is its
// `operator=(const char*)` (server.dll:0xbdc7b0).

#include "../../include/source2/tier1/kv3.h" // KV3ID_t, CKV3FormatInfo, Plat_UUIDToString

void GetKV3FormatDisplayName(const CKV3FormatInfo* pFmt, CUtlString* pOut) { // src: server.dll:0xb6e840 (78 B)
    char szID[37];
    const char* pszName = pFmt->m_pszName;
    if (!pszName || !*pszName) {
        Plat_UUIDToString(&pFmt->m_ID, szID, sizeof(szID));
        if (szID[0])
            pszName = szID;
        else
            pszName = "00000000-0000-0000-0000-000000000000";
    }
    *pOut = pszName;
}
