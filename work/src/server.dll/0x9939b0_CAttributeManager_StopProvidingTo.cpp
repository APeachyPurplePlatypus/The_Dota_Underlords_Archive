// game/shared/econ/attribute_manager.cpp
// src: public TF2 SDK CAttributeManager::ClearCache, StopProvidingTo and RemoveProvider; the recorded methods of the class call
//      them (server.dll:0x9db260 OnAttributeValuesChanged jumps to 0x993df0).
#define GAME_DLL // the server header is used for both modules; the client copies are built with /DCLIENT_DLL
#ifdef CLIENT_DLL
#define CBaseEntity C_BaseEntity // public SDK: the shared code names the client class this way
#endif
#include "source2/server_attribute_manager.h"

class CBaseEntity : public CEntityInstance {};

static const int ATTRIB_REAPPLY_PARITY_MASK = 63; // public TF2 SDK ATTRIB_REAPPLY_PARITY_BITS (6)

// public TF2 SDK ihasattributes.h
inline IHasAttributes* GetAttribInterface(CBaseEntity* pEntity) {
    return dynamic_cast<IHasAttributes*>(pEntity);
}

inline CHandle<CBaseEntity> HandleOf(CBaseEntity* pEntity) {
    CHandle<CBaseEntity> hEntity;
    SetHandlePartsFromEntity(hEntity, pEntity);
    return hEntity;
}

// server.dll:0x993df0 (437 B), client.dll:0x8dc820 (388 B, without the parity)
void CAttributeManager::ClearCache() {
    if (m_bPreventLoopback)
        return;
    m_CachedResults.Purge();
    m_bPreventLoopback = true;
    for (int i = 0; i < m_Receivers.Count(); i++) {
        IHasAttributes* pAttribInterface = GetAttribInterface(EntityFromHandle(m_Receivers[i]));
        if (pAttribInterface) {
            if (CAttributeManager* pManager = pAttribInterface->GetAttributeManager())
                pManager->ClearCache();
        }
    }
    IHasAttributes* pMyAttribInterface = GetAttribInterface(EntityFromHandle(m_hOuter.m_Value));
    if (pMyAttribInterface) {
        if (CAttributeManager* pManager = pMyAttribInterface->GetAttributeManager())
            pManager->ClearCache();
    }
    m_bPreventLoopback = false;
#ifndef CLIENT_DLL
    m_iReapplyProvisionParity = (m_iReapplyProvisionParity + 1) & ATTRIB_REAPPLY_PARITY_MASK;
    Am3(); // slot 3, empty in this class
#endif
}

inline void CAttributeManager::RemoveProvider(CBaseEntity* pProvider) {
    IHasAttributes* pOwnerAttribInterface = GetAttribInterface(pProvider);
    if (!IsBeingProvidedToBy(pProvider))
        return;
    m_Providers.FindAndFastRemove(HandleOf(pProvider));
    pOwnerAttribInterface->GetAttributeManager()->m_Receivers.FindAndFastRemove(HandleOf(EntityFromHandle(m_hOuter.m_Value)));
    ClearCache();
}

// server.dll:0x9939b0 (444 B); the client copy 0x8dc410 is parked
void CAttributeManager::StopProvidingTo(CBaseEntity* pProvider) {
    IHasAttributes* pAttribInterface = GetAttribInterface(pProvider);
    if (pAttribInterface) {
        if (CAttributeManager* pManager = pAttribInterface->GetAttributeManager())
            pManager->RemoveProvider(pProvider);
#ifndef CLIENT_DLL
        m_iReapplyProvisionParity = (m_iReapplyProvisionParity + 1) & ATTRIB_REAPPLY_PARITY_MASK;
        Am3(); // slot 3, empty in this class
#endif
    }
}
