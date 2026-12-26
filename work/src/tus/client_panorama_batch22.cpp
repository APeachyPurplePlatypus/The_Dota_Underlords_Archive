// Reconstructed Source 2 client.dll resource/entity/UI helpers batch 22 (gem-w1, r16)
// Canonical recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

class IMemAllocB22 {
public:
    virtual void v00() = 0;
    virtual void* Alloc(size_t nSize) = 0;                    // slot 1 (+0x08)
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void Free(void* pMem) = 0;                        // slot 5 (+0x28)
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void FreeAligned(uint8_t nTag, void* pMem) = 0;   // slot 10 (+0x50)
};

extern "C" __declspec(dllimport) IMemAllocB22* g_pMemAlloc; // src: tier0.dll!g_pMemAlloc

void* operator new(size_t nSize); // src: client.dll:0x8d90d0

// =============================================================================
// 1. Sub-handle lookup helper (client.dll:0xaf13b0, 246 B; twin srv:0xba2330)
// =============================================================================
struct SHandleIdB22 {
    int32_t m_nIndex;
};

class ISubItemB22 {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual int32_t GetKey(int32_t nArg) = 0;           // slot 25 (+0xc8)
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual bool CheckFlags(int32_t nMask) = 0;         // slot 33 (+0x108)
};

class CSubContainerB22;

class CSubOwnerB22 {
public:
    SHandleIdB22* GetFirst(SHandleIdB22* pOut);                            // src: client.dll:0xaec040
    SHandleIdB22* GetNext(SHandleIdB22* pOut, int32_t nPrev);              // src: client.dll:0xaee4c0
    bool IsValidSlot(int32_t nSlot);                                       // src: client.dll:0xaee060
    ISubItemB22* GetItem(int32_t nSlot);                                   // src: client.dll:0xaef2b0
    void InitItem(int32_t nSlot);                                          // src: client.dll:0xaf1940
    CSubContainerB22* GetContainer();                                      // src: client.dll:0xaeff40
};

class CSubContainerB22 {
public:
    SHandleIdB22* FindByKey(SHandleIdB22* pOut, int32_t nKey, int32_t nHint); // src: client.dll:0xaf14b0
};

// src: guess - finds handle matching key within owner or delegates to container (client.dll:0xaf13b0)
SHandleIdB22* FindSubHandleByKeyB22(SHandleIdB22* pOut, CSubOwnerB22* pOwner, int32_t nKey, int32_t nHint) {
    if (!pOwner) {
        pOut->m_nIndex = 0;
    } else {
        SHandleIdB22 h;
        if (pOwner->GetFirst(&h)->m_nIndex == -1) {
            pOut->m_nIndex = -1;
        } else if (pOwner->GetNext(&h, 0)->m_nIndex == -1) {
            if (pOwner->IsValidSlot(0)) {
                ISubItemB22* pItem = pOwner->GetItem(0);
                if (!pItem->CheckFlags(0x1000)) {
                    pOwner->InitItem(0);
                }
                pOut->m_nIndex = (pItem->GetKey(0) == nKey) ? 0 : -1;
            } else {
                pOut->m_nIndex = (nKey == 0) ? 0 : -1;
            }
        } else {
            pOwner->GetContainer()->FindByKey(pOut, nKey, nHint);
        }
    }
    return pOut;
}

// =============================================================================
// 2-4. Resource handle ref/binding helpers (0xaf2ab0, 181 B; 0xaf3e90, 185 B; 0xaf3f50, 230 B)
// =============================================================================
struct SResourceBindingB22 {
    void* m_pData;          // +0x00
    uint64_t m_Reserved08;  // +0x08
    uint32_t m_nFlags;      // +0x10 (bit 5 = 0x20 tracked)
    uint32_t m_Reserved14;  // +0x14
    long m_nRefCount;       // +0x18
};
static_assert(offsetof(SResourceBindingB22, m_nFlags) == 0x10, "m_nFlags");
static_assert(offsetof(SResourceBindingB22, m_nRefCount) == 0x18, "m_nRefCount");

class IResourceSystemB22 {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void DestroyBinding(SResourceBindingB22* pBinding) = 0;                          // slot 2 (+0x10)
    virtual void OnAddRef(SResourceBindingB22* pBinding, int32_t nMode, void* pHandle) = 0;  // slot 3 (+0x18)
    virtual void OnRelease(SResourceBindingB22* pBinding, int32_t nMode, void* pHandle) = 0; // slot 4 (+0x20)
};

extern IResourceSystemB22* g_pResourceSystemB22; // src: client.dll:0x111bc68
extern void FreeAuxResourceB22(void* pAux);      // src: client.dll:0x286480

struct SResourceHandleCoreB22 {
    SResourceBindingB22* m_pBinding; // +0x00

    void Release() {
        if (m_pBinding && g_pResourceSystemB22) {
            if (m_pBinding->m_nFlags & 0x20) {
                g_pResourceSystemB22->OnRelease(m_pBinding, 2, this);
            }
            _InterlockedDecrement(&m_pBinding->m_nRefCount);
            if (g_pResourceSystemB22 && m_pBinding->m_nRefCount == 0) {
                g_pResourceSystemB22->DestroyBinding(m_pBinding);
            }
        }
        m_pBinding = nullptr;
    }

    ~SResourceHandleCoreB22() {
        Release();
    }
};

