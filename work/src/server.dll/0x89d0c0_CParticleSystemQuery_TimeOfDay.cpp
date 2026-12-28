// src: RTTI .?AVCParticleSystemQuery@@ (server.dll vtable 0xf4f0a0, slot 39); schema CEnvTimeOfDay2 m_DynamicKeys, m_DynamicValues;
//      twin of client.dll:0x86c0c0. The server reads the networked values themselves, the client its blended copy.
#include "source2/server_env_time_of_day2.h"
#include "source2/client_particlequery.h"

inline int FindTimeOfDayKey(const CUtlStringToken (&ids)[TIME_OF_DAY_DYNAMIC_PARAMS], int32_t nKey) { // guess: name
    for (int i = 0; i < TIME_OF_DAY_DYNAMIC_PARAMS; ++i) {
        if (nKey == static_cast<int32_t>(ids[i].m_nHashCode)) {
            return i;
        }
    }
    return -1;
}

// server.dll:0x89d0c0 (200 B)
CPsqPodVec3 CParticleSystemQuery::GetTimeOfDayValue(int32_t nKey, const CPsqPodVec3& vecDefault) {
    const CEnvTimeOfDay2* pTimeOfDay = g_pActiveEnvTimeOfDay2;
    if (pTimeOfDay) {
        const CTimeOfDayDynamicValues& values = pTimeOfDay->m_DynamicValues[0];
        int nVector = FindTimeOfDayKey(pTimeOfDay->m_DynamicKeys.m_VectorIDs.m_Value, nKey);
        if (nVector != -1) {
            return *reinterpret_cast<const CPsqPodVec3*>(&values.m_Vectors[nVector]); // the query interface's own plain Vector
        }
        int nFloat = FindTimeOfDayKey(pTimeOfDay->m_DynamicKeys.m_FloatIDs.m_Value, nKey);
        if (nFloat != -1) {
            float flValue = values.m_Floats[nFloat];
            return {flValue, flValue, flValue};
        }
    }
    return vecDefault;
}
