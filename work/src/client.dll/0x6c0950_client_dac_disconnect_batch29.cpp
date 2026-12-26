// src: client.dll batch 29 (gem-w4 r17) - CDACNetwork_Client::DisconnectFromServer (0x6c0950)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stdint.h>
#include "source2/client_dac_network_client.h"
#include "source2/panorama_event_parse.h"

extern "C" __declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...); // src: imp:tier0.dll!LoggingSystem_Log

extern int g_LogChanConstants_115ac8c; // src: client.dll:0x115ac8c
extern int g_LogChanNetwork_11539e8;   // src: client.dll:0x11539e8

extern void OpDeleteSized_acbeb0(void* pMem, size_t nSize); // src: client.dll:0xacbeb0

struct CDACGameConstants_6c0950 {
    uint64_t m_ConstantEntries[19]; // sizeof == 0x98
    ~CDACGameConstants_6c0950(); // src: client.dll:0x69a450
    static void operator delete(void* pMem, size_t nSize) {
        OpDeleteSized_acbeb0(pMem, nSize);
    }
};

extern CDACGameConstants_6c0950* g_pGameConstants_10aee68; // src: client.dll:0x10aee68

class DACEvent_10a8bf4 {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8bf4
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget) {
        return new panorama::CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

struct INetConn_6c0950 {
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0;
    virtual void Slot3() = 0; virtual void Slot4() = 0;
    virtual void CloseConnection(int32_t hConn, int32_t nReason, const char* pszMsg, bool bLinger) = 0; // slot 5 (+0x28)
};

struct INetDriver_111bde0 {
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0; virtual void Slot57() = 0; virtual void Slot58() = 0; virtual void Slot59() = 0;
    virtual void Slot60() = 0; virtual void Slot61() = 0;
    virtual INetConn_6c0950* GetSockets() = 0; // slot 62 (+0x1f0)
};

struct IClientState_111b610 {
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void OnDisconnected() = 0; // slot 45 (+0x168)
};

extern INetDriver_111bde0* g_pNetDriver_111bde0;   // src: client.dll:0x111bde0
extern IClientState_111b610* g_pClientState_111b610;// src: client.dll:0x111b610
extern bool g_bSkipClientNotify_115a342;            // src: client.dll:0x115a342
extern bool g_bNetworkActive_11574d8;               // src: client.dll:0x11574d8

static void DestroyConstants_Inline() {
    if (LoggingSystem_IsChannelEnabled(g_LogChanConstants_115ac8c, static_cast<LoggingSeverity_t>(1))) {
        LoggingSystem_Log(g_LogChanConstants_115ac8c, static_cast<LoggingSeverity_t>(1), "CDACGameConstants::DestroyConstants()\n");
    }
    delete g_pGameConstants_10aee68;
    g_pGameConstants_10aee68 = nullptr;
}

// client.dll:0x6c0950 (467 B)
void CDACNetwork_Client::DisconnectFromServer(int32_t nReason, const char* pszMsg) {
    DestroyConstants_Inline();
    if (m_hConnection != 0) {
        LoggingSeverity_t eSeverity = static_cast<LoggingSeverity_t>(2);
        if (nReason == 0 || static_cast<uint32_t>(nReason - 1000) <= 999u) {
            eSeverity = static_cast<LoggingSeverity_t>(1);
        }
        if (LoggingSystem_IsChannelEnabled(g_LogChanNetwork_11539e8, eSeverity)) {
            LoggingSystem_Log(
                g_LogChanNetwork_11539e8,
                eSeverity,
                "CDACNetwork_Client::DisconnectFromServer( %d, '%s' )\n",
                nReason,
                pszMsg ? pszMsg : "");
        }
        g_pNetDriver_111bde0->GetSockets()->CloseConnection(m_hConnection, nReason, pszMsg, false);
        m_hConnection = 0;
        if (!g_bSkipClientNotify_115a342) {
            g_pClientState_111b610->OnDisconnected();
        }
        UpdateConnectionState();
        ResetSession();
        m_bConnected = false;
        g_bNetworkActive_11574d8 = false;
    }
    panorama::UIEngine()->DispatchEvent(DACEvent_10a8bf4::MakeEvent(nullptr));
}
