// src: RTTI (.?AVCGameItemDefinition_EconItemInterfaceWrapper@@ : .?AVIEconItemInterface@@ in client.dll);
//      public Source SDK 2013 econ_item_interface.h (IEconItemInterface::IterateAttributes, slot 26)
//      and econ_item_schema.cpp (CEconItemDefinition::IterateAttributes).
// Reconstructed Source 2 client CGameItemDefinition_EconItemInterfaceWrapper::IterateAttributes
// (client.dll:0x8f1db0, 231 B, 3 chunks).
// Compiler: MSVC 14.29.30148 (`--profile valve --toolset 14.29.30148`, canonical flags).

#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/econ_item.h"
#include "source2/econ_item_def_attributes.h"

class CGameItemDefinition_EconItemInterfaceWrapper : public IEconItemInterface {
public:
    void IterateAttributes(IEconItemAttributeIterator* pIterator) const override;

    const CEconItemDefinition* m_pItemDef; // +0x08
};
static_assert(offsetof(CGameItemDefinition_EconItemInterfaceWrapper, m_pItemDef) == 0x08,
              "CGameItemDefinition_EconItemInterfaceWrapper::m_pItemDef");

// client.dll:0x8f1db0 (231 B, 3 chunks)
void CGameItemDefinition_EconItemInterfaceWrapper::IterateAttributes(IEconItemAttributeIterator* pIterator) const {
    m_pItemDef->IterateAttributes(pIterator);
}