struct CResourceHandleB22 : public SResourceHandleCoreB22 {
    void* m_pBuffer;                 // +0x08
    void* m_pAux;                    // +0x10
    bool m_bOwnsBuffer;              // +0x18
    uint8_t m_bFlag19;               // +0x19
    uint16_t m_Reserved1A;           // +0x1a
    float m_flField1C;               // +0x1c
    float m_flField20;               // +0x20
    uint32_t m_Reserved24;           // +0x24

    void ReleaseBinding() {
        Release();
    }

    void AddRefBinding(SResourceBindingB22* pBinding) {
        m_pBinding = pBinding;
        if (pBinding) {
            if (pBinding->m_nFlags & 0x20) {
                g_pResourceSystemB22->OnAddRef(pBinding, 2, this);
            }
            _InterlockedIncrement(&m_pBinding->m_nRefCount);
        }
    }

    void ClearOwnedData() {
        if (m_bOwnsBuffer) {
            if (m_pBuffer) {
                uintptr_t aligned = reinterpret_cast<uintptr_t>(m_pBuffer) & ~static_cast<uintptr_t>(7);
                void* pRaw = *reinterpret_cast<void**>(aligned - 8);
                g_pMemAlloc->FreeAligned(0x37, pRaw);
            }
            if (m_pAux) {
                FreeAuxResourceB22(m_pAux);
            }
        }
        m_pBuffer = nullptr;
        m_pAux = nullptr;
        m_bOwnsBuffer = false;
    }

    // src: guess - clears owned buffer/aux and releases resource binding (client.dll:0xaf2ab0)
    void Reset();

    // src: guess - destructor variant clearing buffer/aux and releasing binding (client.dll:0xaf3e90)
    ~CResourceHandleB22();

    // src: guess - transfers ownership of binding and buffer to destination handle (client.dll:0xaf3f50)
    void MoveTo(CResourceHandleB22* pDst);
};
static_assert(offsetof(CResourceHandleB22, m_bFlag19) == 0x19, "m_bFlag19");
static_assert(offsetof(CResourceHandleB22, m_Reserved24) == 0x24, "m_Reserved24");

void CResourceHandleB22::Reset() {
    ClearOwnedData();
    Release();
    m_bFlag19 = 0;
}

CResourceHandleB22::~CResourceHandleB22() {
    ClearOwnedData();
    // Base SResourceHandleCoreB22::~SResourceHandleCoreB22 releases m_pBinding
    m_bFlag19 = 0;
}

void CResourceHandleB22::MoveTo(CResourceHandleB22* pDst) {
    pDst->ReleaseBinding();
    pDst->AddRefBinding(m_pBinding);
    pDst->m_pBuffer = m_pBuffer;
    pDst->m_pAux = m_pAux;
    pDst->m_bOwnsBuffer = m_bOwnsBuffer;
    pDst->m_bFlag19 = m_bOwnsBuffer ? 1 : 0;
    pDst->m_flField1C = m_flField1C;
    pDst->m_flField20 = m_flField20;
    pDst->m_Reserved24 = m_Reserved24;
    m_pBuffer = nullptr;
    m_pAux = nullptr;
    m_bOwnsBuffer = false;
}

// =============================================================================
// 5. Object factory helper (client.dll:0xaf52b0, 108 B; 3 twins)
// =============================================================================
struct SRefHandleB22 {
    uint32_t m_nLow;
    uint32_t m_nHigh;

    bool operator==(const SRefHandleB22& other) const {
        return m_nLow == other.m_nLow && m_nHigh == other.m_nHigh;
    }
};

extern uint16_t g_DefaultTagB22;        // src: client.dll:0x104b950
extern SRefHandleB22 g_InvalidRefB22;   // src: client.dll:0x1052a50
extern void* g_pFactoryVTableB22;       // src: client.dll:0xcbd5f0

struct SFactoryMemberB22 {
    uint8_t m_Data[0x38]; // RULE-EXCEPTION: filler-member, opaque factory body
    void Init(void* pArg); // src: client.dll:0xaf4dd0
};

struct SFactoryBaseB22 {
    void* m_pVTable;          // +0x00
    uint16_t m_nTag;          // +0x08
    uint16_t m_Reserved0A;    // +0x0a
    SRefHandleB22 m_Handle;   // +0x0c
    uint32_t m_Reserved14;    // +0x14

    SFactoryBaseB22()
        : m_nTag(g_DefaultTagB22)
        , m_Handle(g_InvalidRefB22) {}
};

struct SFactoryObjectB22 : public SFactoryBaseB22 {
    SFactoryMemberB22 m_Body; // +0x18
    void* m_pExtra;           // +0x50

    explicit SFactoryObjectB22(void* pArg) {
        m_pVTable = &g_pFactoryVTableB22;
        m_pExtra = nullptr;
        m_Body.Init(pArg);
    }
};
static_assert(sizeof(SFactoryObjectB22) == 0x58, "SFactoryObjectB22 size");

// src: guess - allocates and initializes factory object (client.dll:0xaf52b0)
SFactoryObjectB22* CreateFactoryObjectB22(void* pArg) {
    return new SFactoryObjectB22(pArg);
}

