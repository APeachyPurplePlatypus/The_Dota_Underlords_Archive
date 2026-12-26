// CUtlVector<T>::InsertMultipleBefore for element types with a schema class.
// Element types: the RTTI names of the classes whose virtual functions call each function (or a recorded caller).
#include "source2/mathlib_types.h"
#include "source2/game_vector_element_types.h"
#include "source2/dac_item_choice_reward.h"

// src: client.dll:0x614040: RTTI CUtlVectorDataOps<CUtlVector<matrix3x4a_t>> (0x8953e0)
//      server.dll:0x71fe90: called by CBaseAnimating slot 54 (0x6f6dd0), the server form of the C_BaseAnimating slot 46 function
//      (client.dll:0x5e9970) that calls client.dll:0x614040
template int CUtlVector<matrix3x4a_t>::InsertMultipleBefore(int, int);

// src: server.dll:0x3defb0, client.dll:0x29c850: RTTI CSchemaUtlVectorManipulator<CUtlVector<ragdollelement_t>> (server 0x3dee40, client 0x29c5e0)
template int CUtlVector<ragdollelement_t>::InsertMultipleBefore(int, int);

// src: client.dll:0x6b3950: RTTI CSchemaUtlVectorManipulator<CUtlVector<TierChancePerHeroRank>> (0x6b2110)
template int CUtlVector<TierChancePerHeroRank>::InsertMultipleBefore(int, int);

// src: server.dll:0xc3880: RTTI CSchemaUtlVectorManipulator<CUtlVector<DACItemChoiceReward>> (0xc26f0)
template int CUtlVector<DACItemChoiceReward>::InsertMultipleBefore(int, int);
