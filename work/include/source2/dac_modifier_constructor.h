#pragma once
// CDAC_Modifier::CDAC_Modifier, expanded in every CModifierFactory<T>::CreateNewModifier (server.dll:0x1e39a0, 0x1de570 family).
// src: store order of server.dll:0x1e39a0 and 0x1de570. m_pFactory is cleared before the deletion flag: the derived factories keep that
//      store although the factory sets the member again.
#include "dac_modifier.h"
#include "entity_handle_assign.h"
#include <string.h>

inline CDAC_Modifier::CDAC_Modifier() {
    m_pFactory = nullptr;
    m_bMarkedForDeletion = false;
    m_pAuraFactory = reinterpret_cast<IModifierFactory*>(0x33333);
    m_iStackCount = 0;
    memset(m_ModifierFunctions, 0, sizeof(m_ModifierFunctions));
    m_iAttributes = 0;
    m_iSynergyLevel = 0;
    m_hAbility = nullptr;
    m_bPurgedDestroy = false;
}
