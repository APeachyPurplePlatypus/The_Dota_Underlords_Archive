// src: RTTI .?AVCLogicAuto@@ (server.dll) slot 123; public Source SDK game/server/logicauto.cpp CLogicAuto::Think; schema CLogicAuto.
#include "source2/server_logic_auto.h"
#include "source2/entity_io.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_entity_index_lookup.h"
#include "source2/server_multi_source.h"

enum { SF_AUTO_FIREONCE = 0x01 };                                                              // public Source SDK logicauto.cpp
enum GLOBALESTATE { GLOBAL_OFF = 0, GLOBAL_ON = 1, GLOBAL_DEAD = 2 };                          // public Source SDK globalstate.h

extern bool g_bPressDemo; // src: server.dll:0x12b62c0, set from the command line option "-pressdemo" (0x84a5df); guess: name

// src: public Source SDK globalstate.h
static inline uint8_t GlobalEntity_GetState(const char* pGlobalname) {
    IGlobalStateManager* pGlobalState = &g_GlobalStateManager;
    return pGlobalState->GetState(pGlobalState->GetIndex(pGlobalname));
}

// src: public Source SDK util.cpp
static inline void UTIL_Remove(CBaseEntity* pEntity) { FUN_00b2b7e0(g_pGameEntitySystem, pEntity); }
static inline CBasePlayer* UTIL_GetLocalPlayer() {
    if (!gpGlobals || gpGlobals->m_nMaxClients < 1) {
        return nullptr;
    }

    CEntityIdentity* pIdentity = IdentityByIndex(&g_pWorldEntitySystem->m_EntityList, CEntityIndex(1));
    CBaseEntity* pEntity = pIdentity ? pIdentity->m_pInstance : nullptr;
    if (!pEntity || !pEntity->IsPlayer()) {
        return nullptr;
    }

    return static_cast<CBasePlayer*>(pEntity);
}

// server.dll:0x87dac0 (853 B)
void CLogicAuto::Think()
{
    if (!m_globalstate.m_pString || GlobalEntity_GetState(m_globalstate.m_pString) == GLOBAL_ON) {
        if (gpGlobals->m_eLoadType == MapLoad_Transition) {
            m_OnMapTransition.FireOutput(nullptr, this);
        } else if (gpGlobals->m_eLoadType == MapLoad_NewGame) {
            m_OnNewGame.FireOutput(nullptr, this);
        } else if (gpGlobals->m_eLoadType == MapLoad_LoadGame) {
            m_OnLoadGame.FireOutput(nullptr, this);
        } else if (gpGlobals->m_eLoadType == MapLoad_Background) {
            m_OnBackgroundMap.FireOutput(nullptr, this);
        }

        m_OnMapSpawn.FireOutput(nullptr, this);

        if (g_bPressDemo) {
            m_OnDemoMapSpawn.FireOutput(nullptr, this);
        }

        if (g_pGameRules->IsMultiplayer()) {
            // In multiplayer, fire the new map / round events.
            if (g_pGameRules->InRoundRestart()) {
                m_OnMultiNewRound.FireOutput(nullptr, this);
            } else {
                m_OnMultiNewMap.FireOutput(nullptr, this);
            }
        }

        if (m_spawnflags & SF_AUTO_FIREONCE) {
            UTIL_Remove(this);
        }

        CBasePlayer* pPlayer = UTIL_GetLocalPlayer();
        if (pPlayer && EntitySystemInstance(EntitySystemHandle(pPlayer->m_hPropHMDAvatar))) {
            m_OnVREnabled.FireOutput(nullptr, this);
        } else {
            m_OnVRNotEnabled.FireOutput(nullptr, this);
        }
    }
}
