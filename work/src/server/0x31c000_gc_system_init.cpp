// src: RTTI (.?AVCDACServerGCSystem@@)
//      str "item_schema_initialized" @ 0xdfaa58
//      str "Unable to establish a connection to the GC to enter matchmaking" @ 0xdfa9e0
//      imp:tier0.dll!RegisterMobileEventListener, imp:vstdlib.dll!RandomInt
// Reconstructed CDACServerGCSystem::Init (server.dll:0x31c000, 231 B).

#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) void __cdecl RegisterMobileEventListener(void* pListener);
extern "C" __declspec(dllimport) int __cdecl RandomInt(int iLow, int iHigh);

// src: Source 2 ConVar layout (server_entities.h:408) with m_nValue at +0x58
struct ConVarGC {
    void* m_pVTable;               // +0x00
    ConVarGC* m_pNext;             // +0x08
    bool m_bRegistered;            // +0x10
    const char* m_pszName;         // +0x18
    const char* m_pszHelpString;   // +0x20
    uint64_t m_nFlags;             // +0x28
    void* m_pChangeCallback;       // +0x30
    ConVarGC* m_pParent;           // +0x38
    const char* m_pszDefaultValue; // +0x40
    const char* m_pszString;       // +0x48
    uint32_t m_StringLength;       // +0x50
    float m_fValue;                // +0x54
    int32_t m_nValue;              // +0x58
};
static_assert(offsetof(ConVarGC, m_nValue) == 0x58, "ConVarGC::m_nValue");

// src: guess - game event manager interface with AddListener at vtable +0x18
class IGameEventManager2 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual int AddListener(void* pListener, const char* pszName, bool bServerSide); // +0x18
};

// src: guess - item schema singleton helper
struct CItemSchemaMgr {
    void Init(); // server.dll:0x18f270
};

CItemSchemaMgr* GetItemSchemaMgr(); // server.dll:0x18f110
namespace GCSDK {
class CRTimeClockOps {
public:
    static void UpdateRealTime(); // server.dll:0xb41cd0
};
}
bool GetIsMode2();                  // server.dll:0xbfefc0

// src: server.dll:0xbdc7b0 (CUtlString::operator=(const char*))
class CUtlString {
public:
    CUtlString& operator=(const char* pszString); // server.dll:0xbdc7b0
    void* m_pData;
};

// src: guess - primary IGameSystem base of size 0x10
class IBaseGameSystem {
public:
    virtual bool Init(); // +0x00
    uint64_t m_nBaseState; // +0x08
};

// src: guess - secondary base at +0x10 for mobile event listener
class IMobileEventListener {
public:
    virtual ~IMobileEventListener();
};

extern IGameEventManager2* g_pGameEventManager; // server.dll:0x12b3870

// src: guess - IGameEventListener2 subobject at +0x3e0
struct CGameEventListenerSubobj {
    void* m_pVTable;
    bool m_bRegisteredForEvents; // +0x08
    uint64_t m_nReserved10;

    int ListenForGameEvent(const char* pszEventName) {
        IGameEventManager2* pMgr = g_pGameEventManager;
        m_bRegisteredForEvents = true;
        return pMgr->AddListener(this, pszEventName, true);
    }
};

extern ConVarGC* g_pGCConnectTimeoutMinutes;    // server.dll:0x1275d38
extern ConVarGC* g_pGCWatchdogRandomSeconds;    // server.dll:0x1275f78
extern int32_t g_nServerClockSeconds;           // server.dll:0x1253e7c

class CDACServerGCSystem : public IBaseGameSystem, public IMobileEventListener {
public:
    virtual bool Init() override; // server.dll:0x31c000

    void SetWatchdogTimeout(int32_t nMinutes, const char* pszReason);

    uint64_t m_nGCStateWords[0x3c8 / 8];         // +0x18..+0x3e0
    CGameEventListenerSubobj m_EventListener;    // +0x3e0
    uint32_t m_nRestartState;                    // +0x3f8
    int32_t m_nNextRestartTime;                  // +0x3fc
    int32_t m_nWatchdogTime;                     // +0x400
    uint32_t m_nWatchdogFlags;                   // +0x404
    CUtlString m_strWatchdogReason;              // +0x408
    uint64_t m_nSentinelState[0x37 / 8];         // +0x410..+0x440
    int32_t m_nSchemaEventListenerResult;        // +0x440
};
static_assert(offsetof(CDACServerGCSystem, m_EventListener) == 0x3e0, "m_EventListener");
static_assert(offsetof(CDACServerGCSystem, m_nNextRestartTime) == 0x3fc, "m_nNextRestartTime");
static_assert(offsetof(CDACServerGCSystem, m_nWatchdogTime) == 0x400, "m_nWatchdogTime");
static_assert(offsetof(CDACServerGCSystem, m_strWatchdogReason) == 0x408, "m_strWatchdogReason");
static_assert(offsetof(CDACServerGCSystem, m_nSchemaEventListenerResult) == 0x440, "m_nSchemaEventListenerResult");

void CDACServerGCSystem::SetWatchdogTimeout(int32_t nMinutes, const char* pszReason)
{
    int32_t nSeconds = nMinutes * 60;
    if (GetIsMode2()) {
        if (nSeconds < 0) {
            m_nWatchdogTime = 0;
        } else {
            int32_t nMaxRand = g_pGCWatchdogRandomSeconds->m_nValue;
            int32_t nClamped = (nMaxRand < 0) ? 0 : nMaxRand;
            int32_t nRand = RandomInt(0, nClamped);
            m_nWatchdogTime = g_nServerClockSeconds + nRand + nSeconds;
            m_strWatchdogReason = pszReason;
        }
    }
}

bool CDACServerGCSystem::Init()
{
    RegisterMobileEventListener(static_cast<IMobileEventListener*>(this));
    m_nSchemaEventListenerResult = m_EventListener.ListenForGameEvent("item_schema_initialized");
    GetItemSchemaMgr()->Init();
    GCSDK::CRTimeClockOps::UpdateRealTime();
    SetWatchdogTimeout(g_pGCConnectTimeoutMinutes->m_nValue, "Unable to establish a connection to the GC to enter matchmaking");
    m_nNextRestartTime = RandomInt(0x2a300, 0x3f480) + g_nServerClockSeconds;
    return true;
}
