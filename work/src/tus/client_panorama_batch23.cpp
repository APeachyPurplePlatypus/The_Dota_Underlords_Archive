// Reconstructed Source 2 client.dll panorama/UI/tier1 helpers batch 23 (gem-w1, r17)
// Canonical recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/resource_strong_handle.h"
#include "source2/tier1/kv3_textparser.h"
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

void* operator new(size_t nSize); // src: client.dll:0x8d90d0

extern void FreeAuxResourceB23(void* pAux);                 // src: client.dll:0x286480

// =============================================================================
// 1. Resource handle reset (client.dll:0xaf3e90, 185 B)
// =============================================================================
template <class T>
class CStrongHandleExB23 {
public:
    ResourceHandle_t m_pBinding;
    void Clear() {
        if (m_pBinding && g_pResourceHandleUtils) {
            if (m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS)
                g_pResourceHandleUtils->ResourceReferenceLeakTracking_Release(m_pBinding, RLTG_STRONGHANDLE, (uintptr_t)this);
            --m_pBinding->m_nRefCount;
            if (g_pResourceHandleUtils && m_pBinding->m_nRefCount == 0)
                g_pResourceHandleUtils->DeleteResource(m_pBinding);
        }
        m_pBinding = nullptr;
    }
    ~CStrongHandleExB23() {
        Clear();
    }
};

struct CResourceOwnerB23 {
    CStrongHandleExB23<InfoForResourceTypeIMaterial2> m_hBinding; // +0x00
    char* m_pBuffer;                                              // +0x08
    void* m_pAux;                                                 // +0x10
    bool m_bOwnsBuffer;                                           // +0x18
    bool m_bFlag19;                                               // +0x19

    void ClearOwned() {
        if (m_bOwnsBuffer) {
            if (m_pBuffer) {
                uintptr_t aligned = reinterpret_cast<uintptr_t>(m_pBuffer) & ~static_cast<uintptr_t>(7);
                void* pRaw = *reinterpret_cast<void**>(aligned - 8);
                g_pMemAlloc->RegionFree(0x37, pRaw);
            }
            if (m_pAux) {
                FreeAuxResourceB23(m_pAux);
            }
        }
        m_pBuffer = nullptr;
        m_pAux = nullptr;
        m_bOwnsBuffer = false;
    }

    // src: guess - clears owned buffer/aux, releases strong handle, resets flag (client.dll:0xaf3e90)
    void Reset();
};
static_assert(offsetof(CResourceOwnerB23, m_bFlag19) == 0x19, "m_bFlag19");

void CResourceOwnerB23::Reset() {
    ClearOwned();
    m_hBinding.Clear();
    m_bFlag19 = false;
}

// =============================================================================
// 2. Weak-handle paste selection notifier (client.dll:0xb0d5c0, 256 B)
// =============================================================================
struct SRefHandleB23 {
    uint32_t m_nLow;
    uint32_t m_nHigh;
    bool operator==(const SRefHandleB23& other) const {
        return m_nLow == other.m_nLow && m_nHigh == other.m_nHigh;
    }
};

extern SRefHandleB23 g_InvalidRefB23; // src: client.dll:0x1052a50

struct SUIEventSymbolB23 {
    uint16_t m_nId;
};

struct SUISlotDelegateB23 {
    void* m_pObj;
    void* m_pFn;
};

class IRefTargetB23 {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual IRefTargetB23* ResolveOwner() = 0; // slot 7 (+0x38)
};

class IRefManagerB23 {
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
    virtual void* Lookup(const SRefHandleB23* pHandle) = 0; // slot 35 (+0x118)
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void RegisterEventHandlerA(const SUIEventSymbolB23& sym, void* pPanel, const SUISlotDelegateB23& del) = 0; // slot 40 (+0x140)
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void RegisterEventHandlerB(const SUIEventSymbolB23& sym, const SUISlotDelegateB23& del) = 0; // slot 45 (+0x168)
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
    virtual void SendTextCommand(const char* pText, const char* pTag) = 0; // slot 91 (+0x2d8)
};
extern IRefManagerB23* g_pRefManagerB23; // src: client.dll:0x1121670

