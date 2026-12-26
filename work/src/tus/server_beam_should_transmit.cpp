// src: RTTI .?AVCBeam@@ slot 68; Source SDK game/shared/beam_shared.cpp CBeam::ShouldTransmit.
// Link-time group (work/briefs/COMMON.md "Link-time (LTCG) groups"): the base function CBaseEntity::ShouldTransmit
// (server.dll:0x7d95a0) is expanded in the override, so its recorded source is a member.
#include "../server.dll/0x7d95a0_CBaseEntity_ShouldTransmit.cpp"
#include "source2/server_env_beam.h"

enum { EF_NODRAW = 0x020 };         // public Source SDK const.h
enum { FL_EDICT_DONTSEND = 1 << 3 }; // public Source SDK edict.h

// src: public Source SDK CBaseEntity::GetMoveParent; the hierarchy lives in the scene nodes
inline CBaseEntity* GetMoveParent(const CBaseEntity* pEntity) {
    CGameSceneNode* pParentNode = pEntity->m_pGameSceneNode->m_pParent;
    return pParentNode ? static_cast<CBaseEntity*>(pParentNode->m_pOwner) : nullptr;
}

// server.dll:0x7f5990 (202 B)
int CBeam::ShouldTransmit(const CCheckTransmitInfo* pInfo) {
    if (IsEffectActive(EF_NODRAW))
        return FL_EDICT_DONTSEND;

    // Transmit us with the same rules as our move parent
    if (GetMoveParent(this))
        return GetMoveParent(this)->ShouldTransmit(pInfo);

    return CBaseEntity::ShouldTransmit(pInfo);
}
