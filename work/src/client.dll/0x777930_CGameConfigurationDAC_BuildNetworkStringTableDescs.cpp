// src: RTTI .?AVCGameConfigurationDAC@@ (client.dll vtable 0xe41ae0, slot 29);
//      str "EffectDispatch" @ 0xe5e218, "VguiScreen" @ 0xe5e228, "InfoPanel" @ 0xe5e238, "Scenes" @ 0xe5e244;
//      disasm client.dll:0x777930 (521 B, 3 chained chunks: 0x777930 + 0x77799a + 0x777b10).
// Reconstructed Source 2 client CGameConfigurationDAC method:
//   BuildNetworkStringTableDescs (0x777930, 521 B; src: guess - matches IStringTableRegistrationHost slot 29).

#include "source2/entity2_stringtables.h"
#include "source2/game_config_dac.h"

// client.dll:0x777930 (521 B)
void CGameConfigurationDAC::BuildNetworkStringTableDescs(
    CUtlVector<entity2_stringtables::CNetworkStringTableDesc,
               CUtlMemory<entity2_stringtables::CNetworkStringTableDesc, int>>* pOutTables) {
    using namespace entity2_stringtables;
    GetEntity2StringTableDescriptions(false, *pOutTables);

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