static void* ResolveRefHandleB23(SRefHandleB23& handle) {
    if (handle == g_InvalidRefB23 || !g_pRefManagerB23) {
        return nullptr;
    }
    void* pTarget = g_pRefManagerB23->Lookup(&handle);
    if (!pTarget) {
        handle = g_InvalidRefB23;
        return nullptr;
    }
    return pTarget;
}

struct SUtlStringB23 {
    char* m_pString;
    void Set(const char* pText); // src: client.dll:0xbf7c40
    void Free();                 // src: client.dll:0xaf4d00
    SUtlStringB23() : m_pString(nullptr) {}
    explicit SUtlStringB23(const char* pText) : m_pString(nullptr) { Set(pText); }
    ~SUtlStringB23() {
        if (m_pString) {
            Free();
        }
    }
    const char* Get() const { return m_pString; }
};

class CPasteHandlerB23 {
public:
    virtual void* GetIdentity() = 0; // slot 0 (+0x00)
    uint8_t m_Opaque08[0x44];        // +0x08..+0x4c // RULE-EXCEPTION: filler-member, opaque panel prefix
    int32_t m_nSelStart;             // +0x4c
    int32_t m_nSelEnd;               // +0x50

    SUtlStringB23* BuildSelection(SUtlStringB23* pOut, int32_t nStart, int32_t nEnd); // src: client.dll:0xb0b9c0

    // src: guess - posts #UI_Paste_Selection text command when handle matches identity (client.dll:0xb0d5c0)
    bool OnPasteSelection(SRefHandleB23* pHandle);
};
static_assert(offsetof(CPasteHandlerB23, m_nSelEnd) == 0x50, "m_nSelEnd");

bool CPasteHandlerB23::OnPasteSelection(SRefHandleB23* pHandle) {
    if (ResolveRefHandleB23(*pHandle) != GetIdentity()) {
        return false;
    }
    SUtlStringB23 str;
    if (m_nSelEnd == -1) {
        str.Set("");
    } else {
        BuildSelection(&str, m_nSelStart, m_nSelEnd);
    }
    const char* pszText = str.Get();
    if (pszText && pszText[0]) {
        g_pRefManagerB23->SendTextCommand(pszText, "#UI_Paste_Selection");
    }
    return true;
}

// =============================================================================
// 3. Cloneable 0x30-byte style/data object (client.dll:0xb51150, 324 B)
// =============================================================================
extern uint8_t g_DefaultModeB23; // src: client.dll:0x11228c6

struct SCloneElemB23 {
    uint8_t m_nType;         // +0x00
    uint64_t m_nVal08;       // +0x08
    uint64_t m_nVal10;       // +0x10
    uint8_t m_nFlag18;       // +0x18
    uint32_t m_nData[8];     // +0x1c..+0x3c
    uint32_t m_nPad3C;       // +0x3c

    SCloneElemB23& operator=(const SCloneElemB23& rhs) {
        m_nType = rhs.m_nType;
        m_nVal08 = rhs.m_nVal08;
        m_nVal10 = rhs.m_nVal10;
        m_nFlag18 = rhs.m_nFlag18;
        m_nData[0] = rhs.m_nData[0];
        m_nData[1] = rhs.m_nData[1];
        m_nData[2] = rhs.m_nData[2];
        m_nData[3] = rhs.m_nData[3];
        m_nData[4] = rhs.m_nData[4];
        m_nData[5] = rhs.m_nData[5];
        m_nData[6] = rhs.m_nData[6];
        m_nData[7] = rhs.m_nData[7];
        return *this;
    }
};
static_assert(sizeof(SCloneElemB23) == 0x40, "SCloneElemB23 size");

struct SCloneVecB23 {
    int32_t m_Size;
    SCloneElemB23* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    void GrowVector(int32_t nOld, int32_t nNum); // src: client.dll:0xb52e30
    void SetCount(int32_t nCount) {
        int32_t nDelta = nCount - m_Size;
        if (nDelta > 0) {
            GrowVector(0, nDelta);
        } else if (nDelta < 0) {
            m_Size = nCount;
        }
    }
};

class CCloneBaseB23 {
public:
    virtual ~CCloneBaseB23() {}
    uint8_t m_nMode;     // +0x08
    uint8_t m_nFlag09;   // +0x09

