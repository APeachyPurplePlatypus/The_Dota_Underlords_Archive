// src: str "Share code str is: %s" (client.dll:0xe380e8); DACShareCode_t (client.dll:0x6c8f00, 0x6c7c30)
// client.dll:0x6782f0 (147 B)

#include "source2/client_dac_concommands.h"
#include "source2/dac_share_code.h"

void ConCmd_dac_print_share_code(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    DACShareCode_t shareCode;
    shareCode.InitFromPlayers();
    LoggingSystem_IsChannelEnabled(g_nDACClientLogChannel, LS_WARNING)
        ? LoggingSystem_Log(g_nDACClientLogChannel, LS_WARNING, "Share code str is: %s", shareCode.ToString().Get())
        : 0;
}
