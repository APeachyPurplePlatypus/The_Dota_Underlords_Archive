// src: public SDK tier1/utlvector.h CUtlVector<T>::InsertMultipleBefore(int, int) instantiations proven in host.dll:
//      host.dll:0x1e3890 (321 B, 6 chunks): CUtlVector<DACStreetfightRound> (caller 0x1d39a4, streetfights.vdacdefs "rounds"),
//      host.dll:0x1e3be0 (326 B, 6 chunks): CUtlVector<DACPuzzleModelOverride_t> (caller 0x1da638 DACPuzzleDef::operator=, loader 0x1b48d0 "model_overrides"),
//      host.dll:0x1e3d30 (290 B, 6 chunks): CUtlVector<UnderlordID_t> (callers 0x1d5f74 / 0x1d8524, loader 0x1ba5be "underlords"),
//      host.dll:0x1e7650 (333 B, 6 chunks): CUtlVector<FootstepSoundHashes_t> (RTTI .?AV?$CSurfacePropDataTable@Ufootstep_sounds_t@@@@ @ 0x33de68),
//      host.dll:0x1ea8e0 (346 B, 6 chunks): CUtlVector<CUtlVector<IGameSystem*>> (caller 0x1e8440 CGameSystemEventDispatcher::RegisterEventListener).
// Canonical recipe: area=game/engine (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/dac_shareddefs.h"
#include "source2/dac_streetfight_def.h"
#include "source2/host_footsteps.h"
#include "source2/tier1/utlvector.h"

class IGameSystem; // src: RTTI .?AVIGameSystem@@ (host.dll:0x33e2c0)

// src: host.dll:0x1b48d0 (str "model_overrides" @ 0x33b520 reads [0] and [1] string pairs into DACPuzzleDef+0xa8;
//      host.dll:0x1e3be0 zero-initializes both pointers; guess: struct name)
struct DACPuzzleModelOverride_t {
    const char* m_pszSourceModel;   // +0x00
    const char* m_pszOverrideModel; // +0x08

    DACPuzzleModelOverride_t() : m_pszSourceModel(nullptr), m_pszOverrideModel(nullptr) {}
};
static_assert(sizeof(DACPuzzleModelOverride_t) == 0x10, "DACPuzzleModelOverride_t size");

template int CUtlVector<DACStreetfightRound>::InsertMultipleBefore(int elem, int num);
template int CUtlVector<DACPuzzleModelOverride_t>::InsertMultipleBefore(int elem, int num);
template int CUtlVector<UnderlordID_t>::InsertMultipleBefore(int elem, int num);
template int CUtlVector<FootstepSoundHashes_t>::InsertMultipleBefore(int elem, int num);
template int CUtlVector<CUtlVector<IGameSystem*> >::InsertMultipleBefore(int elem, int num);
