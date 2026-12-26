// src: RTTI (.?AV?$CEntityComponentHelperT@V<Component>@@V?$CEntityComponentHelper{Contained,Referenced}@V<Component>@@@@@@,
//      server.dll); component names from the class info functions (str "CHitboxComponent", ...).
// The per-component helper singleton. Each is reached from a dynamic initialiser that links it into a global list.
#include "source2/entity_component_helper.h"

// guess: name of GetClassInfo
class CHitboxComponent : public EntityComponentHelperInfo {
public:
    static EntityComponentClassInfo_t* GetClassInfo(); // src: server.dll:0xa6ec0
};
class CLightComponent : public EntityComponentHelperInfo {
public:
    static EntityComponentClassInfo_t* GetClassInfo(); // src: server.dll:0xa7170
};
class CRenderComponent : public EntityComponentHelperInfo {
public:
    static EntityComponentClassInfo_t* GetClassInfo(); // src: server.dll:0xad880
};
class CDamageComponent : public EntityComponentHelperInfo {
public:
    static EntityComponentClassInfo_t* GetClassInfo(); // src: server.dll:0x8149e0
};
class CHealthComponent : public EntityComponentHelperInfo {
public:
    static EntityComponentClassInfo_t* GetClassInfo(); // src: server.dll:0x866aa0
};

// server.dll:0xa7070
template CEntityComponentHelperT<CHitboxComponent, CEntityComponentHelperContained<CHitboxComponent>>* CEntityComponentHelperT<CHitboxComponent, CEntityComponentHelperContained<CHitboxComponent>>::Instance();
// server.dll:0xa7320
template CEntityComponentHelperT<CLightComponent, CEntityComponentHelperReferenced<CLightComponent>>* CEntityComponentHelperT<CLightComponent, CEntityComponentHelperReferenced<CLightComponent>>::Instance();
// server.dll:0xada30
template CEntityComponentHelperT<CRenderComponent, CEntityComponentHelperReferenced<CRenderComponent>>* CEntityComponentHelperT<CRenderComponent, CEntityComponentHelperReferenced<CRenderComponent>>::Instance();
// server.dll:0x814b90
template CEntityComponentHelperT<CDamageComponent, CEntityComponentHelperContained<CDamageComponent>>* CEntityComponentHelperT<CDamageComponent, CEntityComponentHelperContained<CDamageComponent>>::Instance();
// server.dll:0x866c50
template CEntityComponentHelperT<CHealthComponent, CEntityComponentHelperContained<CHealthComponent>>* CEntityComponentHelperT<CHealthComponent, CEntityComponentHelperContained<CHealthComponent>>::Instance();
