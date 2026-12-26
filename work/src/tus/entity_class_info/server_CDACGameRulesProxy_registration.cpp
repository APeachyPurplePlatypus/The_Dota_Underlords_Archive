// src: server.dll:0xb4b70. Entity class registration of CDACGameRulesProxy: the getter, which the module keeps out of line. Names and addresses are the ones it loads.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CDACGameRulesProxy;
class CGameRulesProxy;
class CBaseEntity;

template <> ScriptClassDesc_t* GetScriptDesc<CBaseEntity>(); // src: server.dll:0x427f00

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern datamap_t g_CDACGameRulesProxy_DataDescMap; // src: server.dll:0x113f8a0; guess: name (the class's m_DataMap)
extern datamap_t g_CGameRulesProxy_DataDescMap; // src: server.dll:0x115f260; guess: name (the class's m_DataMap)

DECLARE_ENTITY_CLASS_INFO(CBaseEntity);
IMPLEMENT_ENTITY_CLASS_INFO(CGameRulesProxy, CBaseEntity, nullptr, "CGameRulesProxy",
                            &SchemaClassBindingStorage<CGameRulesProxy>::s_Binding, &g_CGameRulesProxy_DataDescMap); // info server.dll:0x1299af8, binding 0x115f1f0
IMPLEMENT_ENTITY_CLASS_INFO(CDACGameRulesProxy, CGameRulesProxy, "dac_gamerules", "CDACGameRulesProxy",
                            &SchemaClassBindingStorage<CDACGameRulesProxy>::s_Binding, &g_CDACGameRulesProxy_DataDescMap); // info server.dll:0x1299b30, binding 0x113c490

DECLARE_ENTITY_CLASS(CDACGameRulesProxy);
ENTITY_CLASS_GETTER(CDACGameRulesProxy, CBaseEntity)

} // namespace ServerEntityClassInit
