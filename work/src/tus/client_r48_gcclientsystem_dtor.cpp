// src: RTTI (.?AVCGCClientSystem@@, .?AVCAutoGameSystem@@, .?AVIGameSystem@@, .?AVIMobileEventListener@@)
// client.dll r48 (build 552):
//   0x9367a0 (125 B) - CGCClientSystem::??_G

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

void operator delete(void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

extern "C" __declspec(dllimport) void UnregisterMobileEventListener(void* pListener);

class IGameSystem {
public:
    uint64_t m_Opaque08; // +0x08 // RULE-EXCEPTION: filler-member, opaque base field
    virtual ~IGameSystem() {}
};
static_assert(sizeof(IGameSystem) == 0x10, "IGameSystem size");

class CAutoGameSystem : public IGameSystem {
public:
    virtual ~CAutoGameSystem() override = default;
};
static_assert(sizeof(CAutoGameSystem) == 0x10, "CAutoGameSystem size");

class IMobileEventListener {
public:
    uint64_t m_Opaque08;   // +0x08 // RULE-EXCEPTION: filler-member, opaque listener field
    uint8_t m_bRegistered; // +0x10 (offset +0x20 in CGCClientSystem)
    uint8_t m_Pad11[7];    // +0x11..+0x18 // RULE-EXCEPTION: filler-member, alignment tail
    virtual ~IMobileEventListener() {
        if (m_bRegistered) {
            UnregisterMobileEventListener(this);
        }
    }
};
static_assert(sizeof(IMobileEventListener) == 0x18, "IMobileEventListener size");

struct CGCClientSystemMember {
    uint8_t m_Opaque00[0x380]; // RULE-EXCEPTION: filler-member, opaque GC client member
    ~CGCClientSystemMember();  // src: client.dll:0xa8ac40
};

class CGCClientSystem : public CAutoGameSystem, public IMobileEventListener {
public:
    uint64_t m_Opaque28;            // +0x28 // RULE-EXCEPTION: filler-member, opaque field
    CGCClientSystemMember m_Member; // +0x30..+0x3b0
    CGCClientSystem();
    virtual ~CGCClientSystem() override {}
};
static_assert(offsetof(CGCClientSystem, m_Member) == 0x30, "m_Member");
static_assert(sizeof(CGCClientSystem) == 0x3b0, "CGCClientSystem size");

CGCClientSystem::CGCClientSystem() {}
