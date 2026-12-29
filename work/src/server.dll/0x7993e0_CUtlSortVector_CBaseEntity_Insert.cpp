// src: str "report_entities", "Lists all entities" (command registration server.dll:0x6301d);
//      public Source SDK game/server/entitylist.cpp CC_ReportEntities / CSortedEntityList::AddEntityToList
//      calling CUtlSortVector<CBaseEntity*, CEntityReportLess>::Insert (server.dll:0x7993e0, called at 0x747a96).
//      Matched via local MSVC permuter / near-miss registry.
// Area game: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/server_entity_iteration.h"
#include "source2/client_command_args.h"
#include "source2/server_sorted_entity_list.h"

// Instantiates CUtlSortVector<CBaseEntity*, CEntityReportLess>::Insert (server.dll:0x7993e0, 524 B, 3 chunks)
void CC_ReportEntities(const CCommandContext& context, const CCommand& args) {
    CSortedEntityList list;
    CBaseEntity* pEntity = NextEnt(nullptr);
    while (pEntity) {
        list.AddEntityToList(pEntity);
        pEntity = NextEnt(pEntity);
    }
    list.ReportEntityList();
}
