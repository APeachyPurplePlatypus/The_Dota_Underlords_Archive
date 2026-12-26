// src: RTTI (.?AVCDebugOverlayGameSystem@@ in client.dll & server.dll, vtables 0xe53180 / 0xe531d0;
//      str "developer" @ 0xe49450; layout and bases in debug_overlay_game_system.h)
// Reconstructed Source 2 CDebugOverlayGameSystem straight-line methods
// (3 RVAs in client.dll + 2 exact 1:1 twins in server.dll):
//   AddWhiteDeveloperMessage (0x6d95b0 / 0x7112c0, 111 B),
//   AddGoldDeveloperMessage (0x6d9620 / 0x711330, 111 B),
//   OnSetActiveOverlays (0x6d9ed0, 84 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/debug_overlay_game_system.h"

// Source 2 ConVar / ConCommandBase header layout (m_nIntValue at +0x58)
struct CDebugConVar {
    void* m_pVTable;               // +0x00
    void* m_pNext;                 // +0x08
    bool m_bRegistered;            // +0x10
    const char* m_pszName;         // +0x18
    const char* m_pszHelpString;   // +0x20
    uint64_t m_nFlags;             // +0x28
    void* m_pParent;               // +0x30
    const char* m_pszDefaultValue; // +0x38
    char* m_pszStringValue;        // +0x40
    int32_t m_nStringLength;       // +0x48
    float m_flFloatValue;               // +0x4c
    uint8_t m_OpaqueConVarMid[0x08];    // +0x50..+0x58 // RULE-EXCEPTION: filler-member, opaque ConVar value union field before m_nIntValue (+0x58)
    int32_t m_nIntValue;                // +0x58
};
static_assert(offsetof(CDebugConVar, m_nIntValue) == 0x58, "CDebugConVar::m_nIntValue offset");

struct COverlayConVarRef {
    void* m_pHandle;         // +0x00
    CDebugConVar* m_pConVar; // +0x08

    COverlayConVarRef(const char* pszName); // src: client.dll:0xbf9740
    ~COverlayConVarRef();                   // src: client.dll:0xbf98e0
};

// Source 2 CGlobalVarsBase (curtime at +0x54)
struct CDebugGlobalVars {
    float m_flRealTime;                  // +0x00
    int32_t m_nFrameCount;               // +0x04
    float m_flAbsFrameTime;              // +0x08
    float m_flAbsFrameStartStdDev;       // +0x0c
    int32_t m_nMaxClients;               // +0x10
    int32_t m_nTickCount;                // +0x14
    float m_flIntervalPerTick;           // +0x18
    float m_flInterpAmount;              // +0x1c
    int32_t m_nSimTicksThisFrame;        // +0x20
    int32_t m_nNetworkProtocol;          // +0x24
    void* m_pSaveData;                   // +0x28
    bool m_bClient;                      // +0x30
    bool m_bRemoteClient;                // +0x31
    int32_t m_nTimestampNetworkBase;     // +0x34
    int32_t m_nTimestampRandomizeWindow; // +0x38
    int32_t m_nServerTick;               // +0x3c
    void* m_pMapName;                    // +0x40
    void* m_pMapGroupName;               // +0x48
    int32_t m_nMapVersion;               // +0x50
    float m_flCurTime;                   // +0x54
};
static_assert(offsetof(CDebugGlobalVars, m_flCurTime) == 0x54, "CDebugGlobalVars::m_flCurTime offset");

extern CDebugGlobalVars* g_pOverlayGlobals;          // src: client.dll:0x115f6e8

// client.dll:0x6d95b0 (111 B), server.dll:0x7112c0 (111 B)
void CDebugOverlayGameSystem::AddWhiteDeveloperMessage(const char* pszMsg) {
    if (g_pDebugOverlay != nullptr) {
        COverlayConVarRef dev("developer");
        if (dev.m_pConVar->m_nIntValue > 0) {
            g_pDebugOverlay->AddTextOverlayMessage(
                pszMsg,
                static_cast<double>(g_pOverlayGlobals->m_flCurTime),
                ColorRGBA_t(255, 255, 255, 255));
        }
    }
}

// client.dll:0x6d9620 (111 B), server.dll:0x711330 (111 B)
void CDebugOverlayGameSystem::AddGoldDeveloperMessage(const char* pszMsg) {
    if (g_pDebugOverlay != nullptr) {
        COverlayConVarRef dev("developer");
        if (dev.m_pConVar->m_nIntValue > 0) {
            g_pDebugOverlay->AddTextOverlayMessage(
                pszMsg,
                static_cast<double>(g_pOverlayGlobals->m_flCurTime),
                ColorRGBA_t(0xC4, 0xB5, 0x50, 0xFF));
        }
    }
}

// client.dll:0x6d9ed0 (84 B)
void CDebugOverlayGameSystem::OnSetActiveOverlays(const void* pUnused, const void* pContext, float flDuration) {
    (void)pUnused;
    if (m_bOverlayEnabled) {
        m_pChannelA->PushTimedOverlay(pContext, flDuration);
        m_pChannelB->PushTimedOverlay(pContext, flDuration);
    }
}
