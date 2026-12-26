// src: schema (CBaseAnimating time delta clamp, server.dll:0x6f4bc0)
#include <stdint.h>

struct CServerGlobalVarsView {
    uint8_t m_aPrefixFields[0x10];
    float m_flCurTime;
    uint8_t m_aTimingFields[0x14];
    void (*m_pfnValidateCurTime)(int);
    bool m_bInSimulation;
    bool m_bDisableCurTimeValidation;

    float CurTime() const {
        if (!m_bDisableCurTimeValidation && !m_bInSimulation && m_pfnValidateCurTime) {
            m_pfnValidateCurTime(1);
        }
        return m_flCurTime;
    }
};

extern CServerGlobalVarsView* g_pServerGlobals;

static inline float GetServerCurTime() {
    CServerGlobalVarsView* pGlobals = g_pServerGlobals;
    if (!pGlobals) {
        return 0.0f;
    }
    return pGlobals->CurTime();
}

#define CLAMP_MACRO(val, minVal, maxVal) (((val) > (maxVal)) ? (maxVal) : (((val) < (minVal)) ? (minVal) : (val)))

struct CAnimTimingData {
    uint8_t m_aPrefixFields[0x230];
    float m_flTargetTime;   // +0x230
};

struct CAnimControllerHolder {
    uint8_t m_aPrefixFields[0x40];
    CAnimTimingData* m_pTiming; // +0x40
};

struct CAnimNodeState {
    void* m_pOwner;
    CAnimControllerHolder* m_pHolder; // +0x08
    uint8_t m_aNodeFields[0x70];
    float m_flBaseTime;               // +0x80
};

struct CAnimOwnerObj {
    uint8_t m_aPrefixFields[0x3c0];
    CAnimNodeState* m_pNode;          // +0x3c0
};

class CBodyComponentProxy {
public:
    void** m_pVTable;

    CAnimOwnerObj* GetOwnerObj() {
        typedef CAnimOwnerObj* (*FnV40)(CBodyComponentProxy*);
        return reinterpret_cast<FnV40>(m_pVTable[0x40 / 8])(this);
    }
};

class CBaseAnimatingTimeClamp {
public:
    uint8_t m_aEntityFields[0x1a0];
    CBodyComponentProxy* m_pBodyComponent; // +0x1a0

    float ComputeClampedElapsed();
};

float CBaseAnimatingTimeClamp::ComputeClampedElapsed() {
    CAnimOwnerObj* pOwner = m_pBodyComponent->GetOwnerObj();
    CAnimNodeState* pNode = pOwner ? pOwner->m_pNode : nullptr;
    CAnimTimingData* pTiming = pNode->m_pHolder ? pNode->m_pHolder->m_pTiming : nullptr;
    float flTarget = pTiming->m_flTargetTime;

    if (flTarget < GetServerCurTime()) {
        if (GetServerCurTime() - flTarget > 0.2f) {
            return 0.2f;
        }
        if (GetServerCurTime() - flTarget < 0.0f) {
            return 0.0f;
        }
        return GetServerCurTime() - flTarget;
    }

    float flDelta = flTarget - pNode->m_flBaseTime;
    if (flDelta < 0.0f) {
        flDelta = 0.0f;
    }
    if (flDelta > 0.2f) {
        flDelta = 0.2f;
    }
    return flDelta;
}