// =============================================================================
// 6-7. Lazy child-object setter helpers (0xb01200, 160 B; 0xb012d0, 131 B)
// =============================================================================
class ILazyChildB22 {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void v52() = 0;
    virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void v55() = 0;
    virtual void v56() = 0;
    virtual void Destroy(int32_t nMode) = 0; // slot 57 (+0x1c8)
    virtual void v58() = 0;
    virtual void v59() = 0;
    virtual void v60() = 0;
    virtual void v61() = 0;
    virtual void v62() = 0;
    virtual void v63() = 0;
    virtual void v64() = 0;
    virtual void v65() = 0;
    virtual void v66() = 0;
    virtual void v67() = 0;
    virtual void v68() = 0;
    virtual void v69() = 0;
    virtual void v70() = 0;
    virtual void v71() = 0;
    virtual void v72() = 0;
    virtual void v73() = 0;
    virtual void v74() = 0;
    virtual void v75() = 0;
    virtual void v76() = 0;
    virtual void v77() = 0;
    virtual void v78() = 0;
    virtual void Attach(const void* pTarget, uint32_t nMode) = 0; // slot 79 (+0x278)
};

class CLazyChildImplB22 {
public:
    void* m_pVTable;
    uint8_t m_Data[0x100]; // +0x08..+0x108 // RULE-EXCEPTION: filler-member, opaque child body
    CLazyChildImplB22(void* pOwner, uint32_t nFlags); // src: client.dll:0xb09470
};
static_assert(sizeof(CLazyChildImplB22) == 0x108, "CLazyChildImplB22 size");

class CLazyChildOwnerAB22 {
public:
    uint8_t m_Opaque00[0x30]; // +0x00 // RULE-EXCEPTION: filler-member, opaque owner prefix
    ILazyChildB22* m_pChild;  // +0x30
    uint32_t m_nMode;         // +0x38

    // src: guess - attaches or destroys lazy child with optional mode override (client.dll:0xb01200)
    void SetChild(const void* pTarget, uint32_t nMode);
};
static_assert(offsetof(CLazyChildOwnerAB22, m_pChild) == 0x30, "m_pChild");

void CLazyChildOwnerAB22::SetChild(const void* pTarget, uint32_t nMode) {
    if (!pTarget) {
        if (m_pChild) {
            m_pChild->Destroy(1);
            m_pChild = nullptr;
        }
        return;
    }
    if (!m_pChild) {
        m_pChild = reinterpret_cast<ILazyChildB22*>(new CLazyChildImplB22(this, 0));
    }
    if (nMode) {
        m_nMode = nMode;
    } else {
        nMode = m_nMode;
    }
    m_pChild->Attach(pTarget, nMode);
}

class CLazyChildOwnerBB22 {
public:
    uint8_t m_Opaque00[0x28]; // +0x00 // RULE-EXCEPTION: filler-member, opaque owner prefix
    ILazyChildB22* m_pChild;  // +0x28
    uint32_t m_nMode;         // +0x30

    // src: guess - attaches or destroys lazy child using stored mode (client.dll:0xb012d0)
    void SetChild(const void* pTarget);
};
static_assert(offsetof(CLazyChildOwnerBB22, m_pChild) == 0x28, "m_pChild");

void CLazyChildOwnerBB22::SetChild(const void* pTarget) {
    if (!pTarget) {
        if (m_pChild) {
            m_pChild->Destroy(1);
            m_pChild = nullptr;
        }
        return;
    }
    if (!m_pChild) {
        m_pChild = reinterpret_cast<ILazyChildB22*>(new CLazyChildImplB22(this, 0));
    }
    m_pChild->Attach(pTarget, m_nMode);
}

// =============================================================================
// 8-9, 12, 14. Weak-ref entity handle dispatch helpers
//   0xb05330 (131 B), 0xb0d6c0 (169 B), 0xb5f7d0 (244 B), 0xb6f950 (227 B)
// =============================================================================
class IRefTargetB22 {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual IRefTargetB22* ResolveOwner() = 0; // slot 7 (+0x38)
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual bool Matches(void* pSelf) = 0; // slot 51 (+0x198)
};

class IRefSubSystemB22 {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void Register(void* pKey, void* pData) = 0; // slot 19 (+0x98)
};

class IRefManagerB22 {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual IRefSubSystemB22* GetSubSystem() = 0; // slot 20 (+0xa0)
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual IRefTargetB22* Lookup(const SRefHandleB22* pHandle) = 0; // slot 35 (+0x118)
};

extern IRefManagerB22* g_pRefManagerB22; // src: client.dll:0x1121670

static IRefTargetB22* ResolveRefHandleB22(SRefHandleB22& handle) {
    if (handle == g_InvalidRefB22 || !g_pRefManagerB22) {
        return nullptr;
    }
    IRefTargetB22* pTarget = g_pRefManagerB22->Lookup(&handle);
    if (!pTarget) {
        handle = g_InvalidRefB22;
        return nullptr;
    }
    return pTarget;
}

class CRefOwnerAB22 {
public:
    uint8_t m_Opaque00[0x28]; // +0x00 // RULE-EXCEPTION: filler-member, opaque owner prefix
    SRefHandleB22 m_Handle;   // +0x28

    void ApplyTarget(IRefTargetB22* pTarget, bool bFlag); // src: client.dll:0xb05ba0

    // src: guess - resolves member handle and reapplies target (client.dll:0xb05330)
    bool ReapplyTarget();
};
static_assert(offsetof(CRefOwnerAB22, m_Handle) == 0x28, "m_Handle");

