// src: called by client.dll:0x319da0 for the field descriptions of two data maps (steps of 0x68 bytes); member offsets of
//      typedescription_t (public Source SDK datamap.h)
#include "source2/predictioncopy.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* pszFirst, const char* pszSecond);

// client.dll:0xc22e30 (125 B)
bool operator!=(const typedescription_t& a, const typedescription_t& b) {
    if (a.m_pszFieldName && b.m_pszFieldName && V_stricmp_fast(a.m_pszFieldName, b.m_pszFieldName) != 0)
        return true;
    if (a.m_nRawOffset != b.m_nRawOffset)
        return true;
    if (a.m_nFieldSize != b.m_nFieldSize)
        return true;
    if (a.m_nOverrideCount != b.m_nOverrideCount)
        return true;
    if (a.m_nPackedOffset != b.m_nPackedOffset)
        return true;
    if (a.m_nFlags != b.m_nFlags)
        return true;
    if (a.m_flFieldTolerance != b.m_flFieldTolerance)
        return true;
    return false;
}
