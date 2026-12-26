// src: server.dll:0x8c7600, the "DisableMotion" input of CRagdollProp (server.dll:0x8bd640), goes to this function.
#define GAME_DLL
#include "source2/server_disable_motion.h"

// src: server.dll:0x789410 (skeleton, bone mask; does nothing without a model); guess: name
void SkeletonSetupBones(CGameSceneNode* pSkeleton, uint32_t nBoneMask);
enum { BONE_MASK_RAGDOLL = 0x10 }; // guess: name; the value passed at server.dll:0x8c749d

// server.dll:0x8c7480 (232 B). guess: name. The shipped one is a member of CRagdollProp; a free function because the class
// in server_entities.h does not declare it yet.
void RagdollPropDisableMotion(CRagdollProp* pProp) {
    SkeletonSetupBones(static_cast<CGameSceneNode*>(pProp->m_pGameSceneNode->GetSkeletonForAnim()), BONE_MASK_RAGDOLL);
    EntityDisableMotion(pProp);
}
