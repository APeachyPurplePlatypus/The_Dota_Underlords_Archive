// src: RTTI (.?AVCBaseAchievement@@ in server.dll:0x0952e0, 99 B)
// Canonical Source 2 CBaseAchievement scalar deleting dtor (size 0xc0).

#include <stddef.h>
#include <stdint.h>

class IGameEventManager2 {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void RemoveListener(void* pListener) = 0; // +0x28
};
extern IGameEventManager2* g_pGameEventManager; // src: server.dll:0x12b3870

class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class CGameEventListener : public IGameEventListener2 {
public:
    ~CGameEventListener() override {
        if (m_bRegistered) {
            if (g_pGameEventManager) {
                g_pGameEventManager->RemoveListener(this);
            }
            m_bRegistered = false;
        }
    }
    bool m_bRegistered;   // +0x08
    uint8_t m_aPad[0x07]; // +0x09..+0x10 // RULE-EXCEPTION: filler-member, opaque alignment
};

class CBaseAchievement : public CGameEventListener {
public:
    uint8_t m_aBody[0xb0]; // +0x10..+0xc0 // RULE-EXCEPTION: filler-member, opaque achievement fields

    CBaseAchievement();
    ~CBaseAchievement() override {}
};
static_assert(sizeof(CBaseAchievement) == 0xc0, "CBaseAchievement size");

// Emit implicit scalar deleting dtor (server.dll:0x0952e0, 99 B)
CBaseAchievement::CBaseAchievement() {}
