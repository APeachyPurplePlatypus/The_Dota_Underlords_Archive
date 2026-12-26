// src: server.dll:0xfd4c0. The class info getter of CDAC_Ability_NaturesProphet_WrathOfNature, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CDAC_Ability has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CDAC_Ability_NaturesProphet_WrathOfNature;
class CDAC_Ability;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CDAC_Ability_NaturesProphet_WrathOfNature_DataDescMap; // src: server.dll:0x1142e30; guess: name (the class's m_DataMap)
extern datamap_t g_CDAC_Ability_DataDescMap; // src: server.dll:0x1140250; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseEntity);
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability, CBaseEntity, "dac_ability", "CDAC_Ability",
                            &SchemaClassBindingStorage<CDAC_Ability>::s_Binding, &g_CDAC_Ability_DataDescMap); // info server.dll:0x1299998
DECLARE_ENTITY_CLASS_INFO(CDAC_Ability_NaturesProphet_WrathOfNature);

EntClassInfo_t* CDAC_Ability_NaturesProphet_WrathOfNature_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CDAC_Ability_ClassInfo> s_info("natures_prophet_wrath_of_nature", "CDAC_Ability_NaturesProphet_WrathOfNature", "CDAC_Ability_NaturesProphet_WrathOfNature",
        &SchemaClassBindingStorage<CDAC_Ability_NaturesProphet_WrathOfNature>::s_Binding, &g_CDAC_Ability_NaturesProphet_WrathOfNature_DataDescMap); // server.dll:0x129f7e8
    return &s_info;
}

} // namespace ServerEntityClassInit
