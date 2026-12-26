// src: RTTI (.?AVCDACServerGCSystem@@)
//      str "CDACLobby" @ 0xdfaa70, "CDACServerStaticLobby" @ 0xdfaad8, "CDACServerDynamicLobby" @ 0xdfab60
//      imp:tier0.dll!RegisterAssertionFailureListener
// Reconstructed CDACServerGCSystem::RegisterSOClasses (server.dll:0x31c190, 289 B).

#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) void __cdecl RegisterAssertionFailureListener(void* pListener);

// src: guess - engine server interface with GetAppID at vtable +0x218
class IVEngineServerGC {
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
    virtual void Slot64(); virtual void Slot65(); virtual void Slot66();
    virtual uint32_t GetAppID(); // +0x218
};

// src: guess - GCSDK shared object registration helpers
void RegisterSOType(int nTypeID, void* (*pfnCreate)(), uint32_t nFlags, const char* pszClassName,
                    const char* pszBuildCacheMsg, const char* pszCreateMsg, const char* pszUpdateMsg); // server.dll:0xb519a0

void* CreateCDACLobby();              // server.dll:0x375ac0
void* CreateCDACServerStaticLobby();  // server.dll:0x375ba0
void* CreateCDACServerDynamicLobby(); // server.dll:0x375bf0

extern IVEngineServerGC* engine;      // server.dll:0x12b5fb8
extern uint8_t g_bAssertionListenerRegistered; // server.dll:0x1270310
extern uint8_t g_AssertionListener[];          // server.dll:0x11ef220

struct CGCClientSystemSubobj {
    void Init(int nArg, bool bFlag); // server.dll:0xb4c2a0
};

class CDACServerGCSystem {
public:
    // src: guess - registers assertion listener and DAC shared object types
    void RegisterSOClasses(); // server.dll:0x31c190

    uint64_t m_nReserved00[0x30 / 8];
    CGCClientSystemSubobj m_GCClient; // +0x30
};
static_assert(offsetof(CDACServerGCSystem, m_GCClient) == 0x30, "m_GCClient");

void CDACServerGCSystem::RegisterSOClasses()
{
    uint32_t nAppID = engine->GetAppID();
    if (nAppID == 0xfa136 || engine->GetAppID() == 0xfa122) {
        if (!g_bAssertionListenerRegistered) {
            RegisterAssertionFailureListener(g_AssertionListener);
            g_bAssertionListenerRegistered = 1;
        }
    }

    RegisterSOType(0x65, &CreateCDACLobby, 0, "CDACLobby",
                   "BuildCacheSubscribed(CDACLobby)", "Create(CDACLobby)", "Update(CDACLobby)");
    RegisterSOType(0x69, &CreateCDACServerStaticLobby, 0, "CDACServerStaticLobby",
                   "BuildCacheSubscribed(CDACServerStaticLobby)", "Create(CDACServerStaticLobby)", "Update(CDACServerStaticLobby)");
    RegisterSOType(0x66, &CreateCDACServerDynamicLobby, 0, "CDACServerDynamicLobby",
                   "BuildCacheSubscribed(CDACServerDynamicLobby)", "Create(CDACServerDynamicLobby)", "Update(CDACServerDynamicLobby)");
    m_GCClient.Init(0, true);
}
