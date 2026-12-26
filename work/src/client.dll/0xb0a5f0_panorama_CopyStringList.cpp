// src: client.dll:0xb0a5f0, beside the CLabel functions (vtable 0xcc0520). guess: the names. Written by opus56d; it matches
//      unchanged since CUtlMemory::EnsureCapacity uses CanGrow().
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

void* operator new(size_t nSize); // src: client.dll:0x8d90d0

namespace panorama {

// client.dll:0xb0a5f0
void CopyStringList(const CUtlVector<CUtlString>* pFrom, CUtlVector<CUtlString>*& pTo) {
    pTo = nullptr;
    if (!pFrom)
        return;

    pTo = new CUtlVector<CUtlString>;
    const CUtlVector<CUtlString>& vecFrom = *pFrom;
    pTo->EnsureCapacity(vecFrom.Count());
    for (int i = 0; i < vecFrom.Count(); ++i) {
        int iNew = pTo->AddToTail();
        pTo->Element(iNew).Set(vecFrom[i].Get());
    }
}

} // namespace panorama
