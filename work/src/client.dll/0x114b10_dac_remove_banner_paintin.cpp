// src: str "dac_show_banner_paintin", "Show painted-in animated banner of specified ID" (console command registered
//      by the static initializer 0xb280), "Will attempt to show painted-in animated banner of specified ID\n";
//      str "dac_remove_banner_paintin", "Remove painted-in animated banner of specified ID" (registered by 0xb2d0),
//      "Will attempt to remove painted-in animated banner of specified ID\n"
#include "../../include/source2/client_dac_concommands.h"
#include "../../include/source2/client_ui_banner_paintin.h"

// Console command callback: dac_show_banner_paintin <banner id> (client.dll:0x114a40)
void dac_show_banner_paintin(const CCommandContext& context, const CCommand& args)
{
    Msg("Will attempt to show painted-in animated banner of specified ID\n");
    if (args.ArgC() < 2)
        return;
    panorama::UIEngine()->DispatchEventAsync(0.0f, MakeEvent_DACShowBannerPaintin(nullptr, args[1]));
}

// Console command callback: dac_remove_banner_paintin <banner id> (client.dll:0x114b10)
void dac_remove_banner_paintin(const CCommandContext& context, const CCommand& args)
{
    Msg("Will attempt to remove painted-in animated banner of specified ID\n");
    if (args.ArgC() < 2)
        return;
    panorama::UIEngine()->DispatchEventAsync(0.0f, MakeEvent_DACRemoveBannerPaintin(nullptr, args[1]));
}
