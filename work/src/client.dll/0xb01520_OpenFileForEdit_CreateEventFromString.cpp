// src: str "OpenFileForEdit" (event type client.dll:0x104ba04; registered in client.dll:0x0650b0 via thunk 0xb029f0);
//      RTTI .?AV?$CUIEvent4@PEBDHHH@panorama@@.
// panorama.lib: OpenFileForEdit(const char*, int, int, int) event, CreateEventFromString (client.dll:0xb01520, 458 B, 3 chunks).
// The shipped parser calls ParseEventEnd out of line (client.dll:0x08e3e0): that happens when the translation unit
// holds a second parser, as the real one does. Built together with adjacent RadioSelected (client.dll:0xb004a0).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_panorama_uievent_factories.h"
#include "source2/panorama_event_parse.h"
#include "0xb004a0_RadioSelected_CreateEventFromString.cpp"

namespace panorama {

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class OpenFileForEdit {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104ba04

    static IUIEvent* CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* pchFile, int nLine, int nCol, int nArg3) {
        return new CUIEvent4<const char*, int, int, int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, pchFile, nLine, nCol, nArg3);
    }
};

// client.dll:0xb01520 (458 B, 3 chunks)
IUIEvent* OpenFileForEdit::CreateEventFromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd)
{
    return CreateEvent4FromString<OpenFileForEdit, const char*, int, int, int>(pPanel, pchEvent, ppchEventEnd);
}

} // namespace panorama
