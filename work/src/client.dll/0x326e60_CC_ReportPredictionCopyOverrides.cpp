// src: console command "cl_report_predcopy_overrides", "Report prediction copy overrides" (registered by client.dll:0x2e2a0);
//      str "Overrides\n", "%s has %d variants\n", "%s has no variants\n"
#include "source2/predictioncopy.h"
#include "source2/client_command_args.h"
#include "source2/tier1/utlmap.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsgFormat, ...);
extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);

extern int LOG_PREDICTION_CHANNEL; // src: client.dll:0x115d60c; guess: name

// guess: name. The data maps with prediction overrides by class name; the maps of one class form a list through m_pExtra
// (client.dll:0x31b7b5 links them).
extern CUtlMap<const char*, datamap_t*, int> g_PredictionCopyOverrides; // src: client.dll:0x1151860

// client.dll:0x326e60 (390 B)
void CC_ReportPredictionCopyOverrides(const CCommandContext& context, const CCommand& args) {
    if (LoggingSystem_IsChannelEnabled(LOG_PREDICTION_CHANNEL, LS_WARNING))
        LoggingSystem_Log(LOG_PREDICTION_CHANNEL, LS_WARNING, "Overrides\n");

    FOR_EACH_MAP(g_PredictionCopyOverrides, i) {
        datamap_t* pFirst = g_PredictionCopyOverrides[i];
        int nVariants = 0;
        for (datamap_t* pMap = pFirst; pMap; pMap = static_cast<datamap_t*>(pMap->m_pExtra))
            ++nVariants;
        if (nVariants > 1)
            Msg("%s has %d variants\n", pFirst->dataClassName, nVariants);
        else
            Msg("%s has no variants\n", pFirst->dataClassName);
    }
}
