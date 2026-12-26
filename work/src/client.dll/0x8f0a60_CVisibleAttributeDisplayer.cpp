// src: RTTI .?AVCEconItemDescription@@ (client.dll:0xeba2a0), the VPROF names of the functions; public TF2 econ_item_description.cpp.
#define SOURCE2_NO_GLOBAL_NEW
#define CLIENT_DLL
#include "source2/econ_item_description.h"
#include "source2/econ_item_tools.h"
#include "source2/tier0/bufferstring_growable.h"
#include "source2/tier0/vprof.h"

class CVisibleAttributeDisplayer : public IEconItemAttributeIterator {
public:
    using IEconItemAttributeIterator::OnIterateAttributeValue;
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, unsigned int value) override; // client.dll:0x8f0960

    void Finalize(const CLocalizationProvider* pLocalizationProvider, CEconItemDescription* out_pDescription) {
        m_vecAttributes.Sort(&AttributeSort);
        for (int i = 0; i < m_vecAttributes.Count(); i++) {
            out_pDescription->AddAttributeDescription(pLocalizationProvider, m_vecAttributes[i].m_pAttrDef, m_vecAttributes[i].m_value, NUM_ATTRIB_COLORS);
        }
    }

private:
    struct attrib_iterator_value_t {
        const CEconItemAttributeDefinition* m_pAttrDef; // +0x00
        uint32_t m_value;                               // +0x08
    };

    // client.dll:0x8f0a60
    static int __cdecl AttributeSort(const attrib_iterator_value_t* pA, const attrib_iterator_value_t* pB) {
        const CEconItemAttributeDefinition* pAttrDefA = pA->m_pAttrDef;
        const CEconItemAttributeDefinition* pAttrDefB = pB->m_pAttrDef;
        int iDelta = pAttrDefA->m_iEffectType - pAttrDefB->m_iEffectType;
        if (iDelta == 0) {
            iDelta = pAttrDefA->GetDefinitionIndex() - pAttrDefB->GetDefinitionIndex();
        }
        return iDelta;
    }

    CUtlVector<attrib_iterator_value_t> m_vecAttributes; // +0x08
};

// client.dll:0x8f0aa0 (575 B)
void CEconItemDescription::Generate_VisibleAttributes(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem) {
    VPROF_BUDGET("CEconItemDescription::Generate_VisibleAttributes()", "Econ Description");

    CVisibleAttributeDisplayer AttributeDisplayer;
    pEconItem->IterateAttributes(&AttributeDisplayer);
    AttributeDisplayer.Finalize(pLocalizationProvider, this);
}
