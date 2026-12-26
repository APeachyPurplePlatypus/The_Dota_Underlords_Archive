// src: vtable slot 7 of .?AVCEntityDissolve@@; public Source SDK game/server/EntityDissolve.cpp CEntityDissolve::Spawn
#define GAME_DLL
#include "source2/server_entity_dissolve.h"
#include "source2/networkvar.h"
#include "source2/networkvar_plain_member.h"
#include "source2/server_think_context.h"

enum { kRenderFxNone = 0, kRenderTransColor = 1 }; // public Source SDK const.h

// src: server.dll:0xfb6efc = 0x15840392, the token of "ElectroThinkContext" (SDK: s_pElectroThinkContext)
extern const ThinkContextHash_t s_ElectroThinkContext;

void SetRenderColor(CBaseModelEntity* pEntity, uint8_t r, uint8_t g, uint8_t b); // src: server.dll:0x435260

inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

inline CBaseEntity* GetMoveParent(const CBaseEntity* pEntity) {
    CGameSceneNode* pParent = pEntity->m_pGameSceneNode->m_pParent;
    return pParent ? static_cast<CBaseEntity*>(pParent->m_pOwner) : nullptr;
}

NETWORK_VAR_CHANGER(CEntityDissolve, m_flFadeInStart)
NETWORK_VAR_CHANGER(CEntityDissolve, m_flFadeInLength)
NETWORK_VAR_CHANGER(CEntityDissolve, m_flFadeOutModelStart)
NETWORK_VAR_CHANGER(CEntityDissolve, m_flFadeOutModelLength)
NETWORK_VAR_CHANGER(CEntityDissolve, m_flFadeOutStart)
NETWORK_VAR_CHANGER(CEntityDissolve, m_flFadeOutLength)
NETWORK_VAR_CHANGER(CBaseModelEntity, m_nRenderMode)
NETWORK_VAR_CHANGER(CBaseModelEntity, m_nRenderFX)

#define SET_NETWORK_VAR(ownerClass, member, value) SetNetworkVar<ownerClass##_NetworkVar_##member>(member, value)

inline void SetRenderColorA(CBaseModelEntity* pEntity, uint8_t a) {
    if (pEntity->m_clrRender[3] != a) {
        pEntity->NetworkStateChanged(offsetof(CBaseModelEntity, m_clrRender), -1, ChangeAccessorFieldPathIndex_t());
        pEntity->m_clrRender[3] = a;
    }
}

// server.dll:0x81a6a0 (1112 B)
void CEntityDissolve::Spawn(const CEntityKeyValues* pKeyValues) {
    CBaseEntity::Spawn(pKeyValues);

    if (m_nDissolveType == ENTITY_DISSOLVE_ELECTRICAL || m_nDissolveType == ENTITY_DISSOLVE_ELECTRICAL_LIGHT) {
        if (dynamic_cast<CRagdollProp*>(GetMoveParent(this)))
            EntitySetThink(this, static_cast<BASEPTR>(&CEntityDissolve::ElectrocuteThink), CurTime() + 0.01f, s_ElectroThinkContext, nullptr);
    }

    // Setup our times
    SET_NETWORK_VAR(CEntityDissolve, m_flFadeInStart, 0.0f);
    SET_NETWORK_VAR(CEntityDissolve, m_flFadeInLength, 1.0f);
    SET_NETWORK_VAR(CEntityDissolve, m_flFadeOutModelStart, 1.9f);
    SET_NETWORK_VAR(CEntityDissolve, m_flFadeOutModelLength, 2.0f - 1.9f);
    SET_NETWORK_VAR(CEntityDissolve, m_flFadeOutStart, 2.0f);
    SET_NETWORK_VAR(CEntityDissolve, m_flFadeOutLength, 0.0f);

    if (m_nDissolveType == ENTITY_DISSOLVE_CORE) {
        SET_NETWORK_VAR(CEntityDissolve, m_flFadeInStart, 0.0f);
        SET_NETWORK_VAR(CEntityDissolve, m_flFadeOutStart, 0.2f);
        SET_NETWORK_VAR(CEntityDissolve, m_flFadeOutModelStart, 0.1f);
        SET_NETWORK_VAR(CEntityDissolve, m_flFadeOutModelLength, 0.05f);
        SET_NETWORK_VAR(CEntityDissolve, m_flFadeInLength, 0.1f);
    }

    SET_NETWORK_VAR(CBaseModelEntity, m_nRenderMode, static_cast<int8_t>(kRenderTransColor));
    SetRenderColor(this, 255, 255, 255);
    SetRenderColorA(this, 255);
    SET_NETWORK_VAR(CBaseModelEntity, m_nRenderFX, static_cast<int8_t>(kRenderFxNone));

    EntitySetThink(this, static_cast<BASEPTR>(&CEntityDissolve::DissolveThink), 0.0f, ThinkContextHash_t(), nullptr);
    if (CurTime() > m_flStartTime) {
        // Necessary for server-side ragdolls
        DissolveThink();
    } else {
        EntitySetNextThink(this, CurTime() + 0.01f, ThinkContextHash_t());
    }
}
