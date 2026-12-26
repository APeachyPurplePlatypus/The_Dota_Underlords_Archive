// src: RTTI (.?AVCDevtestHierarchy@@ in server.dll); vtable slot 9 Activate;
//      str ("%s has a health specified in model '%s'. Use prop_physics or prop_dynamic instead.\n");
//      reuses work/include/source2/server_devtest.h, server_entity_component.h,
//      server_entity_handle_lookup.h, server_entity_motion.h read-only.
#include "source2/server_devtest.h"
#include "source2/server_entity_component.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_entity_motion.h"

extern "C" __declspec(dllimport) void Warning(const char* pszFmt, ...);

static inline const char* GetSkeletonModelName(const CBaseEntity* pEntity) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(GetBodyComponent(pEntity->m_pEntity)->m_pSceneNode->GetSkeletonForAnim());
    if (pSkeleton) {
        const char* pszName = pSkeleton->m_modelState.m_ModelName.m_pString;
        if (pszName)
            return pszName;
    }
    return "";
}

static inline const char* GetEntityClassname(const CBaseEntity* pEntity) {
    const char* pszName = pEntity->m_pEntity->m_designerName;
    return pszName ? pszName : "";
}

// src: RTTI CDevtestHierarchy; local subclass exposes Activate without editing shared server_devtest.h
class CDevtestHierarchyActivate : public CDevtestHierarchy {
public:
    void Activate(int nActivateType) override;
};

// server.dll:0xa6ff70 (261 B)
void CDevtestHierarchyActivate::Activate(int nActivateType) {
    CBaseAnimating::Activate(nActivateType);

    if (m_takedamage == 0 && m_iHealth != 0) {
        const char* pszModelName = GetSkeletonModelName(this);
        const char* pszClassname = GetEntityClassname(this);
        Warning("%s has a health specified in model '%s'. Use prop_physics or prop_dynamic instead.\n",
                pszClassname, pszModelName);
    }

    CBaseEntity* pChild = EntityInstanceFromHandle(reinterpret_cast<const CConcreteEntityListView*>(g_pEntityList), m_hChild);
    if (pChild) {
        if (m_bChildIsDynamic)
            EntitySetMoveType(pChild, 6, 0);
        else
            EntitySetMoveType(pChild, 0, 0);
    }
}
