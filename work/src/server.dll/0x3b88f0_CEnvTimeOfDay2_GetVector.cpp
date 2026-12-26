// src: str "GetVector" (script binding, server.dll:0x3bc7b0); schema CTimeOfDayDynamicKeys::m_VectorIDs,
//      CTimeOfDayDynamicValues::m_Vectors
#include "source2/server_env_time_of_day2.h"

// server.dll:0x3b88f0
Vector CEnvTimeOfDay2::GetVector(CUtlStringToken tok, const Vector& vDefault) {
    int nIndex = m_DynamicKeys.FindVector(tok);
    const Vector& vValue = nIndex != -1 ? m_DynamicValues[0].m_Vectors[nIndex] : vDefault;
    return vValue;
}
