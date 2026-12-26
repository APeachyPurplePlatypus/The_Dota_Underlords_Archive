// src: RTTI (.?AVC_PropVRHand@@, .?AVCViewAngleAnimation@@, .?AVClientModeShared@@,
//      .?AVCEconItemDescription@@, .?AVC_DAC_Banner@@, .?AVIClientMode@@,
//      .?AVCGameEventListener@@, .?AVIGameEventListener2@@, .?AVIEconItemDescription@@)
// client.dll r44 ??_G batch 3 (5 functions, 1,263 B, build 552)
//   0x88b3f0 (308 B) - C_PropVRHand::??_G
//   0x8a9e10 (269 B) - CViewAngleAnimation::??_G
//   0x65f2d0 (191 B) - ClientModeShared::??_G
//   0x930cc0 (175 B) - CEconItemDescription::??_G
//   0x608980 (320 B) - C_DAC_Banner::??_G

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

void operator delete(void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

class IMemAllocMinimal {
public:
    virtual void* Alloc(size_t nSize) = 0;       // +0x00
    virtual void* Realloc(void*, size_t) = 0;    // +0x08
    virtual void Slot10() = 0;
    virtual void Slot18() = 0;
    virtual void Slot20() = 0;
    virtual void Free(void* pMem) = 0;           // +0x28
};

extern "C" __declspec(dllimport) IMemAllocMinimal* g_pMemAlloc; // src: tier0.dll!g_pMemAlloc

template <class T>
struct SimpleUtlMemory {
    T* m_pMemory;               // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    bool IsExternallyAllocated() const { return (m_nGrowSize & 0xc0000000) != 0; }

    void Purge() {
        if (!IsExternallyAllocated()) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~SimpleUtlMemory() { Purge(); }
};

template <class T>
struct SimpleUtlVector {
    int32_t m_Size;               // +0x00
    uint32_t m_Pad04;             // +0x04 // RULE-EXCEPTION: filler-member, alignment before m_Memory
    SimpleUtlMemory<T> m_Memory;  // +0x08

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }

    ~SimpleUtlVector() {
        Purge();
    }
};
static_assert(sizeof(SimpleUtlVector<int>) == 0x18, "SimpleUtlVector size");

template <class T>
struct SimpleUtlPtrVector {
    int32_t m_Size;                // +0x00
    uint32_t m_Pad04;              // +0x04 // RULE-EXCEPTION: filler-member, alignment before m_Memory
    SimpleUtlMemory<T*> m_Memory;  // +0x08

    void PurgeAndDeleteElements() {
        for (int32_t i = m_Size - 1; i >= 0; --i) {
            delete m_Memory.m_pMemory[i];
        }
        m_Size = 0;
        m_Memory.Purge();
    }

    ~SimpleUtlPtrVector() {
        PurgeAndDeleteElements();
    }
};
static_assert(sizeof(SimpleUtlPtrVector<void>) == 0x18, "SimpleUtlPtrVector size");

// ============================================================================
// 1. C_PropVRHand (client.dll:0x88b3f0, 308 B, sizeof=0x1048)
// ============================================================================
struct VRHandSubObject {
    uint8_t m_Opaque00[0x180]; // +0x00..+0x180 // RULE-EXCEPTION: filler-member, opaque subobject body
    ~VRHandSubObject();        // src: client.dll:0x88b530
};

class C_PropVRHandBase {
public:
    virtual ~C_PropVRHandBase(); // src: client.dll:0x88c000
    uint8_t m_Opaque08[0xe00];   // +0x08..+0xe08 // RULE-EXCEPTION: filler-member, opaque base body
};

class C_PropVRHand : public C_PropVRHandBase {
public:
    C_PropVRHand();
    virtual ~C_PropVRHand() = default;

    SimpleUtlVector<uint64_t> m_VecE08;  // +0xe08
    uint8_t m_OpaqueE20[0x68];           // +0xe20..+0xe88 // RULE-EXCEPTION: filler-member, opaque mid
    VRHandSubObject m_SubE88;            // +0xe88
    SimpleUtlVector<uint64_t> m_Vec1008; // +0x1008
    uint8_t m_Opaque1020[0x28];          // +0x1020..+0x1048 // RULE-EXCEPTION: filler-member, opaque tail
};
static_assert(offsetof(C_PropVRHand, m_VecE08) == 0xe08, "m_VecE08");
static_assert(offsetof(C_PropVRHand, m_SubE88) == 0xe88, "m_SubE88");
static_assert(offsetof(C_PropVRHand, m_Vec1008) == 0x1008, "m_Vec1008");
static_assert(sizeof(C_PropVRHand) == 0x1048, "C_PropVRHand size");

C_PropVRHand::C_PropVRHand() {}

// ============================================================================
// 2. CViewAngleAnimation (client.dll:0x8a9e10, 269 B, sizeof=0x510)
// ============================================================================
class IPredictionCopyable {
public:
    virtual void PredictionCopyable_Slot0();
};

class IParticlePropertyOuter {
public:
    virtual void ParticlePropertyOuter_Slot0();
};

class C_BaseEntity {
public:
    virtual ~C_BaseEntity(); // src: client.dll:0x7c4ba0
    uint8_t m_Opaque08[0x30]; // +0x08..+0x38 // RULE-EXCEPTION: filler-member, opaque entity prefix
};

class C_BaseEntityVA : public C_BaseEntity, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    uint8_t m_Opaque48[0x490]; // +0x48..+0x4d8 // RULE-EXCEPTION: filler-member, opaque entity body
};
static_assert(sizeof(C_BaseEntityVA) == 0x4d8, "C_BaseEntityVA size");

