// src: host.dll:0x1e4630..0x1e4724 (CResourceManifestPrerequisite::~CResourceManifestPrerequisite, 244B x3, 7 chunks);
//      3-DLL shared across host.dll (0x1e4630), server.dll (0x421830), client.dll (0x2f6e40);
//      RTTI (.?AVCResourceManifestPrerequisite@@, base .?AVIPrerequisite@@).
// Reconstructed Source 2 Translation Unit: CResourceManifestPrerequisite destructor.
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, flags=[]).

#include "../../include/source2/host_resource_manifest.h"

CResourceManifestPrerequisite::~CResourceManifestPrerequisite() { // src: host.dll:0x1e4630 (244B x3, 7 chunks)
    int nCount = m_vecManifests.Count();
    for (int i = 0; i < nCount; ++i) {
        g_pResourceSystemManifest->DestroyResourceManifest(m_vecManifests[i]);
    }
}
