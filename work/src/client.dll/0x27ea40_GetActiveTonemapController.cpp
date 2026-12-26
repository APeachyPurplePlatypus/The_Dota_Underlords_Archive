// src: callers client.dll:0x27eb90 (slot 8 of C_TonemapController2, RTTI) and 0x2914e0; entity class client.dll:0x114a7c8 of C_TonemapController2
#include "source2/client_tonemap_controller2.h"
#include "include/w193_entity_lookup.h"

class CEntityClass;
namespace ClientEntityClassInit { extern CEntityClass* g_pEntityClass_C_TonemapController2; } // src: client.dll:0x114a7c8
extern C_BasePlayer* g_pLocalPlayers[]; // src: client.dll:0x11622d8

static inline C_BasePlayer* GetLocalPlayer(int nSlot) { // guess: name
    return nSlot == -1 ? g_pLocalPlayers[0] : g_pLocalPlayers[nSlot];
}

// client.dll:0x27ea40 (324 B) guess: name. The controller of the player whose view is shown: the observed one in the modes in-eye (4) and
// chase (5).
C_TonemapController2* GetActiveTonemapController(int nSlot) {
    C_BasePlayer* pPlayer = GetLocalPlayer(nSlot);
    if (!pPlayer)
        return nullptr;
    if (pPlayer->GetObserverMode() == 4 || pPlayer->GetObserverMode() == 5) {
        C_BaseEntity* pTarget = pPlayer->GetObserverTarget();
        if (pTarget && pTarget->IsPlayer())
            pPlayer = ToBasePlayer(pTarget);
    }
    // client_entities.h has the member as uint64_t; the schema span of 8 bytes is a handle and padding
    const CBaseHandle& hController = reinterpret_cast<const CBaseHandle&>(pPlayer->m_hTonemapController);
    if (hController.IsValid() && EntityFromHandle(hController)->m_pEntity->m_pClass == ClientEntityClassInit::g_pEntityClass_C_TonemapController2)
        return static_cast<C_TonemapController2*>(EntityFromHandle(hController));
    return nullptr;
}
