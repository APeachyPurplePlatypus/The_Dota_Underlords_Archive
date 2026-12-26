// src: str "ent_debug_anim", "Use the specified entity for animation debugging." (command registration, client.dll:0x275e0),
//      "animdebugger"; the entity arguments follow public Source SDK game/server/baseentity.cpp GetNextCommandEntity
#include "source2/client_entity_index_lookup.h"
#include "source2/client_command_args.h"
#include "source2/interfaces/ianimationsystem.h"
#include "source2/interfaces/ivconcomm.h"
#include "source2/interfaces/ivengineclient2.h"
#include "source2/tier1/utlbuffer.h"
#include "include/w193_entity_lookup.h"

extern "C" __declspec(dllimport) int V_atoi(const char* pszString);

// guess: name. True when the whole string is digits.
inline bool IsNumber(const char* psz) {
    if (psz) {
        for (; *psz; ++psz) {
            if (*psz < '0' || *psz > '9')
                return false;
        }
    }
    return true;
}

// guess: name. The local player of the split screen slot that typed the command.
inline C_BasePlayer* GetCommandPlayer(const CCommandContext& context) {
    CEntityIndex nPlayerIndex = g_pEngineClient->GetLocalPlayer(context.m_nPlayerSlot);
    return ToBasePlayer(UTIL_PlayerByIndex(nPlayerIndex));
}

// src: public Source SDK CBaseEntity::entindex
inline int entindex(const C_BaseEntity* pEntity) { return pEntity->GetEntityIndex().m_nValue; }

// client.dll:0x2b25d0
void CC_EntDebugAnim(const CCommandContext& context, const CCommand& args) {
    const uint32_t nRemoteCommandTag = 0x434d4e44; // 'CMND'

    int nEntityIndex = -1;
    const char* pszName = "";

    if (args.ArgC() > 1 && args[1][0]) {
        pszName = args[1];
        if (IsNumber(args[1]))
            nEntityIndex = V_atoi(args[1]);
    }

    if (nEntityIndex == -1) {
        C_BasePlayer* pPlayer = GetCommandPlayer(context);
        C_BaseEntity* pPrevious = EntityFromHandle(CBaseHandle(g_pAnimationSystem->GetDebugEntity()));
        C_BaseEntity* pEntity = GetNextCommandEntity(pPlayer, pszName, pPrevious);
        if (pEntity)
            nEntityIndex = entindex(pEntity);
    }

    g_pAnimationSystem->SetDebugEntity(nEntityIndex);

    if (nEntityIndex != -1) {
        CUtlBuffer buf(0, 0, CUtlBuffer::TEXT_BUFFER);
        buf.PutString("animdebugger");
        if (g_pVConComm)
            g_pVConComm->SendData(nRemoteCommandTag, 0, buf.TellMaxPut() + 1, buf.Base());
    }
}
