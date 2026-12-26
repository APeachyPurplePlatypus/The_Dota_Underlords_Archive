// src: server.dll:0xc6ec0. The class info getter of CBasePlayer, which the module keeps out of line; names and addresses are the ones it loads (src: str).
// CBaseCombatCharacter has no getter of its own in the module: its info is expanded here.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CBasePlayer;
class CBaseCombatCharacter;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CBasePlayer_DataDescMap; // src: server.dll:0x11cc350; guess: name (the class's m_DataMap)
extern datamap_t g_CBaseCombatCharacter_DataDescMap; // src: server.dll:0x118d3c0; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseFlex);
IMPLEMENT_ENTITY_CLASS_INFO(CBaseCombatCharacter, CBaseFlex, nullptr, "CBaseCombatCharacter",
                            &SchemaClassBindingStorage<CBaseCombatCharacter>::s_Binding, &g_CBaseCombatCharacter_DataDescMap); // info server.dll:0x12992d8
DECLARE_ENTITY_CLASS_INFO(CBasePlayer);

EntClassInfo_t* CBasePlayer_ClassInfo::GetEntityClassInfo() {
    static CEntClassInfoInitT<CBaseCombatCharacter_ClassInfo> s_info(nullptr, "CBasePlayer", "CBasePlayer",
        &SchemaClassBindingStorage<CBasePlayer>::s_Binding, &g_CBasePlayer_DataDescMap); // server.dll:0x1299318
    return &s_info;
}

} // namespace ServerEntityClassInit
