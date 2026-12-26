// server.dll:0xb3cb90 / client.dll:0xa6e480 (205 B): the helper singleton of CScriptComponent. Slot 2 of CScriptComponent
// has the same body, so the link keeps one of the two.
// src: RTTI .?AV?$CEntityComponentHelperT@VCScriptComponent@@V?$CEntityComponentHelperReferenced@VCScriptComponent@@@@
#include "source2/entity_component_helper.h"

class CScriptComponent : public EntityComponentHelperInfo {
public:
    enum { HELPER_FLAGS = -1 };
    static EntityComponentClassInfo_t* GetClassInfo(); // src: server.dll:0xb3ca70
};

typedef CEntityComponentHelperT<CScriptComponent, CEntityComponentHelperReferenced<CScriptComponent>> CScriptComponentHelper;

template CScriptComponentHelper* CScriptComponentHelper::Instance();

// server.dll:0x093070 / client.dll:0x0635e0 (226 B): the dynamic initialiser, with Instance() expanded
static CEntityComponentHelperRegister<CScriptComponentHelper> g_ScriptComponentHelperRegister; // guess: name
