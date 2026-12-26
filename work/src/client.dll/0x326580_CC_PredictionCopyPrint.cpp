// src: str "cl_predictioncopy_print:  no such entity %d\n"; public Source SDK game/shared/predictioncopy.cpp
#include "source2/predictioncopy.h"
#include "source2/client_command_args.h"
#include "source2/client_entity_index_lookup.h"
#include "source2/client_prediction_field_table.h"

extern "C" __declspec(dllimport) int V_atoi(const char* pszString);
extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);

extern CGameEntitySystem* g_pGameEntitySystem; // src: client.dll:0x111b040
extern int LOG_PREDICTION_CHANNEL; // src: client.dll:0x115d60c; guess: name

// src: public Source SDK util.h UTIL_EntityByIndex
inline C_BaseEntity* UTIL_EntityByIndex(CEntityIndex nIndex) {
    return reinterpret_cast<C_BaseEntity*>(EntityInUseByIndex(&g_pGameEntitySystem->m_EntityList, nIndex));
}

// client.dll:0x326580
void CC_PredictionCopyPrint(const CCommandContext& context, const CCommand& args) {
    if (args.ArgC() <= 1) {
        if (LoggingSystem_IsChannelEnabled(LOG_PREDICTION_CHANNEL, LS_WARNING))
            LoggingSystem_Log(LOG_PREDICTION_CHANNEL, LS_WARNING, "Usage:  %s <entindex>", args[0]);
        return;
    }

    CEntityIndex entindex(V_atoi(args[1]));

    C_BaseEntity* pEntity = UTIL_EntityByIndex(entindex);
    if (!pEntity) {
        if (LoggingSystem_IsChannelEnabled(LOG_PREDICTION_CHANNEL, LS_WARNING))
            LoggingSystem_Log(LOG_PREDICTION_CHANNEL, LS_WARNING, "cl_predictioncopy_print:  no such entity %d\n", entindex.Get());
        return;
    }

    datamap_t* dmap = pEntity->GetPredDescMap();
    if (!dmap)
        return;

    PrepareDataMap(dmap);

    PrintDataMapFields(dmap);
}