    CCloneBaseB23() : m_nMode(g_DefaultModeB23), m_nFlag09(0) {}
    CCloneBaseB23(const CCloneBaseB23& other) : m_nMode(other.m_nMode), m_nFlag09(other.m_nFlag09) {}
};

class CCloneObjB23 : public CCloneBaseB23 {
public:
    SCloneVecB23 m_Vec;  // +0x10
    uint8_t m_nFlag28;   // +0x28

    CCloneObjB23() : m_nFlag28(0) {
        m_Vec.m_Size = 0;
        m_Vec.m_pMemory = nullptr;
        m_Vec.m_nAllocationCount = 0;
        m_Vec.m_nGrowSize = 0;
    }

    // src: guess - clones object and copies 0x40-byte element vector (client.dll:0xb51150)
    virtual CCloneObjB23* Clone() const;
};
static_assert(sizeof(CCloneObjB23) == 0x30, "CCloneObjB23 size");

CCloneObjB23* CCloneObjB23::Clone() const {
    CCloneObjB23* pCopy = new CCloneObjB23();
    pCopy->m_nMode = m_nMode;
    pCopy->m_nFlag09 = m_nFlag09;
    pCopy->m_Vec.m_Size = 0;
    pCopy->m_Vec.m_pMemory = nullptr;
    pCopy->m_Vec.m_nAllocationCount = 0;
    pCopy->m_Vec.m_nGrowSize = 0;
    pCopy->m_nFlag28 = m_nFlag28;
    int32_t nCount = m_Vec.m_Size;
    const SCloneElemB23* pSrc = m_Vec.m_pMemory;
    pCopy->m_Vec.SetCount(nCount);
    if (pSrc) {
        for (int32_t i = 0; i < nCount; ++i) {
            pCopy->m_Vec.m_pMemory[i] = pSrc[i];
        }
    }
    return pCopy;
}

// =============================================================================
// 4. Panel factory with 2 event listeners (client.dll:0xb64190, 287 B)
// =============================================================================
extern void* g_pPanelAVTableB23;      // src: client.dll:0xcd0c08
extern SUIEventSymbolB23 g_SymA1B23;  // src: client.dll:0x104c0fc
extern SUIEventSymbolB23 g_SymA2B23;  // src: client.dll:0x104ce44
extern void OnPanelAEvent1B23();      // src: client.dll:0xb642c0
extern void OnPanelAEvent2B23();      // src: client.dll:0xb642b0

class CPanelABaseB23 {
public:
    CPanelABaseB23(void* pOwner, void* pArg); // src: client.dll:0xb05fc0
    void* m_pVTable;           // +0x00
    uint8_t m_Opaque08[0xd0];  // +0x08 // RULE-EXCEPTION: filler-member, opaque panel base
};

class CPanelAB23 : public CPanelABaseB23 {
public:
    uint32_t m_nState;   // +0xd8
    float m_flDelay;     // +0xdc
    int32_t m_nValE0;    // +0xe0
    int32_t m_nValE4;    // +0xe4
    uint8_t m_bFlagE8;   // +0xe8
    uint8_t m_bFlagE9;   // +0xe9

    CPanelAB23(void* pOwner, void* pArg)
        : CPanelABaseB23(pOwner, pArg)
        , m_nState(0)
        , m_flDelay(0.1f)
        , m_nValE0(-1)
        , m_nValE4(-1)
        , m_bFlagE8(1)
        , m_bFlagE9(0) {
        *reinterpret_cast<void**>(this) = &g_pPanelAVTableB23;
        if (g_pRefManagerB23) {
            SUISlotDelegateB23 d1 = { this, reinterpret_cast<void*>(&OnPanelAEvent1B23) };
            SUIEventSymbolB23 s1 = g_SymA1B23;
            g_pRefManagerB23->RegisterEventHandlerA(s1, this, d1);
        }
        if (g_pRefManagerB23) {
            SUISlotDelegateB23 d2 = { this, reinterpret_cast<void*>(&OnPanelAEvent2B23) };
            SUIEventSymbolB23 s2 = g_SymA2B23;
            g_pRefManagerB23->RegisterEventHandlerA(s2, this, d2);
        }
    }
};
static_assert(sizeof(CPanelAB23) == 0xf0, "CPanelAB23 size");

