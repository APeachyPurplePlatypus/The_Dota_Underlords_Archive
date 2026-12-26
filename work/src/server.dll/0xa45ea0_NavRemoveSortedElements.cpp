// src: disasm server.dll:0xa45ea0..0xa46014 (372 B, 3 chunks); called by navlib 0xa1a7a5 after sorting
//      two 64-bit element arrays to filter out matching entries in-place and shrink via SetCountNonDestructively.
// guess: function name (NavRemoveSortedElements).
#include <stdint.h>

#include "source2/tier1/utlvector.h"

// server.dll:0xa45ea0 (372 B, 3 chunks)
void NavRemoveSortedElements(CUtlVector<uint64_t>& vecTarget, int nRemoveCount, const uint64_t* pRemove) {
    int nWrite = 0;
    int nRead = 0;
    int nRemoveIdx = 0;

    while (nRemoveIdx < nRemoveCount && nRead < vecTarget.Count()) {
        if (pRemove[nRemoveIdx] > vecTarget[nRead]) {
            if (nWrite != nRead) {
                vecTarget[nWrite] = vecTarget[nRead];
            }
            ++nRead;
            ++nWrite;
        } else if (pRemove[nRemoveIdx] < vecTarget[nRead]) {
            ++nRemoveIdx;
        } else {
            ++nRead;
        }
    }

    if (nWrite != nRead) {
        while (nRead < vecTarget.Count()) {
            vecTarget[nWrite++] = vecTarget[nRead++];
        }
        vecTarget.SetCountNonDestructively(nWrite);
    }
}
