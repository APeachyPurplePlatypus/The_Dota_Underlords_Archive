// src: disasm server.dll:0xa47ab0..0xa47c49 (409 B, 3 chunks);
//      filters elements present in a sorted uint64_t vector out of a target sorted uint64_t vector in-place.
// guess: function name (NavRemoveSortedU64; sibling of 0xa45ea0_NavRemoveSortedElements.cpp).
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#include <stdint.h>

#include "source2/tier1/utlvector.h"

// server.dll:0xa47ab0 (409 B, 3 chunks)
void NavRemoveSortedU64(const CUtlVector<uint64_t>& vecRemove, CUtlVector<uint64_t>& vecTarget) {
    int nRemoveIdx = 0;
    int nWrite = 0;
    int nRead = 0;
    int nRemoveCount = vecRemove.Count();
    int nTargetCount = vecTarget.Count();

    while (nRemoveIdx < nRemoveCount && nRead < nTargetCount) {
        if ((nRemoveIdx < nRemoveCount - 1 && vecRemove[nRemoveIdx] >= vecRemove[nRemoveIdx + 1]) ||
            vecRemove[nRemoveIdx] < vecTarget[nRead]) {
            ++nRemoveIdx;
        } else if (vecRemove[nRemoveIdx] > vecTarget[nRead]) {
            if (nWrite != nRead) {
                vecTarget[nWrite] = vecTarget[nRead];
            }
            ++nWrite;
            ++nRead;
        } else {
            ++nRead;
        }
    }

    while (nRead < nTargetCount) {
        vecTarget[nWrite++] = vecTarget[nRead++];
    }

    vecTarget.SetCountNonDestructively(nWrite);
}
