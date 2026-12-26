// src: RTTI CGameConfiguration (vtable client.dll:0xd6e628 slot 32); str "commands"
// Recipe: game area, 14.29 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.
#include "source2/client_dac_input.h"
#include "source2/game_configuration.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);

static const int32_t COMMAND_TARGET_CONFIG = 5; // guess: name

// client.dll:0x293b90 (137 B). Queues the text of every "commands" option as console commands.
void CGameConfiguration::RunCommandOptions(int32_t nOptions, const GameConfigOption_t* pOptions) {
    for (int i = 0; i < nOptions; ++i) {
        if (V_stricmp_fast(pOptions[i].m_strName.Get(), "commands") == 0)
            g_pDacInputService->AddCommandText(COMMAND_TARGET_CONFIG, pOptions[i].m_strValue.Get(), 0, 0);
    }
}
