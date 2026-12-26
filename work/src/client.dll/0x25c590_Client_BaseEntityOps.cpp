// src: RTTI (.?AVC_BaseEntity@@, .?AVC_BasePlayer@@ in client.dll)
//      schema (work/schemas/client.dll.json: C_BaseEntity 0x4d8, C_BasePlayer 0x14a8, CSkeletonInstance 0x4c0)
//      disasm client.dll:0x25c590, 0x08b920, 0x7ca9d0, 0x7daad0 (4 roots / 18 .pdata rows, 690 B)
//      reads client_entities.h, entity_common.h, tier1/utlmemory.h 100% read-only.
// Canonical recipe: MSVC 14.29.30037 --profile valve (/Iwork/include, 0 /d2*).

#include "source2/client_base_entity_ops.h"

static inline C_BaseEntity* FindTeamForNumber(int8_t nTeamNum) {
    for (int32_t i = 0; i < g_ClientTeamList.m_Size; ++i) {
        if (g_ClientTeamList.m_Memory.m_pMemory[i]->m_iTeamNum == nTeamNum) {
            return g_ClientTeamList.m_Memory.m_pMemory[i];
        }
    }
    return nullptr;
}

static inline IAnimGraphItemList* ReadSkeletonAnimGraph(const CSkeletonInstance* pSkel) {
    const uint8_t* pClothFlag = static_cast<const uint8_t*>(
        static_cast<const void*>(&pSkel->m_modelState.m_bClientClothCreationSuppressed));
    return *static_cast<IAnimGraphItemList* const*>(static_cast<const void*>(pClothFlag - 8));
}

// client.dll:0x25c590 (159 B, 5 .pdata rows, exact-refs)
int32_t C_BaseEntityOps::GetAnimGraphItems(void** ppOut, int32_t nMax) {
    if (!m_CBodyComponent) {
        return 0;
    }
    CSkeletonInstance* pSkel = static_cast<CSkeletonInstance*>(
        m_CBodyComponent->m_pSceneNode->GetSkeletonForAnim());
    if (!pSkel) {
        return 0;
    }
    IAnimGraphItemList* pGraph = ReadSkeletonAnimGraph(pSkel);
    if (!pGraph) {
        return 0;
    }
    int32_t nCount = pGraph->GetItemCount();
    if (nCount < nMax) {
        nMax = nCount;
    }
    for (int32_t i = 0; i < nMax; ++i) {
        ppOut[i] = pGraph->GetItem(i);
    }
    return nMax;
}

// client.dll:0x08b920 (183 B, 3 .pdata rows)
void* C_BaseEntityOps::PredCopy_Alloc() {
    UTL_ERROR(
        "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\c_baseentity.h",
        0x334,
        "C_BaseEntity::PredCopy_Alloc",
        "CEntityInstance::PredCopy_Alloc called, this is invalid!!!");
    return nullptr;
}

// client.dll:0x7ca9d0 (177 B, 3 .pdata rows)
bool C_BaseEntityOps::InSameTeam(const C_BaseEntity* pOther) const {
    if (!pOther) {
        return false;
    }
    C_BaseEntity* pOtherTeam = FindTeamForNumber(pOther->m_iTeamNum);
    C_BaseEntity* pMyTeam = FindTeamForNumber(m_iTeamNum);
    return pOtherTeam == pMyTeam;
}

// client.dll:0x7daad0 (171 B, 7 .pdata rows)
void C_BasePlayerAmmoOps::OnAmmoTypeChanged(int32_t nAmmoType) {
    if (nAmmoType >= g_nMaxAmmoTypes) {
        return;
    }
    C_BasePlayer* pLocal = g_pLocalPlayer;
    if (!pLocal) {
        return;
    }
    for (int32_t i = 0; i < pLocal->m_hMyWeapons.m_Size; ++i) {
        IWeaponAmmoNotify* pWeapon = static_cast<IWeaponAmmoNotify*>(
            static_cast<void*>(pLocal->GetWeapon(i)));
        if (pWeapon) {
            if (pWeapon->GetPrimaryAmmoType() == nAmmoType) {
                pWeapon->OnAmmoChanged();
                break;
            }
            if (pWeapon->GetSecondaryAmmoType() == nAmmoType) {
                pWeapon->OnAmmoChanged();
                break;
            }
        }
    }
}
