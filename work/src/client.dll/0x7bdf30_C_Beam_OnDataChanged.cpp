// src: RTTI (.?AVC_Beam@@ vtable client.dll:0xe65500 slot 86 = C_BaseEntity::OnDataChanged);
//      public Source SDK game/shared/beam_shared.cpp CBeam::OnDataChanged;
//      str "C:\buildworker\dac_rel_win64\build\src\game\client\c_baseentity.cpp" (line 0x13b8, inlined AddToEntityList).
#include <string.h>
#include "source2/client_beam.h"
#include "source2/client_collision_bounds.h"
#include "source2/client_entity_handle_lookup.h"
#include "source2/client_entity_lists.h"
#include "source2/client_env_screen_overlay.h"

#define EF_DELETE_IN_PROGRESS (1 << 9) // public Source 2 SDK entityidentity.h

static inline void AddEntityToListInline(C_BaseEntity* pEntity, int nList, int nValue) {
    bool bDeleteInProgress = (pEntity->m_pEntity->m_flags & EF_DELETE_IN_PROGRESS) != 0;
    if (bDeleteInProgress)
        return;

    CAutoLockT<CThreadFastMutex> lock(g_ClientEntityLists[nList].m_Mutex,
                                      "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\c_baseentity.cpp", 0x13b8);
    unsigned short* pListEntries = reinterpret_cast<unsigned short*>(pEntity->m_ListEntry);
    unsigned short hEntry = pListEntries[nList];
    if (hEntry == g_ClientEntityLists[nList].m_Entities.InvalidIndex()) {
        hEntry = g_ClientEntityLists[nList].m_Entities.AddToTail();
        pListEntries[nList] = hEntry;
        EntityListEntityEntry_t& newEntry = g_ClientEntityLists[nList].m_Entities[hEntry];
        newEntry.m_pEntity = pEntity;
        newEntry.m_nValue = nValue;
    } else {
        EntityListEntityEntry_t& entry = g_ClientEntityLists[nList].m_Entities[hEntry];
        if (entry.m_nValue != nValue)
            entry.m_nValue = nValue;
    }
}

// client.dll:0x7bdf30 (1132 B)
void C_Beam::OnDataChanged(DataUpdateType_t updateType) {
    (void)updateType;
    m_flLastMessageTime = g_pScreenOverlayEngineTime->GetLastTimeStamp();

    for (int i = 0; i < 10; ++i) {
        C_BaseEntity* pEnt = ClientEntityFromHandle(m_hAttachEntity[i]);
        if (!pEnt)
            continue;
        C_BaseCombatWeapon* pWeapon = pEnt->MyCombatWeaponPointer();
        if (!pWeapon)
            continue;
        if (!pWeapon->ShouldDrawBase())
            continue;

        C_BaseEntity* pOwnerEnt = ClientSystemEntityFromHandle(pWeapon->m_hOwner);
        if (!pOwnerEnt)
            continue;
        C_BaseEntity* pOwner = static_cast<C_BaseEntity*>(pOwnerEnt->IsVisiblePointTarget());
        if (!pOwner || !pOwner->IsPlayer())
            continue;

        C_BasePlayer* pPlayer = static_cast<C_BasePlayer*>(pOwner);
        C_BaseEntity* pViewModel = ClientEntityFromHandle(reinterpret_cast<const CEntityHandle&>(pPlayer->m_hViewModel));
        if (pPlayer->GetObserverMode() == 4) {
            C_BaseEntity* pTarget = pPlayer->GetObserverTarget();
            if (pTarget && pTarget->IsPlayer() && pTarget != pPlayer) {
                C_BasePlayer* pTargetPlayer = static_cast<C_BasePlayer*>(pTarget);
                if (pTargetPlayer->GetObserverMode() == 0) {
                    pViewModel = pTargetPlayer->GetViewModel(0);
                }
            }
        }

        if (pViewModel) {
            CBaseHandle hNew = HandleFromEntity(pViewModel);
            reinterpret_cast<CNetworkArrayBase<CBaseHandle, 10>*>(m_hAttachEntity)->Set(i, hNew);
        }
    }

    Vector mins, maxs;
    ComputeBounds(mins, maxs);
    m_Collision.SetCollisionBounds(mins, maxs);
    AddEntityToListInline(this, 1, 0);
}
