// src: RTTI (.?AVCDevtestHierarchy@@ in server.dll)
// src: str "Health: %d, collision group: %d, nav ignore: %s", "yes"
// server.dll:0x71bdb0 (299 B)
#define SOURCE2_NO_GLOBAL_NEW
#include "include/CDevtestHierarchy.h"
#include "../../include/source2/server_info_visibility_box.h"

template <int N> void FormatToBuffer(char* pDest, const char* pFormat, ...); // src: server.dll:0x3c6800
int32_t Server_AnimatingDrawDebugText(CBaseEntity* pSelf, uint64_t nFlags, int32_t nDebugBits); // src: server.dll:0x6f76d0

static inline float Devtest_GetCurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals) {
        return 0.0f;
    }
    return pGlobals->GetCurTime();
}

// collision group of the entity; 4 when it has no collision property
static inline int32_t Devtest_CollisionGroup(CBaseEntity* pEnt) {
    if (!pEnt->GetCollisionProp()) {
        return 4;
    }
    return pEnt->GetCollisionProp()->m_CollisionGroup;
}

int32_t CDevtestHierarchy::DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits) {
    int32_t nOffset = Server_AnimatingDrawDebugText(this, nFlags, nDebugBits);
    if ((nFlags & 1u) != 0 && (nDebugBits & 0x800) != 0) {
        char szBuf[512];
        bool bNavIgnored = !(Devtest_GetCurTime() > m_flNavIgnoreUntilTime);
        int32_t nGroup = Devtest_CollisionGroup(this);
        FormatToBuffer<512>(szBuf, "Health: %d, collision group: %d, nav ignore: %s", m_iHealth, nGroup, bNavIgnored ? "yes" : "no");
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
    }
    return nOffset;
}
