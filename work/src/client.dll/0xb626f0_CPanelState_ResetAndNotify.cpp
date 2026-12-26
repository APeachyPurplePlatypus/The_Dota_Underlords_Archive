// src: guess - increment counter, clear state, notify host via vcall, call helper, return true
#include <stdint.h>

struct IHostBase {
    virtual void S0() = 0; virtual void S1() = 0; virtual void S2() = 0; virtual void S3() = 0;
    virtual void S4() = 0; virtual void S5() = 0; virtual void S6() = 0; virtual void S7() = 0;
    virtual void S8() = 0; virtual void S9() = 0; virtual void S10() = 0; virtual void S11() = 0;
    virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0; virtual void S15() = 0;
    virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0; virtual void S19() = 0;
    virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0;
    virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0;
    virtual void S28() = 0; virtual void S29() = 0; virtual void S30() = 0; virtual void S31() = 0;
    virtual void S32() = 0; virtual void S33() = 0; virtual void S34() = 0; virtual void S35() = 0;
    virtual void S36() = 0; virtual void S37() = 0; virtual void S38() = 0; virtual void S39() = 0;
    virtual void S40() = 0; virtual void S41() = 0; virtual void S42() = 0; virtual void S43() = 0;
    virtual void S44() = 0; virtual void S45() = 0; virtual void S46() = 0; virtual void S47() = 0;
    virtual void S48() = 0; virtual void S49() = 0; virtual void S50() = 0; virtual void S51() = 0;
    virtual void OnStateChanged() = 0;
};

struct CPanelState {
    uint64_t m_Vtbl;
    IHostBase* m_pHost;
    uint64_t m_Fields[16];
    uint32_t m_nLow;
    uint32_t m_nHigh;
    uint64_t m_Field98;
    int m_nGeneration;
    void ResetHelper(void* pArg);
    bool ResetAndNotify();
};

bool CPanelState::ResetAndNotify() {
    ++m_nGeneration;
    m_nLow = 0;
    m_nHigh = 0;
    m_pHost->OnStateChanged();
    ResetHelper(nullptr);
    return true;
}