// src: guess - allocates panel A subclass and registers two UI event handlers (client.dll:0xb64190)
CPanelAB23* CreatePanelAB23(void* pArg, IRefTargetB23* pParent) {
    return new CPanelAB23(pParent ? pParent->ResolveOwner() : nullptr, pArg);
}

// =============================================================================
// 5. Panel factory with 3 event listeners (client.dll:0xb8cbb0, 347 B)
// =============================================================================
extern void* g_pPanelBVTableB23;      // src: client.dll:0xcd5ee0
extern SUIEventSymbolB23 g_SymB1B23;  // src: client.dll:0x104ba00
extern SUIEventSymbolB23 g_SymB2B23;  // src: client.dll:0x104c14c
extern SUIEventSymbolB23 g_SymB3B23;  // src: client.dll:0x104c148
extern void OnPanelBEvent1B23();      // src: client.dll:0xb8ce10
extern void OnPanelBEvent2B23();      // src: client.dll:0xb8cd10

class IPanelInnerB23 {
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
    virtual void SetInteractive(bool bVal) = 0; // slot 29 (+0xe8)
};

class CPanelBBaseB23 {
public:
    CPanelBBaseB23(void* pOwner, void* pArg); // src: client.dll:0xaf5d30
    void* m_pVTable;           // +0x00
    IPanelInnerB23* m_pInner;  // +0x08
    uint8_t m_Opaque10[0x10];  // +0x10 // RULE-EXCEPTION: filler-member, opaque panel base
};

class CPanelBB23 : public CPanelBBaseB23 {
public:
    SRefHandleB23 m_Handle;    // +0x20
    uint8_t m_bFlag28;         // +0x28

    CPanelBB23(void* pOwner, void* pArg)
        : CPanelBBaseB23(pOwner, pArg)
        , m_Handle(g_InvalidRefB23)
        , m_bFlag28(0) {
        m_pVTable = &g_pPanelBVTableB23;
        m_pInner->SetInteractive(false);
        if (g_pRefManagerB23) {
            SUISlotDelegateB23 d1 = { this, reinterpret_cast<void*>(&OnPanelBEvent1B23) };
            SUIEventSymbolB23 s1 = g_SymB1B23;
            g_pRefManagerB23->RegisterEventHandlerB(s1, d1);
        }
        if (g_pRefManagerB23) {
            SUISlotDelegateB23 d2 = { this, reinterpret_cast<void*>(&OnPanelBEvent2B23) };
            SUIEventSymbolB23 s2 = g_SymB2B23;
            g_pRefManagerB23->RegisterEventHandlerB(s2, d2);
        }
        if (g_pRefManagerB23) {
            SUISlotDelegateB23 d3 = { this, reinterpret_cast<void*>(&OnPanelBEvent2B23) };
            SUIEventSymbolB23 s3 = g_SymB3B23;
            g_pRefManagerB23->RegisterEventHandlerB(s3, d3);
        }
    }
};
static_assert(sizeof(CPanelBB23) == 0x30, "CPanelBB23 size");

// src: guess - allocates panel B subclass and registers three UI event handlers (client.dll:0xb8cbb0)
CPanelBB23* CreatePanelBB23(void* pArg, IRefTargetB23* pParent) {
    return new CPanelBB23(pParent ? pParent->ResolveOwner() : nullptr, pArg);
}

// =============================================================================
// 6-8. CResourceName Set / Format / FixupAndHash (0xbf1c40, 0xbf1d90, 0xbf1ee0)
// =============================================================================
extern bool FixupResourceName(CBufferString& name);                                                    // src: client.dll:0xbf1700
extern bool FixupResourceNameWithExtension(CBufferString* pName, const char* pExtension, bool bForce); // src: client.dll:0xbf1a10
extern uint64_t MurmurHash64B23(const void* pKey, int nLen, uint32_t nSeed);                           // src: client.dll:0xbf8b60
extern uint64_t ComputeResourceExtHashB23(const char* pName);                                          // src: client.dll:0xbf15b0

