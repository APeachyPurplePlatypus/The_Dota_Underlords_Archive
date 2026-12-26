// src: schema (CGlobalVarsBase::GetCurTime, server.dll:0x125e630), server.dll:0x9ff550 (84 B)
#include "source2/server_entities.h"

struct CTimedObject_9ff550 {
    uint8_t m_aPrefix[0x414];
    float m_flEndTime;
};

struct CTimeChecker_9ff550 {
    bool HasExpired(const CTimedObject_9ff550* pObj) const;
};

bool CTimeChecker_9ff550::HasExpired(const CTimedObject_9ff550* pObj) const {
    float flCurTime = !gpGlobals ? 0.0f : gpGlobals->GetCurTime();
    return flCurTime > pObj->m_flEndTime;
}
