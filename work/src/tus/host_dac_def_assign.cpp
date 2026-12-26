// src: RTTI .?AUDAC_ModifierData_t@@, .?AUDAC_SynergyData_t@@, .?AUDAC_WaveData_t@@, .?AUDACUnitDef@@
//      (host.dll:0x1d9e70, 0x1da6b0, 0x1daa10, 0x1dab70; 5,318 B, 18 chunks)
// Canonical Source 2 DAC definition copy-assignment operators (/GL LTCG TU).
// Recipe: area=game (14.29.30148, --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include).

#include "source2/dac_modifier_data.h"
#include "source2/dac_definitions.h"

// Out-of-line CUtlVector member instantiations emitted in host.dll (0x1bafe0, 0x1bc5c0, 0x1bd6d0, 0x1db500, 0x1db620, 0x1e3600, 0x1e3740)
extern template void CUtlVector<int32_t>::SetCountNonDestructively(int count);
extern template void CUtlVector<float>::SetCountNonDestructively(int count);
extern template int CUtlVector<CUtlString>::InsertMultipleBefore(int elem, int num);
extern template CUtlVector<const char*>& CUtlVector<const char*>::operator=(const CUtlVector<const char*>& other);
extern template CUtlVector<bool>& CUtlVector<bool>::operator=(const CUtlVector<bool>& other);
extern template CUtlVector<uint32_t>& CUtlVector<uint32_t>::operator=(const CUtlVector<uint32_t>& other);
extern template int CUtlVector<DACUnitDef::HypeBarColor_t>::InsertMultipleBefore(int elem, int num);
extern template int CUtlVector<DAC_WaveUnit_t>::InsertMultipleBefore(int elem, int num);

DAC_ModifierData_t& DAC_ModifierData_t::operator=(const DAC_ModifierData_t& other) = default; // src: host.dll:0x1d9e70 (1668 B, 4 chunks)
DAC_SynergyData_t& DAC_SynergyData_t::operator=(const DAC_SynergyData_t& other) = default;   // src: host.dll:0x1da6b0 (863 B, 2 chunks)
DAC_WaveData_t& DAC_WaveData_t::operator=(const DAC_WaveData_t& other) = default;            // src: host.dll:0x1daa10 (345 B, 7 chunks)
DACUnitDef& DACUnitDef::operator=(const DACUnitDef& other) = default;                        // src: host.dll:0x1dab70 (2442 B, 5 chunks)