bool CRefOwnerAB22::ReapplyTarget() {
    IRefTargetB22* pTarget = ResolveRefHandleB22(m_Handle);
    ApplyTarget(nullptr, true);
    ApplyTarget(pTarget, true);
    return true;
}

class IPanelLikeB22 {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void v52() = 0;
    virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void v55() = 0;
    virtual void v56() = 0;
    virtual void v57() = 0;
    virtual void v58() = 0;
    virtual void v59() = 0;
    virtual void v60() = 0;
    virtual void v61() = 0;
    virtual void v62() = 0;
    virtual void v63() = 0;
    virtual void v64() = 0;
    virtual void v65() = 0;
    virtual void v66() = 0;
    virtual void v67() = 0;
    virtual void v68() = 0;
    virtual void v69() = 0;
    virtual void ClearState(void* pArg) = 0; // slot 70 (+0x230)
};

class CRefOwnerBB22 {
public:
    virtual void* GetIdentity() = 0; // slot 0 (+0x00)
    IPanelLikeB22* m_pPanel;         // +0x08
    uint8_t m_Opaque10[0x10];        // +0x10 // RULE-EXCEPTION: filler-member, opaque owner gap
    uint8_t m_Payload20[0x60];       // +0x20 // RULE-EXCEPTION: filler-member, opaque payload
    void* m_pKey;                    // +0x80

    // src: guess - clears panel and registers payload when handle matches identity (client.dll:0xb0d6c0)
    bool OnHandleNotify(SRefHandleB22* pHandle);
};
static_assert(offsetof(CRefOwnerBB22, m_pKey) == 0x80, "m_pKey");

bool CRefOwnerBB22::OnHandleNotify(SRefHandleB22* pHandle) {
    if (ResolveRefHandleB22(*pHandle) == GetIdentity()) {
        m_pPanel->ClearState(nullptr);
        g_pRefManagerB22->GetSubSystem()->Register(m_pKey, m_Payload20);
    }
    return true;
}

class CRefOwnerCB22 {
public:
    virtual void* GetIdentity() = 0; // slot 0 (+0x00)
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void v52() = 0;
    virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void v55() = 0;
    virtual void v56() = 0;
    virtual void v57() = 0;
    virtual void v58() = 0;
    virtual void v59() = 0;
    virtual void v60() = 0;
    virtual void v61() = 0;
    virtual void v62() = 0;
    virtual void v63() = 0;
    virtual void v64() = 0;
    virtual void v65() = 0;
    virtual void v66() = 0;
    virtual void v67() = 0;
    virtual void v68() = 0;
    virtual void v69() = 0;
    virtual void v70() = 0;
    virtual void v71() = 0;
    virtual void v72() = 0;
    virtual void v73() = 0;
    virtual void v74() = 0;
    virtual void v75() = 0;
    virtual void v76() = 0;
    virtual void v77() = 0;
    virtual void v78() = 0;
    virtual void Activate() = 0; // slot 79 (+0x278)

    // src: guess - activates if handle owner matches this or target matches identity (client.dll:0xb5f7d0)
    bool TryActivateForHandle(SRefHandleB22* pHandle);
};

bool CRefOwnerCB22::TryActivateForHandle(SRefHandleB22* pHandle) {
    IRefTargetB22* pTarget = ResolveRefHandleB22(*pHandle);
    IRefTargetB22* pOwner = pTarget ? pTarget->ResolveOwner() : nullptr;
    if (pOwner != reinterpret_cast<IRefTargetB22*>(this)) {
        if (!ResolveRefHandleB22(*pHandle)->Matches(GetIdentity())) {
            return false;
        }
    }
    Activate();
    return true;
}

