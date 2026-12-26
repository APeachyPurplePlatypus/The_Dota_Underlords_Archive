// src: server.dll:0x1f3770 (3ch), client.dll:0x3171c0 (3ch), host.dll:0x1ecaa0 (3ch)
// Reconstructed Source 2 Translation Unit: nested CUtlVector<T>::RemoveAll() & AddToTail() instantiations.
// Canonical recipe: area=tier1/game (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include "source2/tier1/tier1_utlvector_nested.h"

template void CUtlVectorKV3<DACKeyedIdListEntry>::RemoveAll();
template void CUtlVectorKV3<DACSetupActionEntry>::RemoveAll();
template int CUtlVectorKV3<CPredictionDiffEntry>::AddToTail(const CPredictionDiffEntry&);
