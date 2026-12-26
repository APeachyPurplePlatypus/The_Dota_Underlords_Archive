// src: RTTI (.?AVCNavVolume@@ in server.dll);
//      reads frozen navlib_volumes.h read-only.
// Reconstructed Source 2 server CNavVolume leaf method (1 RVA / 25 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, /Iwork/include, 0 /d2*).

#include "source2/server_nav_volume_leaf.h"

using namespace ServerNavLeafDetail;

// server.dll:0x44d1f0 (25 B) - CNavVolume::CleanupVolume
void CNavVolumeLeafOps::CleanupVolume() {
    NavVolumePreCleanup(this);
    NavVolumeCleanupGlobal(g_pNavVolumeCleanupTarget);
}
