// src: RTTI server.dll 0x0c2700 CSchemaUtlVectorManipulator slot 2.
#include "source2/dac_item_choice_reward.h"
#include "source2/schemasystem/schema_utlvector_manipulator.h"

using RewardVector = CUtlVector<DACItemChoiceReward>;

template <>
void CSchemaUtlVectorManipulator<RewardVector, DACItemChoiceReward>::Swap(void* pCollection, int nIndexA, int nIndexB)
{
    RewardVector* pVector = static_cast<RewardVector*>(pCollection);
    DACItemChoiceReward temp;
    temp = pVector->Element(nIndexA);
    pVector->Element(nIndexA) = pVector->Element(nIndexB);
    pVector->Element(nIndexB) = temp;
}