class CResourceNameB23 {
public:
    CBufferStringFixed<200> m_sName; // +0x00
    uint64_t m_nResourceID;          // +0xd0
    uint64_t m_nExtHash;             // +0xd8

    void Clear() {
        m_sName.Clear();
        m_nResourceID = 0;
        m_nExtHash = 0;
    }

    // src: public Source 2 SDK CResourceName::Set (client.dll:0xbf1c40)
    bool Set(const char* pszName);
    // src: public Source 2 SDK CResourceName::Format (client.dll:0xbf1d90)
    bool Format(const char* pszFormat, ...);
    // src: guess - fixes up resource name with optional extension and updates hashes (client.dll:0xbf1ee0)
    bool Fixup(const char* pszExtension, bool bForceExtension);
};
static_assert(offsetof(CResourceNameB23, m_nResourceID) == 0xd0, "m_nResourceID");
static_assert(sizeof(CResourceNameB23) == 0xe0, "CResourceNameB23 size");

bool CResourceNameB23::Set(const char* pszName) {
    m_sName.Set(pszName);
    if (m_sName.Length() == 0) {
        Clear();
        return true;
    }
    if (!FixupResourceName(m_sName)) {
        Clear();
        return false;
    }
    m_nResourceID = MurmurHash64B23(m_sName.Get(), m_sName.Length(), 0xEDABCDEF);
    m_nExtHash = ComputeResourceExtHashB23(m_sName.Get());
    return true;
}

bool CResourceNameB23::Format(const char* pszFormat, ...) {
    va_list args;
    va_start(args, pszFormat);
    m_sName.Clear();
    m_sName.AppendFormatV(pszFormat, args);
    va_end(args);
    if (m_sName.Length() == 0) {
        Clear();
        return true;
    }
    if (!FixupResourceName(m_sName)) {
        Clear();
        return false;
    }
    m_nResourceID = MurmurHash64B23(m_sName.Get(), m_sName.Length(), 0xEDABCDEF);
    m_nExtHash = ComputeResourceExtHashB23(m_sName.Get());
    return true;
}

bool CResourceNameB23::Fixup(const char* pszExtension, bool bForceExtension) {
    if (m_sName.Length() == 0) {
        m_sName.Clear();
        m_nResourceID = 0;
        m_nExtHash = ComputeResourceExtHashB23(m_sName.Get());
        return true;
    }
    bool bOk;
    if (pszExtension) {
        if (bForceExtension) {
            m_sName.SetExtension(pszExtension);
        }
        bOk = FixupResourceNameWithExtension(&m_sName, pszExtension, false);
    } else {
        bOk = FixupResourceName(m_sName);
    }
    if (!bOk) {
        Clear();
        return false;
    }
    m_nResourceID = MurmurHash64B23(m_sName.Get(), m_sName.Length(), 0xEDABCDEF);
    m_nExtHash = ComputeResourceExtHashB23(m_sName.Get());
    return true;
}

// =============================================================================
// 9. Recursive KeyValues tree visitor (client.dll:0xbfd0d0, 340 B)
// =============================================================================
#pragma pack(push, 4)
struct SKVNodeB23 {
    SKVNodeB23* m_pSub;   // +0x00
    uint32_t m_nFlags;    // +0x08 (0x07000000 type mask, 0x40000000 is section)
    SKVNodeB23* m_pPeer;  // +0x0c

    bool IsLeaf() const { return (m_nFlags & 0x07000000) != 0; }
    bool IsSection() const { return !IsLeaf() && (m_nFlags & 0x40000000) != 0; }

    SKVNodeB23* GetFirstSubKey() const {
        if (IsSection()) {
            return m_pSub;
        }
        return nullptr;
    }

    SKVNodeB23* GetFirstValue() const {
        SKVNodeB23* p = GetFirstSubKey();
        while (p && !p->IsLeaf()) {
            p = p->m_pPeer;
        }
        return p;
    }

    SKVNodeB23* GetNextValue() const {
        SKVNodeB23* p = m_pPeer;
        while (p && !p->IsLeaf()) {
            p = p->m_pPeer;
        }
        return p;
    }

