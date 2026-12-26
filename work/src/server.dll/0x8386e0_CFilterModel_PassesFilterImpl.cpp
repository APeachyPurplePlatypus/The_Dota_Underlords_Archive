// src: RTTI .?AVCFilterModel@@ (server.dll); schema CFilterModel::m_iFilterModel; public Source SDK filters.cpp
//      (compare the entity's model name with the filter's).
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_filter_model.h"

// guess: name. Model name of the entity's skeleton, null without one.
inline CUtlSymbolLarge GetEntityModelName(CBaseEntity* pEntity) {
    FilterMassDetail::CPhysSkeletonNodeMass* pSkeleton = static_cast<FilterMassDetail::CPhysSkeletonNodeMass*>(
        GetBodyComponent(pEntity->m_pEntity)->m_pSceneNode->GetSkeletonForAnim());
    return pSkeleton ? pSkeleton->m_modelState.m_ModelName : CUtlSymbolLarge();
}

// src: public SDK game/shared/util_shared.h FStrEq
inline bool FStrEq(const char* sz1, const char* sz2) {
    if (sz1 == sz2) {
        return true;
    }
    return strcmp(sz1, sz2) == 0;
}

// server.dll:0x8386e0 (158 B)
bool CFilterModel::PassesFilterImpl(CBaseEntity* pCaller, CBaseEntity* pEntity) {
    (void)pCaller;
    return FStrEq(m_iFilterModel.String(), GetEntityModelName(pEntity).String());
}
