// src: RTTI .?AVCBaseCombatCharacter@@ slot 15; public Source SDK game/server/basecombatcharacter.cpp
//      CBaseCombatCharacter::Restore; str "%s (%s) removing class relationships due to level transition\n".
#include "source2/server_filter_model.h"
#include "source2/server_entity_iteration.h"
#include "source2/resource_strong_handle.h"

extern "C" __declspec(dllimport) void DevMsg(int level, const char* pMsg, ...); // src: imp:tier0.dll!DevMsg

inline ResourceBindingBase_t* GetSkeletonModel(const CBaseAnimating* pAnimating) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(
        GetBodyComponent(pAnimating->m_pEntity)->m_pSceneNode->GetSkeletonForAnim());
    return pSkeleton ? static_cast<ResourceBindingBase_t*>(pSkeleton->m_modelState.m_hModel) : nullptr;
}

inline void LockStudioHdr(CBaseAnimating* pAnimating) {
    if (!pAnimating->m_bHasAnimGraphCache && GetSkeletonModel(pAnimating)) {
        pAnimating->m_bHasAnimGraphCache = true;
    }
}

inline CBaseEntity* LookupEntityHandle(const CBaseHandle& h) {
    if (h.m_Index > 0xFFFFFFFDu)
        return nullptr;
    int nEntry = HandleEntryIndex(h);
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[nEntry / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdent = &pChunk[nEntry % 512];
    if (!pIdent || pIdent->m_EHandle != h.m_Index)
        return nullptr;
    return pIdent->m_pInstance;
}

// server.dll:0x7ba9e0 (435 B)
int CBaseCombatCharacter::Restore(IRestore& restore) {
    int status = CBaseEntity::Restore(restore);
    LockStudioHdr(this);
    if (!status)
        return 0;

    ChangeFaction(m_nFaction);

    if (gpGlobals->m_eLoadType == MapLoad_Transition) {
        const char* pszClassname = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
        const char* pszName = m_pEntity->m_name ? m_pEntity->m_name : "";
        DevMsg(2, "%s (%s) removing class relationships due to level transition\n", pszName, pszClassname);
        for (int i = m_Relationship.Count() - 1; i >= 0; --i) {
            if (!LookupEntityHandle(m_Relationship[i].entity) && m_Relationship[i].classType != static_cast<Class_T>(0)) {
                m_Relationship.FastRemove(i);
            }
        }
    }

    return status;
}
