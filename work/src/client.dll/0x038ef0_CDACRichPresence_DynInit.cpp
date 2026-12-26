// src: RTTI (.?AVCDACRichPresence@@, .?AV?$CCallback@VCDACRichPresence@@UPersonaStateChange_t@@$0A@@@,
//      .?AV?$CCallback@VCDACRichPresence@@UFriendRichPresenceUpdate_t@@$0A@@@);
//      disasm client.dll:0x038ef0 (176 B) - dynamic initializer for g_DACRichPresence (client.dll:0x10af210)

#include <stddef.h>
#include <stdint.h>

#include "source2/entity_common.h"
#include "source2/gameeventlistener.h"
#include "source2/tier1/utlhashtable.h"
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlstring.h"

extern "C" {
__declspec(dllimport) void SteamAPI_RegisterCallback(void* pCallback, int iCallback);
__declspec(dllimport) void SteamAPI_UnregisterCallback(void* pCallback);
}

struct PersonaStateChange_t {
    enum { k_iCallback = 304 };
    uint64_t m_ulSteamID;
    int m_nChangeFlags;
};

struct FriendRichPresenceUpdate_t {
    enum { k_iCallback = 336 };
    uint64_t m_steamIDFriend;
    uint32_t m_nAppID;
};

class CCallbackBase {
public:
    CCallbackBase() : m_nCallbackFlags(0), m_iCallback(0) {}
    virtual void Run(void* pvParam) = 0;
    virtual void Run(void* pvParam, bool bIOFailure, uint64_t hSteamAPICall) = 0;
    virtual int GetCallbackSizeBytes() = 0;

protected:
    uint8_t m_nCallbackFlags;
    int m_iCallback;
};

template <class T, class P, bool bGameserver = false>
class CCallback : public CCallbackBase {
public:
    typedef void (T::*func_t)(P*);

    CCallback(T* pObj, func_t func) : m_pObj(pObj), m_Func(func) {
        SteamAPI_RegisterCallback(this, P::k_iCallback);
    }

    ~CCallback() {
        if (m_nCallbackFlags & 1) {
            SteamAPI_UnregisterCallback(this);
        }
    }

    virtual void Run(void* pvParam) override { (m_pObj->*m_Func)(static_cast<P*>(pvParam)); }
    virtual void Run(void* pvParam, bool, uint64_t) override { (m_pObj->*m_Func)(static_cast<P*>(pvParam)); }
    virtual int GetCallbackSizeBytes() override { return sizeof(P); }

private:
    T* m_pObj;
    func_t m_Func;
};

class CDACRichPresence : public CAutoGameSystem, public CGameEventListener {
public:
    CDACRichPresence()
        : m_nRichPresenceMode(0)
        , m_ulPartySteamID(0)
        , m_bInParty(false)
        , m_bDirty(false)
        , m_PendingQueries(32)
        , m_flLastFrameTime(0.0)
        , m_flNextFriendRefreshTime(0.0)
        , m_flLastSelfUpdateTime(0.0)
        , m_flLastQueryTime(0.0)
        , m_cbPersonaStateChange(this, &CDACRichPresence::OnPersonaStateChange)
        , m_cbFriendRichPresenceUpdate(this, &CDACRichPresence::OnFriendRichPresenceUpdate) {}

    ~CDACRichPresence(); // src: client.dll:0x6c6490
    void FireGameEvent(IGameEvent* event) override; // src: client.dll:0x6d86cc

    void OnPersonaStateChange(PersonaStateChange_t* pParam);            // src: client.dll:0x6c7be0
    void OnFriendRichPresenceUpdate(FriendRichPresenceUpdate_t* pParam); // src: client.dll:0x6c7be0

    uint64_t m_nRichPresenceMode;                                        // +0x020
    CUtlString m_sRichPresenceDisplay;                                   // +0x028
    CUtlString m_sRichPresenceParams[5];                                 // +0x030
    uint64_t m_ulPartySteamID;                                           // +0x058
    bool m_bInParty;                                                     // +0x060
    bool m_bDirty;                                                       // +0x061
    CUtlMap<uint64_t, void*, int, CDefLess<uint64_t>> m_mapFriends;      // +0x068
    CUtlHashtable<uint32_t, uint32_t> m_PendingQueries;                  // +0x098
    double m_flLastFrameTime;                                            // +0x0b8
    double m_flNextFriendRefreshTime;                                    // +0x0c0
    double m_flLastSelfUpdateTime;                                       // +0x0c8
    double m_flLastQueryTime;                                            // +0x0d0
    CCallback<CDACRichPresence, PersonaStateChange_t> m_cbPersonaStateChange; // +0x0d8
    CCallback<CDACRichPresence, FriendRichPresenceUpdate_t> m_cbFriendRichPresenceUpdate; // +0x100
};
static_assert(offsetof(CDACRichPresence, m_sRichPresenceDisplay) == 0x028, "m_sRichPresenceDisplay");
static_assert(offsetof(CDACRichPresence, m_mapFriends) == 0x068, "m_mapFriends");
static_assert(offsetof(CDACRichPresence, m_PendingQueries) == 0x098, "m_PendingQueries");
static_assert(offsetof(CDACRichPresence, m_flLastFrameTime) == 0x0b8, "m_flLastFrameTime");
static_assert(offsetof(CDACRichPresence, m_cbPersonaStateChange) == 0x0d8, "m_cbPersonaStateChange");
static_assert(offsetof(CDACRichPresence, m_cbFriendRichPresenceUpdate) == 0x100, "m_cbFriendRichPresenceUpdate");
static_assert(sizeof(CDACRichPresence) == 0x128, "CDACRichPresence size");

CDACRichPresence g_DACRichPresence;
