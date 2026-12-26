// src: str "C_GameEntity" (class registration strings); disasm client.dll:0x0257b0 (577 B).
// Entity class registration of C_GameEntity in the shared-header form (source2/entity_class_init.h): the getter is only
// called by the initialiser of its cache pointer and is expanded there (the dynamic initialiser is the shipped
// function). C_GameEntity derives directly from the entity library's CEntityInstance, which has no class-info getter of
// its own: its info is read from its entity class, and its script description comes from the library's getter.
#include "source2/entity_class_init.h"

class C_GameEntity;

namespace ClientEntityClassInit {
using namespace EntityClassInit;

CEntityClass* GetEntityClass_CEntityInstance(); // src: client.dll:0xa550e0 (entity library)
// src: client.dll:0xa67f20 (entity library; forwards a null class pointer to the CEntityInstance description getter
//      0xa64bf0) guess: name
ScriptClassDesc_t* GetScriptDesc_CEntityInstance();

struct CEntityInstance_ClassInfo {
    static EntClassInfo_t* GetEntityClassInfo() { return GetEntityClass_CEntityInstance()->m_pClassInfo; }
};

extern datamap_t g_C_GameEntity_DataMap; // src: client.dll:0x105f900
// src: str "C_GameEntity" (no designer name, no second data map); static at client.dll:0x1131788
IMPLEMENT_ENTITY_CLASS_INFO(C_GameEntity, CEntityInstance, nullptr, "C_GameEntity", &g_C_GameEntity_DataMap, nullptr);

// src: client.dll:0x0257b0 (577 B) str "C_GameEntity"; cache pointer client.dll:0x114b958
DECLARE_ENTITY_CLASS(C_GameEntity);
_ENTITY_CLASS_GETTER(C_GameEntity, GetScriptDesc_CEntityInstance(), nullptr)
ENTITY_CLASS_INSTANCE(C_GameEntity);
} // namespace ClientEntityClassInit