struct ViewAngleEntry {
    uint8_t m_Opaque00[0x20]; // +0x00..+0x20 // RULE-EXCEPTION: filler-member, opaque 0x20 entry
};
static_assert(sizeof(ViewAngleEntry) == 0x20, "ViewAngleEntry size");

class CViewAngleAnimation : public C_BaseEntityVA {
public:
    virtual ~CViewAngleAnimation();

    uint64_t m_Opaque4d8;                     // +0x4d8 // RULE-EXCEPTION: filler-member, opaque prefix
    SimpleUtlPtrVector<ViewAngleEntry> m_Keys; // +0x4e0
    uint8_t m_Opaque4f8[0x18];                // +0x4f8..+0x510 // RULE-EXCEPTION: filler-member, opaque tail
};
static_assert(offsetof(CViewAngleAnimation, m_Keys) == 0x4e0, "m_Keys");
static_assert(sizeof(CViewAngleAnimation) == 0x510, "CViewAngleAnimation size");

CViewAngleAnimation::~CViewAngleAnimation() {}

// ============================================================================
// 3. ClientModeShared (client.dll:0x65f2d0, 191 B, sizeof=0x40)
// ============================================================================
class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class IGameEventManager2Minimal {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04();
    virtual void RemoveListener(IGameEventListener2* pListener); // slot 5 (+0x28)
};

extern IGameEventManager2Minimal* g_pGameEventManager2; // src: client.dll:0x118d6a0

class CGameEventListener : public IGameEventListener2 {
public:
    ~CGameEventListener() {
        if (m_bRegisteredForEvents) {
            if (g_pGameEventManager2) {
                g_pGameEventManager2->RemoveListener(this);
            }
            m_bRegisteredForEvents = false;
        }
    }
    bool m_bRegisteredForEvents; // +0x08
};

class IClientMode {
public:
    virtual ~IClientMode() {}
};

struct ClientModeSubObject {
    uint8_t m_Opaque00[0x20]; // +0x00..+0x20 // RULE-EXCEPTION: filler-member, opaque 0x20 subobject
    ~ClientModeSubObject();   // src: client.dll:0x70d160
};
static_assert(sizeof(ClientModeSubObject) == 0x20, "ClientModeSubObject size");

template <class T>
struct SimpleOwnedPtr {
    T* m_pObject;
    ~SimpleOwnedPtr() {
        T* p = m_pObject;
        m_pObject = nullptr;
        delete p;
    }
};

