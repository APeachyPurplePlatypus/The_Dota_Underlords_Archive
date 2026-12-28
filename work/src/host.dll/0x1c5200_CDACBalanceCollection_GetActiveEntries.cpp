// src: the calls of the thirteen name lookups in host.dll; type and layout: dac_balance_collection.h. guess: name
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/dac_balance_collection.h"

// host.dll:0x1c5200 (412 B). Callers: CDACGameManager::ActivateDefinitionSet (0x1c4225, the abilities at +0x70, and one call for each
// further table) and the thirteen lookups that begin with 0x1be55f. The instantiation stands in for them until they are solved.
template CUtlVector<DAC_AbilityData_t*> CDACBalanceCollection<DAC_AbilityData_t, DACAbilityID_t>::GetActiveEntries() const;
