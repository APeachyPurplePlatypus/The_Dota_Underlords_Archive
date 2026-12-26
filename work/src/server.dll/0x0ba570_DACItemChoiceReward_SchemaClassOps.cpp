// src: schema DACItemChoiceReward (server.dll, sizeof 0x20: m_nRewardID, m_vecChoices); str "DACItemChoiceReward_Choice",
//      "CUtlVector".
// server.dll:0x0ba570 (656 B) schema class ops of the value class DACItemChoiceReward (ops 0..6, static binding):
// op 0 registers m_vecChoices (field 1) as the atomic collection "CUtlVector" of the declared choice class; op 1 is the
// member-wise assignment (reward id, then CUtlVector::operator=); the inline constructor stores -1 and an empty
// vector; op 3 is `delete` of a class with a non-trivial destructor (null test, ~CUtlVector, sized free).
// The sized free is the out-of-line `operator delete(void*, size_t)` (server.dll:0xb7f090), hence the define below.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/dac_item_choice_reward.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void DACItemChoiceReward::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    CSchemaType* pChoiceClass = pScope->FindType_DeclaredClass("DACItemChoiceReward_Choice");
    SchemaClassFieldStorage<DACItemChoiceReward>::s_Fields[1].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<DACItemChoiceReward_Choice>), alignof(CUtlVector<DACItemChoiceReward_Choice>),
        sizeof(DACItemChoiceReward_Choice), pChoiceClass,
        &CSchemaUtlVectorManipulator<CUtlVector<DACItemChoiceReward_Choice>, DACItemChoiceReward_Choice>::s_Manipulator);
}

template void* SchemaClassBindingDeleteOpsWithFieldTypes<DACItemChoiceReward>(int, void*, const void*);
