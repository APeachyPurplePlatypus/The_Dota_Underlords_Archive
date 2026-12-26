// src: str "ShowWorldLayerAndSpawnEntities" and "HideWorldLayerAndDestroyEntities" (inputs of CInfoWorldLayer); called by
//      CDACClientSimulation (0x66a1f8, 0x6749ac) with its own object, which the function does not use.
#include "source2/client_info_world_layer.h"
#include "source2/dac_client_simulation.h"
#include "source2/entity_event_queue.h"

// public Source 2 SDK CEntityInstance::GetEntityName; guess: a free function here
static inline CUtlSymbolLarge GetEntityName(const CEntityInstance* pEntity) { return pEntity->m_pEntity->m_name; }

extern CEntitySystemEventQueue* g_pEntityEventQueue; // src: client.dll:0x111b040 (the entity system)

// client.dll:0x674c40
void CDACClientSimulation::SetWorldLayerEnabled(const char* pszEntityName, bool bEnabled) {
    const char* pszInput = bEnabled ? "ShowWorldLayerAndSpawnEntities" : "HideWorldLayerAndDestroyEntities";

    CClientEntityIterator iter(nullptr, nullptr);
    while (C_BaseEntity* pEntity = iter.Next()) {
        CInfoWorldLayer* pWorldLayer = dynamic_cast<CInfoWorldLayer*>(pEntity);
        if (pWorldLayer && V_stricmp_fast(GetEntityName(pWorldLayer).String(), pszEntityName) == 0) {
            g_pEntityEventQueue->AddEvent(pWorldLayer, pszInput, pWorldLayer, pWorldLayer, CVariant(""), 0.0f, 0);
            return;
        }
    }
}
