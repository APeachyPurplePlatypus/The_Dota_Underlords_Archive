// Console commands of the DAC client HUD input file (shop / scoreboard key commands): each definition is the public
// Source SDK CON_COMMAND form (registration object + callback from one definition). The registrations pass no help
// text (`xor r9d,r9d` in the initialisers client.dll:0x35430 .. 0x35870). dac_shop_reroll / dac_shop_lock
// (0x65e0f0 / 0x65e140), dac_buy_slot1..5 and the other commands of the file are not reconstructed here.
// "+dac_scoreboard" / "-dac_scoreboard" are not identifiers, so they are the direct `static ConCommand` form.
// src: str "dac_shop_toggle", "dac_shop_levelup", "dac_tab_dps", "dac_toggle_scoreboard", "dac_toggle_chat",
//      "+dac_scoreboard", "-dac_scoreboard", "dac_send_1_gold_to_teammate", "dac_send_5_gold_to_teammate"; event
//      names from their registrations: "DACToggleShop" (type id client.dll:0x10a95a8), "DACBuyEXP" (0x10a8b88), "DACShowBattleStatsTab" (0x10a8d34), "DACToggleScoreboard" (0x10a8f7c),
//      "DACToggleChat" (0x10a8d68), "DACShowScoreboard" (0x10a8f74), "DACHideScoreboard" (0x10a8f78),
//      "DACSendGold" (0x10a8ba4; RTTI .?AV?$CUIEvent1@H@panorama@@ vtable client.dll:0xcc0d90).
#include "source2/panorama_event_parse.h"
#include "source2/client_command_args.h"
#include "source2/concommand.h"

// guess: class shape (event descriptor with the type id and MakeEvent, as in the recorded event factories, e.g.
// work/src/client.dll/0x092250_DACCarouselMoveLeft_MakeEvent.cpp); names are the registered event strings.
#define DAC_DECLARE_EVENT0(name)                                                                        \
    class name {                                                                                        \
    public:                                                                                             \
        static CUIEventType s_EventType;                                                                \
        static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget)                          \
        {                                                                                               \
            return new panorama::CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);        \
        }                                                                                               \
    }

DAC_DECLARE_EVENT0(DACToggleShop);
DAC_DECLARE_EVENT0(DACBuyEXP);
DAC_DECLARE_EVENT0(DACShowBattleStatsTab);
DAC_DECLARE_EVENT0(DACToggleScoreboard);

class DACSendGold {
public:
    static CUIEventType s_EventType;
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int a0)
    {
        return new panorama::CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

extern int32_t g_nClientOverlayPhase;            // src: client.dll:0x115a360 (name as in client_ui_format_and_callback_ops.h)

// client.dll:0x65e050
CON_COMMAND(dac_shop_toggle, nullptr)
{
    if (g_nClientOverlayPhase == 7)
        return;
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACToggleShop::MakeEvent(nullptr));
}

// client.dll:0x65e190
CON_COMMAND(dac_shop_levelup, nullptr)
{
    if (g_nClientOverlayPhase == 7)
        return;
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACBuyEXP::MakeEvent(nullptr));
}

// client.dll:0x65ebe0
CON_COMMAND(dac_tab_dps, nullptr)
{
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACShowBattleStatsTab::MakeEvent(nullptr));
}

// client.dll:0x65efd0
CON_COMMAND(dac_toggle_scoreboard, nullptr)
{
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACToggleScoreboard::MakeEvent(nullptr));
}

// client.dll:0x65f180
CON_COMMAND(dac_send_1_gold_to_teammate, nullptr)
{
    if (g_nClientOverlayPhase != 3)
        return;
    panorama::UIEngine()->DispatchEvent(DACSendGold::MakeEvent(nullptr, 1));
}

// client.dll:0x65f220
CON_COMMAND(dac_send_5_gold_to_teammate, nullptr)
{
    if (g_nClientOverlayPhase != 3)
        return;
    panorama::UIEngine()->DispatchEvent(DACSendGold::MakeEvent(nullptr, 5));
}

DAC_DECLARE_EVENT0(DACToggleChat);
DAC_DECLARE_EVENT0(DACShowScoreboard);
DAC_DECLARE_EVENT0(DACHideScoreboard);

extern "C" __declspec(dllimport) double Plat_FloatTime(); // imp: tier0.dll (client.dll IAT 0xc897b8)
extern bool g_bDACHudChatToggleBlocked;        // src: client.dll:0x1158c3a  guess: name
extern float g_flDACHudChatToggleBlockedTime;  // src: client.dll:0x1158c3c  guess: name

// client.dll:0x65df70
CON_COMMAND(dac_toggle_chat, nullptr)
{
    if (g_bDACHudChatToggleBlocked)
        return;
    if (Plat_FloatTime() < g_flDACHudChatToggleBlockedTime + 0.1f)
        return;
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACToggleChat::MakeEvent(nullptr));
}

// client.dll:0x65ee90  guess: callback / object names (the registered name is "+dac_scoreboard")
static void dac_scoreboard_down(const CCommandContext& context, const CCommand& args)
{
    switch (g_nClientOverlayPhase) {
    case 5:
    case 6:
    case 7:
        return;
    }
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACShowScoreboard::MakeEvent(nullptr));
}
static ConCommand g_dac_scoreboard_down("+dac_scoreboard", dac_scoreboard_down, nullptr, 0, nullptr);

// client.dll:0x65ef40  guess: callback / object names (the registered name is "-dac_scoreboard")
static void dac_scoreboard_up(const CCommandContext& context, const CCommand& args)
{
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACHideScoreboard::MakeEvent(nullptr));
}
static ConCommand g_dac_scoreboard_up("-dac_scoreboard", dac_scoreboard_up, nullptr, 0, nullptr);
