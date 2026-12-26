// src: RTTI (CPushable, server.dll:0x8444c0)
#include <stddef.h>
#include <stdint.h>

struct CServerGlobalVars {
    uint8_t m_aPrefix[0x10];
    float m_flCurTime;           // +0x10
    uint8_t m_aMid[0x14];
    void (*m_pfnCheckTime)(int); // +0x28
    bool m_bAllowTimeReadA;      // +0x30
    bool m_bAllowTimeReadB;      // +0x31
};

extern CServerGlobalVars* gpGlobals;

static inline float GetServerCurTime() {
    CServerGlobalVars* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    if (!pGlobals->m_bAllowTimeReadB && !pGlobals->m_bAllowTimeReadA && pGlobals->m_pfnCheckTime) {
        pGlobals->m_pfnCheckTime(1);
    }
    return pGlobals->m_flCurTime;
}

struct CPushEntityIdentity {
    uint8_t m_aIdentPrefix[0x10];
    uint32_t m_EHandle;           // +0x10
    uint8_t m_aIdentMid[0x1c];    // +0x14..+0x30
    uint32_t m_nFlags;            // +0x30
};

struct CPushEntityView {
    void** m_pVTable;
    void* m_pScriptBinding;
    CPushEntityIdentity* m_pEntity; // +0x10

    uint32_t GetRefEHandle() const {
        if (!m_pEntity)
            return 0xffffffffu;
        uint32_t raw = m_pEntity->m_EHandle;
        int32_t entry = (raw == 0xffffffffu) ? 0x7fff : static_cast<int32_t>(raw & 0x7fffu);
        int32_t serial = static_cast<int32_t>(raw >> 15) - static_cast<int32_t>(m_pEntity->m_nFlags & 1u);
        return static_cast<uint32_t>(entry) | (static_cast<uint32_t>(serial) << 15);
    }
};

class CPushable {
public:
    uint8_t m_aPrefixFields[0xc8];
    uint32_t m_hLastPusher;   // +0xc8
    float m_flLastPushTime;   // +0xcc

    void RecordPusher(CPushEntityView* pPusher);
};
static_assert(offsetof(CPushable, m_hLastPusher) == 0xc8, "m_hLastPusher");
static_assert(offsetof(CPushable, m_flLastPushTime) == 0xcc, "m_flLastPushTime");

static inline uint32_t GetEntityRefHandle(CPushEntityView* pPusher) {
    if (pPusher && pPusher->m_pEntity) {
        uint32_t raw = pPusher->m_pEntity->m_EHandle;
        int32_t entry = (raw == 0xffffffffu) ? 0x7fff : static_cast<int32_t>(raw & 0x7fffu);
        int32_t serial = static_cast<int32_t>(raw >> 15) - static_cast<int32_t>(pPusher->m_pEntity->m_nFlags & 1u);
        return static_cast<uint32_t>(entry) | (static_cast<uint32_t>(serial) << 15);
    }
    return 0xffffffffu;
}

void CPushable::RecordPusher(CPushEntityView* pPusher) {
    m_hLastPusher = GetEntityRefHandle(pPusher);
    m_flLastPushTime = GetServerCurTime();
}
