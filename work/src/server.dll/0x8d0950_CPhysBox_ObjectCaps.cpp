// src: RTTI (.?AVCPhysBox@@, server.dll:0x8d0950, 132 B, vtable slot 18)
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_item_generic.h"

namespace {
inline uint32_t BaseEntityObjectCaps(CBaseEntity* pSelf) {
    CGameSceneNode* pParent = pSelf->m_pGameSceneNode->m_pParent;
    if (pParent && pParent->m_pOwner) {
        CBaseEntity* pOwner = static_cast<CBaseEntity*>(pParent->m_pOwner);
        uint32_t nFlags = pOwner->GetHierarchyTransmitFlags() & 0x8Fu;
        if (pOwner->IsPlayer()) {
            return nFlags | 0x80u;
        }
        return nFlags;
    }
    return 0x80u;
}
} // namespace

class CPhysBox_8d0950 : public CBaseEntity {
public:
    uint32_t ObjectCaps();
};

uint32_t CPhysBox_8d0950::ObjectCaps() {
    uint32_t nCaps = BaseEntityObjectCaps(this) | 0x40000000u;
    if (static_cast<bool>(m_spawnflags & 0x80000u)) {
        nCaps |= 0x21u;
    }
    return nCaps;
}
