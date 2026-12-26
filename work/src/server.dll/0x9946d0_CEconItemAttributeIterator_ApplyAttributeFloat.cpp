// game/shared/econ/attribute_manager.cpp
// src: RTTI .?AVCEconItemAttributeIterator_ApplyAttributeFloat@@ (vtable server.dll:0xf9ae08 slots 6 and 7); bodies = public TF2 SDK
#define GAME_DLL
#include "source2/econ_attribute_iterators.h"

// server.dll:0x9946d0 (308 B with the jump table)
bool CEconItemAttributeIterator_ApplyAttributeFloat::OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef,
                                                                              unsigned int value) {
    if (GetCachedClass(pAttrDef) != m_iszAttribHook) {
        return true;
    }
    if (m_pItemList && !m_pItemList->HasElement(m_pOuter)) {
        m_pItemList->AddToTail(m_pOuter);
    }
    ApplyAttribute(pAttrDef, m_flValue, *reinterpret_cast<float*>(&value));
    return true;
}

// server.dll:0x994810 (304 B with the jump table)
bool CEconItemAttributeIterator_ApplyAttributeFloat::OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef,
                                                                              float value) {
    if (GetCachedClass(pAttrDef) != m_iszAttribHook) {
        return true;
    }
    if (m_pItemList && !m_pItemList->HasElement(m_pOuter)) {
        m_pItemList->AddToTail(m_pOuter);
    }
    ApplyAttribute(pAttrDef, m_flValue, value);
    return true;
}
