// src: server.dll:0x0c2700 CSchemaUtlVectorManipulator<CUtlVector<DACItemChoiceReward>, DACItemChoiceReward>::Swap (461 B)
//      schema: DACItemChoiceReward (sizeof 0x20: m_nRewardID + CUtlVector<DACItemChoiceReward_Choice>)
//      Using default-construct + copy-assign (`ELEMENT temp; temp = ...;`) reproduces the shipped self-assignment
//      check and exact 144/144 instruction sequence (461/461 B) under canonical MSVC 14.29.30148.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include "source2/dac_item_choice_reward.h"

template <class VECTOR, class ELEMENT>
class CSchemaUtlVectorSwapManipulator {
public:
    virtual int GetCount(void* pCollection) { return static_cast<VECTOR*>(pCollection)->Count(); }
    virtual void* GetElement(void* pCollection, int nIndex) { return &static_cast<VECTOR*>(pCollection)->Element(nIndex); }
    virtual void Swap(void* pCollection, int nIndexA, int nIndexB)
    {
        VECTOR* pVector = static_cast<VECTOR*>(pCollection);
        ELEMENT temp;
        temp = pVector->Element(nIndexA);
        pVector->Element(nIndexA) = pVector->Element(nIndexB);
        pVector->Element(nIndexB) = temp;
    }
};

template class CSchemaUtlVectorSwapManipulator<CUtlVector<DACItemChoiceReward>, DACItemChoiceReward>;
