// src: RTTI (.?AVCAmmoDefInitializer@@);
//      disasm server.dll:0x792c90 (28 B), client.dll:0x79ffc0 (28 B).
// Canonical recipe: area=unattributed (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include "source2/ammo_def_initializer.h"

bool CAmmoDefInitializer::Init() {
    IAmmoDefInterface* pAmmoDef = &g_AmmoDefSingleton;
    pAmmoDef->Init();
    return true;
}
