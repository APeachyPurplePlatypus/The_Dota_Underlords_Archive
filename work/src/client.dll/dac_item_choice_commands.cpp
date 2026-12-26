// Console command "dac_toggle_item_choice_picker" (DAC client item choice picker file): the public Source SDK CON_COMMAND form (registration object + callback from one
// definition); the other commands of the original file are not reconstructed here.
// src: str "dac_toggle_item_choice_picker"; event name from its registration: "DACDebugToggleItemChoiceRewardPicker" (type id client.dll:0x10a8e18).
#include "source2/panorama_event_parse.h"
#include "source2/client_command_args.h"
#include "source2/concommand.h"

// guess: class shape (event descriptor with the type id and MakeEvent, as in the recorded event factories, e.g.
// work/src/client.dll/0x092250_DACCarouselMoveLeft_MakeEvent.cpp); the name is the registered event string.
class DACDebugToggleItemChoiceRewardPicker {
public:
    static CUIEventType s_EventType;
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget)
    {
        return new panorama::CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// client.dll:0x16dd80
CON_COMMAND(dac_toggle_item_choice_picker, "")
{
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACDebugToggleItemChoiceRewardPicker::MakeEvent(nullptr));
}
