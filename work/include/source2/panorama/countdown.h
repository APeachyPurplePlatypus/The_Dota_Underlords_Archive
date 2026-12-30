#pragma once

#include "panel2d.h"
#include "../tier1/utlstring.h"
#include "../panorama_event.h"

namespace panorama {

// src: RTTI CCountdown@panorama (client.dll:0xcda1b0), properties at 0xba6c60 and factory at 0xba7070.
class CCountdown : public CPanel2D {
public:
    bool BSetProperty(CPanoramaSymbol symName, const char* pchValue) override;
    virtual int64_t GetCurrentTime(); // src: guess - slot 79, client.dll:0xba7230
    void OnCountdownPropertyChanged();

    int64_t m_nStartTime;
    int64_t m_nEndTime;
    float m_flUpdateInterval;
    CUtlString m_strTimeDialogVar;
    int m_nUpdateCounter;
};
static_assert(offsetof(CCountdown, m_nStartTime) == 0x20, "CCountdown::m_nStartTime");
static_assert(offsetof(CCountdown, m_nEndTime) == 0x28, "CCountdown::m_nEndTime");
static_assert(offsetof(CCountdown, m_flUpdateInterval) == 0x30, "CCountdown::m_flUpdateInterval");
static_assert(offsetof(CCountdown, m_strTimeDialogVar) == 0x38, "CCountdown::m_strTimeDialogVar");
static_assert(offsetof(CCountdown, m_nUpdateCounter) == 0x40, "CCountdown::m_nUpdateCounter");
static_assert(sizeof(CCountdown) == 0x48, "CCountdown size");

// src: str "UpdateCountdownInternal" (client.dll:0x071f10), event parser at 0xba6eb0.
struct UpdateCountdownInternal {
    static CPanoramaSymbol s_symEvent;
    static CUIEventType s_EventType;

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, int nUpdateCounter) {
        return new CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, nUpdateCounter);
    }
};

} // namespace panorama
