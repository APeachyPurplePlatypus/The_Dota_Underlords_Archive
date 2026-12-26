// src: RTTI (.?AVCDAC_UI_Popup_Hero@@, .?AV?$CUIEvent1@PEBD@panorama@@); str "DAC_UI.SeasonInfo_HeroesExit"
#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_event.h"
#include "source2/panorama/iuiengine.h"
#include "source2/tier1/utlvector.h"

void operator delete(void* p, size_t n);

namespace panorama {
extern CUIEventType g_EventType_PlaySoundEffect; // src: client.dll:0x10a8fb0
}

class CDAC_UI_PopupHeroSoundMgr {
public:
    void SetState_64f1a0(int nState, int nArg);
};

extern CDAC_UI_PopupHeroSoundMgr g_PopupHeroSoundMgr_1158aa0;

class CDAC_UI_PopupHeroBase {
public:
    virtual ~CDAC_UI_PopupHeroBase(); // src: client.dll:0x93f330
    uint64_t m_aBaseFields[16];
};
static_assert(sizeof(CDAC_UI_PopupHeroBase) == 0x88, "CDAC_UI_PopupHeroBase size");

class CDAC_UI_Popup_Hero : public CDAC_UI_PopupHeroBase {
public:
    ~CDAC_UI_Popup_Hero() override;

    CUtlVector<void*> m_vecEntries88; // +0x88..+0xa0
};
static_assert(offsetof(CDAC_UI_Popup_Hero, m_vecEntries88) == 0x88, "m_vecEntries88");
static_assert(sizeof(CDAC_UI_Popup_Hero) == 0xa0, "CDAC_UI_Popup_Hero size");

CDAC_UI_Popup_Hero::~CDAC_UI_Popup_Hero() {
    g_PopupHeroSoundMgr_1158aa0.SetState_64f1a0(1, 0);
    panorama::IUIEngine* pUIEngine = g_pUIEngine;
    pUIEngine->DispatchEventAsync(
        0.0f,
        new panorama::CUIEvent1<const char*>(
            panorama::g_EventType_PlaySoundEffect,
            nullptr,
            "DAC_UI.SeasonInfo_HeroesExit"));
}
