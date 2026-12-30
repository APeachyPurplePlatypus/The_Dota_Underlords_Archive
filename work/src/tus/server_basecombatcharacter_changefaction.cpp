// src: public Source SDK game/server/basecombatcharacter.cpp CBaseCombatCharacter::ChangeFaction
//      (server.dll:0x7c01d0, RTTI slot 376) and ~CBaseCombatCharacter (server.dll:0x7ba4f0),
//      plus CUtlVector<CHandle<CBaseCombatCharacter>>::FindAndFastRemove (server.dll:0x7e2220).
#include "source2/entity_handle_parts.h"
#include "source2/server_entities.h"
#include "source2/server_entity_handle_list.h"

// server.dll:0x7c01d0 (414 B)
void CBaseCombatCharacter::ChangeFaction(int nNewFaction) {
    if (m_nFaction != 0 && m_aFactions.Count() != 0) {
        CHandle<CBaseCombatCharacter> hSelf;
        SetHandlePartsFromEntity(hSelf, this);
        m_aFactions[m_nFaction].FindAndFastRemove(hSelf);
    }

    m_nFaction = nNewFaction;

    if (nNewFaction != 0) {
        if (m_aFactions.Count() == 0) {
            AllocateDefaultFactionRelationships();
        }
        CHandle<CBaseCombatCharacter> hSelf;
        SetHandlePartsFromEntity(hSelf, this);
        m_aFactions[m_nFaction].AddToTail(hSelf);
    }
}

// server.dll:0x7ba4f0 (authentic second caller of m_aFactions[m_nFaction].FindAndFastRemove in basecombatcharacter.cpp)
CBaseCombatCharacter::~CBaseCombatCharacter() {
    if (m_nFaction != 0 && m_aFactions.Count() != 0) {
        CHandle<CBaseCombatCharacter> hSelf;
        SetHandlePartsFromEntity(hSelf, this);
        m_aFactions[m_nFaction].FindAndFastRemove(hSelf);
    }

    ResetVisibilityCache(this);
    ClearLastKnownArea();
}
