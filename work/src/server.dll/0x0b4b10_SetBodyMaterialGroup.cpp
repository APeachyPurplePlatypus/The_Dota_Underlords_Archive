// src: guess - script callback at server.dll:0x0a4436 sets the skeleton's material group.
// src: schema - CBodyComponent::m_pSceneNode and CSkeletonInstance::m_materialGroup.
#define GAME_DLL
#include "source2/server_skeleton_material_group.h"
#include "source2/networkvar_plain_member.h"
#include "source2/networkvar.h"

struct MaterialGroupChanger {
    static void NetworkStateChanged(void* pVar)
    {
        NetworkVarStateChanged<ISceneNodeNetworkState>(pVar, offsetof(CSkeletonInstance, m_materialGroup),
            ChangeAccessorFieldPathIndex_t());
    }
};

void SetBodyMaterialGroup(CBodyComponentServer* pBody, CUtlStringToken group)
{
    auto* pSkeleton = static_cast<CSkeletonInstance*>(pBody->m_pSceneNode->GetSkeletonForAnim());
    if (pSkeleton)
        SetNetworkVar<MaterialGroupChanger>(pSkeleton->m_materialGroup, group.m_nHashCode);
}
