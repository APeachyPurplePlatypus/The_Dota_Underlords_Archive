// src: RTTI (.?AVC_BaseEntity@@ / .?AVC_DOTA_LightInfo@@, client.dll:0x7ca2b0, 430 B);
//      public Source SDK C_BaseEntity::OnDataChanged.
#include "source2/client_entities.h"
#include "source2/tier1/splitscreenslot.h"

enum { MAX_SPLITSCREEN_PLAYERS = 1 };
extern bool g_bPredictionEnabled;                       // src: client.dll:0x10aeb9a; guess: name
extern C_BasePlayer* s_pLocalPlayer[MAX_SPLITSCREEN_PLAYERS]; // src: client.dll:0x11622d8; public Source SDK name
extern CUtlVector<C_BaseEntity*> g_vecPostDataEntities; // src: client.dll:0x11582a8; guess: name

static inline C_BasePlayer* GetLocalPlayer(CSplitScreenSlot nSlot) { return s_pLocalPlayer[nSlot.m_Data]; }

static inline bool HasAnyLocalPlayer() {
    for (CSplitScreenSlot nSlot(0); nSlot.m_Data < MAX_SPLITSCREEN_PLAYERS; ++nSlot.m_Data) {
        if (GetLocalPlayer(nSlot))
            return true;
    }
    return false;
}

// client.dll:0x7ca2b0 (430 B, 3 CHAININFO chunks)
void C_BaseEntity::OnDataChanged(DataUpdateType_t updateType) {
    if (IsPredictionEligible() && g_bPredictionEnabled && HasAnyLocalPlayer()) {
        if (static_cast<uint8_t>(m_bPredictionEligible) != 0 && !m_pIntermediateData) {
            C_BasePlayer* pOwner = GetOwnerPlayer();
            if (pOwner)
                InitPredictable(pOwner);
        }
    }
    if (updateType == DATA_UPDATE_CREATED) {
        OnNewEntityCreated();
        if (ShouldRegisterForPostDataList()) {
            if (g_vecPostDataEntities.Find(this) == -1)
                g_vecPostDataEntities.AddToTail(this);
        }
    }
}
