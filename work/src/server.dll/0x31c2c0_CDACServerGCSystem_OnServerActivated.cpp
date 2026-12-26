// src: RTTI (.?AVCDACServerGCSystem@@)
//      str "SV:  CDOTAGCServerSystem - couldn't add listener because Steam wasn't ready\n" @ 0xdfac40
//      str "SV:  CDOTAGCServerSystem - adding listener\n" @ 0xdfab78
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled, imp:tier0.dll!LoggingSystem_Log
// Reconstructed CDACServerGCSystem::OnServerActivated (server.dll:0x31c2c0, 270 B).

#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) bool __cdecl LoggingSystem_IsChannelEnabled(int nChannelID, int nSeverity);
extern "C" __declspec(dllimport) void __cdecl LoggingSystem_Log(int nChannelID, int nSeverity, const char* pszFmt, ...);

enum EAccountType {
    k_EAccountTypeInvalid = 0,
    k_EAccountTypeIndividual = 1,
    k_EAccountTypeMultiseat = 2,
    k_EAccountTypeGameServer = 3,
    k_EAccountTypeAnonGameServer = 4,
    k_EAccountTypePending = 5,
    k_EAccountTypeContentServer = 6,
    k_EAccountTypeClan = 7,
    k_EAccountTypeChat = 8,
    k_EAccountTypeConsoleUser = 9,
    k_EAccountTypeAnonUser = 10,
    k_EAccountTypeMax = 11,
};

enum EUniverse {
    k_EUniverseInvalid = 0,
    k_EUniversePublic = 1,
    k_EUniverseBeta = 2,
    k_EUniverseInternal = 3,
    k_EUniverseDev = 4,
    k_EUniverseMax = 5,
};

// src: Steamworks steamclientpublic.h CSteamID layout and IsValid()
class CSteamID {
public:
    union SteamID_t {
        struct SteamIDComponent_t {
            uint32_t m_unAccountID : 32;
            unsigned int m_unAccountInstance : 20;
            unsigned int m_EAccountType : 4;
            EUniverse m_EUniverse : 8;
        } m_comp;
        uint64_t m_unAll64Bits;
    } m_steamid;

    bool IsValid() const {
        if (m_steamid.m_comp.m_EAccountType <= k_EAccountTypeInvalid || m_steamid.m_comp.m_EAccountType >= k_EAccountTypeMax)
            return false;
        if (m_steamid.m_comp.m_EUniverse <= k_EUniverseInvalid || m_steamid.m_comp.m_EUniverse >= k_EUniverseMax)
            return false;
        if (m_steamid.m_comp.m_EAccountType == k_EAccountTypeIndividual) {
            if (m_steamid.m_comp.m_unAccountID == 0 || m_steamid.m_comp.m_unAccountInstance != 1)
                return false;
        }
        if (m_steamid.m_comp.m_EAccountType == k_EAccountTypeClan) {
            if (m_steamid.m_comp.m_unAccountID == 0 || m_steamid.m_comp.m_unAccountInstance != 0)
                return false;
        }
        if (m_steamid.m_comp.m_EAccountType == k_EAccountTypeGameServer) {
            if (m_steamid.m_comp.m_unAccountID == 0)
                return false;
        }
        return true;
    }
};

// src: guess - engine server interface with GetGameServerSteamID at vtable +0x2b8
class IVEngineServerSteamID {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47();
    virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51();
    virtual void Slot52(); virtual void Slot53(); virtual void Slot54(); virtual void Slot55();
    virtual void Slot56(); virtual void Slot57(); virtual void Slot58(); virtual void Slot59();
    virtual void Slot60(); virtual void Slot61(); virtual void Slot62(); virtual void Slot63();
    virtual void Slot64(); virtual void Slot65(); virtual void Slot66(); virtual void Slot67();
    virtual void Slot68(); virtual void Slot69(); virtual void Slot70(); virtual void Slot71();
    virtual void Slot72(); virtual void Slot73(); virtual void Slot74(); virtual void Slot75();
    virtual void Slot76(); virtual void Slot77(); virtual void Slot78(); virtual void Slot79();
    virtual void Slot80(); virtual void Slot81(); virtual void Slot82(); virtual void Slot83();
    virtual void Slot84(); virtual void Slot85(); virtual void Slot86();
    virtual const CSteamID* GetGameServerSteamID(CSteamID* pOut); // +0x2b8
};

struct CGCClientBase {
    uint64_t m_nReserved00[0x30 / 8];
    uint8_t m_SOCacheClient; // +0x30
};
void AddSharedObjectListener(void* pGCClientSOCache, void* pListener); // server.dll:0xb43bc0
void OnServerActivatedPost(); // server.dll:0x39efb0

extern IVEngineServerSteamID* engine; // server.dll:0x12b5fb8
extern int32_t g_nLogChannelGC;                // server.dll:0x127ebec
extern CGCClientBase* g_pGCClient;             // server.dll:0x12bdac8

class CDACServerGCSystem {
public:
    // src: guess - attaches SOCache listener using server SteamID once Steam is ready
    void OnServerActivated(); // server.dll:0x31c2c0

    uint64_t m_nReserved00[0x3d8 / 8];
    uint8_t m_SOListener;              // +0x3d8
    uint64_t m_nReserved3E0[0x40 / 8]; // +0x3e0..+0x420
    CSteamID m_ServerSteamID;          // +0x420
};
static_assert(offsetof(CDACServerGCSystem, m_SOListener) == 0x3d8, "m_SOListener");
static_assert(offsetof(CDACServerGCSystem, m_ServerSteamID) == 0x420, "m_ServerSteamID");

void CDACServerGCSystem::OnServerActivated()
{
    {
        CSteamID tmpID;
        m_ServerSteamID = *engine->GetGameServerSteamID(&tmpID);
    }
    if (m_ServerSteamID.IsValid()) {
        if (LoggingSystem_IsChannelEnabled(g_nLogChannelGC, 0)) {
            LoggingSystem_Log(g_nLogChannelGC, 0, "SV:  CDOTAGCServerSystem - adding listener\n");
        }
        AddSharedObjectListener(&g_pGCClient->m_SOCacheClient, &m_SOListener);
    } else {
        if (LoggingSystem_IsChannelEnabled(g_nLogChannelGC, 2)) {
            LoggingSystem_Log(g_nLogChannelGC, 2, "SV:  CDOTAGCServerSystem - couldn't add listener because Steam wasn't ready\n");
        }
    }
    OnServerActivatedPost();
}
