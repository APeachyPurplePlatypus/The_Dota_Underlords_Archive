// Console command "party_refresh" (DAC client party panel file): the public Source SDK CON_COMMAND form (registration object + callback from one
// definition); the other commands of the original file are not reconstructed here.
// src: str "party_refresh"; event name from its registration: "DACPartyRefresh" (type id client.dll:0x10a900c).
#include "source2/panorama_event_parse.h"
#include "source2/client_command_args.h"
#include "source2/concommand.h"

// guess: class shape (event descriptor with the type id and MakeEvent, as in the recorded event factories, e.g.
// work/src/client.dll/0x092250_DACCarouselMoveLeft_MakeEvent.cpp); the name is the registered event string.
class DACPartyRefresh {
public:
    static CUIEventType s_EventType;
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget)
    {
        return new panorama::CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// client.dll:0x1a9ea0
CON_COMMAND(party_refresh, "Refreshes the party panel")
{
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACPartyRefresh::MakeEvent(nullptr));
}