class IScrollHostB22 {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void v52() = 0;
    virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void v55() = 0;
    virtual void v56() = 0;
    virtual void v57() = 0;
    virtual void v58() = 0;
    virtual void v59() = 0;
    virtual void v60() = 0;
    virtual void v61() = 0;
    virtual void v62() = 0;
    virtual void v63() = 0;
    virtual void v64() = 0;
    virtual void v65() = 0;
    virtual void v66() = 0;
    virtual void v67() = 0;
    virtual void v68() = 0;
    virtual void v69() = 0;
    virtual void v70() = 0;
    virtual void v71() = 0;
    virtual void v72() = 0;
    virtual void v73() = 0;
    virtual void v74() = 0;
    virtual void v75() = 0;
    virtual void v76() = 0;
    virtual void v77() = 0;
    virtual void v78() = 0;
    virtual void v79() = 0;
    virtual void v80() = 0;
    virtual void v81() = 0;
    virtual void v82() = 0;
    virtual void v83() = 0;
    virtual void v84() = 0;
    virtual void v85() = 0;
    virtual void v86() = 0;
    virtual void v87() = 0;
    virtual void v88() = 0;
    virtual void v89() = 0;
    virtual void v90() = 0;
    virtual void v91() = 0;
    virtual void v92() = 0;
    virtual void v93() = 0;
    virtual void v94() = 0;
    virtual void v95() = 0;
    virtual void v96() = 0;
    virtual void v97() = 0;
    virtual void v98() = 0;
    virtual void v99() = 0;
    virtual void v100() = 0;
    virtual void v101() = 0;
    virtual void v102() = 0;
    virtual void v103() = 0;
    virtual void v104() = 0;
    virtual void v105() = 0;
    virtual void v106() = 0;
    virtual void v107() = 0;
    virtual void v108() = 0;
    virtual void v109() = 0;
    virtual void v110() = 0;
    virtual void v111() = 0;
    virtual void v112() = 0;
    virtual void v113() = 0;
    virtual void v114() = 0;
    virtual void v115() = 0;
    virtual void v116() = 0;
    virtual void v117() = 0;
    virtual void v118() = 0;
    virtual void v119() = 0;
    virtual void v120() = 0;
    virtual void v121() = 0;
    virtual void v122() = 0;
    virtual void v123() = 0;
    virtual void v124() = 0;
    virtual void v125() = 0;
    virtual void v126() = 0;
    virtual void v127() = 0;
    virtual void v128() = 0;
    virtual void v129() = 0;
    virtual void v130() = 0;
    virtual void v131() = 0;
    virtual void v132() = 0;
    virtual void v133() = 0;
    virtual void v134() = 0;
    virtual void v135() = 0;
    virtual void v136() = 0;
    virtual void v137() = 0;
    virtual void v138() = 0;
    virtual void v139() = 0;
    virtual void v140() = 0;
    virtual void v141() = 0;
    virtual void v142() = 0;
    virtual void v143() = 0;
    virtual void v144() = 0;
    virtual void v145() = 0;
    virtual void v146() = 0;
    virtual void v147() = 0;
    virtual void v148() = 0;
    virtual void v149() = 0;
    virtual void v150() = 0;
    virtual void v151() = 0;
    virtual void v152() = 0;
    virtual void v153() = 0;
    virtual void v154() = 0;
    virtual void v155() = 0;
    virtual void v156() = 0;
    virtual void v157() = 0;
    virtual void v158() = 0;
    virtual void v159() = 0;
    virtual void v160() = 0;
    virtual void v161() = 0;
    virtual void v162() = 0;
    virtual void v163() = 0;
    virtual void v164() = 0;
    virtual void v165() = 0;
    virtual void v166() = 0;
    virtual void v167() = 0;
    virtual void v168() = 0;
    virtual void v169() = 0;
    virtual void v170() = 0;
    virtual void v171() = 0;
    virtual void v172() = 0;
    virtual void v173() = 0;
    virtual void v174() = 0;
    virtual void v175() = 0;
    virtual void v176() = 0;
    virtual void v177() = 0;
    virtual void v178() = 0;
    virtual void v179() = 0;
    virtual void v180() = 0;
    virtual void v181() = 0;
    virtual void v182() = 0;
    virtual void v183() = 0;
    virtual void v184() = 0;
    virtual void v185() = 0;
    virtual void v186() = 0;
    virtual void v187() = 0;
    virtual void v188() = 0;
    virtual void v189() = 0;
    virtual void v190() = 0;
    virtual void v191() = 0;
    virtual void v192() = 0;
    virtual void v193() = 0;
    virtual void v194() = 0;
    virtual void v195() = 0;
    virtual void v196() = 0;
    virtual void v197() = 0;
    virtual void v198() = 0;
    virtual void v199() = 0;
    virtual void v200() = 0;
    virtual void v201() = 0;
    virtual void v202() = 0;
    virtual void v203() = 0;
    virtual void v204() = 0;
    virtual void v205() = 0;
    virtual void v206() = 0;
    virtual void v207() = 0;
    virtual void v208() = 0;
    virtual void v209() = 0;
    virtual void v210() = 0;
    virtual void v211() = 0;
    virtual void v212() = 0;
    virtual void v213() = 0;
    virtual void v214() = 0;
    virtual void v215() = 0;
    virtual void v216() = 0;
    virtual void v217() = 0;
    virtual void v218() = 0;
    virtual void v219() = 0;
    virtual void v220() = 0;
    virtual void v221() = 0;
    virtual void v222() = 0;
    virtual void v223() = 0;
    virtual void v224() = 0;
    virtual void v225() = 0;
    virtual void v226() = 0;
    virtual void v227() = 0;
    virtual void v228() = 0;
    virtual void v229() = 0;
    virtual void v230() = 0;
    virtual void v231() = 0;
    virtual void v232() = 0;
    virtual void v233() = 0;
    virtual void v234() = 0;
    virtual void v235() = 0;
    virtual void v236() = 0;
    virtual void v237() = 0;
    virtual void v238() = 0;
    virtual void v239() = 0;
    virtual void v240() = 0;
    virtual void v241() = 0;
    virtual void v242() = 0;
    virtual void v243() = 0;
    virtual void v244() = 0;
    virtual void v245() = 0;
    virtual void v246() = 0;
    virtual void v247() = 0;
    virtual void v248() = 0;
    virtual void v249() = 0;
    virtual void v250() = 0;
    virtual void v251() = 0;
    virtual void v252() = 0;
    virtual void v253() = 0;
    virtual void v254() = 0;
    virtual void v255() = 0;
    virtual void ScrollToRect(float x0, float x1, float y0, float y1, bool bA, bool bB, bool bC) = 0; // slot 256 (+0x800)
};

class CScrollOwnerB22 {
public:
    virtual void* GetIdentity() = 0; // slot 0 (+0x00)
    IScrollHostB22* m_pHost;         // +0x08
    uint8_t m_Opaque10[0x94];        // +0x10 // RULE-EXCEPTION: filler-member, opaque owner gap
    float m_flX;                     // +0xa4
    float m_flY;                     // +0xa8
    float m_flHeight;                // +0xac

