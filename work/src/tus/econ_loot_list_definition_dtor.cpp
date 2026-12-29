// src: RTTI (.?AVCEconLootListDefinition@@ in server.dll & client.dll);
//      server.dll:0x99fdb0 / client.dll:0x8f8440 (~CEconLootListDefinition, 712 B x2 = 1,424 B).
// Canonical recipe: area=game (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/econ_loot_list_definition.h"

CEconLootListDefinition::~CEconLootListDefinition() {
    for (uint32_t i = 0; i < 4; ++i) {
        ReleaseSubList(i);
    }
}
