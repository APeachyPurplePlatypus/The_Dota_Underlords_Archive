// src: RTTI - server.dll CSprite slot 68 (0x967fa0).
// src: guess - sprites attached to a view model follow its transmission policy.
#include "source2/server_sprite.h"

int CSprite::ShouldTransmit(const CCheckTransmitInfo* pInfo) {
    CGameSceneNode* parentNode = m_pGameSceneNode->m_pParent;
    if (parentNode) {
        CBaseEntity* parent = static_cast<CBaseEntity*>(parentNode->m_pOwner);
        if (parent) {
            CBaseAnimating* animating = parent->GetBaseAnimating();
            if (animating && animating->IsViewModel())
                return animating->ShouldTransmit(pInfo);
        }
    }
    return 4; // FL_EDICT_PVSCHECK
}
