// Console commands "dac_show_underlord_picker" / "dac_hide_underlord_picker" (DAC client underlord picker file): the
// public Source SDK CON_COMMAND_F form (registration object + callback from one definition). Both registrations
// carry the same help text and flag bit 1 (initialisers client.dll:0x1ed00 / 0x1ed50).
// src: str "dac_show_underlord_picker", "dac_hide_underlord_picker", "Show the underlord picker"; event name from
//      its registration: "DACDevShowUnderlordPicker" (type id client.dll:0x10a9624; RTTI .?AV?$CUIEvent1@_N@panorama@@
//      vtable client.dll:0xcbf500).
#include "source2/panorama_event_parse.h"
#include "source2/client_command_args.h"
#include "source2/concommand.h"

// guess: class shape (event descriptor with the type id and MakeEvent, as in the recorded event factories, e.g.
// work/src/client.dll/0x092250_DACCarouselMoveLeft_MakeEvent.cpp); the name is the registered event string.
class DACDevShowUnderlordPicker {
public:
    static CUIEventType s_EventType;
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool a0)
    {
        return new panorama::CUIEvent1<bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

// client.dll:0x22b380
CON_COMMAND_F(dac_show_underlord_picker, "Show the underlord picker", 2)
{
    panorama::UIEngine()->DispatchEvent(DACDevShowUnderlordPicker::MakeEvent(nullptr, true));
}

// client.dll:0x22b410
CON_COMMAND_F(dac_hide_underlord_picker, "Show the underlord picker", 2)
{
    panorama::UIEngine()->DispatchEvent(DACDevShowUnderlordPicker::MakeEvent(nullptr, false));
}
