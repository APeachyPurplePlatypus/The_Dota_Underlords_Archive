#pragma once
// src: RTTI (.?AVCNavVolume@@ in server.dll);
//      reads frozen navlib_volumes.h read-only.
// Standalone Source 2 server nav volume leaf operations header.

#include <stddef.h>
#include <stdint.h>

#include "source2/navlib_volumes.h"

namespace ServerNavLeafDetail {

extern void* g_pNavVolumeCleanupTarget;      // src: server.dll:0x1135c80

void NavVolumePreCleanup(CNavVolume* pSelf); // src: server.dll:0x095180
void NavVolumeCleanupGlobal(void* pTarget);  // src: server.dll:0xbd9e10

} // namespace ServerNavLeafDetail

class CNavVolumeLeafOps : public CNavVolume {
public:
    void CleanupVolume(); // server.dll:0x44d1f0 (25 B)
};
static_assert(sizeof(CNavVolumeLeafOps) == sizeof(CNavVolume), "CNavVolumeLeafOps size");
