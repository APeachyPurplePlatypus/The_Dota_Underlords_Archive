// src: RTTI (.?AVCBaseFilter@@, .?AVCFilterMultiple@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_filter_multiple.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CFilterMultiple methods (2 RVAs / 599 B):
//   PassesFilterImpl (0x837e50, 323 B), PassesDamageFilterImpl (0x837fa0, 276 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_filter_multiple.h"

namespace {
inline CEntityIdentity* Filter_GetIdentity(uint32_t nIdx) {
    uint32_t nChunk = nIdx >> 9;
    if (nChunk >= 64u) {
        return nullptr;
    }
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[nChunk];
    if (!pChunk) {
        return nullptr;
    }
    return &pChunk[nIdx & 0x1FFu];
}

inline CBaseEntity* Filter_ResolveHandle(CBaseHandle h) {
    uint32_t nHandle = h.m_Index;
    if (nHandle > 0xFFFFFFFDu) {
        return nullptr;
    }
    uint32_t nEntry = nHandle & CBaseHandle::ENT_ENTRY_MASK;
    CEntityIdentity* pId = Filter_GetIdentity(nEntry);
    if (pId && pId->m_EHandle == nHandle) {
        return pId->m_pInstance;
    }
    return nullptr;
}
} // namespace

// server.dll:0x837e50 (323 B)
bool CFilterMultiple::PassesFilterImpl(CBaseEntity* pCaller, CBaseEntity* pEntity) {
    if (m_nFilterType == 0) {
        for (int32_t i = 0; i < 10; ++i) {
            CBaseFilter* pFilter = static_cast<CBaseFilter*>(Filter_ResolveHandle(m_hFilter[i]));
            if (pFilter) {
                bool bPass = pFilter->PassesFilterImpl(pCaller, pEntity);
                if (pFilter->m_bNegated) {
                    bPass = !bPass;
                }
                if (!bPass) {
                    return false;
                }
            }
        }
        return true;
    }
    for (int32_t i = 0; i < 10; ++i) {
        CBaseFilter* pFilter = static_cast<CBaseFilter*>(Filter_ResolveHandle(m_hFilter[i]));
        if (pFilter) {
            bool bPass = pFilter->PassesFilterImpl(pCaller, pEntity);
            if (pFilter->m_bNegated) {
                bPass = !bPass;
            }
            if (bPass) {
                return true;
            }
        }
    }
    return false;
}

// server.dll:0x837fa0 (276 B)
bool CFilterMultiple::PassesDamageFilterImpl(const CTakeDamageInfo& info) {
    if (m_nFilterType == 0) {
        for (int32_t i = 0; i < 10; ++i) {
            CBaseEntity* pFilter = Filter_ResolveHandle(m_hFilter[i]);
            if (pFilter) {
                if (!pFilter->PassesDamageFilter(info)) {
                    return false;
                }
            }
        }
        return true;
    }
    for (int32_t i = 0; i < 10; ++i) {
        CBaseEntity* pFilter = Filter_ResolveHandle(m_hFilter[i]);
        if (pFilter) {
            if (pFilter->PassesDamageFilter(info)) {
                return true;
            }
        }
    }
    return false;
}
