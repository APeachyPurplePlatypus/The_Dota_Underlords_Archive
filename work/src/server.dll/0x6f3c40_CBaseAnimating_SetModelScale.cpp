// src: guess - CBaseAnimating slot 224 sets skeleton scale and clears data object type 2.
// server.dll:0x6f3c40 (76 B)
#include "source2/server_entities.h"
#include "source2/engine_entityio_p23.h"

void CBaseAnimating::SetModelScale(float flScale)
{
    auto* pSkeleton = static_cast<CSkeletonInstance*>(m_pGameSceneNode->GetSkeletonForAnim());
    pSkeleton->SetLocalScale(flScale);

    auto* pIdentity = static_cast<CEntityIdentityLinkOps*>(m_pEntity);
    if (static_cast<bool>((pIdentity->m_fDataObjectTypes >> 2) & 1u))
        pIdentity->ClearDataObjectType(2);
}
