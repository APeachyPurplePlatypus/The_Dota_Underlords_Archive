// src: client.dll:0x87e890; caller 0x881fe8. Members per the schema (m_iEFlags, m_pGameSceneNode; CGameSceneNode m_pOwner, m_pChild,
//      m_pNextSibling); the child loop is the public Source SDK 2013 FirstMoveChild / NextMovePeer walk
#include "source2/client_entities.h"

// client.dll:0x87e890
void C_BaseEntity::AddEFlagsRecursive(int nEFlagMask, bool bUnk) {
    m_iEFlags |= nEFlagMask;
    for (C_BaseEntity* pChild = FirstMoveChild(); pChild; pChild = pChild->NextMovePeer())
        pChild->AddEFlagsRecursive(nEFlagMask, false);
}