    SKVNodeB23* GetFirstTrueSubKey() const {
        SKVNodeB23* p = GetFirstSubKey();
        while (p && p->IsLeaf()) {
            p = p->m_pPeer;
        }
        return p;
    }

    SKVNodeB23* GetNextTrueSubKey() const {
        SKVNodeB23* p = m_pPeer;
        while (p && p->IsLeaf()) {
            p = p->m_pPeer;
        }
        return p;
    }
};
static_assert(offsetof(SKVNodeB23, m_pPeer) == 0x0c, "m_pPeer");
#pragma pack(pop)

class IKVVisitorB23 {
public:
    virtual bool OnEnterSection(SKVNodeB23* pNode) = 0;            // slot 0
    virtual bool OnVisitLeaf(SKVNodeB23* pNode, int nDepth) = 0;   // slot 1
    virtual void OnLeaveSection(SKVNodeB23* pNode, int nDepth) = 0;// slot 2
};

// src: guess - recursively traverses KeyValues tree calling visitor hooks (client.dll:0xbfd0d0)
bool VisitKVTreeB23(SKVNodeB23* pNode, IKVVisitorB23* pVisitor, int nDepth) {
    if (!pVisitor->OnEnterSection(pNode)) {
        return false;
    }
    if (pNode) {
        for (SKVNodeB23* pVal = pNode->GetFirstValue(); pVal; pVal = pVal->GetNextValue()) {
            if (!pVisitor->OnVisitLeaf(pVal, nDepth + 1)) {
                return false;
            }
        }
        for (SKVNodeB23* pSub = pNode->GetFirstTrueSubKey(); pSub; pSub = pSub->GetNextTrueSubKey()) {
            if (!VisitKVTreeB23(pSub, pVisitor, nDepth + 1)) {
                return false;
            }
        }
    }
    pVisitor->OnLeaveSection(pNode, nDepth);
    return true;
}

// =============================================================================
// 10. KeyValues pool-scoped buffer loader (client.dll:0xc02970, 319 B)
// =============================================================================
struct HKeySymbolB23 {
    uint32_t m_nSymbol;
};

class IKeyValuesSystemB23 {
public:
    virtual void* AllocKeyValuesMemory() = 0; // slot 0 (+0x00)
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual HKeySymbolB23* GetSymbolForStringCaseSensitive(HKeySymbolB23* pOut, HKeySymbolB23& hCaseInsensitive, const char* pName, bool bCreate) = 0; // slot 9 (+0x48)
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void* AllocMemoryPool() = 0; // slot 16 (+0x80)
    virtual void v17() = 0;
    virtual void* SetCurrentPool(void* pPool) = 0; // slot 18 (+0x90)
};

extern "C" __declspec(dllimport) IKeyValuesSystemB23* KeyValuesSystem(); // src: tier0.dll!KeyValuesSystem

#pragma pack(push, 4)
struct CKeyValuesB23 {
    CKeyValuesB23* m_pSub;   // +0x00
    uint32_t m_nFlags;       // +0x08
    CKeyValuesB23* m_pPeer;  // +0x0c

    bool LoadFromBuffer(const char* pBuffer); // src: client.dll:0xc01c40

    CKeyValuesB23(const char* pName)
        : m_pSub(nullptr)
        , m_pPeer(nullptr) {
        m_nFlags = (m_nFlags & 0x80FFFFFF) | 0x00FFFFFF;
        HKeySymbolB23 hCI;
        hCI.m_nSymbol = 0x00FFFFFF;
        HKeySymbolB23 hCS;
        HKeySymbolB23* pSym = KeyValuesSystem()->GetSymbolForStringCaseSensitive(&hCS, hCI, pName, true);
        uint32_t nSame = (pSym->m_nSymbol == hCI.m_nSymbol) ? 0x20000000u : 0u;
        m_nFlags = (m_nFlags & 0xDF000000u) | nSame | (pSym->m_nSymbol & 0x00FFFFFFu);
    }

    static void* operator new(size_t) {
        return KeyValuesSystem()->AllocKeyValuesMemory();
    }
};
#pragma pack(pop)

struct SKVWrapperB23 {
    CKeyValuesB23* m_pKV;
    void* m_pPool;
    SKVWrapperB23() : m_pKV(nullptr), m_pPool(nullptr) {}
};

