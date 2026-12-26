// src: host.dll:0x1e42b0 (CResourceManifestPrerequisite::IsReady)
// Reconstructed Source 2 Translation Unit: CResourceManifestPrerequisite::IsReady.
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, flags=[]).

#include "../../include/source2/host_resource_manifest.h"

int CResourceManifestPrerequisite::IsReady() { // src: host.dll:0x1e42b0 (108B)
    int nCount = m_vecManifests.Count();
    for (int i = 0; i < nCount; ++i) {
        void* hManifest = m_vecManifests[i];
        if (!g_pResourceSystemManifest->IsResourceManifestLoaded(hManifest)) {
            return 0;
        }
    }
    return 1;
}
