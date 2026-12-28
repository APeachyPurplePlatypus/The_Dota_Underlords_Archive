// src: RTTI .?AVCDAC_DB_Page_Heropedia_HowToPlay@@ (vtable client.dll:0xd0bff0), .?AVCDAC_DB_Page_Heropedia_Items@@ (0xd0bd00),
//      slot 57 of both; str "DAC_UI.SeasonInfo_ItemsExit". The page constructors play "DAC_UI.SeasonInfo_ItemsOpen".
// Linked with /GL: the shipped code reads the engine pointer before the first store of the destructor; a single object reads it later.
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_db_page_heropedia_heroes.h"
#include "source2/panorama_event0.h"

// src: 0x18c6c0_DACHudPlaySoundEffect_CreateEventFromString.cpp has the same event
class DACHudPlaySoundEffect {
public:
    static panorama::CRegisteredUIEventType s_EventType; // src: client.dll:0x10a8fb0

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* pszSound) {
        return new panorama::CUIEvent1<const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, pszSound);
    }
};

// client.dll:0xb80b0 (242 B)
CDAC_DB_Page_Heropedia_HowToPlay::~CDAC_DB_Page_Heropedia_HowToPlay() {
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACHudPlaySoundEffect::MakeEvent(nullptr, "DAC_UI.SeasonInfo_ItemsExit"));
}

// client.dll:0xb84d0 (242 B)
CDAC_DB_Page_Heropedia_Items::~CDAC_DB_Page_Heropedia_Items() {
    panorama::UIEngine()->DispatchEventAsync(0.0f, DACHudPlaySoundEffect::MakeEvent(nullptr, "DAC_UI.SeasonInfo_ItemsExit"));
}
