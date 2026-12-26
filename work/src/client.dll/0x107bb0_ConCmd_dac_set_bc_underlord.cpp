// src: str "dac_set_bc_underlord", "Too few arguments passed to dac_set_bc_underlord, 1 expected\n";
//      str "DACEventUnderlordUpdated" (event symbol client.dll:0x10a8afc, factory client.dll:0x0c6700).
// Area game: MSVC 14.29.30148 (--profile valve), flags /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/panorama_dispatch_event.h"
#include "include/w181_dac_event_schema.h"
#include "source2/client_command_args.h"

extern "C" {
__declspec(dllimport) void Msg(const char* pMsg, ...); // src: tier0.dll!Msg
__declspec(dllimport) int V_atoi(const char* pStr);   // src: tier0.dll!V_atoi
}

struct DACEventUnderlordUpdated {
    static panorama::CPanoramaSymbol s_symEvent; // src: client.dll:0x10a8afc
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, UnderlordID_t nOldID, UnderlordID_t nNewID); // src: client.dll:0x0c6700
};

// client.dll:0x107bb0 (171 B, 3-chunk chain: 0x107bb0 + 0x107c1a + 0x107c51)
void ConCmd_dac_set_bc_underlord(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (args.ArgC() < 2) {
        Msg("Too few arguments passed to dac_set_bc_underlord, 1 expected\n");
        return;
    }
    UnderlordID_t unUnderlord;
    unUnderlord.m_Value = static_cast<uint8_t>(V_atoi(args.Arg(1)));
    CDACEventSchema::GetActiveSchema()->SetSelectedUnderlord(unUnderlord);
    panorama::DispatchEvent(DACEventUnderlordUpdated(), nullptr, UnderlordID_t(), unUnderlord);
}
