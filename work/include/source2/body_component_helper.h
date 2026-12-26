#pragma once
// The body components as their helper singletons see them.
// src: RTTI .?AV?$CEntityComponentHelperT@V<Component>@@V?$CEntityComponentHelperReferenced@V<Component>@@@@@@ (vtables server.dll:0xc92860,
//      0xc92898, 0xc928d0, 0xede5e0, 0xede650, 0xede618); component names from the class info functions; the base of each component is
//      the one whose helper it stores
#include "entity_component_helper.h"

template <typename COMPONENT>
using ReferencedComponentHelper = CEntityComponentHelperT<COMPONENT, CEntityComponentHelperReferenced<COMPONENT>>;

// guess: name of GetClassInfo
struct BodyComponentHelperInfo : EntityComponentHelperInfo {
    enum { HELPER_FLAGS = 0x43ff };
};

class CBodyComponent : public BodyComponentHelperInfo {
public:
    static EntityComponentClassInfo_t* GetClassInfo();  // src: server.dll:0xa4c30
    static ScriptClassDesc_t* GetScriptDescription();   // src: server.dll:0xa3d00 (str "Body Component Scriptdesc")
};
class CBodyComponentSkeletonInstance : public BodyComponentHelperInfo {
public:
    static EntityComponentClassInfo_t* GetClassInfo(); // src: server.dll:0xa4eb0
    static CEntityComponentHelper* GetBaseHelper() { return ReferencedComponentHelper<CBodyComponent>::Instance(); }
};
class CBodyComponentPoint : public BodyComponentHelperInfo {
public:
    static EntityComponentClassInfo_t* GetClassInfo(); // src: server.dll:0xa5130
    static CEntityComponentHelper* GetBaseHelper() { return ReferencedComponentHelper<CBodyComponent>::Instance(); }
};
// src: RTTI, the client names two of them with the C_ prefix (vtables client.dll:0xe1db30, 0xe1db68) and keeps the third name (0xe1dba0)
#ifdef CLIENT_DLL
#define CBodyComponentBaseAnimating C_BodyComponentBaseAnimating
#define CBodyComponentBaseAnimatingOverlay C_BodyComponentBaseAnimatingOverlay
#endif

class CBodyComponentBaseAnimating : public BodyComponentHelperInfo {
public:
    static EntityComponentClassInfo_t* GetClassInfo(); // src: server.dll:0x6f9ce0
    static CEntityComponentHelper* GetBaseHelper() { return ReferencedComponentHelper<CBodyComponentSkeletonInstance>::Instance(); }
};
class CBodyComponentBaseAnimatingOverlay : public BodyComponentHelperInfo {
public:
    static EntityComponentClassInfo_t* GetClassInfo(); // src: server.dll:0x6ffea0
    static CEntityComponentHelper* GetBaseHelper() { return ReferencedComponentHelper<CBodyComponentSkeletonInstance>::Instance(); }
};
class CBodyComponentBaseModelEntity : public BodyComponentHelperInfo {
public:
    static EntityComponentClassInfo_t* GetClassInfo(); // src: server.dll:0x7032f0
    static CEntityComponentHelper* GetBaseHelper() { return ReferencedComponentHelper<CBodyComponentSkeletonInstance>::Instance(); }
};
