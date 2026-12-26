// src: client.dll batch 29 (gem-w4 r17) - event_set_level / event_add_currency handler (0x1b2040)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <math.h>
#include <stdint.h>
#include "source2/panorama_event_parse.h"

class DACEvent_10a90d8 {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a90d8
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget) {
        return new panorama::CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

struct CEngineClient_1b2040 {
    virtual ~CEngineClient_1b2040() = 0;
    virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0; virtual void Slot4() = 0;
    virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0; virtual void Slot8() = 0;
    virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0;
    virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0; virtual void Slot16() = 0;
    virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot20() = 0;
    virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0; virtual void Slot24() = 0;
    virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0; virtual void Slot28() = 0;
    virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0; virtual void Slot32() = 0;
    virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void ExecuteClientCmd(const char* pszCmd) = 0; // slot 36 (+0x120)
};

extern CEngineClient_1b2040* g_pEngineClient_118e828; // src: client.dll:0x118e828

struct CBufferFmt256_1b2040 {
    int32_t m_nLength;
    int32_t m_nAllocatedSize;
    uint8_t m_nFlags;
    char m_szStorage[263]; // total 0x110 bytes

    CBufferFmt256_1b2040* Format(const char* pszFmt, ...); // src: client.dll:0x090530
};

// src: str "event_set_level %d" / "event_add_currency %d" (client.dll:0x1b2040, 408 B)
class CDACLevelProgressPanel_1b2040 {
public:
    uint8_t m_Reserved0[0x68];
    int32_t m_nCurrentLevel; // +0x68

    void RefreshLevel_93f5d0(int32_t nFlags); // src: client.dll:0x93f5d0
    bool ApplyLevelDelta_1b2040(float flDelta);
};

bool CDACLevelProgressPanel_1b2040::ApplyLevelDelta_1b2040(float flDelta) {
    float flWhole = floorf(flDelta);
    int32_t nDelta = static_cast<int32_t>(flWhole);
    float flRemainder = flDelta - static_cast<float>(nDelta);
    int32_t nNewLevel = m_nCurrentLevel + nDelta;
    CBufferFmt256_1b2040 cmdBuf;
    CBufferFmt256_1b2040 currBuf;
    if (nNewLevel != m_nCurrentLevel) {
        g_pEngineClient_118e828->ExecuteClientCmd(
            reinterpret_cast<const char*>(cmdBuf.Format("event_set_level %d", nNewLevel)) + 9);
    }
    if (flRemainder > 0.0001f) {
        int32_t nCurrency = static_cast<int32_t>(floorf(flRemainder * 1000.0f));
        g_pEngineClient_118e828->ExecuteClientCmd(
            reinterpret_cast<const char*>(currBuf.Format("event_add_currency %d", nCurrency)) + 9);
    }
    panorama::UIEngine()->DispatchEvent(DACEvent_10a90d8::MakeEvent(nullptr));
    RefreshLevel_93f5d0(0);
    return true;
}
