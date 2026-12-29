// src: str "report_simthinklist", "Lists all simulating/thinking entities" (server.dll:0x57c20);
//      str "Class: %s (%d)\n", "Total %d entities (%d empty)\n" (server.dll:0x7925e0, client.dll:0x79fa00);
//      public Source SDK game/server/entitylist.cpp CC_ReportSimThinkList, CSortedEntityList::ReportEntityList.
// LTCG unity unit: CC_ReportSimThinkList keeps CSortedEntityList's m_pMemory and m_nGrowSize in callee-saved
// registers across CSortedEntityList::ReportEntityList via whole-program /GL side-effect analysis.
#include <string.h>

#include "source2/client_command_args.h"
#include "source2/entity_spawner.h"
#include "source2/gameentitysystem.h"
#include "source2/server_entity_iteration.h"
#include "source2/server_sorted_entity_list.h"
#include "source2/sim_think_manager.h"

extern CSimThinkManager g_SimThinkManager;     // src: server.dll:0x11f4118, client.dll:0x10abbc0
extern CGameEntitySystem* g_pGameEntitySystem; // src: server.dll:0x12538a0, client.dll:0x111b040

// src: public Source SDK util_shared.h
static inline bool FStrEq(const char* sz1, const char* sz2) { return sz1 == sz2 || strcmp(sz1, sz2) == 0; }

// noinline: shipped calls CSortedEntityList::ReportEntityList out of line at server.dll:0x7925e0 / client.dll:0x79fa00
__declspec(noinline) void CSortedEntityList::ReportEntityList() {
    const char* pLastClass = "";
    int count = 0;
    for (int i = 0; i < m_sortedList.Count(); i++) {
        CBaseEntity* pEntity = m_sortedList[i];
        if (!pEntity)
            continue;
        const char* pClassname = EntityClassname(pEntity);
        if (!FStrEq(pClassname, pLastClass)) {
            if (count) {
                if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_WARNING))
                    LoggingSystem_Log(LOG_GENERAL, LS_WARNING, "Class: %s (%d)\n", pLastClass, count);
            }
            pLastClass = pClassname;
            count = 1;
        } else {
            count++;
        }
    }
    if (pLastClass[0] && count) {
        if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_WARNING))
            LoggingSystem_Log(LOG_GENERAL, LS_WARNING, "Class: %s (%d)\n", pLastClass, count);
    }
    if (m_sortedList.Count()) {
        if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_WARNING))
            LoggingSystem_Log(LOG_GENERAL, LS_WARNING, "Total %d entities (%d empty)\n", m_sortedList.Count(), m_emptyCount);
    }
}

static inline CBaseEntity* EntityInstanceByIndex(int nIndex) {
    int nChunk = nIndex >> 9;
    if (static_cast<uint32_t>(nChunk) > 63u)
        return nullptr;
    CEntityIdentity* pChunk = g_pGameEntitySystem->m_EntityList.m_pIdentityChunks[nChunk];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[nIndex & 0x1FFu];
    if (!pIdentity)
        return nullptr;
    return static_cast<CBaseEntity*>(pIdentity->m_pInstance);
}

// server.dll:0x403bb0, client.dll:0x2c6880 (515 B)
__declspec(dllexport) void CC_ReportSimThinkList(const CCommandContext& context, const CCommand& args) {
    uint32_t simthink[NUM_ENT_ENTRIES / 32];
    memset(simthink, 0, sizeof(simthink));
    int32_t minEnt, maxEnt;
    static_cast<ISimulationThinkManager*>(&g_SimThinkManager)->BuildThinkList(simthink, &minEnt, &maxEnt);

    CSortedEntityList list;
    for (int i = minEnt; i <= maxEnt; ++i) {
        if ((simthink[i >> 5] & (1u << (i & 31))) == 0)
            continue;
        CBaseEntity* pEntity = EntityInstanceByIndex(i);
        if (!pEntity)
            continue;
        CEntityIdentity* pId = IdentityFromHandle(GetEntityRefEHandle(pEntity));
        list.AddEntityToList(pId ? pId->m_pInstance : nullptr);
    }
    list.ReportEntityList();
}