    // src: guess - scrolls host panel to padded rect when handle matches identity (client.dll:0xb6f950)
    bool ScrollIfOwner(SRefHandleB22* pHandle);
};
static_assert(offsetof(CScrollOwnerB22, m_flX) == 0xa4, "m_flX");
static_assert(offsetof(CScrollOwnerB22, m_flHeight) == 0xac, "m_flHeight");

bool CScrollOwnerB22::ScrollIfOwner(SRefHandleB22* pHandle) {
    if (ResolveRefHandleB22(*pHandle) == GetIdentity()) {
        const float flPad = m_flHeight * 0.15f;
        m_pHost->ScrollToRect(m_flX, m_flX + 1.0f, m_flY - flPad, (m_flY + m_flHeight) + flPad, false, true, false);
        return true;
    }
    return false;
}

// =============================================================================
// 10. Panel predicate check + refresh (client.dll:0xb15d50, 105 B; 3 twins)
// =============================================================================
class ICheckPanelB22 {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual bool IsEnabled() = 0; // slot 30 (+0xf0)
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void v52() = 0;
    virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void v55() = 0;
    virtual void v56() = 0;
    virtual void v57() = 0;
    virtual void v58() = 0;
    virtual void v59() = 0;
    virtual void v60() = 0;
    virtual void v61() = 0;
    virtual void v62() = 0;
    virtual void v63() = 0;
    virtual void v64() = 0;
    virtual void v65() = 0;
    virtual void v66() = 0;
    virtual void v67() = 0;
    virtual void v68() = 0;
    virtual void v69() = 0;
    virtual void v70() = 0;
    virtual void v71() = 0;
    virtual void v72() = 0;
    virtual void v73() = 0;
    virtual void v74() = 0;
    virtual void v75() = 0;
    virtual void v76() = 0;
    virtual void v77() = 0;
    virtual void v78() = 0;
    virtual void v79() = 0;
    virtual void v80() = 0;
    virtual void v81() = 0;
    virtual void v82() = 0;
    virtual void v83() = 0;
    virtual void v84() = 0;
    virtual void v85() = 0;
    virtual void v86() = 0;
    virtual void v87() = 0;
    virtual void v88() = 0;
    virtual void v89() = 0;
    virtual void v90() = 0;
    virtual void v91() = 0;
    virtual void v92() = 0;
    virtual void v93() = 0;
    virtual void v94() = 0;
    virtual void v95() = 0;
    virtual void v96() = 0;
    virtual void v97() = 0;
    virtual void v98() = 0;
    virtual void v99() = 0;
    virtual void v100() = 0;
    virtual void v101() = 0;
    virtual void v102() = 0;
    virtual void v103() = 0;
    virtual void v104() = 0;
    virtual void v105() = 0;
    virtual void v106() = 0;
    virtual void v107() = 0;
    virtual void v108() = 0;
    virtual void v109() = 0;
    virtual void v110() = 0;
    virtual void v111() = 0;
    virtual void v112() = 0;
    virtual void v113() = 0;
    virtual void v114() = 0;
    virtual void v115() = 0;
    virtual void v116() = 0;
    virtual void v117() = 0;
    virtual void v118() = 0;
    virtual void v119() = 0;
    virtual void v120() = 0;
    virtual void v121() = 0;
    virtual void v122() = 0;
    virtual void v123() = 0;
    virtual void v124() = 0;
    virtual void v125() = 0;
    virtual void v126() = 0;
    virtual void v127() = 0;
    virtual void v128() = 0;
    virtual void v129() = 0;
    virtual void v130() = 0;
    virtual void v131() = 0;
    virtual void v132() = 0;
    virtual void v133() = 0;
    virtual void v134() = 0;
    virtual void v135() = 0;
    virtual void v136() = 0;
    virtual void v137() = 0;
    virtual void v138() = 0;
    virtual void v139() = 0;
    virtual void v140() = 0;
    virtual void v141() = 0;
    virtual void v142() = 0;
    virtual void v143() = 0;
    virtual void v144() = 0;
    virtual void v145() = 0;
    virtual void v146() = 0;
    virtual void v147() = 0;
    virtual void v148() = 0;
    virtual void v149() = 0;
    virtual void v150() = 0;
    virtual void v151() = 0;
    virtual void v152() = 0;
    virtual void v153() = 0;
    virtual void v154() = 0;
    virtual void v155() = 0;
    virtual void v156() = 0;
    virtual void v157() = 0;
    virtual void v158() = 0;
    virtual void v159() = 0;
    virtual void v160() = 0;
    virtual void v161() = 0;
    virtual void v162() = 0;
    virtual void v163() = 0;
    virtual void v164() = 0;
    virtual void v165() = 0;
    virtual void v166() = 0;
    virtual void v167() = 0;
    virtual void v168() = 0;
    virtual void v169() = 0;
    virtual void v170() = 0;
    virtual void v171() = 0;
    virtual void v172() = 0;
    virtual void v173() = 0;
    virtual void v174() = 0;
    virtual void v175() = 0;
    virtual void v176() = 0;
    virtual void v177() = 0;
    virtual void v178() = 0;
    virtual void v179() = 0;
    virtual void v180() = 0;
    virtual void v181() = 0;
    virtual bool OnCheck() = 0;    // slot 182 (+0x5b0)
    virtual void v183() = 0;
    virtual void v184() = 0;
    virtual void v185() = 0;
    virtual void v186() = 0;
    virtual void v187() = 0;
    virtual void v188() = 0;
    virtual void v189() = 0;
    virtual void v190() = 0;
    virtual void v191() = 0;
    virtual void v192() = 0;
    virtual void v193() = 0;
    virtual void v194() = 0;
    virtual void v195() = 0;
    virtual void v196() = 0;
    virtual void v197() = 0;
    virtual void v198() = 0;
    virtual bool CanTrigger() = 0; // slot 199 (+0x638)
};