// src: guess - parses KeyValues from buffer into dedicated memory pool (client.dll:0xc02970)
SKVWrapperB23* ParseKeyValuesPooledB23(uint8_t nType, const char* pBuffer) {
    SKVWrapperB23* pWrap = new SKVWrapperB23();
    pWrap->m_pPool = KeyValuesSystem()->AllocMemoryPool();
    void* pPrevPool = KeyValuesSystem()->SetCurrentPool(pWrap->m_pPool);
    CKeyValuesB23* pKV = new CKeyValuesB23("");
    pKV->m_nFlags = (pKV->m_nFlags & 0xF7FFFFFFu) | (static_cast<uint32_t>(nType) << 27);
    bool bOk = pKV->LoadFromBuffer(pBuffer);
    KeyValuesSystem()->SetCurrentPool(pPrevPool);
    pWrap->m_pKV = bOk ? pKV : nullptr;
    return pWrap;
}

// =============================================================================
// 11. CUtlRBTree::Insert (client.dll:0xc069e0, 322 B)
// =============================================================================
template <class T>
struct SRBNodeB23 {
    int32_t m_Left;    // +0x00
    int32_t m_Right;   // +0x04
    int32_t m_Parent;  // +0x08
    int32_t m_Tag;     // +0x0c
    T m_Data;          // +0x10
};
static_assert(sizeof(SRBNodeB23<uint64_t>) == 0x18, "SRBNodeB23 size");

struct CRBTreeB23 {
    bool (*m_LessFunc)(const uint64_t& a, const uint64_t& b); // +0x00
    SRBNodeB23<uint64_t>* m_pMemory;                          // +0x08
    int32_t m_nAllocationCount;                               // +0x10
    int32_t m_nGrowSize;                                      // +0x14
    int32_t m_Root;                                           // +0x18
    int32_t m_NumElements;                                    // +0x1c

    int32_t NewNode(const uint64_t& key);    // src: client.dll:0xc07f40
    void InsertRebalance(int32_t nNode);     // src: client.dll:0xb8af00
};

struct CRBTreeOwnerB23 {
    CRBTreeB23* m_pTree;

    // src: public Source 2 SDK CUtlRBTree::Insert (client.dll:0xc069e0)
    void Insert(uint64_t key);
};

void CRBTreeOwnerB23::Insert(uint64_t key) {
    CRBTreeB23* pTree = m_pTree;
    int32_t current = pTree->m_Root;
    int32_t parent = -1;
    bool leftchild = false;
    while (current != -1) {
        parent = current;
        if (pTree->m_LessFunc(key, pTree->m_pMemory[current].m_Data)) {
            leftchild = true;
            current = pTree->m_pMemory[current].m_Left;
        } else if (pTree->m_LessFunc(pTree->m_pMemory[current].m_Data, key)) {
            leftchild = false;
            current = pTree->m_pMemory[current].m_Right;
        } else {
            int32_t newNode = pTree->NewNode(key);
            SRBNodeB23<uint64_t>* pMem = pTree->m_pMemory;
            pMem[newNode].m_Parent = current;
            pMem[newNode].m_Left = -1;
            pMem[newNode].m_Right = -1;
            pMem[newNode].m_Tag = 0;
            if (current != -1) {
                pTree->m_pMemory[current].m_Right = newNode;
            } else {
                pTree->m_Root = newNode;
            }
            pTree->InsertRebalance(newNode);
            ++pTree->m_NumElements;
            return;
        }
    }
    int32_t newNode = pTree->NewNode(key);
    SRBNodeB23<uint64_t>* pMem = pTree->m_pMemory;
    pMem[newNode].m_Parent = parent;
    pMem[newNode].m_Left = -1;
    pMem[newNode].m_Right = -1;
    pMem[newNode].m_Tag = 0;
    if (parent != -1) {
        if (leftchild) {
            pTree->m_pMemory[parent].m_Left = newNode;
        } else {
            pTree->m_pMemory[parent].m_Right = newNode;
        }
    } else {
        pTree->m_Root = newNode;
    }
    pTree->InsertRebalance(newNode);
    ++pTree->m_NumElements;
}
