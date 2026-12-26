// src: host.dll:0x1bb0c0 (5ch); server.dll:0x1f0ff0 (5ch), 0x1f17e0 (5ch), 0x1f39b0 (5ch);
//      client.dll:0x8e930 (5ch), 0x2d74b0 (5ch), 0x835600 (5ch Purge)
// Reconstructed Source 2 Translation Unit: nested CUtlVector<T> destructor & Purge instantiations (35 exact-refs rows).
// Canonical recipe: area=tier1/game (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include "source2/tier1/tier1_utlvector_nested.h"

template CUtlVectorKV3<CUtlVectorKV3<DACSlotId>>::~CUtlVectorKV3();
template CUtlVectorKV3<DACKeyedIdListEntry>::~CUtlVectorKV3();
template CUtlVectorKV3<DACSetupActionEntry>::~CUtlVectorKV3();
