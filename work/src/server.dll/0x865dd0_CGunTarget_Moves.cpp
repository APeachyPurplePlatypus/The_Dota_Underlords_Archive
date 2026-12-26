// src: RTTI .?AVCGunTarget@@; public Source SDK game/server/guntarget.cpp CGunTarget::Start, Next, Wait; str "InPass"
// The target of the test guns: it runs along a chain of path corners and tells each corner when it arrives.
#define GAME_DLL
#include "source2/networkvar.h"
#include "source2/server_gun_target.h"
#include "source2/networkvar_plain_member.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_entity_attributes.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_entity_name_search.h"
#include "source2/server_entity_think.h"
#include "source2/variant.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_takedamage)
NETWORK_VAR_CHANGER(CBaseEntity, m_fFlags)

// public Source SDK const.h
enum { DAMAGE_NO = 0, DAMAGE_YES = 2 };
enum { FL_AIMTARGET = 1 << 16 };

void OnEntityFlagsChanged(CBaseEntity* pEntity, uint32_t nOldFlags, uint32_t nNewFlags); // src: server.dll:0x3e5600

// src: public Source SDK baseentity_shared.h AddFlag
inline void AddFlag(CBaseEntity* pEntity, uint32_t nFlags) {
    uint32_t nOldFlags = pEntity->m_fFlags;
    SetNetworkVar<CBaseEntity_NetworkVar_m_fFlags>(pEntity->m_fFlags, nOldFlags | nFlags);
    OnEntityFlagsChanged(pEntity, nOldFlags, pEntity->m_fFlags);
}

// src: server.dll:0xb17a60 (public SDK CBaseEntity::AcceptInput; here a method of the entity instance)
bool EntityAcceptInput(CBaseEntity* pEntity, const char* szInputName, CBaseEntity* pActivator, CBaseEntity* pCaller, CVariant* pValue, int outputID);

// src: public Source SDK CBaseEntity::GetNextTarget
inline CBaseEntity* GetNextTarget(CBaseEntity* pEntity) {
    if (!pEntity->m_target.m_pString)
        return nullptr;
    return FindEntityByName(nullptr, pEntity->m_target, pEntity);
}

// server.dll:0x865dd0 (532 B)
void CGunTarget::Start() {
    SetNetworkVar<CBaseEntity_NetworkVar_m_takedamage>(m_takedamage, static_cast<uint8_t>(DAMAGE_YES));
    SetEntityAttribute(m_pEntity, g_takeDamageAttribute, DAMAGE_YES);
    AddFlag(this, FL_AIMTARGET);
    m_hTargetEnt = HandleFromEntity(GetNextTarget(this));
    if (EntityInstanceFromHandle(g_pEntityList, m_hTargetEnt) == nullptr)
        return;
    SetHealth(GetMaxHealth());
    Next();
}

// server.dll:0x865ff0 (352 B)
void CGunTarget::Next() {
    Entity_SetThink(this, nullptr, 0.0f, ThinkContextToken(), nullptr);

    m_hTargetEnt = HandleFromEntity(GetNextTarget(this));
    CBaseEntity* pTarget = EntityInstanceFromHandle(g_pEntityList, m_hTargetEnt);

    if (!pTarget) {
        Stop();
        return;
    }
    m_pfnMoveDone = static_cast<BASEPTR>(&CGunTarget::Wait);
    LinearMove(pTarget->m_pGameSceneNode->m_vecOrigin.m_vecValue, m_flSpeed);
}

// server.dll:0x866150 (325 B)
void CGunTarget::Wait() {
    CBaseEntity* pTarget = EntityInstanceFromHandle(g_pEntityList, m_hTargetEnt);
    if (!pTarget) {
        Stop();
        return;
    }

    // Fire the pass target if there is one
    CVariant emptyVariant;
    EntityAcceptInput(pTarget, "InPass", this, this, &emptyVariant, 0);

    m_flWait = pTarget->GetDelay();
    m_target = pTarget->m_target;
    m_pfnMoveDone = static_cast<BASEPTR>(&CGunTarget::Next);
    if (m_flWait != 0) { // -1 wait will wait forever!
        SetMoveDoneTime(m_flWait);
    } else {
        Next(); // do it RIGHT now!
    }
}
