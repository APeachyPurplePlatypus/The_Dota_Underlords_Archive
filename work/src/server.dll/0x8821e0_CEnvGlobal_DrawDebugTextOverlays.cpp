// src: RTTI (.?AVCEnvGlobal@@ in server.dll)
// src: schema (work/schemas/server.dll.json CEnvGlobal, sizeof 0x480, base CLogicalEntity)
// src: str "State: %s", "Value: ON", "Value: OFF", "Value: DEAD"
// server.dll:0x8821e0 (chained, 381 B)
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_info_visibility_box.h"
#include "../../include/source2/server_env_global.h"

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);

// The shared IGlobalStateManager declares GetState as unsigned; the shipped caller sign-extends it.
class IGlobalStateManager {
public:
    virtual void Gs0(); virtual void Gs1(); virtual void Gs2(); virtual void Gs3();
    virtual int32_t GetIndex(const char* pszGlobalName); // slot 4 (+0x20)
    virtual int8_t GetState(int32_t nIndex);             // slot 5 (+0x28)
};
extern IGlobalStateManager g_GlobalStateManager; // src: server.dll:0x11f8db0

int32_t CEnvGlobal::DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits) {
    int32_t nOffset = Server_VisBoxBaseDrawDebugText(this, nFlags, nDebugBits);
    if ((nFlags & 1u) != 0 && (nDebugBits & 0x4000) != 0) {
        char szBuf[512];
        V_snprintf(szBuf, sizeof(szBuf), "State: %s", m_globalstate.String());
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
        IGlobalStateManager* pMgr = &g_GlobalStateManager;
        switch (pMgr->GetState(pMgr->GetIndex(m_globalstate.String()))) {
        case 0:
            _V_strncpy(szBuf, "Value: OFF", sizeof(szBuf));
            break;
        case 1:
            _V_strncpy(szBuf, "Value: ON", sizeof(szBuf));
            break;
        case 2:
            _V_strncpy(szBuf, "Value: DEAD", sizeof(szBuf));
            break;
        }
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
    }
    return nOffset;
}
