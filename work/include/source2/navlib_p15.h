#pragma once
// Standalone Source 2 server navlib multi-chunk area teardown and CNavVolumeVector cache reset declarations.
// src: RTTI (.?AVCNavMesh@@, .?AVCNavVolumeVector@@, .?AVCNavVolumeAll@@, .?AVCNavArea@@ in server.dll);
//      schema (work/schemas/server.dll.json CNavVolumeVector : CNavVolume, sizeof == 0xa0);
//      verified against server.dll:0xba7b90 (CNavMesh vtable slot 4 +0x20, 239 B, 5ch) and
//      server.dll:0xbb0410 (CNavVolumeVector/CNavVolumeAll vtable slot 2 +0x10, 256 B, 5ch).
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`, 0 `/fp:fast`;
//                   reads navlib_volumes.h, navlib_p13.h, tier1/utlvector.h read-only; 0 opaque filler).

#include <stddef.h>
#include <stdint.h>

#include "source2/navlib_volumes.h"
#include "source2/navlib_p13.h"
#include "source2/tier1/utlvector.h"

extern bool g_bSuppressNavAreaUpdateBlocked; // src: server.dll:0x125a161 (.data)

// ---- 1) CNavMeshAreaDestroy::DestroyArea (server.dll:0xba7b90, CNavMesh vtable slot 4 +0x20, 239 B, 5ch) ----

// src: server.dll:0xba7b90 (derives from navlib_p13.h CNavAreaMeshOps : CNavArea; deleting destructor at vtable slot 1 +0x08)
class CNavAreaDestroyOps : public CNavAreaMeshOps {
public:
    void Destroy(int nFlags) { (void)nFlags; delete this; } // dispatches virtual ~CNavPoly() at slot 1 (+0x08)
};
static_assert(offsetof(CNavAreaDestroyOps, m_nBlockFlags) == 0x78, "CNavAreaDestroyOps::m_nBlockFlags");
static_assert(offsetof(CNavAreaDestroyOps, m_nAreaState84) == 0x84, "CNavAreaDestroyOps::m_nAreaState84");
static_assert(sizeof(CNavAreaDestroyOps) == 0xf0, "CNavAreaDestroyOps size");

// src: server.dll:0xba7b90 (derives from navlib_p13.h CNavMeshAreaBatch : CNavMesh; 0 opaque filler)
class CNavMeshAreaDestroy : public CNavMeshAreaBatch {
public:
    void DestroyArea(CNavAreaDestroyOps* pArea); // src: server.dll:0xba7b90 (239 B, 5ch)

private:
    inline void FastRemoveAreaEntry(int nIdx) {
        m_areas.FastRemove(nIdx);
    }
};
static_assert(offsetof(CNavMeshAreaDestroy, m_areas) == 0x08, "CNavMeshAreaDestroy::m_areas");
static_assert(offsetof(CNavMeshAreaDestroy, m_pMeshListener) == 0x30, "CNavMeshAreaDestroy::m_pMeshListener");

// ---- 2) CNavVolumeVector::Rebuild (server.dll:0xbb0410, vtable slot 2 +0x10, 256 B, 5ch) ----

// src: schema (work/schemas/server.dll.json CNavVolumeVector : CNavVolume, sizeof == 0xa0:
//              m_pAreas@0x78, m_bHasBeenPreFiltered@0x80, m_FilteredAreas@0x88)
class CNavVolumeVector : public CNavVolume {
public:
    void Rebuild() override; // src: server.dll:0xbb0410 (vtable slot 2 +0x10, 256 B, 5ch)
    void PreFilter();        // src: server.dll:0xbb0510 (678 B, 4ch; caller 0xbb03c9); guess: name

    CUtlVector<CNavArea*>* m_pAreas;      // +0x78 (schema offset 120)
    bool m_bHasBeenPreFiltered;           // +0x80 (schema offset 128)
    CUtlVector<CNavArea*> m_FilteredAreas;// +0x88 (schema offset 136, span 24)
};
static_assert(offsetof(CNavVolumeVector, m_pAreas) == 120, "CNavVolumeVector::m_pAreas");
static_assert(offsetof(CNavVolumeVector, m_bHasBeenPreFiltered) == 128, "CNavVolumeVector::m_bHasBeenPreFiltered");
static_assert(offsetof(CNavVolumeVector, m_FilteredAreas) == 136, "CNavVolumeVector::m_FilteredAreas");
static_assert(sizeof(CNavVolumeVector) == 160, "CNavVolumeVector size");
