// game/shared/econ/attribute_manager.cpp
// src: RTTI .?AVCEconItemAttributeIterator_ApplyAttributeFloat@@ slot 6; body = public TF2 SDK. The client expands AddToTail;
//      the server copies (0x9946d0, 0x994810) call it. Observation about our compile units only, not about the original
//      file: in a source that uses the helper twice our compiler keeps it as a call (work/notes/inline-limit-ab2.md).
//      The unsigned overload client.dll:0x8dd0b0 is parked.
#define GAME_DLL
#include "source2/econ_attribute_iterators.h"

// client.dll:0x8dd2c0 (516 B, jump table included)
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
