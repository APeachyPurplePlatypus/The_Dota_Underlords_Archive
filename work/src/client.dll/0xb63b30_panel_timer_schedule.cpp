// src: guess - panel timer/callback reschedule helper (client.dll:0xb63b30, 168 B)
// src: str "NoName" @ client.dll:0xcd0bc0
// Area recipe: panorama (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include)
#include <stdint.h>

namespace panorama {

struct ScheduledDelegate {
    void* m_pObject;
    void* m_pFunction;
    ScheduledDelegate(const ScheduledDelegate& other) {
        m_pFunction = other.m_pFunction;
        m_pObject = other.m_pObject;
    }
};

struct IUIEngineTimer {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual double GetCurrentTime() = 0; // +0x50
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot50() = 0;
    virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void Slot57() = 0;
    virtual void Slot58() = 0;
    virtual void Slot59() = 0;
    virtual void Slot60() = 0;
    virtual void Slot61() = 0;
    virtual void Slot62() = 0;
    virtual void Slot63() = 0;
    virtual void Slot64() = 0;
    virtual void Slot65() = 0;
    virtual void Slot66() = 0;
    virtual void Slot67() = 0;
    virtual void Slot68() = 0;
    virtual void Slot69() = 0;
    virtual void Slot70() = 0;
    virtual void Slot71() = 0;
    virtual void Slot72() = 0;
    virtual void Slot73() = 0;
    virtual void Slot74() = 0;
    virtual void Slot75() = 0;
    virtual void Slot76() = 0;
    virtual void Slot77() = 0;
    virtual void Slot78() = 0;
    virtual void Slot79() = 0;
    virtual void Slot80() = 0;
    virtual void Slot81() = 0;
    virtual void Slot82() = 0;
    virtual void Slot83() = 0;
    virtual void Slot84() = 0;
    virtual void Slot85() = 0;
    virtual void Slot86() = 0;
    virtual void Slot87() = 0;
    virtual void Slot88() = 0;
    virtual void Slot89() = 0;
    virtual void Slot90() = 0;
    virtual void Slot91() = 0;
    virtual void Slot92() = 0;
    virtual void Slot93() = 0;
    virtual void Slot94() = 0;
    virtual void Slot95() = 0;
    virtual void Slot96() = 0;
    virtual void Slot97() = 0;
    virtual void Slot98() = 0;
    virtual void Slot99() = 0;
    virtual void Slot100() = 0;
    virtual void Slot101() = 0;
    virtual void Slot102() = 0;
    virtual void Slot103() = 0;
    virtual void Slot104() = 0;
    virtual void Slot105() = 0;
    virtual void Slot106() = 0;
    virtual void Slot107() = 0;
    virtual void Slot108() = 0;
    virtual void Slot109() = 0;
    virtual void Slot110() = 0;
    virtual void Slot111() = 0;
    virtual void Slot112() = 0;
    virtual void Slot113() = 0;
    virtual void Slot114() = 0;
    virtual void Slot115() = 0;
    virtual void Slot116() = 0;
    virtual void Slot117() = 0;
    virtual void Slot118() = 0;
    virtual void Slot119() = 0;
    virtual void Slot120() = 0;
    virtual void Slot121() = 0;
    virtual void Slot122() = 0;
    virtual void Slot123() = 0;
    virtual void Slot124() = 0;
    virtual void Slot125() = 0;
    virtual void Slot126() = 0;
    virtual void Slot127() = 0;
    virtual void Slot128() = 0;
    virtual void Slot129() = 0;
    virtual void Slot130() = 0;
    virtual void Slot131() = 0;
    virtual void Slot132() = 0;
    virtual void Slot133() = 0;
    virtual void Slot134() = 0;
    virtual void Slot135() = 0;
    virtual void Slot136() = 0;
    virtual void Slot137() = 0;
    virtual void Slot138() = 0;
    virtual void Slot139() = 0;
    virtual void Slot140() = 0;
    virtual void Slot141() = 0;
    virtual void Slot142() = 0;
    virtual void Slot143() = 0;
    virtual int ScheduleFunction(double flTime, ScheduledDelegate fn, const char* pszName) = 0; // +0x480
    virtual void CancelScheduledFunction(int nHandle) = 0; // +0x488
    virtual double GetFrameTime() = 0; // +0x490
};

extern IUIEngineTimer* g_pUIEngine; // src: client.dll:0x1121670

struct CPanelTimer {
    double m_flFireTime;          // +0x00
    int m_nHandle;                // +0x08
    uint32_t m_nReserved0C;       // +0x0c
    ScheduledDelegate m_Callback; // +0x10

    void Cancel();
    void Schedule(double flDelay);
};

void CPanelTimer::Cancel() {
    if (m_nHandle != -1) {
        if (g_pUIEngine && g_pUIEngine->GetFrameTime() < m_flFireTime) {
            g_pUIEngine->CancelScheduledFunction(m_nHandle);
        }
        m_nHandle = -1;
    }
}

void CPanelTimer::Schedule(double flDelay) {
    Cancel();
    double flMinDelay = 0.0001;
    double flClamped = flDelay > flMinDelay ? flDelay : flMinDelay;
    m_flFireTime = g_pUIEngine->GetCurrentTime() + flClamped;
    m_nHandle = g_pUIEngine->ScheduleFunction(m_flFireTime, m_Callback, "NoName");
}

} // namespace panorama