class ClientModeShared : public IClientMode, public CGameEventListener {
public:
    virtual ~ClientModeShared();

    uint8_t m_Opaque18[0x20];                 // +0x18..+0x38 // RULE-EXCEPTION: filler-member, opaque mid
    SimpleOwnedPtr<ClientModeSubObject> m_Sub38; // +0x38
};
static_assert(offsetof(ClientModeShared, m_Sub38) == 0x38, "m_Sub38");
static_assert(sizeof(ClientModeShared) == 0x40, "ClientModeShared size");

ClientModeShared::~ClientModeShared() {}

// ============================================================================
// 4. CEconItemDescription (client.dll:0x930cc0, 175 B, sizeof=0x60)
// ============================================================================
struct EconDescHeader {
    uint8_t m_Opaque00[0x20]; // +0x00..+0x20 // RULE-EXCEPTION: filler-member, opaque header
    ~EconDescHeader();        // src: client.dll:0x924e00
};

struct EconDescSubVector {
    uint8_t m_Opaque00[0x18]; // +0x00..+0x18 // RULE-EXCEPTION: filler-member, opaque subvector
    ~EconDescSubVector();     // src: client.dll:0x922d40
};

class IEconItemDescription {
public:
    virtual ~IEconItemDescription() {}
    EconDescHeader m_Header; // +0x08
};

class CEconItemDescription : public IEconItemDescription {
public:
    CEconItemDescription();
    virtual ~CEconItemDescription() = default;

    EconDescSubVector m_Sub28;           // +0x28
    SimpleUtlVector<uint64_t> m_Vec40;   // +0x40
    uint64_t m_Opaque58;                 // +0x58 // RULE-EXCEPTION: filler-member, opaque tail
};
static_assert(offsetof(CEconItemDescription, m_Sub28) == 0x28, "m_Sub28");
static_assert(offsetof(CEconItemDescription, m_Vec40) == 0x40, "m_Vec40");
static_assert(sizeof(CEconItemDescription) == 0x60, "CEconItemDescription size");

CEconItemDescription::CEconItemDescription() {}

// ============================================================================
// 5. C_DAC_Banner (client.dll:0x608980, 320 B, sizeof=0xcb0)
// ============================================================================
struct BannerSubB28 {
    uint8_t m_Opaque00[0x130]; // +0x00..+0x130 // RULE-EXCEPTION: filler-member, opaque subobject
    ~BannerSubB28();           // src: client.dll:0x077a80
};

struct BannerSubC58 {
    uint8_t m_Opaque00[0x28]; // +0x00..+0x28 // RULE-EXCEPTION: filler-member, opaque subobject
    ~BannerSubC58();          // src: client.dll:0x60d6f0
};

class C_DAC_BannerBase {
public:
    virtual ~C_DAC_BannerBase(); // src: client.dll:0x6e3b30
    uint8_t m_Opaque08[0xb20];   // +0x08..+0xb28 // RULE-EXCEPTION: filler-member, opaque base body
};

class C_DAC_Banner : public C_DAC_BannerBase {
public:
    C_DAC_Banner();
    virtual ~C_DAC_Banner() = default;

    BannerSubB28 m_SubB28;               // +0xb28
    BannerSubC58 m_SubC58;               // +0xc58
    SimpleUtlVector<uint64_t> m_VecC80;  // +0xc80
    SimpleUtlVector<uint64_t> m_VecC98;  // +0xc98
};
static_assert(offsetof(C_DAC_Banner, m_SubB28) == 0xb28, "m_SubB28");
static_assert(offsetof(C_DAC_Banner, m_SubC58) == 0xc58, "m_SubC58");
static_assert(offsetof(C_DAC_Banner, m_VecC80) == 0xc80, "m_VecC80");
static_assert(offsetof(C_DAC_Banner, m_VecC98) == 0xc98, "m_VecC98");
static_assert(sizeof(C_DAC_Banner) == 0xcb0, "C_DAC_Banner size");

C_DAC_Banner::C_DAC_Banner() {}
