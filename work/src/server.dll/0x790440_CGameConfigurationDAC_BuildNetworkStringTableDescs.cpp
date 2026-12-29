// src: RTTI .?AVCGameConfigurationDAC@@ (server.dll vtable slot 29);
//      str "EffectDispatch" @ 0xef5698, "VguiScreen" @ 0xef55b0, "InfoPanel" @ 0xef55c0, "Scenes" @ 0xef55cc;
//      disasm server.dll:0x790440 (521 B, 3 chained chunks: 0x790440 + 0x7904aa + 0x790620).
// Reconstructed Source 2 server CGameConfigurationDAC method:
//   BuildNetworkStringTableDescs (0x790440, 521 B; src: guess - matches IStringTableRegistrationHost slot 29).

#include "source2/entity2_stringtables.h"
#include "source2/game_config_dac.h"

// server.dll:0x790440 (521 B)
void CGameConfigurationDAC::BuildNetworkStringTableDescs(
    CUtlVector<entity2_stringtables::CNetworkStringTableDesc,
               CUtlMemory<entity2_stringtables::CNetworkStringTableDesc, int>>* pOutTables) {
    using namespace entity2_stringtables;
    GetEntity2StringTableDescriptions(true, *pOutTables);

    static CNetworkStringTableDesc s_Tables[] = {
        {
            "EffectDispatch",
            &g_pStringTableEffectDispatch,
            TableInstalledCallback_t(),
            TableChangedCallback_t(&OnEffectDispatchStringTableChanged),
        },
        {
            "VguiScreen",
            &g_pStringTableVguiScreen,
            TableInstalledCallback_t(),
            TableChangedCallback_t(&OnVguiScreenStringTableChanged),
        },
        {
            "InfoPanel",
            &g_pStringTableInfoPanel,
            {},
            {},
            0,
        },
        {
            "Scenes",
            &g_pStringTableScenes,
            {},
            {},
            2,
        },
    };

    for (int i = 0; i < sizeof(s_Tables) / sizeof(s_Tables[0]); ++i) {
        pOutTables->AddToTail(s_Tables[i]);
    }
}
