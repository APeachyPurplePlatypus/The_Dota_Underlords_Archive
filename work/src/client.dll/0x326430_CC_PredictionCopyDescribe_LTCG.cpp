// src: str "cl_predictioncopy_describe", "Describe datamap_t for entindex" (command registration, client.dll:0x2e200),
//      "Usage:  %s <entindex>", "cl_predictioncopy_describe:  no such entity %d\n"; public Source SDK game/shared/predictioncopy.cpp
// Link-time group (/GL): 0x326430 is the only caller of 0x31a1a0, which is the only caller of 0x319f50 (each also calls itself);
// the constant packing argument (0) is propagated into both.
#include "source2/predictioncopy.h"
#include "source2/client_command_args.h"
#include "source2/client_entity_index_lookup.h"
#include "source2/tier1/fmtstr.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

extern "C" __declspec(dllimport) int V_atoi(const char* pszString);
extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);

extern CGameEntitySystem* g_pGameEntitySystem; // src: client.dll:0x111b040
extern int LOG_PREDICTION_CHANNEL; // src: client.dll:0x115d60c; guess: name

// public Source SDK datamap.h; names in the tables at client.dll:0xda8d30 and 0xda8d70
enum { TD_OFFSET_NORMAL = 0, TD_OFFSET_PACKED, TD_OFFSET_COUNT };
enum { FIELD_EMBEDDED = 10, FTYPEDESC_PRIVATE = 0x0200 };

struct ValueName_t { // guess: name
    const char* m_pszName;
    int m_nValue;
};

// Both tables end with a null name and -1. guess: names
extern const ValueName_t g_CopyTypeNames[]; // src: client.dll:0xda8d30 "PC_NON_NETWORKED_ONLY" 0, "PC_NETWORKED_ONLY" 1, "Everything" 2
extern const ValueName_t g_OffsetNames[];   // src: client.dll:0xda8d70 "TD_OFFSET_NORMAL" 0, "TD_OFFSET_PACKED" 1

inline const char* ValueName(const ValueName_t* pNames, int nValue) {
    for (; pNames->m_pszName; ++pNames) {
        if (pNames->m_nValue == nValue)
            return pNames->m_pszName;
    }
    return "__UNKNOWN__";
}

// client.dll:0x319f50 (578 B); guess: name
void DescribeCopyRuns(datamap_t* pMap, int nCopyType, int nPacking) {
    const CUtlVector<datarun_t>& runs = pMap->m_pOptimizedDataMap->m_Info[nCopyType].m_CopyRuns;
    const CUtlVector<typedescription_t>& list = pMap->m_pOptimizedDataMap->m_Info[nCopyType].m_Flat.m_Flattened;
    Msg("   Runs for copy type: %s, packing: %s\n", ValueName(g_CopyTypeNames, nCopyType), ValueName(g_OffsetNames, nPacking));

    for (int i = 0; i < runs.Count(); ++i) {
        const datarun_t& run = runs[i];
        CUtlString fields;
        for (int j = run.m_nStartFlatField; j <= run.m_nEndFlatField; ++j) {
            const typedescription_t& field = list[j];
            fields += CFmtStr("%s(%d)", field.m_pszFieldName, field.m_nFieldSizeInBytes);
            fields += ", ";
        }
        fields.TrimRight(", ");
        Msg("     %5d:  %5d -> %5d (%5d bytes): %s\n", i, run.m_nStartOffset[nPacking], run.m_nStartOffset[nPacking] + run.m_nLength,
            run.m_nLength, fields.String());
    }

    for (int i = 0; i < pMap->m_pOptimizedDataMap->m_CustomFields.Count(); ++i) {
        const optimized_field_t& field = pMap->m_pOptimizedDataMap->m_CustomFields[i];
        if (!(field.m_nFlags & FTYPEDESC_PRIVATE) && field.m_pSubMap)
            DescribeCopyRuns(field.m_pSubMap, nCopyType, nPacking);
    }
}

