// src: RTTI .?AVCEnvDOFController@@; str "UpdateParamBlend" (datadesc @ 0x81c460);
//      schema (work/schemas/server.dll.json: CEnvDOFController 0x470, base CPointEntity 0x440);
//      SDK (public Source SDK game/server/env_dof_controller.cpp).
// Reconstructed Source 2 server CEnvDOFController::UpdateParamBlend (server.dll:0x81d270, 588 B).
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/server_engine_entity_ops.h"
#include "source2/server_game_clients.h"
#include "source2/server_think_context.h"

namespace {

template <class T, class TOuter, size_t FieldOffset>
class CNetworkVarField {
public:
    const T& Get() const { return m_Value; }
    T& GetForModify() {
        NetworkVarStateChanged<TOuter>(this, FieldOffset, ChangeAccessorFieldPathIndex_t());
        return m_Value;
    }

private:
    T m_Value;
};

inline int GetHandleEntryIndex(const CBaseHandle& h) {
    if (!h.IsValid()) {
        return CBaseHandle::ENT_ENTRY_MASK;
    }
    return h.m_Index & CBaseHandle::ENT_ENTRY_MASK;
}

inline CEntityIdentity* LookupEntityIdentity(const CBaseHandle& hEnt) {
    if (hEnt.m_Index > 0xFFFFFFFDu) {
        return nullptr;
    }
    int nIndex = GetHandleEntryIndex(hEnt);
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[nIndex / 512];
    if (!pChunk) {
        return nullptr;
    }
    CEntityIdentity* pIdentity = &pChunk[nIndex % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEnt.m_Index) {
        return nullptr;
    }
    return pIdentity;
}

inline CBaseEntity* LookupEntityByHandle(const CBaseHandle& hEnt) {
    CEntityIdentity* pIdentity = LookupEntityIdentity(hEnt);
    return pIdentity ? static_cast<CBaseEntity*>(pIdentity->m_pInstance) : nullptr;
}

inline CBasePlayer* GetLocalPlayer() {
    if (!gpGlobals || gpGlobals->m_nMaxClients > 1) {
        return nullptr;
    }
    if (1 > gpGlobals->m_nMaxClients) {
        return nullptr;
    }
    CBaseEntity* pEntity = FindWorldEntityByIndex(g_pWorldEntitySystem, 1);
    if (!pEntity) {
        return nullptr;
    }
    return pEntity->IsPlayer() ? static_cast<CBasePlayer*>(pEntity) : nullptr;
}

inline const Vector& GetEntityAbsOrigin(const CBaseEntity* pEnt) {
    CGameSceneNode* pNode = pEnt->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return pNode->m_vecAbsOrigin;
}

} // namespace

class CEnvDOFController : public CPointEntity {
public:
    float m_flFocusTargetRange;                                             // +0x440
    CUtlSymbolLarge m_strFocusTargetName;                                   // +0x448
    CBaseHandle m_hFocusTarget;                                             // +0x450
    CNetworkVarField<bool, CEnvDOFController, 0x454> m_bDOFEnabled;         // +0x454
    CNetworkVarField<float, CEnvDOFController, 0x458> m_flNearBlurDepth;    // +0x458
    CNetworkVarField<float, CEnvDOFController, 0x45c> m_flNearFocusDepth;   // +0x45c
    CNetworkVarField<float, CEnvDOFController, 0x460> m_flFarFocusDepth;    // +0x460
    CNetworkVarField<float, CEnvDOFController, 0x464> m_flFarBlurDepth;     // +0x464
    CNetworkVarField<float, CEnvDOFController, 0x468> m_flNearBlurRadius;   // +0x468
    CNetworkVarField<float, CEnvDOFController, 0x46c> m_flFarBlurRadius;    // +0x46c

    void UpdateParamBlend(); // src: str "UpdateParamBlend" (server.dll:0x81d270)
};
static_assert(offsetof(CEnvDOFController, m_flFocusTargetRange) == 0x440, "m_flFocusTargetRange");
static_assert(offsetof(CEnvDOFController, m_hFocusTarget) == 0x450, "m_hFocusTarget");
static_assert(offsetof(CEnvDOFController, m_flFarFocusDepth) == 0x460, "m_flFarFocusDepth");
static_assert(offsetof(CEnvDOFController, m_flFarBlurDepth) == 0x464, "m_flFarBlurDepth");
static_assert(sizeof(CEnvDOFController) == 0x470, "CEnvDOFController size");

// server.dll:0x81d270 (588 B)
void CEnvDOFController::UpdateParamBlend() {
    if (LookupEntityIdentity(m_hFocusTarget)) {
        CBasePlayer* pPlayer = GetLocalPlayer();
        const Vector& vecPlayerOrigin = GetEntityAbsOrigin(pPlayer);
        CBaseEntity* pFocusTarget = LookupEntityByHandle(m_hFocusTarget);
        const Vector& vecTargetOrigin = GetEntityAbsOrigin(pFocusTarget);

        float flDist = vecTargetOrigin.DistTo(vecPlayerOrigin);
        m_flFarFocusDepth.GetForModify() = flDist + m_flFocusTargetRange;
        m_flFarBlurDepth.GetForModify() = m_flFarFocusDepth.Get() + 500.0f;
    }
    EntitySetThink(this, static_cast<BASEPTR>(&CEnvDOFController::UpdateParamBlend), 0.0f, ThinkContextHash_t(), nullptr);
    EntitySetNextThink(this, (!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) + 0.1f, ThinkContextHash_t());
}
