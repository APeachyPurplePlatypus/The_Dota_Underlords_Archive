// The names and values of the time-of-day parameters
// src: client.dll:0x27b140 (287 B), str "float%d", "vector%d"; client.dll:0x27b290 (719 B),
//      str "CTimeOfDayDynamicKeyVaules: %s is not a valid slot name or is the wrong type.\n"
#include "source2/client_entities.h"
#include "source2/interfaces/istringtokensystem.h"
#include "source2/time_of_day_dynamic.h"
#include "source2/vscript/script_scope.h"

extern int g_nLogChannelGameRules; // src: client.dll:0x115ac8c (as in client_game_rules.h)
template <int N> void FormatToBuffer(char* pDest, const char* pFormat, ...); // src: client.dll:0x281a20 (N = 16)
bool VariantToFloat(const CVariant* pValue, float* pflResult);               // src: client.dll:0x280720 guess: name
bool VariantToVector(const CVariant* pValue, Vector* pvecResult);            // src: client.dll:0x2802f0 guess: name

void CTimeOfDayDynamicKeys::Reset() {
    for (int i = 0; i < TIME_OF_DAY_DYNAMIC_PARAMS; i++) {
        char szName[16];
        FormatToBuffer<16>(szName, "float%d", i);
        m_FloatIDs.Set(i, StringTokenOrZero(szName));
    }
    for (int i = 0; i < TIME_OF_DAY_DYNAMIC_PARAMS; i++) {
        char szName[16];
        FormatToBuffer<16>(szName, "vector%d", i);
        m_VectorIDs.Set(i, StringTokenOrZero(szName));
    }
}

void CTimeOfDayDynamicValues::LoadFromScript(HSCRIPT hTable, IScriptVM* pVM, const CTimeOfDayDynamicKeys& keys) {
    CVariant key;
    CVariant value;
    int nEntries = pVM->GetNumElements(hTable);
    int nIterator = pVM->GetKeyValue(hTable, 0, &key, &value);
    for (int i = 0; i < nEntries; i++) {
        CUtlStringToken name = StringTokenOrZero(key.ToString());
        int nSlot;
        if ((value.m_type == FIELD_FLOAT32 || value.m_type == FIELD_FLOAT64) && (nSlot = keys.FindFloat(name)) != -1) {
            VariantToFloat(&value, &m_Floats[nSlot]);
        } else if (value.m_type == FIELD_VECTOR && (nSlot = keys.FindVector(name)) != -1) {
            VariantToVector(&value, &m_Vectors[nSlot]);
        } else {
            if (LoggingSystem_IsChannelEnabled(g_nLogChannelGameRules, static_cast<LoggingSeverity_t>(2)))
                LoggingSystem_Log(g_nLogChannelGameRules, static_cast<LoggingSeverity_t>(2),
                                  "CTimeOfDayDynamicKeyVaules: %s is not a valid slot name or is the wrong type.\n", key.ToString());
        }
        pVM->ReleaseValue(key);
        pVM->ReleaseValue(value);
        nIterator = pVM->GetKeyValue(hTable, nIterator, &key, &value);
    }
}