// client.dll:0x31a1a0 (600 B); guess: name. The recursive call passes 1 as the last argument
// (0x31a3be); the body does not read it. guess: its name and the 0 of the first call, which the shipped caller does not set.
void DescribeFlattenedList(datamap_t* pMap, int nCopyType, int nPacking, int nLevel) {
    Msg("%s for copy type: %s, packing: %s\n", pMap->dataClassName, ValueName(g_CopyTypeNames, nCopyType), ValueName(g_OffsetNames, nPacking));

    const datamapinfo_t& info = pMap->m_pOptimizedDataMap->m_Info[nCopyType];
    int nEnd = 0;
    int nStart = 0;
    int nRuns = 0;
    int nBytes = 0;
    for (int i = 0; i < info.m_Flat.m_Flattened.Count(); ++i) {
        const typedescription_t& field = info.m_Flat.m_Flattened[i];
        int nOffset = field.m_nOffsets[nPacking];
        if (i == 0) {
            nEnd = nOffset;
            nStart = nOffset;
        }
        if (field.m_FieldType != FIELD_EMBEDDED) {
            if (nEnd != nOffset) {
                Msg("    gap of %d bytes [last run %d bytes]\n", nOffset - nEnd, nEnd - nStart);
                ++nRuns;
                nBytes += nEnd - nStart;
                nStart = nOffset;
            }
            nEnd = field.m_nOffsets[nPacking] + field.m_nFieldSizeInBytes;
        }
        Msg("  %d:  %s [flat %d] [sort %d] %d bytes\n", i, field.m_pszFieldName, field.m_nOffsets[TD_OFFSET_NORMAL], field.m_nOffsets[nPacking], field.m_nFieldSizeInBytes);
    }
    if (nEnd != nStart) {
        Msg("    last run %d bytes\n", nEnd - nStart);
        ++nRuns;
        nBytes += nEnd - nStart;
    }
    if (nRuns > 0)
        Msg("%d runs, %d bytes in runs, %f avg bytes per run\n", nRuns, nBytes, static_cast<float>(nBytes) / static_cast<float>(nRuns));

    for (int i = 0; i < pMap->m_pOptimizedDataMap->m_CustomFields.Count(); ++i) {
        const optimized_field_t& field = pMap->m_pOptimizedDataMap->m_CustomFields[i];
        if (!(field.m_nFlags & FTYPEDESC_PRIVATE) && field.m_pSubMap)
            DescribeFlattenedList(field.m_pSubMap, nCopyType, nPacking, 1);
    }

    DescribeCopyRuns(pMap, nCopyType, nPacking);
}

// src: public Source SDK util.h UTIL_EntityByIndex
inline C_BaseEntity* UTIL_EntityByIndex(CEntityIndex nIndex) {
    return reinterpret_cast<C_BaseEntity*>(EntityInUseByIndex(&g_pGameEntitySystem->m_EntityList, nIndex));
}

// client.dll:0x326430
void CC_PredictionCopyDescribe(const CCommandContext& context, const CCommand& args) {
    if (args.ArgC() <= 1) {
        if (LoggingSystem_IsChannelEnabled(LOG_PREDICTION_CHANNEL, LS_WARNING))
            LoggingSystem_Log(LOG_PREDICTION_CHANNEL, LS_WARNING, "Usage:  %s <entindex>", args[0]);
        return;
    }

    CEntityIndex entindex(V_atoi(args[1]));

    C_BaseEntity* pEntity = UTIL_EntityByIndex(entindex);
    if (!pEntity) {
        if (LoggingSystem_IsChannelEnabled(LOG_PREDICTION_CHANNEL, LS_WARNING))
            LoggingSystem_Log(LOG_PREDICTION_CHANNEL, LS_WARNING, "cl_predictioncopy_describe:  no such entity %d\n", entindex.Get());
        return;
    }

    datamap_t* dmap = pEntity->GetPredDescMap();
    if (!dmap)
        return;

    PrepareDataMap(dmap);
    for (int i = 0; i < PC_COPYTYPE_COUNT; ++i)
        DescribeFlattenedList(dmap, i, TD_OFFSET_NORMAL, 0);
}
