// src: public SDK tier1/utlvector.h instantiations called by DAC definition copy-assignment operators in host.dll:
//      0x1bafe0 CUtlVector<int32_t>::SetCountNonDestructively (223 B, 4 chunks),
//      0x1bc5c0 CUtlVector<const char*>::operator= (295 B, 6 chunks),
//      0x1e3600 CUtlVector<DACUnitDef::HypeBarColor_t>::InsertMultipleBefore (320 B, 6 chunks).
// Recipe: area=game (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include).

#include "source2/dac_definitions.h"

template void CUtlVector<int32_t>::SetCountNonDestructively(int count); // src: host.dll:0x1bafe0 (223 B, 4 chunks)
template CUtlVector<const char*>& CUtlVector<const char*>::operator=(const CUtlVector<const char*>& other); // src: host.dll:0x1bc5c0 (295 B, 6 chunks)
template int CUtlVector<DACUnitDef::HypeBarColor_t>::InsertMultipleBefore(int elem, int num); // src: host.dll:0x1e3600 (320 B, 6 chunks)
