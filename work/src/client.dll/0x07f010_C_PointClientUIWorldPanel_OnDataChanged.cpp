// src: RTTI (.?AVC_PointClientUIWorldPanel@@, .?AVC_PointClientUIWorldTextPanel@@ in client.dll)
//      str "text_label" @ 0xd01de8, imp:tier0.dll!g_pMemAlloc
// Reconstructed Source 2 world panel entity lifecycle methods (3 RVAs / 945 B):
//   C_PointClientUIWorldPanel::OnSpawn (0x07ec20, 225 B, vtable 0xd062d8 slot 7),
//   C_PointClientUIWorldPanel::OnDataChanged (0x07f010, 335 B, vtable 0xd062d8 slot 8),
//   C_PointClientUIWorldTextPanel::OnDataChanged (0x082640, 385 B, vtable slot 8).
// Link-time (/GL) shares CUtlVector<CEntityHandle>::AddToTail (client.dll:0x087a00) across all 3 callers.

#include <float.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/client_point_world_text_panel.h"
#define CLIENT_DLL
#include "source2/entity_spawner.h"
#include "source2/tier1/utlvector.h"

extern CUtlVector<CEntityHandle> g_vecWorldPanelEntities; // src: client.dll:0x1143ef8
extern void Panel2D_SetDialogVariable(panorama::CPanel2D* pPanel, const char* pszVar, const char* pszVal); // src: client.dll:0xafe780
extern void BaseWorldPanel_SetActive(CBaseWorldPanel* pPanel, bool bActive); // src: client.dll:0x076190

static inline uint32_t QueryWorldPanelEntityIndex(C_PointClientUIWorldPanel* pEnt) {
    int32_t nEntIdx;
    pEnt->QueryEntityIndex(&nEntIdx);
    return static_cast<uint32_t>(nEntIdx);
}

// src: RTTI - C_PointClientUIWorldPanel::OnSpawn (client.dll:0x07ec20, 225 B)
void C_PointClientUIWorldPanel_OnSpawn(C_PointClientUIWorldPanel* pPanel, CEntityKeyValues* pKV) {
    ClientUIEntity_EntityInstanceSpawn(pPanel, pKV);
    pPanel->Spawn(pKV);
    if (pKV) {
        pPanel->m_pSpawnKeyValues = new CEntityKeyValues;
        CEntityKeyValuesArenaScope arenaScope(pPanel->m_pSpawnKeyValues);
        pPanel->m_pSpawnKeyValues->CopyFrom(pKV, true);
    }
    g_vecWorldPanelEntities.AddToTail(GetEntityRefEHandle(pPanel));
}

// src: RTTI - C_PointClientUIWorldPanel::OnDataChanged (client.dll:0x07f010, 335 B)
void C_PointClientUIWorldPanel_OnDataChanged(C_PointClientUIWorldPanel* pPanel, int32_t nUpdateType) {
    ClientUIHud_BaseOnDataChanged(pPanel, nUpdateType);

    pPanel->m_pClientAlphaProperty->SetRenderFX(
        static_cast<uint8_t>(pPanel->m_nRenderFX),
        static_cast<uint8_t>(pPanel->m_nRenderMode),
        FLT_MAX,
        0.0f);

    IClientAlphaProperty* pAlpha = pPanel->m_pClientAlphaProperty;
    pAlpha->SetEntityIndex(QueryWorldPanelEntityIndex(pPanel));

    pPanel->m_pClientAlphaProperty->SetDistanceFade(pPanel->m_flFadeScale, pPanel->m_fadeMinDist, pPanel->m_fadeMaxDist);

    if (!(pPanel->m_flShadowStrength <= -1.0f)) {
        if ((pPanel->m_nSceneObjectOverrideFlags & 1) == 0) {
            pPanel->m_nSceneObjectOverrideFlags |= 1;
        }
    }

    pPanel->m_bForceRecreateNextUpdate = true;
    if (nUpdateType == 0) {
        g_vecWorldPanelEntities.AddToTail(GetEntityRefEHandle(pPanel));
    }

    g_ClientUIHudThinkList.SetNextClientThink(pPanel->GetEntityHandle(), 0, &ClientUIHud_ClientThinkThunk, -1293.0f);
    pPanel->m_bCheckCSSClasses = true;
}

// src: RTTI - C_PointClientUIWorldTextPanel::OnDataChanged (client.dll:0x082640, 385 B)
void C_PointClientUIWorldTextPanel_OnDataChanged(C_PointClientUIWorldTextPanel* pPanel, int32_t nUpdateType) {
    C_PointClientUIWorldPanel_OnDataChanged(pPanel, nUpdateType);
    if (nUpdateType == 1) {
        Panel2D_SetDialogVariable(pPanel->m_WorldPanel.m_pPanelRoot, "text_label", pPanel->m_messageText);
        BaseWorldPanel_SetActive(&pPanel->m_WorldPanel, pPanel->m_bEnabled);
    }
}
