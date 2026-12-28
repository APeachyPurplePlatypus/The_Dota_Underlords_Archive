// src: str "DACSendBoardSpray" (its event registration passes this parser to client.dll:0xaf5a50); argument types from the list builder
//      client.dll:0x1310e0
#include "source2/panorama_event_parse.h"

// guess: class shape (event descriptor with MakeEvent); name from the registered event string.
class DACSendBoardSpray {
public:
    static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, unsigned int nBoardSprayID, float flX, float flY); // src: client.dll:0x130eb0
};

// client.dll:0x130fc0 (288 B)
panorama::IUIEvent* DACSendBoardSpray::CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) {
    return panorama::CreateEvent3FromString<DACSendBoardSpray, unsigned int, float, float>(pPanel, pchEvent, ppchEventEnd);
}
