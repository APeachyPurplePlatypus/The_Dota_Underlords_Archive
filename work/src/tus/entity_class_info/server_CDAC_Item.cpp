// src: server.dll:0xb66c0. The class info getter of CDAC_Item, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CDAC_Ability has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CDAC_Item;
class CDAC_Ability;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CDAC_Item_DataDescMap; // src: server.dll:0x113f838; guess: name (the class's m_DataMap)
extern datamap_t g_CDAC_Ability_DataDescMap; // src: server.dll:0x1140250; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseEntity);
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability, CBaseEntity, "dac_ability", "CDAC_Ability",
                            &SchemaClassBindingStorage<CDAC_Ability>::s_Binding, &g_CDAC_Ability_DataDescMap); // info server.dll:0x1299998
DECLARE_ENTITY_CLASS_INFO(CDAC_Item);

EntClassInfo_t* CDAC_Item_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CDAC_Ability_ClassInfo> s_info("dac_item", "CDAC_Item", "CDAC_Item",
        &SchemaClassBindingStorage<CDAC_Item>::s_Binding, &g_CDAC_Item_DataDescMap); // server.dll:0x1299588
    return &s_info;
}

} // namespace ServerEntityClassInit
