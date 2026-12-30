// src: RTTI (.?AVCChangeLevel@@ in server.dll, vtable slot 117 StartTouch);
//      str ("In level transition: %s %s\n");
//      imp:tier0.dll!Plat_FloatTime, imp:tier0.dll!?DevMsg@@YAXPEBDZZ;
//      public Source SDK game/server/triggers.cpp CChangeLevel::TouchChangeLevel / StartTouch.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#include "source2/server_change_level.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_engine_dac_concommands.h"
#include "source2/networkvar.h"
#include "source2/networkvar_plain_member.h"

extern "C" __declspec(dllimport) double Plat_FloatTime(); // src: imp:tier0.dll!Plat_FloatTime
__declspec(dllimport) void DevMsg(const char* pMsg, ...); // src: imp:tier0.dll!?DevMsg@@YAXPEBDZZ

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_fFlags)

void OnEntityFlagsChanged(CBaseEntity* pEntity, uint32_t nOldFlags, uint32_t nNewFlags); // src: server.dll:0x3e5600

enum {
    FL_FROZEN = 1 << 5,             // public Source SDK const.h
    EFL_DIRTY_ABSVELOCITY = 1 << 12, // public Source SDK const.h
    MOVETYPE_NOCLIP = 8,            // public Source SDK const.h
};

static CChangeLevel* g_pPendingChangeLevel = nullptr; // src: server.dll:0x12bc860
extern CBaseHandle g_hPendingChangeLevelActivator;    // src: server.dll:0x11fa7a8

// src: public Source SDK baseentity_shared.h AddFlag
inline void AddFlag(CBaseEntity* pEntity, uint32_t nFlagsToAdd) {
    uint32_t nOldFlags = pEntity->m_fFlags;
    SetNetworkVar<CBaseEntity_NetworkVar_m_fFlags>(pEntity->m_fFlags, nOldFlags | nFlagsToAdd);
    OnEntityFlagsChanged(pEntity, nOldFlags, pEntity->m_fFlags);
}

inline const Vector& GetAbsVelocity(CBaseEntity* pEntity) {
    if (pEntity->IsEFlagSet(EFL_DIRTY_ABSVELOCITY)) {
        pEntity->CalcAbsoluteVelocity();
    }
    return pEntity->m_vecAbsVelocity;
}

// server.dll:0x977c30 (554 B, chained 0x977c30..0x977e5a)
void CChangeLevel::StartTouch(CBaseEntity* pOther) {
    CBaseTrigger::StartTouch(pOther);

    if (m_bNoTouch)
        return;

    if (!pOther || !pOther->IsPlayer())
        return;

    if (m_bTouched)
        return;

    CBasePlayer* pPlayer = static_cast<CBasePlayer*>(pOther);
    if (pPlayer->m_bSinglePlayerGameEnding == true) {
        m_bTouched = true;
        {
            Vector vecVel = GetAbsVelocity(pPlayer);
            vecVel.x *= 0.5f;
            vecVel.y *= 0.5f;
            pPlayer->SetAbsVelocity(vecVel);
        }
        AddFlag(pPlayer, FL_FROZEN);
        return;
    }

    bool bInVR = ServerEngineCmdDetail::g_pVREngineServer &&
                 ServerEngineCmdDetail::g_pVREngineServer->IsVREnabled() &&
                 ServerEngineCmdDetail::g_pVREngineServer->IsVRModeActive();
    bool bInVehicle = pPlayer->IsInAVehicle();
    if (!bInVR && !bInVehicle && pPlayer->m_MoveType == MOVETYPE_NOCLIP) {
        static double flLastWarning = -2.5; // src: server.dll:0x11e59a0
        double flCurTime = Plat_FloatTime();
        if (flCurTime - flLastWarning > 2.5) {
            flLastWarning = flCurTime;
            DevMsg("In level transition: %s %s\n", m_sMapName.String(), m_sLandmarkName.String());
        }
        return;
    }

    m_bTouched = true;
    g_pPendingChangeLevel = this;
    SetHandlePartsFromEntity(g_hPendingChangeLevelActivator, pOther);
}
