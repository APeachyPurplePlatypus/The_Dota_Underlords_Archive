// src: RTTI .?AVCTonemapController2@@ slots 9 and 10; public Source SDK game/server/env_tonemap_controller.cpp (master controller)
#include "include/w166_tonemap_controller2.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_entity_index_lookup.h"
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlrbtree_insert.h"

static bool UIntLess(const uint32_t& left, const uint32_t& right) { return left < right; }

static CUtlMap<uint32_t, CTonemapController2*> g_MasterTonemapControllers(0, 0, UIntLess); // server.dll:0x11f2050, by spawn group handle; guess: name

// guess: name. The spawn group handle of an entity sits beside the identity flags (client.dll:0x5cb602 looks its world group up).
inline uint32_t GetEntitySpawnGroup(const CEntityInstance* pEnt) { return pEnt->m_pEntity ? pEnt->m_pEntity->m_nFlagsHigh : 0; }

inline CTonemapController2* GetMasterTonemapController(uint32_t nSpawnGroup) {
    unsigned short i = g_MasterTonemapControllers.FindKey(nSpawnGroup);
    return i != g_MasterTonemapControllers.InvalidIndex() ? g_MasterTonemapControllers[i] : nullptr;
}

// server.dll:0x3bfcd0 (266 B)
void CTonemapController2::Activate(int nActivateType) {
    CBaseEntity::Activate(nActivateType);
    if (m_bMaster)
        g_MasterTonemapControllers.InsertOrReplace(GetEntitySpawnGroup(this), this);
}

// guess: name. Takes the controller off the player's list, however often it was added.
inline void RemoveDestroyedTonemapController(CBasePlayer* pPlayer, CTonemapController2* pController) {
    for (int i = pPlayer->m_TonemapControllers.Count() - 1; i >= 0; i--) {
        if (pPlayer->m_TonemapControllers[i].m_pController == pController) {
            pPlayer->m_TonemapControllers.Remove(i);
            if (EntityInstanceFromHandle(g_pEntityList, pPlayer->m_hTonemapController) == pController)
                pPlayer->UpdateTonemapController();
            return;
        }
    }
}

// server.dll:0x3bfde0 (840 B)
void CTonemapController2::UpdateOnRemove() {
    CBaseEntity::UpdateOnRemove();

    for (int i = 1; i <= gpGlobals->m_nMaxClients; i++) {
        CBasePlayer* pPlayer = UTIL_PlayerByIndex(i);
        if (pPlayer)
            RemoveDestroyedTonemapController(pPlayer, this);
    }

    if (GetMasterTonemapController(GetEntitySpawnGroup(this)) == this)
        g_MasterTonemapControllers.Remove(GetEntitySpawnGroup(this));
}
