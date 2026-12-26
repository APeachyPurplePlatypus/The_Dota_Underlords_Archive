// src: RTTI (.?AV?$CEntityComponentHelperT@V<Component>@@V?$CEntityComponentHelper{Contained,Referenced}@V<Component>@@@@@@,
//      client.dll); component names from the class info functions (str "CHitboxComponent", ...).
// The per-component helper singleton. Each is reached from a dynamic initialiser that links it into a global list.
#include "source2/entity_component_helper.h"

// guess: name of GetClassInfo
class CHitboxComponent : public EntityComponentHelperInfo {
public:
    static EntityComponentClassInfo_t* GetClassInfo(); // src: client.dll:0x24d210
};
class CLightComponent : public EntityComponentHelperInfo {
public:
    static EntityComponentClassInfo_t* GetClassInfo(); // src: client.dll:0x24d4c0
};
class CRenderComponent : public EntityComponentHelperInfo {
public:
    static EntityComponentClassInfo_t* GetClassInfo(); // src: client.dll:0x2523b0
};

// client.dll:0x24d3c0
template CEntityComponentHelperT<CHitboxComponent, CEntityComponentHelperContained<CHitboxComponent>>* CEntityComponentHelperT<CHitboxComponent, CEntityComponentHelperContained<CHitboxComponent>>::Instance();
// client.dll:0x24d670
template CEntityComponentHelperT<CLightComponent, CEntityComponentHelperReferenced<CLightComponent>>* CEntityComponentHelperT<CLightComponent, CEntityComponentHelperReferenced<CLightComponent>>::Instance();
// client.dll:0x252560
template CEntityComponentHelperT<CRenderComponent, CEntityComponentHelperReferenced<CRenderComponent>>* CEntityComponentHelperT<CRenderComponent, CEntityComponentHelperReferenced<CRenderComponent>>::Instance();
