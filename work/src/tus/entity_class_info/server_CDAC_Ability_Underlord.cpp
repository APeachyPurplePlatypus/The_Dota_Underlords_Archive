// src: server.dll:0xb4ea0. The class info getter of CDAC_Ability_Underlord, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CDAC_Ability has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CDAC_Ability_Underlord;
class CDAC_Ability;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CDAC_Ability_Underlord_DataDescMap; // src: server.dll:0x1140208; guess: name (the class's m_DataMap)
extern datamap_t g_CDAC_Ability_DataDescMap; // src: server.dll:0x1140250; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseEntity);
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability, CBaseEntity, "dac_ability", "CDAC_Ability",
                            &SchemaClassBindingStorage<CDAC_Ability>::s_Binding, &g_CDAC_Ability_DataDescMap); // info server.dll:0x1299998
DECLARE_ENTITY_CLASS_INFO(CDAC_Ability_Underlord);

EntClassInfo_t* CDAC_Ability_Underlord_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CDAC_Ability_ClassInfo> s_info("dac_ability_underlord", "CDAC_Ability_Underlord", "CDAC_Ability_Underlord",
        &SchemaClassBindingStorage<CDAC_Ability_Underlord>::s_Binding, &g_CDAC_Ability_Underlord_DataDescMap); // server.dll:0x1299838
    return &s_info;
}

} // namespace ServerEntityClassInit
