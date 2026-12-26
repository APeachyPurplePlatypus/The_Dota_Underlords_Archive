// src: disasm (server.dll:0x879340, 63 B)
#include <cstdint>

struct IEntityListener_879340 {
    uint64_t m_vptr;
};

struct CGameEntitySystem_879340 {
    void AddListener(IEntityListener_879340* pListener);
};

extern CGameEntitySystem_879340* g_pGameEntitySystem;

class CLogicNavigation_879340 {
public:
    void ApplyToExisting();
    void EnableListener();

    uint64_t m_aEntityState[0x440 / 8];
    IEntityListener_879340 m_Listener;
    bool m_bRegistered;
};
static_assert(__builtin_offsetof(CLogicNavigation_879340, m_Listener) == 0x440, "listener");
static_assert(__builtin_offsetof(CLogicNavigation_879340, m_bRegistered) == 0x448, "reg");

void CLogicNavigation_879340::EnableListener() {
    if (!m_bRegistered) {
        m_bRegistered = true;
        g_pGameEntitySystem->AddListener(&m_Listener);
        ApplyToExisting();
    }
}
