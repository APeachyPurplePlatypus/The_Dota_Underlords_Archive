#pragma once
// src: server.dll:0xbe9ed0 / client twin CCoJob::GetName (93 B, recorded from work/src/tus/tier1_rr2_p19.cpp).
// The body belongs to tier1/cojob.cpp: only that unit expands it, the job manager calls it out of line
// (server.dll:0xbf05c3). Include this file only from the units that make up cojob.cpp.
#include "cojob.h"

inline const char* CCoJob::GetName() const
{
    if (m_pchJobName && m_pchJobName[0] != '\0')
        return m_pchJobName;
    if (m_pJobType)
        return m_pJobType->m_pchName;
    return StripTypeNamePrefix(typeid(*this).raw_name());
}
