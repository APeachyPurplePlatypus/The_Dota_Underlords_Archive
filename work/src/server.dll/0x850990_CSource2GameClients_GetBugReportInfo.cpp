// src: RTTI (.?AVCSource2GameClients@@ in server.dll, vtable slot 27 +0xd8, 0x850990, 704 B, chained);
//      str ("Picker %i/%s - ent %s model %s\n", "%sRecent NPC speech:\n",
//           "%s   time: %6.3f   sound name: %s   scene: %s\n", "%sCurrent time: %6.3f\n");
//      public Source SDK game/server/gameinterface.cpp CServerGameClients::GetBugReportInfo.

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_game_clients.h"
#include "source2/server_filter_model.h"

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);

static inline CBasePlayer* GetLocalPlayerForBugReport() {
    if (!gpGlobals || gpGlobals->m_nMaxClients < 1)
        return nullptr;
    CBaseEntity* pEnt = FindWorldEntityByIndex(g_pWorldEntitySystem, 1);
    if (!pEnt)
        return nullptr;
    return pEnt->IsPlayer() ? static_cast<CBasePlayer*>(pEnt) : nullptr;
}

static inline CUtlSymbolLarge GetEntityModelSymbol(const CBaseEntity* pEntity) {
    CSkeletonInstance* pSkeleton =
        static_cast<CSkeletonInstance*>(GetBodyComponent(pEntity->m_pEntity)->m_pSceneNode->GetSkeletonForAnim());
    return pSkeleton ? pSkeleton->m_modelState.m_ModelName : CUtlSymbolLarge();
}

static inline float GetCurTimeSafe() {
    if (!gpGlobals)
        return 0.0f;
    return gpGlobals->GetCurTime();
}

void CSource2GameClients::GetBugReportInfo(char* buf, int buflen) {
    CGlobalVarsBase* pGlobals = gpGlobals;
    buf[0] = 0;
    if (pGlobals->m_nMaxClients != 1)
        return;

    if (FindWorldEntityByIndex(g_pWorldEntitySystem, 1) && FindWorldEntityByIndex(g_pWorldEntitySystem, 1)->IsPlayer()) {
        CBaseEntity* pPicker = GetLocalPlayerForBugReport()->FindPickerEntity();
        if (pPicker) {
            const char* pszModel = GetEntityModelSymbol(pPicker).String();
            const char* pszName = pPicker->m_pEntity->m_name ? pPicker->m_pEntity->m_name : "";
            const char* pszClass = pPicker->m_pEntity->GetClassname();
            CEntityIndex nIdx = pPicker->GetEntityIndex();
            V_snprintf(buf, buflen, "Picker %i/%s - ent %s model %s\n",
                       nIdx.Get(), pszClass, pszName, pszModel);
        }
    }

    RecentNPCSpeech_t speech[5];
    int nCount = GetRecentNPCSpeech(speech);
    if (nCount > 0) {
        V_snprintf(buf, buflen, "%sRecent NPC speech:\n", buf);
        for (int i = 0; i < nCount; ++i) {
            V_snprintf(buf, buflen, "%s   time: %6.3f   sound name: %s   scene: %s\n",
                       buf, speech[i].time, speech[i].name, speech[i].sceneName);
        }
        V_snprintf(buf, buflen, "%sCurrent time: %6.3f\n",
                   buf, GetCurTimeSafe());
    }
}
