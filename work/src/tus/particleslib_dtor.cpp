// src: RTTI (.?AVCParticleMgr@@ in client.dll, vtable 0xcdee78)
// Reconstructed Source 2 client particleslib destructor TU:
//   - CParticleMgr::~CParticleMgr                     (client.dll:0xbc7380, 279 B)
//   - CParticleMgr::`scalar deleting destructor'      (client.dll:0xbc74f0, 322 B)
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`).

#include "source2/particleslib.h"

CParticleMgr::~CParticleMgr() {
    ReleaseResources();
}
