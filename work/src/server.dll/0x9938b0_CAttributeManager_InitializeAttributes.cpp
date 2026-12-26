// game/shared/econ/attribute_manager.cpp
// src: RTTI CAttributeManager and CAttributeContainer slot 6; body = public TF2 SDK InitializeAttributes
#define GAME_DLL
#include "source2/server_attribute_manager.h"
#include "source2/entity_handle_parts.h"

class CBaseEntity : public CEntityInstance {};

// guess: name; public SDK CHandle( const T* )
inline CHandle<CBaseEntity> HandleFromEntity(CBaseEntity* pEntity) {
    CHandle<CBaseEntity> hEntity;
    SetHandlePartsFromEntity(hEntity, pEntity);
    return hEntity;
}

// schema server.dll.json CAttributeContainer (sizeof 0x140); the item view holds the attribute list at +0x58
class CAttributeContainer : public CAttributeManager {
public:
    void InitializeAttributes(CBaseEntity* pEntity) override; // server.dll:0x9945c0

    struct ItemView_t { // guess: name; the part of CEconItemView that is used here
        void SetManager(CAttributeManager* pManager) { m_pManager = pManager; }

        uint64_t m_Head[21];           // +0x00 RULE-EXCEPTION: filler-member, item fields that this function does not touch
        CAttributeManager* m_pManager; // +0xa8 CAttributeList::m_pManager of the list at +0x58
        uint64_t m_Tail[5];            // +0xb0 RULE-EXCEPTION: filler-member, rest of the attribute list
    } m_Item;                          // +0x68
};
static_assert(sizeof(CAttributeContainer) == 0x140, "CAttributeContainer size");

// server.dll:0x9938b0
void CAttributeManager::InitializeAttributes(CBaseEntity* pEntity) {
    // CNetworkHandle assignment: the entities are compared, not the handle values
    CHandle<CBaseEntity> hEntity = HandleFromEntity(pEntity);
    if (EntityFromHandle(m_hOuter.m_Value) != EntityFromHandle(hEntity)) {
        NetworkVar_m_hOuter::NetworkStateChanged(&m_hOuter);
        m_hOuter.m_Value = hEntity;
    }
    m_bPreventLoopback = false;
}

// server.dll:0x9945c0
void CAttributeContainer::InitializeAttributes(CBaseEntity* pEntity) {
    CAttributeManager::InitializeAttributes(pEntity);
    m_Item.SetManager(this);
    OnAttributeValuesChanged();
}
