// src: guess - CUtlVector<DACItemChoiceReward>::AddVectorToTail (called from CDACPlayerState::AddPendingItemChoiceRewards
// at server.dll:0x32d450; element-wise copy with the DACItemChoiceReward copy constructor inlined: m_nRewardID copy,
// then CUtlVector<DACItemChoiceReward_Choice> copy-assignment: default-constructed memory zeroed, self test,
// SetCountNonDestructively via InsertMultipleBefore, element-wise copy).
#include "source2/tier1/utlvector.h"
#include "source2/dac_item_choice_reward.h"

template int CUtlVector<DACItemChoiceReward>::AddVectorToTail(const CUtlVector<DACItemChoiceReward>&);
