// Console command "dac_show_round_start" (DAC client round start screen file): the public Source SDK CON_COMMAND_F
// form (registration object + callback from one definition; flag bit 1, initialiser client.dll:0x1af90).
// src: str "dac_show_round_start", "<time> Show Round Start screen"; event name from its registration:
//      "DACDevShowRoundStart" (type id client.dll:0x10a9364; RTTI .?AV?$CUIEvent1@M@panorama@@ vtable client.dll:0xccec20).
#include "source2/panorama_event_parse.h"
#include "source2/client_command_args.h"
#include "source2/concommand.h"

extern "C" __declspec(dllimport) double V_atof(const char* pStr); // imp: tier0.dll (client.dll IAT 0xc89b78)

// guess: class shape (event descriptor with the type id and MakeEvent, as in the recorded event factories, e.g.
// work/src/client.dll/0x092250_DACCarouselMoveLeft_MakeEvent.cpp); the name is the registered event string.
class DACDevShowRoundStart {
public:
    static CUIEventType s_EventType;
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, float a0)
    {
        return new panorama::CUIEvent1<float>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0x1eb1e0
CON_COMMAND_F(dac_show_round_start, "<time> Show Round Start screen", 2)
{
    float flTime = 4.0f;
    if (args.ArgC() >= 2)
        flTime = V_atof(args[1]);
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACDevShowRoundStart::MakeEvent(nullptr, flTime));
}
