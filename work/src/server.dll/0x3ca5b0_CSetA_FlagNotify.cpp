// src: FUN_003ca5b0 / FUN_003ca5f0 / FUN_003803f0 (NetworkStateChanged-style flag setters)
struct CNetState {
    virtual void Notify0(int off, int idx, int pk);
    virtual void Notify1(int off, int idx, int pk);
};
struct CSetA {
    char unk0[0x440];
    CNetState m_net;
    char pad1[0x498 - 0x440 - sizeof(CNetState)];
    bool m_bFlag;
    void SetOn();
    void SetOff();
};
static_assert(__builtin_offsetof(CSetA, m_net) == 0x440, "layout");
static_assert(__builtin_offsetof(CSetA, m_bFlag) == 0x448, "layout");
void CSetA::SetOn() { if (m_bFlag != true) { m_net.Notify0(0x58, -1, 0xffff); m_bFlag = true; } }
void CSetA::SetOff() { if (m_bFlag) { m_net.Notify0(0x58, -1, 0xffff); m_bFlag = false; } }
