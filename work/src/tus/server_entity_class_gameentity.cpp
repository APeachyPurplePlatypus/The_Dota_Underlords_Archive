// src: str "CGameEntity" (class registration strings); disasm server.dll:0x055130 (577 B).
// Entity class registration of CGameEntity in the shared-header form (source2/entity_class_init.h): the getter is only
// called by the initialiser of its cache pointer and is expanded there (the dynamic initialiser is the shipped
// function). CGameEntity derives directly from the entity library's CEntityInstance, which has no class-info getter of
// its own: its info is read from its entity class, and its script description comes from the library's getter.
#include "source2/entity_class_init.h"

class CGameEntity;

namespace ServerEntityClassInit {
using namespace EntityClassInit;

CEntityClass* GetEntityClass_CEntityInstance(); // src: server.dll:0xb275f0 (entity library)
// src: server.dll:0xb18e20 (entity library; forwards a null class pointer to the CEntityInstance description getter
//      0xb15d60) guess: name
ScriptClassDesc_t* GetScriptDesc_CEntityInstance();

struct CEntityInstance_ClassInfo {
    static EntClassInfo_t* GetEntityClassInfo() { return GetEntityClass_CEntityInstance()->m_pClassInfo; }
};

extern datamap_t g_CGameEntity_DataMap; // src: server.dll:0x115ccd0
// src: str "CGameEntity" (no designer name, no second data map); static at server.dll:0x1298a28
IMPLEMENT_ENTITY_CLASS_INFO(CGameEntity, CEntityInstance, nullptr, "CGameEntity", &g_CGameEntity_DataMap, nullptr);

// src: server.dll:0x055130 (577 B) str "CGameEntity"; cache pointer server.dll:0x1277c08
DECLARE_ENTITY_CLASS(CGameEntity);
_ENTITY_CLASS_GETTER(CGameEntity, GetScriptDesc_CEntityInstance(), nullptr)
ENTITY_CLASS_INSTANCE(CGameEntity);
} // namespace ServerEntityClassInit
