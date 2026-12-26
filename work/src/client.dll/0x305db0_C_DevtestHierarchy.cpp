// src: RTTI (.?AVC_DevtestHierarchy@@ in client.dll:0x305db0, 0x5e65d0, 0x5e6940, 0x5e81f0, 0x5e83f0)
//      str "OnBreak" @ 0xd9eb88
// C_BreakableProp::OnBreak (vtable slot 266) and the C_BaseAnimating overrides of slots 11, 12, 104 and 225.

#include "../../include/source2/client_devtest_hierarchy.h"

void C_BreakableProp::OnBreak(const Vector& vecVelocity, const Vector& angVel, C_BaseEntity* pBreaker) {
    (void)vecVelocity;
    (void)angVel;
    uint64_t hAct;
    if (pBreaker) {
        if (!pBreaker->m_pEntity->m_nReserved28) {
            Hierarchy_EnsureEntityIO(pBreaker, 0);
        }
        hAct = pBreaker->m_pEntity->m_nReserved28;
    } else {
        hAct = 0;
    }
    Hierarchy_FireEntityIO(this, nullptr, "OnBreak", nullptr, hAct);
}

void C_BaseAnimating::PreDataUpdate(DataUpdateType_t updateType) {
    CSkeletonInstance* pSkel = static_cast<CSkeletonInstance*>(m_pGameSceneNode->GetSkeletonForAnim());
    IHierarchyAnimController* pCtrl = pSkel
        ? static_cast<IHierarchyAnimController*>(static_cast<void*>(pSkel->m_pAnimationController))
        : nullptr;
    pCtrl->PreDataUpdate(this, updateType);

    if (Hierarchy_PreDataChangeEvent(this, updateType, &m_DataChangeEventRef)) {
        OnDataChangedNotify(updateType);
    }
    if (updateType == 0) {
        m_flFirstReceivedTime = g_pHierarchyEngineTime->GetLastTimeStamp();
        OnFirstReceived();
    }
    m_bAnimTimeChanged = false;
    m_bSimulationTimeChanged = false;
}

static inline uint32_t GetHierarchyEntryIndex(CEntityIdentity* pIdent) {
    uint32_t nEntry = CBaseHandle::ENT_ENTRY_MASK;
    if (pIdent) {
        uint32_t nHandle = pIdent->m_EHandle;
        nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX)
            ? CBaseHandle::ENT_ENTRY_MASK
            : (nHandle & CBaseHandle::ENT_ENTRY_MASK);
    }
    return nEntry;
}

void C_BaseAnimating::OnDormantStateChanged(int nOldState, int nNewState) {
    Hierarchy_EntityOnDormantStateChanged(this, nOldState, nNewState);
    if (m_pCollision) {
        bool bNetworked;
        if (m_pEntity->m_flags & 0x800u) {
            bNetworked = ((m_pEntity->m_flags >> 6) & 1u) != 0;
        } else {
            bNetworked = GetHierarchyEntryIndex(m_pEntity) < 0x4000u;
        }
        if (bNetworked) {
            Hierarchy_MarkCollisionDirty(this);
        }
        if (nNewState != 0) {
            if (m_Glow.m_pOverlayB) {
                g_pSceneSystem->DeleteSceneObject(m_Glow.m_pOverlayB);
                m_Glow.m_pOverlayB = nullptr;
            }
            if (m_Glow.m_pOverlayA) {
                g_pSceneSystem->DeleteSceneObject(m_Glow.m_pOverlayA);
                m_Glow.m_pOverlayA = nullptr;
            }
        }
    }
    OnShadowEffectChanged();
    Hierarchy_UpdateParticles(m_Particles, nNewState == 1);
    if (nNewState == 0) {
        m_nOldMuzzleFlashParity = m_nMuzzleFlashParity;
    } else if (nNewState == 1) {
        Hierarchy_ResetMuzzleFlash(this, -2);
    }
}

HSequence C_BaseAnimating::SelectWeightedSequence(int nActivity, void* pModifiers, int nSeed) {
    CSkeletonInstance* pSkel = m_pGameSceneNode->GetSkeletonInstance();
    IHierarchyAnimController* pCtrl = pSkel
        ? static_cast<IHierarchyAnimController*>(static_cast<void*>(pSkel->m_pAnimationController))
        : nullptr;
    void** ppModel = static_cast<void**>(pCtrl->m_pSkeleton->m_modelState.m_hModel);
    if (ppModel && *ppModel) {
        HSequence hOut;
        Hierarchy_SelectWeightedSequenceModel(&hOut, *ppModel, nActivity, pModifiers, nSeed);
        return hOut;
    }
    HSequence hInvalid;
    hInvalid.m_Value = -1;
    return hInvalid;
}

bool C_BaseAnimating::ShouldAnimate() {
    CSkeletonInstance* pSkel = m_pGameSceneNode->GetSkeletonInstance();
    IHierarchyAnimController* pCtrl = pSkel
        ? static_cast<IHierarchyAnimController*>(static_cast<void*>(pSkel->m_pAnimationController))
        : nullptr;
    return pCtrl->m_pAnimGraph != nullptr;
}
