// src: schema DACItemChoiceReward_Choice (server.dll, sizeof 8: m_unItemID, m_bAvailable); str "DACAbilityID_t".
// server.dll:0x0ba2d0 (228 B) schema class ops of the value class DACItemChoiceReward_Choice (ops 0..6, static
// binding): op 0 registers the declared class "DACAbilityID_t" for field 0; the inline constructor zeroes the id and
// the flag.
#include "source2/dac_item_choice_reward.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void DACItemChoiceReward_Choice::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    SchemaClassFieldStorage<DACItemChoiceReward_Choice>::s_Fields[0].m_pSchemaType =
        pScope->FindType_DeclaredClass("DACAbilityID_t");
}

template void* SchemaClassBindingOpsWithFieldTypes<DACItemChoiceReward_Choice>(int, void*, const void*);
