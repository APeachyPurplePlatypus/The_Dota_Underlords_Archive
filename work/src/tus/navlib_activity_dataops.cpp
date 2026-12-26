// Source 2 CActivityDataOps save/restore custom field ops TU.
// src: RTTI (??_7CActivityDataOps@@6B@), str "ACT_INVALID", imp:tier0.dll!V_stricmp_fast;
//      server.dll:0xba2b30 (159 B), 0xba2bd0 (158 B).
// Canonical recipe: plain 14.29.30037 --profile valve (0 /d2, 0 /fp:fast).

#include <string.h>
#include "source2/navlib_volumes.h"

// src: server.dll:0xba2b30 (159 B)
void CActivityDataOps::Save(const SaveRestoreFieldInfo_t& fieldInfo, ISave* pSave) {
    int act = *fieldInfo.m_pField;
    const char* pszName;
    if (act == -1) {
        pszName = "ACT_INVALID";
    } else {
        pszName = g_pActivityList ? g_pActivityList->GetName(act) : nullptr;
        if (!pszName)
            pszName = g_pActivityList ? g_pActivityList->GetName(0) : nullptr;
    }
    int len = (int)strlen(pszName) + 1;
    pSave->WriteIntArray(&len, 1);
    pSave->WriteString(pszName);
}

// src: server.dll:0xba2bd0 (158 B)
void CActivityDataOps::Restore(const SaveRestoreFieldInfo_t& fieldInfo, IRestore* pRestore) {
    char szName[1024];
    int* pAct = fieldInfo.m_pField;
    int len = pRestore->ReadInt();
    pRestore->ReadString(szName, sizeof(szName), len);
    if (V_stricmp_fast(szName, "ACT_INVALID") == 0) {
        *pAct = -1;
        return;
    }
    if (g_pActivityList) {
        *pAct = g_pActivityList->FindActivity(szName);
        if (*pAct >= 0)
            return;
    }
    *pAct = 0;
}
