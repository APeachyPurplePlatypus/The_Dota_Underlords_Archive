#pragma once
// src: disasm server.dll:0x20f210 (LoadKV3IntVector) / 0x20f080 (LoadKV3FloatVector);
//      shared KV3 special-value vector loaders invoked by CDAC_Ability::Spawn and CDAC_Item::Spawn.

#include <stdint.h>
#include "tier1/kv3.h"
#include "tier1/utlvector.h"

void LoadKV3IntVector(CUtlVector<int32_t>& out, const KeyValues3* pKV);
void LoadKV3FloatVector(CUtlVector<float>& out, const KeyValues3* pKV);
