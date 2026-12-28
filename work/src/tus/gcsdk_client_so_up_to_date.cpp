// src: caller server.dll:0xb488bd, followed by str "CGCSOCacheSubscriptionCheck(owner=%s) -- need refresh\n"
#include "source2/gcsdk_client_so_partial.h"

using namespace GCSDK;

// server.dll:0xb497a0 / client.dll:0xa91b90 (479 B); guess: name
bool CGCClient::BIsSOCacheUpToDate(CGCClientSharedObjectCache* pCache, const PartialSOCache_t& partial) {
    if (!pCache || !pCache->m_bSubscribed) {
        return false;
    }
    int iVersion = m_mapSOVersions.FindKey(pCache->GetOwner());
    if (iVersion == m_mapSOVersions.InvalidIndex()) {
        return false;
    }
    const SOVersion_t* pVersion = m_mapSOVersions[iVersion];
    FOR_EACH_MAP(partial.m_mapUpToDate, i) {
        const uint32_t unServiceID = partial.m_mapUpToDate.Key(i);
        const uint64_t ulVersion = partial.m_mapUpToDate[i];
        bool bSameVersion = false;
        for (int iService = 0; iService < pVersion->m_vecServices.Count(); iService++) {
            if (unServiceID == pVersion->m_vecServices[iService].m_unServiceID) {
                bSameVersion = ulVersion == pVersion->m_vecServices[iService].m_ulVersion;
                break;
            }
        }
        if (!bSameVersion) {
            return false;
        }
    }
    return true;
}
