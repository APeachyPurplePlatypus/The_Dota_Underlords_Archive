// Console command "dac_show_vs_screen" (DAC client versus screen file): the public Source SDK CON_COMMAND_F form
// (registration object + callback from one definition; flag bit 1, initialiser client.dll:0x20100).
// src: str "dac_show_vs_screen", "Show the game vs screen"; event names from their registrations:
//      "DACForceHideVSScreen" (type id client.dll:0x10a968c), "DACForceShowVSScreen" (0x10a9688).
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

DAC_DECLARE_EVENT0(DACForceHideVSScreen);
DAC_DECLARE_EVENT0(DACForceShowVSScreen);

// client.dll:0x23ab70
CON_COMMAND_F(dac_show_vs_screen, "Show the game vs screen", 2)
{
    panorama::UIEngine()->DispatchEvent(DACForceHideVSScreen::MakeEvent(nullptr));
    panorama::UIEngine()->DispatchEvent(DACForceShowVSScreen::MakeEvent(nullptr));
}