struct SCheckPanelHolderB22 {
    void* m_pVTable;
    ICheckPanelB22* m_pPanel; // +0x08
};

class CCheckOwnerB22 {
public:
    void OnTriggered(); // src: client.dll:0xb16680

    // src: guess - checks panel enabled/ready/trigger predicates and refreshes owner (client.dll:0xb15d50)
    bool CheckAndNotify(SCheckPanelHolderB22* pHolder);
};

bool CCheckOwnerB22::CheckAndNotify(SCheckPanelHolderB22* pHolder) {
    if (!pHolder->m_pPanel->IsEnabled() || !pHolder->m_pPanel->CanTrigger()) {
        return false;
    }
    bool bResult = pHolder->m_pPanel->OnCheck();
    if (bResult) {
        OnTriggered();
    }
    return bResult;
}

// =============================================================================
// 11. Focus/state transition helper (client.dll:0xb5bf60, 199 B; twin srv:0x228820)
// =============================================================================
class IFocusPanelB22 {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void v52() = 0;
    virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void v55() = 0;
    virtual void v56() = 0;
    virtual void v57() = 0;
    virtual void v58() = 0;
    virtual void v59() = 0;
    virtual void v60() = 0;
    virtual void v61() = 0;
    virtual void v62() = 0;
    virtual void v63() = 0;
    virtual void v64() = 0;
    virtual void v65() = 0;
    virtual void v66() = 0;
    virtual void v67() = 0;
    virtual void v68() = 0;
    virtual void v69() = 0;
    virtual void v70() = 0;
    virtual void v71() = 0;
    virtual void v72() = 0;
    virtual void v73() = 0;
    virtual void v74() = 0;
    virtual void v75() = 0;
    virtual void v76() = 0;
    virtual void v77() = 0;
    virtual void v78() = 0;
    virtual void v79() = 0;
    virtual void v80() = 0;
    virtual void v81() = 0;
    virtual void v82() = 0;
    virtual void v83() = 0;
    virtual void v84() = 0;
    virtual void v85() = 0;
    virtual void v86() = 0;
    virtual void v87() = 0;
    virtual void v88() = 0;
    virtual void v89() = 0;
    virtual void v90() = 0;
    virtual void v91() = 0;
    virtual void v92() = 0;
    virtual void v93() = 0;
    virtual void v94() = 0;
    virtual void v95() = 0;
    virtual void v96() = 0;
    virtual void v97() = 0;
    virtual void v98() = 0;
    virtual void v99() = 0;
    virtual void v100() = 0;
    virtual void v101() = 0;
    virtual void v102() = 0;
    virtual void v103() = 0;
    virtual void v104() = 0;
    virtual void v105() = 0;
    virtual void v106() = 0;
    virtual void v107() = 0;
    virtual void v108() = 0;
    virtual void v109() = 0;
    virtual void v110() = 0;
    virtual void v111() = 0;
    virtual void v112() = 0;
    virtual void v113() = 0;
    virtual void v114() = 0;
    virtual void v115() = 0;
    virtual void v116() = 0;
    virtual void v117() = 0;
    virtual void v118() = 0;
    virtual void v119() = 0;
    virtual void v120() = 0;
    virtual void v121() = 0;
    virtual void v122() = 0;
    virtual void v123() = 0;
    virtual void v124() = 0;
    virtual void v125() = 0;
    virtual void v126() = 0;
    virtual void v127() = 0;
    virtual void v128() = 0;
    virtual void v129() = 0;
    virtual void v130() = 0;
    virtual void v131() = 0;
    virtual void v132() = 0;
    virtual void v133() = 0;
    virtual void v134() = 0;
    virtual void v135() = 0;
    virtual void v136() = 0;
    virtual void v137() = 0;
    virtual void v138() = 0;
    virtual void v139() = 0;
    virtual void v140() = 0;
    virtual void v141() = 0;
    virtual void v142() = 0;
    virtual void v143() = 0;
    virtual void v144() = 0;
    virtual void v145() = 0;
    virtual void v146() = 0;
    virtual void v147() = 0;
    virtual void v148() = 0;
    virtual void v149() = 0;
    virtual void v150() = 0;
    virtual void v151() = 0;
    virtual void v152() = 0;
    virtual void v153() = 0;
    virtual void v154() = 0;
    virtual void v155() = 0;
    virtual void v156() = 0;
    virtual void v157() = 0;
    virtual void v158() = 0;
    virtual void v159() = 0;
    virtual void v160() = 0;
    virtual void v161() = 0;
    virtual void v162() = 0;
    virtual void v163() = 0;
    virtual void v164() = 0;
    virtual void v165() = 0;
    virtual void v166() = 0;
    virtual void v167() = 0;
    virtual void v168() = 0;
    virtual void v169() = 0;
    virtual void v170() = 0;
    virtual void v171() = 0;
    virtual void v172() = 0;
    virtual void v173() = 0;
    virtual void v174() = 0;
    virtual void v175() = 0;
    virtual void v176() = 0;
    virtual void v177() = 0;
    virtual void v178() = 0;
    virtual void v179() = 0;
    virtual void v180() = 0;
    virtual void v181() = 0;
    virtual void v182() = 0;
    virtual void v183() = 0;
    virtual void v184() = 0;
    virtual void v185() = 0;
    virtual void v186() = 0;
    virtual void v187() = 0;
    virtual void v188() = 0;
    virtual void v189() = 0;
    virtual void v190() = 0;
    virtual void v191() = 0;
    virtual void v192() = 0;
    virtual bool IsActiveA() = 0; // slot 193 (+0x608)
    virtual bool IsActiveB() = 0; // slot 194 (+0x610)
};

