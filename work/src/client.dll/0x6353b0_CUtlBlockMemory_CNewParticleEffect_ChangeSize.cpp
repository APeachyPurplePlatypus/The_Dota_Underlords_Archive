// src: str "CUtlBlockMemory<class CUtlReference<class CNewParticleEffect>,int>::ChangeSize" (client.dll:0x6353b0, 417 B, 3ch),
//      str "CUtlBlockMemory overflow!\n", utlblockmemory.h;
//      client.dll:0x62160c (`mov [r9+0x18], r9`) & 0x6353b0 (`shl r14, 5`) prove sizeof(CUtlReference<CNewParticleEffect>) == 0x20.
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include /Iwork/include/source2`).
#include "source2/tier1/utlobjectreference.h"
#include "include/utlblockmemory.h"

class CNewParticleEffect;

template <>
class CUtlReference<CNewParticleEffect> {
public:
    CUtlReference* m_pNext;       // +0x00
    CUtlReference* m_pPrev;       // +0x08
    CNewParticleEffect* m_pObject; // +0x10
    CUtlReference* m_pSelf;       // +0x18 src: client.dll:0x62160c (`mov [r9+0x18], r9`)
};
static_assert(sizeof(CUtlReference<CNewParticleEffect>) == 0x20, "CUtlReference<CNewParticleEffect> size");

template void CUtlBlockMemory<CUtlReference<CNewParticleEffect>, int>::ChangeSize(int);
