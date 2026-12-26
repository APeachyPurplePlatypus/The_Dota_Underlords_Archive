// src: RTTI (.?AVCBaseEntity@@, .?AVCPointWorldText@@, .?AVCCredits@@,
//            .?AVCPointPlayerMoveConstraint@@, .?AVCLogicCollisionPair@@, .?AVCWorld@@ in server.dll);
//      imp (tier0.dll!V_stricmp_fast);
//      reads frozen server_model_point_entity.h and server_world.h read-only.
// Reconstructed Source 2 server entity & world leaf methods (9 RVAs / 421 B, 3 exact-refs).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, /Iwork/include, 0 /d2*).

#include "source2/server_entity_world_leaves.h"

using namespace ServerEntityWorldDetail;

// server.dll:0x835590 (31 B) - CBaseEntity::ClearThink
void CBaseEntityLeafOps::ClearThink() {
    EntitySetThinkImpl(this, nullptr, 0.0f, nullptr, nullptr);
}

// server.dll:0x81ed70 (60 B) - CBaseEntity::SetWorldBounds
void CBaseEntityLeafOps::SetWorldBounds(const Vector& vMin, const Vector& vMax) {
    EntitySetWorldBoundsImpl(this, vMin, vMax);
}

// server.dll:0x9114e0 (57 B, exact-refs) - CPointWorldText::InputEnable
void CPointWorldText::InputEnable() {
    if (m_bEnabled != true) {
        NetworkStateChanged(offsetof(CPointWorldText, m_bEnabled), -1, ChangeAccessorFieldPathIndex_t());
        m_bEnabled = true;
    }
}

// server.dll:0x911520 (57 B, exact-refs) - CPointWorldText::InputDisable
void CPointWorldText::InputDisable() {
    if (m_bEnabled != false) {
        NetworkStateChanged(offsetof(CPointWorldText, m_bEnabled), -1, ChangeAccessorFieldPathIndex_t());
        m_bEnabled = false;
    }
}

// server.dll:0x82f2f0 (39 B) - CCredits::OnDestroyCredits
void CCreditsOps::OnDestroyCredits() {
    CreditsBaseUpdateOnRemove(this);
    if (m_bRolledOutroCredits) {
        CreditsRollOutro();
    }
}

// server.dll:0x8ff5c0 (40 B) - CPointPlayerMoveConstraint::ActivateConstraint
void CPointPlayerMoveConstraintOps::ActivateConstraint(int32_t nArg) {
    EntityBaseActivate(this, nArg);
    m_flRadiusSquared = m_flRadius * m_flRadius;
}

// server.dll:0x888280 (57 B) - CLogicCollisionPair::ActivateCollisionPair
void CLogicCollisionPairOps::ActivateCollisionPair(int32_t nArg) {
    if (m_disabled) {
        CollisionPairEnableImpl(this, nullptr, nullptr, nullptr);
    }
    EntityBaseActivate(this, nArg);
}

// server.dll:0x7965f0 (27 B) - CWorld::OnWorldSpawn
void CWorldSpawnOps::OnWorldSpawn() {
    WorldBaseSpawn(this);
    g_pWorldEntity = this;
}

// server.dll:0x7e67b0 (53 B, exact-refs) - CUtlString case-insensitive less comparator
bool ServerUtlString_CaseInsensitiveLess(const CUtlStringOwned& lhs, const CUtlStringOwned& rhs) {
    return V_stricmp_fast(lhs.m_pString ? lhs.m_pString : "", rhs.m_pString ? rhs.m_pString : "") < 0;
}
