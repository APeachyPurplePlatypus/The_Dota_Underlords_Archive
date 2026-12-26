// src: str "CDACClientSimulation: Manifest %s has finished loading %d/%d manifest requests\n" (client.dll:0xe38080);
//      guess - lambda/functor body inside CDACClientSimulation::OnManifestLoadCompleted.
#include "source2/dac_client_simulation.h"

struct CDACManifestLoadHandler {
    const HGameResourceManifest& m_hManifest;

    bool operator()(DACManifestSet_t* pManifestSet, const char* pszManifestName, bool* pbAllReady) const;
};

// client.dll:0x6701f0
bool CDACManifestLoadHandler::operator()(DACManifestSet_t* pManifestSet, const char* pszManifestName, bool* pbAllReady) const {
    if (!pManifestSet->m_vecManifests.HasElement(m_hManifest)) {
        return false;
    }

    if (pManifestSet->m_vecLoadingManifests.HasElement(m_hManifest)) {
        return false;
    }

    pManifestSet->m_vecLoadingManifests.AddToTail(m_hManifest);

    if (pManifestSet->m_vecLoadingManifests.Count() == pManifestSet->m_vecManifests.Count()) {
        if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, static_cast<LoggingSeverity_t>(1))) {
            LoggingSystem_Log(LOG_GENERAL, static_cast<LoggingSeverity_t>(1),
                "CDACClientSimulation: Manifest %s has finished loading %d/%d manifest requests\n",
                pszManifestName,
                pManifestSet->m_vecLoadingManifests.Count(),
                pManifestSet->m_vecManifests.Count());
        }
        *pbAllReady = true;
    }

    return true;
}
