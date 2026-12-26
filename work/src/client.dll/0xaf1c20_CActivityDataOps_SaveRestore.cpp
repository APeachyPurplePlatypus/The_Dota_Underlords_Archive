// client.dll copy of the CActivityDataOps save/restore custom field ops (activitylist.cpp).
// src: class tag CActivityDataOps (client.dll:0xaf1c20 / 0xaf1cc0; RTTI ??_7CActivityDataOps@@6B@ in server.dll),
//      str "ACT_INVALID" @ 0xe24fb8, imp:tier0.dll!V_stricmp_fast;
//      client.dll:0xaf1c20 Save (159 B), 0xaf1cc0 Restore (158 B); same bodies as the server.dll copies
//      0xba2b30 / 0xba2bd0 (work/src/tus/navlib_activity_dataops.cpp); g_pActivityList is client.dll:0x111bba8.
// Area recipe (client >= 0xa44650 library area): 14.29.30037 --profile valve -- /fp:fast /Iwork/include.

#include <string.h>
#include "source2/navlib_volumes.h"

// src: client.dll:0xaf1c20 (159 B)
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

// src: client.dll:0xaf1cc0 (158 B)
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
