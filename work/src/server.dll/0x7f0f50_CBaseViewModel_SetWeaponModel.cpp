// src: RTTI .?AVCBaseViewModel@@ slot 262; public Source SDK game/shared/baseviewmodel_shared.cpp CBaseViewModel::SetWeaponModel.
#include "source2/server_entity_handle_lookup.h"
#include "source2/network_entity_handle.h"
#include "source2/server_viewmodel.h"
#include "source2/studio_sequence.h"
#include "source2/entity_io.h"
#include "source2/server_skeleton_material_group.h"
#include "source2/server_entity_component.h"
#include "include/networkvar_plain_member.h"

NETWORK_HANDLE_CHANGER(CBaseViewModel, m_hWeapon);
typedef CNetworkEntityHandle<CBaseCombatWeapon, CBaseViewModel_NetworkVar_m_hWeapon> CWeaponNetworkHandle;

enum { ACT_VM_IDLE = 0xb9 }; // ACT_VM_HOLSTER is 0xb8; the activity asked for when the model changes

class CStudioHdr;
struct SequenceResult { // a class with a constructor: the result comes back through the hidden pointer
    SequenceResult(int nSequence) : m_hSequence{nSequence} {}
    HSequence m_hSequence;
};
SequenceResult SelectWeightedSequence(const CStudioHdr* pStudioHdr, int nActivity); // src: server.dll:0xba2210

inline CSkeletonInstance* Skeleton(CGameSceneNode* pNode) { return static_cast<CSkeletonInstance*>(pNode->GetSkeletonForAnim()); }

inline const CStudioHdr* ModelStudioHdr(CBaseEntity* pEntity) {
    CSkeletonInstance* pSkeleton = Skeleton(GetBodyComponent(pEntity->m_pEntity)->m_pSceneNode);
    if (!pSkeleton)
        return nullptr;
    void* hModel = pSkeleton->m_modelState.m_hModel;
    return hModel ? *static_cast<const CStudioHdr**>(hModel) : nullptr;
}
inline ISkeletonAnimationController* AnimationController(CBaseEntity* pEntity) {
    CSkeletonInstance* pSkeleton = Skeleton(pEntity->m_pGameSceneNode);
    return pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
}

// server.dll:0x7f0f50 (543 B)
void CBaseViewModel::SetWeaponModel(const char* pszModelname, CBaseCombatWeapon* pWeapon) {
    reinterpret_cast<CWeaponNetworkHandle&>(m_hWeapon).Set(pWeapon);

    CUtlSymbolLarge str = pszModelname ? AllocPooledString(pszModelname) : CUtlSymbolLarge();
    if (str.m_pString != m_sVMName.m_pString) {
        m_sVMName = str;
        SetModel(m_sVMName.m_pString ? m_sVMName.m_pString : "");
        if (pWeapon)
            pWeapon->WSlot342();
        if (const CStudioHdr* pStudioHdr = ModelStudioHdr(this)) {
            HSequence hSequence = SelectWeightedSequence(pStudioHdr, ACT_VM_IDLE).m_hSequence;
            AnimationController(this)->SetSequence(hSequence, 0);
        }
    }

    if (m_CBodyComponent) {
        CSkeletonInstance* pSkeleton = Skeleton(m_CBodyComponent->m_pSceneNode);
        if (pSkeleton)
            SetNetworkVar<CSkeletonInstance_NetworkVar_m_materialGroup>(pSkeleton->m_materialGroup, MATERIAL_GROUP_DEFAULT);
    }
}