class IFocusNotifyB22 {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void Notify() = 0; // slot 3 (+0x18)
};

struct SFocusStateB22 {
    void* m_pVTable;          // +0x00
    IFocusPanelB22* m_pPanel; // +0x08
    uint8_t m_Opaque10[0x10]; // +0x10 // RULE-EXCEPTION: filler-member, opaque state gap
    IFocusNotifyB22* m_pSub;  // +0x20
    uint8_t m_Opaque28[0x50]; // +0x28 // RULE-EXCEPTION: filler-member, opaque state gap
    int32_t m_nState;         // +0x78
};
static_assert(offsetof(SFocusStateB22, m_pSub) == 0x20, "m_pSub");
static_assert(offsetof(SFocusStateB22, m_nState) == 0x78, "m_nState");

class CFocusOwnerB22 {
public:
    void* m_pVTable;           // +0x00
    IFocusPanelB22* m_pPanel;  // +0x08
    uint8_t m_Opaque10[0x10];  // +0x10 // RULE-EXCEPTION: filler-member, opaque owner gap
    SFocusStateB22* m_pShared; // +0x20
    uint8_t m_Opaque28[0x98];  // +0x28 // RULE-EXCEPTION: filler-member, opaque owner gap
    int32_t m_nFocusState;     // +0xc0

    void OnFocusLost(); // src: client.dll:0xb5baa0

    // src: guess - updates focus state and dispatches notifications (client.dll:0xb5bf60)
    void SetFocusState(int32_t nState, bool bSilent);
};
static_assert(offsetof(CFocusOwnerB22, m_nFocusState) == 0xc0, "m_nFocusState");

void CFocusOwnerB22::SetFocusState(int32_t nState, bool bSilent) {
    SFocusStateB22* pShared = m_pShared;
    if (nState == 2) {
        m_nFocusState = 2;
        pShared->m_nState = 0;
        if (!bSilent && (m_pPanel->IsActiveA() || m_pPanel->IsActiveB())) {
            OnFocusLost();
        }
        return;
    }
    m_nFocusState = 0;
    pShared->m_nState = nState;
    if (pShared->m_pSub && nState != 0 && !bSilent && nState == 1) {
        pShared->m_pSub->Notify();
        if (pShared->m_nState == 2 && (pShared->m_pPanel->IsActiveA() || pShared->m_pPanel->IsActiveB())) {
            pShared->m_pSub->Notify();
        }
    }
}

// =============================================================================
// 13. Wrapped modulo index setter (client.dll:0xb647a0, 155 B; twin srv:0x39eab0)
// =============================================================================
class IGridLayoutB22 {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual int32_t GetRows() = 0; // slot 5 (+0x28)
    virtual int32_t GetCols() = 0; // slot 6 (+0x30)
};

class CGridCursorB22 {
public:
    uint8_t m_Opaque00[0xc8];  // +0x00 // RULE-EXCEPTION: filler-member, opaque owner prefix
    IGridLayoutB22* m_pLayout; // +0xc8
    uint8_t m_OpaqueD0[0x14];  // +0xd0 // RULE-EXCEPTION: filler-member, opaque owner gap
    int32_t m_nIndex;          // +0xe4

    // src: guess - wraps index modulo grid aspect ratio (client.dll:0xb647a0)
    void SetWrappedIndex(int32_t nIndex);
};
static_assert(offsetof(CGridCursorB22, m_pLayout) == 0xc8, "m_pLayout");
static_assert(offsetof(CGridCursorB22, m_nIndex) == 0xe4, "m_nIndex");

void CGridCursorB22::SetWrappedIndex(int32_t nIndex) {
    IGridLayoutB22* pLayout = m_pLayout;
    if (pLayout) {
        int32_t nRows = pLayout->GetRows();
        int32_t nCols = pLayout->GetCols();
        if (nRows != 0 && nCols != 0) {
            int32_t nMod = (nRows > nCols) ? (nRows / nCols) : (nCols / nRows);
            if (nMod != 0) {
                if (nIndex < 0) {
                    int32_t nAdj = nMod - nIndex - 1;
                    nIndex += nAdj - (nAdj % nMod);
                }
                m_nIndex = nIndex % nMod;
                return;
            }
        }
    }
    m_nIndex = 0;
}
