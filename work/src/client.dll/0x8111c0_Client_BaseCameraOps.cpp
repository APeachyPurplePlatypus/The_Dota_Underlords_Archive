// src: RTTI (.?AVCBaseCamera@@, .?AVCFreeCamera@@, .?AVCDACTrack2Camera@@ in client.dll:0x8111c0)
//      imp (tier0.dll!g_pMemAlloc)
//      disasm client.dll:0x8111c0 (1 root / 7 .pdata rows, 161 B, exact-refs)
//      reads tier1/utlvector.h 100% read-only.
// Canonical recipe: MSVC 14.29.30037 --profile valve (/Iwork/include, 0 /d2*).

#include "source2/client_base_camera_ops.h"

// client.dll:0x8111c0 (161 B, 7 .pdata rows, exact-refs)
void CBaseCamera::Deactivate() {
    m_bActive = false;
    if (!m_bOwnsChildren) {
        return;
    }
    int32_t nCount = m_vecChildren.m_Size;
    ICameraChild** pElements = m_vecChildren.m_Memory.m_pMemory;
    int32_t nGrowSize = m_vecChildren.m_Memory.m_nGrowSize;
    m_vecChildren.m_Memory.m_pMemory = nullptr;
    m_vecChildren.m_Memory.m_nAllocationCount = 0;
    m_vecChildren.m_Memory.m_nGrowSize = 0;
    m_vecChildren.m_Size = 0;

    if (nCount > 0) {
        ICameraChild** pCur = pElements;
        uint64_t nRemaining = static_cast<uint32_t>(nCount);
        do {
            if (*pCur) {
                (*pCur)->Release();
            }
            ++pCur;
            --nRemaining;
        } while (nRemaining != 0);
    }
    if ((static_cast<uint32_t>(nGrowSize) & 0xc0000000u) == 0 && pElements) {
        g_pMemAlloc->Free(pElements);
    }
}
