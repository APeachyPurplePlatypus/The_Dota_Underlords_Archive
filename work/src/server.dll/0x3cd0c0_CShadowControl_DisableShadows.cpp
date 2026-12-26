// src: schema CShadowControl (server.dll.json: sizeof 0x458, base CBaseEntity), field m_bDisableShadows +0x454
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- (area recipe flag)
// Real CBaseEntity/Vector/ChangeAccessorFieldPathIndex_t from work/include/source2/server_entities.h.
// guess: function names; the shipped code sets the networked bool and notifies when it changes.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_entities.h"

class CShadowControl : public CBaseEntity {
public:
    void SetDisableShadows();
    void ClearDisableShadows();

    Vector m_shadowDirection;       // src: schema +0x440
    uint32_t m_shadowColor;         // src: schema +0x44c
    float m_flShadowMaxDist;        // src: schema +0x450
    bool m_bDisableShadows;         // src: schema +0x454
    bool m_bEnableLocalLightShadows; // src: schema +0x455
};
static_assert(offsetof(CShadowControl, m_bDisableShadows) == 0x454, "CShadowControl::m_bDisableShadows");

// server.dll:0x3cd0c0 (57 B)
void CShadowControl::SetDisableShadows() {
    if (m_bDisableShadows != true) {
        NetworkStateChanged(offsetof(CShadowControl, m_bDisableShadows), -1, ChangeAccessorFieldPathIndex_t());
        m_bDisableShadows = true;
    }
}

// server.dll:0x3cd100 (57 B)
void CShadowControl::ClearDisableShadows() {
    if (m_bDisableShadows != false) {
        NetworkStateChanged(offsetof(CShadowControl, m_bDisableShadows), -1, ChangeAccessorFieldPathIndex_t());
        m_bDisableShadows = false;
    }
}
