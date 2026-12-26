// src: RTTI (.?AVCDACPlayerItemSlots@@ in server.dll:0x325f90, 297 B)
//      str "CDACPlayerLinkableComponent::~CDACPlayerLinkableComponent" (server.dll:0xdfc4e0)
//      str "m_vecParentPlayerSlots.IsEmpty()" (server.dll:0xdfc5b8)
//      imp tier0.dll!g_pMemAlloc, imp tier0.dll!AssertMsg_ConditionFailed
//      server.dll:0x1dd410 (member dtor at +0x38)
// Canonical Source 2 CDACPlayerItemSlots scalar deleting dtor (size 0x90).

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Realloc_Debug(void* pMem, size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void Free_Debug(void* pMem, const char* pFileName, int nLine) = 0;
    virtual void Free(void* pMem) = 0;
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

struct AssertInfo { const void* pAnchor; };
static int g_assertAnchor = 0; // src: server.dll:0xde67c0 anchor
extern "C" __declspec(dllimport) bool __cdecl AssertMsg_ConditionFailed(
    const AssertInfo* pInfo, const char* pFormat, const char* pFunc, const char* pExpr); // src: imp:tier0.dll!AssertMsg_ConditionFailed

template <typename T>
struct CServerUtlMemory {
    T* m_pMemory;               // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    void Purge() {
        if ((m_nGrowSize & static_cast<int32_t>(0xC0000000u)) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CServerUtlMemory() { Purge(); }
};

template <typename T>
struct CServerUtlVector {
    int32_t m_Size;                // +0x00
    uint32_t m_nAlign04;           // +0x04
    CServerUtlMemory<T> m_Memory;  // +0x08

    bool IsEmpty() const { return m_Size == 0; }

    ~CServerUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CServerUtlVector<int32_t>) == 0x18, "CServerUtlVector size");

struct CDACPlayerItemSlotsSub38 {
    uint8_t m_aData[0x58]; // +0x00..+0x58 // RULE-EXCEPTION: filler-member, opaque subobject destroyed at 0x1dd410
    ~CDACPlayerItemSlotsSub38(); // src: server.dll:0x1dd410
};
static_assert(sizeof(CDACPlayerItemSlotsSub38) == 0x58, "CDACPlayerItemSlotsSub38 size");

class CDACPlayerLinkableComponent {
public:
    CServerUtlVector<void*> m_vecParentPlayerSlots; // +0x08

    virtual ~CDACPlayerLinkableComponent() {
        if (!m_vecParentPlayerSlots.IsEmpty()) {
            static const AssertInfo s_info = { &g_assertAnchor };
            if (AssertMsg_ConditionFailed(
                    &s_info,
                    "Assertion Failed in function %s():\n%s",
                    "CDACPlayerLinkableComponent::~CDACPlayerLinkableComponent",
                    "m_vecParentPlayerSlots.IsEmpty()")) {
                __debugbreak();
            }
        }
    }
};
static_assert(offsetof(CDACPlayerLinkableComponent, m_vecParentPlayerSlots) == 0x08, "m_vecParentPlayerSlots");
static_assert(sizeof(CDACPlayerLinkableComponent) == 0x20, "CDACPlayerLinkableComponent size");

class CDACPlayerItemSlots : public CDACPlayerLinkableComponent {
public:
    CServerUtlVector<int32_t> m_vec20; // +0x20
    CDACPlayerItemSlotsSub38 m_Sub38;  // +0x38

    CDACPlayerItemSlots();
    ~CDACPlayerItemSlots() override = default;
};
static_assert(offsetof(CDACPlayerItemSlots, m_vec20) == 0x20, "m_vec20");
static_assert(offsetof(CDACPlayerItemSlots, m_Sub38) == 0x38, "m_Sub38");
static_assert(sizeof(CDACPlayerItemSlots) == 0x90, "CDACPlayerItemSlots size");

// Emit implicit scalar deleting dtor (server.dll:0x325f90, 297 B)
CDACPlayerItemSlots::CDACPlayerItemSlots() {}
