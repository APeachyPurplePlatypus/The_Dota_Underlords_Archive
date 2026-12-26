// src: RTTI CNavVolume (navlib); called by the volume area walks server.dll:0xbafa76 / 0xbafed9 and by
//      CNavVolumeAll::GetRandomArea (0xbb0379) on each candidate area.
// Recipe: engine area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "../../include/source2/navlib_volumes.h"

// server.dll:0xa55a60 (35 B)
// guess: name
bool CNavVolume::PassesFilter(const CNavArea* pArea) const
{
    return !m_bHasFilter || m_Filter.Passes(pArea);
}
