// src: RTTI (.?AVCGCClientSystem@@ in server.dll:0x9dc680, 154 B)
//      imp:steam_api64.dll!SteamAPI_UnregisterCallback
//      imp:tier0.dll!UnregisterMobileEventListener
//      server.dll:0xb42940 (member dtor)
// Canonical Source 2 CGCClientSystem scalar deleting dtor (size 0x3d8).

#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallback(void* pCallback); // src: imp:steam_api64.dll!SteamAPI_UnregisterCallback
extern "C" __declspec(dllimport) void UnregisterMobileEventListener(void* pListener); // src: imp:tier0.dll!UnregisterMobileEventListener

template <int N>
class CCallbackImpl {
public:
    virtual void Run(void* pvParam) {}
    uint8_t m_nCallbackFlags; // +0x08
    uint8_t m_aPad[0x07];     // +0x09..+0x10 // RULE-EXCEPTION: filler-member, opaque CCallbackBase tail
    uint8_t m_aExtra[0x18];   // +0x10..+0x28 // RULE-EXCEPTION: filler-member, opaque CCallback tail

    ~CCallbackImpl() {
        if (m_nCallbackFlags & 1) {
            SteamAPI_UnregisterCallback(this);
        }
    }
};
static_assert(sizeof(CCallbackImpl<1>) == 0x28, "CCallbackImpl size");

class IMobileEventListener {
public:
    virtual void Placeholder() {}
    uint8_t m_aPad[0x08];  // +0x08..+0x10 // RULE-EXCEPTION: filler-member, opaque alignment
    bool m_bRegistered;    // +0x10
    uint8_t m_aTail[0x0f]; // +0x11..+0x20 // RULE-EXCEPTION: filler-member, opaque listener tail

    ~IMobileEventListener() {
        if (m_bRegistered) {
            UnregisterMobileEventListener(this);
        }
    }
};

struct GCClientMember {
    uint8_t m_aData[0x380]; // RULE-EXCEPTION: filler-member, opaque member body
    ~GCClientMember(); // src: server.dll:0xb42940
};

class IGameSystem {
public:
    virtual ~IGameSystem() {}
    uint8_t m_aPad[0x08]; // +0x08..+0x10 // RULE-EXCEPTION: filler-member, opaque IGameSystem base
};

class CGCClientSystem : public IGameSystem, public IMobileEventListener {
public:
    GCClientMember m_Member;    // +0x30
    CCallbackImpl<1> m_Callback;// +0x3b0

    CGCClientSystem();
    ~CGCClientSystem() override {}
};
static_assert(offsetof(CGCClientSystem, m_Member) == 0x30, "m_Member");
static_assert(offsetof(CGCClientSystem, m_Callback) == 0x3b0, "m_Callback");
static_assert(sizeof(CGCClientSystem) == 0x3d8, "CGCClientSystem size");

// Emit implicit scalar deleting dtor (server.dll:0x9dc680, 154 B)
CGCClientSystem::CGCClientSystem() {}
