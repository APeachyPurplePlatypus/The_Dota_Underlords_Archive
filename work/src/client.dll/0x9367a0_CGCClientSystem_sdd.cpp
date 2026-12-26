// src: RTTI (.?AVCGCClientSystem@@ in client.dll:0x9367a0, 125 B)
//      imp:tier0.dll!UnregisterMobileEventListener
//      client.dll:0xa8ac40 (member dtor)
// Canonical Source 2 CGCClientSystem scalar deleting dtor (size 0x3b0). Twin of server.dll:0x9dc680.

#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) void UnregisterMobileEventListener(void* pListener); // src: imp:tier0.dll!UnregisterMobileEventListener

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
    ~GCClientMember(); // src: client.dll:0xa8ac40
};

class IGameSystem {
public:
    virtual ~IGameSystem() {}
    uint8_t m_aPad[0x08]; // +0x08..+0x10 // RULE-EXCEPTION: filler-member, opaque IGameSystem base
};

class CGCClientSystem : public IGameSystem, public IMobileEventListener {
public:
    GCClientMember m_Member; // +0x30

    CGCClientSystem();
    ~CGCClientSystem() override {}
};
static_assert(offsetof(CGCClientSystem, m_Member) == 0x30, "m_Member");
static_assert(sizeof(CGCClientSystem) == 0x3b0, "CGCClientSystem size");

// Emit implicit scalar deleting dtor (client.dll:0x9367a0, 125 B)
CGCClientSystem::CGCClientSystem() {}
