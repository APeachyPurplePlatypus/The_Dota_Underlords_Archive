// src: public SDK game/client/c_rope.cpp; RTTI .?AVC_RopeKeyframe@@ (vtable client.dll:0xe79a60, slot 10).
//      client.dll:0x801330 is link-time code with CRopeManager::RemoveRopeFromQueuedRenderCaches 0x7ffd10 (its only caller).
#define CLIENT_DLL
#include "source2/client_glow_object_manager.h"
#include "source2/client_rope_keyframe.h"
#include "source2/client_rope_manager.h"
#include "source2/interfaces/igameeventsystem.h"
#include "source2/tier1/utldelegate.h"

extern INetworkMessageInternal* g_pEntityMessagePropagateForceBinding; // src: client.dll:0x118d898 guess: name

#define GAME_CLIENT_PATH "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\"

static CRopeManager s_RopeManager; // client.dll:0x10b9990
CUtlLinkedList<C_RopeKeyframe*, int> g_Ropes;

CRopeManager::CRopeManager() {
    m_aRenderCache.Purge();
    m_pDepthWriteMaterial = nullptr;
}

// client.dll:0x7ffd10 (513 B)
void CRopeManager::RemoveRopeFromQueuedRenderCaches(C_RopeKeyframe* pRope) {
    // volatile: the locking methods of CThreadFastMutex are volatile (tier0_fastmutex.h)
    CAutoLockT<volatile CThreadFastMutex> lock(m_QueuedRenderCachesMutex, GAME_CLIENT_PATH "c_rope.cpp", 0x357);
    uint16_t index = m_RopeQueuedRenderCaches.Head();
    while (m_RopeQueuedRenderCaches.IsValidIndex(index)) {
        RopeQueuedRenderCache_t& renderCacheData = m_RopeQueuedRenderCaches[index];
        for (int i = 0; i != renderCacheData.iCacheCount; ++i) {
            RopeRenderData_t* pCache = &renderCacheData.pCaches[i];
            for (int j = 0; j != pCache->m_nCacheCount; ++j) {
                if (pCache->m_aCache[j] == pRope) {
                    renderCacheData.m_pMutex->Lock(GAME_CLIENT_PATH "c_rope.cpp", 0x364);
                    pCache->m_aCache[j] = nullptr;
                    renderCacheData.m_pMutex->Unlock();
                }
            }
        }
        index = m_RopeQueuedRenderCaches.Next(index);
    }
}

// client.dll:0x801330 (373 B)
void C_RopeKeyframe::UpdateOnRemove() {
    {
        CUtlDelegate<bool(const CEntityMessagePropagateForce&)> handler(this, &C_RopeKeyframe::OnPropagateForce);
        g_pGameEventSystem->UnregisterGameEventHandlerAbstract(nullptr, handler.GetAbstractDelegate(), g_pEntityMessagePropagateForceBinding);
    }
    s_RopeManager.RemoveRopeFromQueuedRenderCaches(this);
    g_Ropes.FindAndRemove(this);
    if (m_bGlowRegistered) {
        uint32_t hEntity = GetEntityRefEHandle(this).m_Index;
        if (g_pGlowObjectManager)
            g_pGlowObjectManager->UnregisterGlowObject(hEntity);
    }
    C_BaseModelEntity::UpdateOnRemove();
}
