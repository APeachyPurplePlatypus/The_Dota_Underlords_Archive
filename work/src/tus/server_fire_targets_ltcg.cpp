// FireTargets with two of its callers, in one link with /GL.
// src: public Source SDK game/server/triggers.cpp FireTargets; game/server/physobj.cpp CPhysBox::VPhysicsUpdate;
//      game/server/baseentity.cpp ConsoleFireTargets, CC_Ent_FireTarget; str "Firing: (%s)\n", "[%03d] Found: %s, firing (%s)\n",
//      "[%03d] Found: %s, firing\n".
// All shipped callers pass USE_TOGGLE and 0 for the last two parameters, so the link step removed both: FireTargets
// (server.dll:0x9692c0) reads three arguments, and none of the calls sets the other two.
// The shipped module has three more calls: two in CMultiplayRules::PlayerKilled (0x89a5e3, 0x89a6a5; function 0x89a510) and one
// in CMultiplayRules::ClientDisconnected (0x89a1d0; function 0x89a130).
// OPEN: neither function is in this group, because neither matches yet. With PlayerKilled in the link our linker expands
// FireTargets at both of its uses there (885 B instead of 478 B), where the shipped code calls it; why is not known
// (work/notes/ltcg-incremental-firetargets.md). The three functions here match with and without it.
#define GAME_DLL
#include "source2/networkvar.h"
#include "source2/server_phys_box.h"
#include "source2/server_entity_index_lookup.h"
#include "source2/client_command_args.h"
#include "source2/logic_measure_movement.h"
#include "source2/networkvar_plain_member.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_spawnflags)

__declspec(dllimport) void Msg(const char* pMsg, ...); // src: imp:tier0.dll!Msg
extern "C" __declspec(dllimport) void DevMsg(int nLevel, const char* pMsg, ...); // src: imp:tier0.dll!DevMsg
const char* Server_EntityIdentityGetName(CEntityIdentity* pIdent);    // src: server.dll:0xb155d0

// src: public Source SDK util_shared.h
enum USE_TYPE { USE_OFF = 0, USE_ON = 1, USE_SET = 2, USE_TOGGLE = 3 };

// src: public Source SDK baseentity.h CBaseEntity::GetDebugName. guess: that it is a function of its own here too; the calls at
//      server.dll:0x7db31d and in FireTargets are evaluated before the tick count, which a direct call does not give
inline const char* GetDebugName(CBaseEntity* pEntity) { return Server_EntityIdentityGetName(pEntity->m_pEntity); }

// guess: name (public Source SDK CBaseEntity::IsMarkedForDeletion tests EFL_KILLME); bit 9 of the identity flags, EF_DELETE_IN_PROGRESS
inline bool IsMarkedForDeletion(CBaseEntity* pEntity) { return (pEntity->m_pEntity->m_flags >> 9) & 1; }

// src: public Source SDK entitylist.h CGlobalEntityList::FindEntityByName. guess: the form around the matcher object
inline CBaseEntity* FindEntityByName(CBaseEntity* pStartEntity, const char* szName, CBaseEntity* pSearchingEntity,
                                     CBaseEntity* pActivator, CBaseEntity* pCaller) {
    if (!szName)
        return nullptr;
    CEntityTargetMatcher matcher(pStartEntity, szName, pSearchingEntity, pActivator, pCaller, nullptr, 0);
    return FUN_b2a500(&matcher);
}

void FireTargets(const char* targetName, CBaseEntity* pActivator, CBaseEntity* pCaller, USE_TYPE useType, float value);

// src: public Source SDK baseentity.h HasSpawnFlags, RemoveSpawnFlags
inline bool HasSpawnFlags(const CBaseEntity* pEntity, uint32_t nFlags) { return (pEntity->m_spawnflags & nFlags) != 0; }
inline void RemoveSpawnFlags(CBaseEntity* pEntity, uint32_t nFlags) {
    SetNetworkVar<CBaseEntity_NetworkVar_m_spawnflags>(pEntity->m_spawnflags, pEntity->m_spawnflags & ~nFlags);
}

// server.dll:0x8d0f50 (223 B)
void CPhysBox::VPhysicsUpdate(IPhysicsObjectBody* pPhysics) {
    BaseClass::VPhysicsUpdate(pPhysics);

    // if this is the first time we have moved, fire our target
    if (HasSpawnFlags(this, SF_PHYSBOX_ASLEEP)) {
        if (!pPhysics->IsAsleep()) {
            m_OnAwakened.FireOutput(this, this);
            FireTargets(m_target.String(), this, this, USE_TOGGLE, 0);
            RemoveSpawnFlags(this, SF_PHYSBOX_ASLEEP);
        }
    }
}

// src: public Source SDK FStrEq
inline bool FStrEq(const char* sz1, const char* sz2) { return sz1 == sz2 || strcmp(sz1, sz2) == 0; }

// src: public Source SDK baseentity.cpp ConsoleFireTargets
inline void ConsoleFireTargets(CBasePlayer* pPlayer, const char* name) {
    // If no name was given use the picker
    if (FStrEq(name, "")) {
        CBaseEntity* pEntity = pPlayer->FindPickerEntity();
        if (pEntity && !IsMarkedForDeletion(pEntity)) {
            Msg("[%03d] Found: %s, firing\n", gpGlobals->m_nTickCount % 1000, GetDebugName(pEntity));
            pEntity->Use(pPlayer, pPlayer, USE_TOGGLE, 0);
            return;
        }
    }
    // Otherwise use name or classname
    FireTargets(name, pPlayer, pPlayer, USE_TOGGLE, 0);
}

// server.dll:0x7db230 (378 B)
void CC_Ent_FireTarget(const CCommandContext& context, const CCommand& args) {
    ConsoleFireTargets(UTIL_GetCommandClient(), args[1]);
}

// server.dll:0x9692c0 (309 B)
void FireTargets(const char* targetName, CBaseEntity* pActivator, CBaseEntity* pCaller, USE_TYPE useType, float value) {
    CBaseEntity* pTarget = nullptr;
    if (!targetName || !targetName[0])
        return;

    DevMsg(2, "Firing: (%s)\n", targetName);

    for (;;) {
        CBaseEntity* pSearchingEntity = pActivator;
        pTarget = FindEntityByName(pTarget, targetName, pSearchingEntity, pActivator, pCaller);
        if (!pTarget)
            break;

        if (!IsMarkedForDeletion(pTarget)) // Don't use dying ents
        {
            DevMsg(2, "[%03d] Found: %s, firing (%s)\n", gpGlobals->m_nTickCount % 1000,
                   GetDebugName(pTarget), targetName);
            pTarget->Use(pActivator, pCaller, useType, value);
        }
    }
}
