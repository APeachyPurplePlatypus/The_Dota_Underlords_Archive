// src: str "Logged on to Steam, set GC connection state to ..." - CGCClient::UpdateConnectionState
//   server.dll:0xb4c700 / client.dll:0xa95150 (356 B x 2 = 712 B)
#include <stddef.h>
#include <stdint.h>
#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#include "source2/tier1/utlvector.h"

extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);

struct SteamUserObj {
    virtual void Slot0() = 0;
    virtual bool BLoggedOn() = 0; // +0x08
};

struct SteamClientVtbl {
    void* m_slots[0x40 / 8];
    bool (*BLoggedOn)(void* self); // +0x40
};
struct SteamClientObj {
    SteamClientVtbl* m_vtbl;
    bool BLoggedOn() { return m_vtbl->BLoggedOn(this); }
};

extern int g_GCClientLogChannel;
extern uint64_t g_GCConnectionEpoch;

enum EGCConnectionState {
    k_EGCState_Connected = 1,
    k_EGCState_NoSession = 2,
    k_EGCState_NoSteam = 4,
    k_EGCState_GCGoingDown = 6,
};

struct CGCClientState {
    uint64_t m_vtable;               // +0x00
    SteamUserObj* m_pSteamUser;      // +0x08
    SteamClientObj* m_pSteamClient;  // +0x10
    uint8_t m_stateBody[0x2b8 - 0x18];
    uint64_t m_nLastTransition;      // +0x2b8
    uint32_t m_nReserved2c0;         // +0x2c0
    int m_eConnectionState;          // +0x2c4
    uint64_t m_fields2c8[3];         // +0x2c8..+0x2df
    int64_t m_nSessionId;            // +0x2e0
    uint64_t m_nSessionField2e8;     // +0x2e8
    uint64_t m_nSessionField2f0;     // +0x2f0

    void UpdateConnectionState();
};
static_assert(offsetof(CGCClientState, m_eConnectionState) == 0x2c4, "m_eConnectionState");
static_assert(offsetof(CGCClientState, m_nSessionId) == 0x2e0, "m_nSessionId");

void CGCClientState::UpdateConnectionState()
{
    bool bLoggedOn = false;
    if (m_pSteamUser) {
        bLoggedOn = m_pSteamUser->BLoggedOn();
    } else if (m_pSteamClient) {
        bLoggedOn = m_pSteamClient->BLoggedOn();
    }

    if (bLoggedOn) {
        if (m_eConnectionState == k_EGCState_NoSteam) {
            m_nLastTransition = g_GCConnectionEpoch;
            m_eConnectionState = k_EGCState_NoSession;
            if (LoggingSystem_IsChannelEnabled(g_GCClientLogChannel, static_cast<LoggingSeverity_t>(1))) {
                LoggingSystem_Log(g_GCClientLogChannel, static_cast<LoggingSeverity_t>(1), "Logged on to Steam, set GC connection state to NO_SESSION\n");
            }
            m_nSessionId = -1;
            m_nSessionField2e8 = 0;
            m_nSessionField2f0 = 0;
        } else if (m_eConnectionState == k_EGCState_GCGoingDown) {
            m_nLastTransition = g_GCConnectionEpoch;
            m_eConnectionState = k_EGCState_Connected;
            if (LoggingSystem_IsChannelEnabled(g_GCClientLogChannel, static_cast<LoggingSeverity_t>(1))) {
                LoggingSystem_Log(g_GCClientLogChannel, static_cast<LoggingSeverity_t>(1), "Logged on to Steam, set GC connection state to GC_GOING_DOWN\n");
            }
            m_nSessionId = -1;
            m_nSessionField2e8 = 0;
            m_nSessionField2f0 = 0;
        }
        return;
    }

    m_nLastTransition = 0;
    if (m_eConnectionState == k_EGCState_Connected) {
        m_eConnectionState = k_EGCState_GCGoingDown;
        if (LoggingSystem_IsChannelEnabled(g_GCClientLogChannel, static_cast<LoggingSeverity_t>(1))) {
            LoggingSystem_Log(g_GCClientLogChannel, static_cast<LoggingSeverity_t>(1), "Logged on to Steam, set GC connection state to STEAM_GOING_DOWN\n");
        }
    } else if (m_eConnectionState != k_EGCState_NoSteam) {
        m_eConnectionState = k_EGCState_NoSteam;
        if (LoggingSystem_IsChannelEnabled(g_GCClientLogChannel, static_cast<LoggingSeverity_t>(2))) {
            LoggingSystem_Log(g_GCClientLogChannel, static_cast<LoggingSeverity_t>(2), "Logged off of Steam, set GC connection state to NO_STEAM\n");
        }
    }
    m_nSessionId = -1;
    m_nSessionField2e8 = 0;
    m_nSessionField2f0 = 0;
}
