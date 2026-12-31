// src: client.dll:0x853a10 CUtlVector<CImpactEffectElement>::InsertMultipleBefore(int, int)
// src: caller work/src/client.dll/0x851250_CImpactEffectElement_SetCount.cpp uses SetCount which calls this
#include "source2/tier1/utlvector.h"
#include "source2/impact_effects_list.h"

template int CUtlVector<CImpactEffectElement>::InsertMultipleBefore(int, int);
