// game/shared/econ/attribute_manager.cpp
// src: RTTI CAttributeManager slot 7, IHasAttributes, CBaseEntity; body = public TF2 SDK CAttributeManager::ApplyAttributeFloat
#define CBaseEntity C_BaseEntity // as the client half of the public SDK does
#define SOURCE2_UTLSYMBOLLARGE_USER_COPY // the symbol parameter is passed by reference
#include "source2/server_attribute_manager.h"

class CBaseEntity : public CEntityInstance {};

// public TF2 SDK ihasattributes.h
inline IHasAttributes* GetAttribInterface(CBaseEntity* pEntity) {
    return dynamic_cast<IHasAttributes*>(pEntity);
}

// client.dll:0x8dccd0 (741 B)
float CAttributeManager::ApplyAttributeFloat(float flValue, CBaseEntity* pInitiator, CUtlSymbolLarge iszAttribHook,
                                             CUtlVector<CBaseEntity*>* pItemList) {
    if (m_bPreventLoopback || !EntityFromHandle(m_hOuter.m_Value))
        return flValue;

    // Two items that provide to the same entity must not call each other again.
    m_bPreventLoopback = true;

    IHasAttributes* pInitiatorAttribInterface = GetAttribInterface(pInitiator);

    for (int iHook = 0; iHook < m_Providers.Count(); iHook++) {
        CBaseEntity* pProvider = EntityFromHandle(m_Providers[iHook]);
        if (!pProvider)
            continue;
        if (pProvider == pInitiator)
            continue;

        IHasAttributes* pAttribInterface = GetAttribInterface(pProvider);

        // Weapons do not provide to other weapons that the same person carries.
        if (pInitiatorAttribInterface &&
            pAttribInterface->GetAttributeManager() &&
            pAttribInterface->GetAttributeManager()->m_ProviderType == PROVIDER_WEAPON &&
            pInitiatorAttribInterface->GetAttributeManager() &&
            pInitiatorAttribInterface->GetAttributeManager()->m_ProviderType == PROVIDER_WEAPON) {
            continue;
        }

        if (CAttributeManager* pManager = pAttribInterface->GetAttributeManager())
            flValue = pManager->ApplyAttributeFloat(flValue, pInitiator, iszAttribHook, pItemList);
    }

    // The owner may have attributes to apply as well.
    IHasAttributes* pMyAttribInterface = GetAttribInterface(EntityFromHandle(m_hOuter.m_Value));
    if (pMyAttribInterface->GetAttributeOwner()) {
        IHasAttributes* pOwnerAttribInterface = GetAttribInterface(pMyAttribInterface->GetAttributeOwner());
        if (pOwnerAttribInterface) {
            if (CAttributeManager* pManager = pOwnerAttribInterface->GetAttributeManager())
                flValue = pManager->ApplyAttributeFloat(flValue, pInitiator, iszAttribHook, pItemList);
        }
    }

    m_bPreventLoopback = false;
    return flValue;
}
