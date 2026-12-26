// src: RTTI (.?AVC_PropVRHand@@, .?AVC_PropVRTrackedObject@@, .?AVC_BaseAnimating@@ in client.dll)
//      schema (work/schemas/client.dll.json C_PropVRTrackedObject sizeof 2448, C_PropVRHand sizeof 4168)
//      str "vr_controller_use" @ 0xe93ac0
// Reconstructed Source 2 C_PropVRHand methods (client.dll, 3 RVAs / +941 B):
//   OnDataChanged (0x889830, 457 B),
//   ShouldShowHand (0x889b20, 253 B),
//   GetUseForwardVector (0x889c90, 231 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_prop_vr_hand.h"

static inline CVRRenderComponentEntry* VRFindRenderComponent(CEntityIdentity* pEntity) {
    CVREntityIdentityView* pView = static_cast<CVREntityIdentityView*>(static_cast<void*>(pEntity));
    uint8_t* pBase = pView->m_pComponentBase;
    if (pBase) {
        uint16_t nOff = pView->m_pClassInfo->m_pComponentSlots[g_nVRRenderComponentIdx];
        if (nOff != 0xFFFFu) {
            return *static_cast<CVRRenderComponentEntry**>(static_cast<void*>(pBase + nOff));
        }
    }
    return nullptr;
}

static inline void* VRGetRenderModelData(CEntityIdentity* pEntity) {
    CVRRenderComponentEntry* pComp = VRFindRenderComponent(pEntity);
    CVRRenderModelInfo* pModel = pComp->m_pSceneObject->GetModelInfo();
    return pModel ? pModel->m_pRenderData : nullptr;
}

static inline IVRHandAttachment* VRLookupAttachment(uint32_t hEnt) {
    if (hEnt > 0xFFFFFFFDu) {
        return nullptr;
    }
    uint32_t nIdx = hEnt & 0x7FFFu;
    CEntityIdentity* pIdent = g_pVREntityList->GetIdentity(nIdx);
    if (!pIdent || pIdent->m_EHandle != hEnt) {
        return nullptr;
    }
    return static_cast<IVRHandAttachment*>(static_cast<void*>(pIdent->m_pInstance));
}

static inline void VRMatrixGetColumn0(const VRMatrix3x4_t& mat, Vector& vOut) {
    vOut.x = mat.m00;
    vOut.y = mat.m10;
    vOut.z = mat.m20;
}

// client.dll:0x889830 (457 B)
void C_PropVRHand::OnDataChanged(int32_t nUpdateType) {
    BaseAnimatingOnDataChanged(nUpdateType);
    OnShadowEffectChanged();
    CVRHMDAvatar* pAvatar = GetHMDAvatar();
    bool bUpdatedFromVR = false;
    if (pAvatar && pAvatar->IsPlayer() && pAvatar->m_bIsLocalVRPlayer) {
        if (nUpdateType == 0) {
            m_nSceneObjectOverrideFlags |= 1;
        }
        if (IsUsingLocalTracking() && !g_pVRSystemA->IsTrackingPaused()) {
            SceneNodeView()->SetAbsOrigin(GetTrackedOrigin());
            SceneNodeView()->SetAbsAngles(GetTrackedAngles());
            bUpdatedFromVR = true;
        }
    }
    if (!bUpdatedFromVR) {
        CVRSceneNodeView* pNode = SceneNodeView();
        pNode->EnsureAbsTransform();
        SetTrackedOrigin(pNode->m_vecAbsOrigin);
        pNode = SceneNodeView();
        pNode->EnsureAbsTransform();
        SetTrackedAngles(pNode->m_angAbsRotation);
    }
    if (VRGetRenderModelData(m_pEntity) != m_pCachedRenderModelData) {
        m_pCachedRenderModelData = VRGetRenderModelData(m_pEntity);
        OnModelChanged();
    }
}

// client.dll:0x889b20 (253 B)
bool C_PropVRHand::ShouldShowHand() {
    if (!m_bIsTracking) {
        return false;
    }
    if (g_pVRSystemB && g_pVRSystemB->IsActive()) {
        if (g_pVRSystemB->IsDashboardOpen() || g_pVRSystemB->IsSystemOverlayActive()) {
            return false;
        }
    }
    for (int32_t i = 0; i < m_hAttachments.m_Size; ++i) {
        IVRHandAttachment* pAtt = VRLookupAttachment(m_hAttachments.m_Memory.m_pMemory[i].m_Index);
        if (pAtt && !pAtt->ShouldShowHand()) {
            return false;
        }
    }
    return true;
}

// client.dll:0x889c90 (231 B)
Vector C_PropVRHand::GetUseForwardVector() {
    Vector vFwd;
    if (!m_nAttachUseIndex) {
        m_nAttachUseIndex = LookupAttachment("vr_controller_use");
    }
    if (m_nAttachUseIndex) {
        VRMatrix3x4_t matAttach;
        if (VRAnimating_GetAttachmentLocalMatrix(this, m_nAttachUseIndex, &matAttach)) {
            VRMatrix3x4_t matResult;
            VRConcatTransforms(GetTrackedTransform(), matAttach, matResult);
            m_matUseTransform = matResult;
            VRMatrixGetColumn0(m_matUseTransform, vFwd);
            return vFwd;
        }
    }
    VRMatrixGetColumn0(GetTrackedTransform(), vFwd);
    return vFwd;
}
