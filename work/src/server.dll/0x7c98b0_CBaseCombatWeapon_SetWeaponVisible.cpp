// src: RTTI CBaseCombatWeapon slot 295 (+0x938); public Source SDK game/shared/basecombatweapon_shared.cpp
//      CBaseCombatWeapon::SetWeaponVisible, CBaseCombatWeapon::GetOwner
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_entity_effects.h"
#include "source2/server_viewmodel.h"

inline CBaseEntity* GetOwner(const CBaseCombatWeapon* pWeapon) {
    CBaseEntity* pOwner = EntitySystemInstance(EntitySystemHandle(pWeapon->m_hOwner));
    return pOwner ? pOwner->MyCombatCharacterPointer() : nullptr;
}

inline CBasePlayer* ToBasePlayer(CBaseEntity* pEntity) {
    if (!pEntity || !pEntity->IsPlayer())
        return nullptr;
    return static_cast<CBasePlayer*>(pEntity);
}

inline CBaseViewModel* GetViewModel(const CBasePlayer* pPlayer, int nIndex) {
    return static_cast<CBaseViewModel*>(EntityInstanceFromHandle(g_pEntityList, pPlayer->m_hViewModel[nIndex]));
}

// server.dll:0x7c98b0 (a free function here: slot 295 has no typed declaration in server_entities.h yet)
void CBaseCombatWeapon_SetWeaponVisible(CBaseCombatWeapon* pWeapon, bool bVisible) {
    CBaseViewModel* pViewModel = nullptr;

    CBasePlayer* pOwner = ToBasePlayer(GetOwner(pWeapon));
    if (pOwner)
        pViewModel = GetViewModel(pOwner, pWeapon->m_nViewModelIndex);

    if (bVisible) {
        RemoveEffects(pWeapon, EF_NODRAW);
        if (pViewModel)
            pViewModel->RemoveEffects(EF_NODRAW);
    } else {
        AddEffects(pWeapon, EF_NODRAW);
        if (pViewModel)
            pViewModel->AddEffects(EF_NODRAW);
    }
}
