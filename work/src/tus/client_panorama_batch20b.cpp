// Reconstructed Source 2 client.dll panorama/utility/atexit batch 20b (gem-w1, r14)
// Canonical recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) void SteamAPI_UnregisterCallback(void* pCallback); // src: steam_api64.dll!SteamAPI_UnregisterCallback
}

class IMemAllocB20b {
public:
    virtual void v00() = 0;
    virtual void* Alloc(size_t nSize) = 0; // slot 1 (+0x08)
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void Free(void* pMem) = 0;     // slot 5 (+0x28)
};
extern "C" __declspec(dllimport) IMemAllocB20b* g_pMemAlloc; // src: tier0.dll!g_pMemAlloc

void operator delete(void* p, size_t nSize); // src: client.dll:0xacbeb0

// Shared CUtlMemory-like inline buffer helper used by global atexit dtors
template <typename T>
struct CUtlMemB20b {
    T* m_pMemory;          // +0x00
    int32_t m_nAllocCount; // +0x08
    int32_t m_nGrowSize;   // +0x0c

    ~CUtlMemB20b() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }
};

// =============================================================================
// 3. Indexed table lookup (client.dll:0xaed200, 94 B)
// =============================================================================
struct SIdxEntryB20b {
    int32_t m_nKey;   // +0x00
    int32_t m_nExtra; // +0x04
    int32_t m_nVal;   // +0x08
};
static_assert(sizeof(SIdxEntryB20b) == 0x0c, "SIdxEntryB20b size");

struct SIdxTableB20b {
    SIdxEntryB20b* m_pEntries; // +0x00
    int32_t m_nAlloc;          // +0x08
    int32_t Find();            // src: client.dll:0xaebb80
};

class CLookupOwnerB20b {
public:
    uint8_t m_Opaque00[0x2e0]; // +0x00..+0x2e0 // RULE-EXCEPTION: filler-member, opaque owner prefix
    SIdxTableB20b m_Table;     // +0x2e0
    uint8_t m_Opaque2F0[0x30]; // +0x2f0..+0x320 // RULE-EXCEPTION: filler-member, opaque owner gap
    int32_t* m_pValues;        // +0x320

    // src: guess - looks up index in table and maps to value array (client.dll:0xaed200)
    int32_t LookupValue();
};
static_assert(offsetof(CLookupOwnerB20b, m_Table) == 0x2e0, "m_Table");
static_assert(offsetof(CLookupOwnerB20b, m_pValues) == 0x320, "m_pValues");

int32_t CLookupOwnerB20b::LookupValue() {
    int32_t nIdx = m_Table.Find();
    if (nIdx >= 0 && nIdx < m_Table.m_nAlloc) {
        const SIdxEntryB20b& entry = m_Table.m_pEntries[nIdx];
        if (entry.m_nKey >= 0) {
            return m_pValues[entry.m_nVal];
        }
    }
    return -1;
}

// =============================================================================
// 4. Origin & matrix translation update (client.dll:0xae5e80, 127 B)
// =============================================================================
struct Vec3B20b {
    float x, y, z;
};

struct Matrix3x4B20b {
    float m[3][4];
    void Multiply(const Matrix3x4B20b* pOther, Matrix3x4B20b* pOut); // src: client.dll:0xad80a0
};

extern Matrix3x4B20b g_BaseMatB20b; // src: client.dll:0x104a988

extern bool VectorsEqualApproxB20b(const Vec3B20b* a, const Vec3B20b* b); // src: client.dll:0x8f040
extern void CopyMatToQuatPosB20b(const Matrix3x4B20b* pMat, void* pOut); // src: client.dll:0xada1e0

class CTransformOwnerB20b {
public:
    Vec3B20b m_vOrigin;          // +0x00
    uint8_t m_Opaque0C[0x19c];   // +0x0c..+0x1a8 // RULE-EXCEPTION: filler-member, opaque transform state
    Matrix3x4B20b m_Mat;         // +0x1a8
    uint8_t m_OutBuf[0x30];      // +0x1d8 // RULE-EXCEPTION: filler-member, opaque output transform

    void Rebuild(); // src: client.dll:0xae5f70

    // src: guess - sets origin and matrix translation column and updates derived transform (client.dll:0xae5e80)
    void SetOrigin(const Vec3B20b& vOrigin);
};
static_assert(offsetof(CTransformOwnerB20b, m_Mat) == 0x1a8, "m_Mat");
static_assert(offsetof(CTransformOwnerB20b, m_OutBuf) == 0x1d8, "m_OutBuf");

void CTransformOwnerB20b::SetOrigin(const Vec3B20b& vOrigin) {
    if (VectorsEqualApproxB20b(&m_vOrigin, &vOrigin)) {
        return;
    }
    m_vOrigin.x = vOrigin.x;
    m_vOrigin.y = vOrigin.y;
    m_vOrigin.z = vOrigin.z;
    m_Mat.m[0][3] = vOrigin.x;
    m_Mat.m[1][3] = vOrigin.y;
    m_Mat.m[2][3] = vOrigin.z;
    Matrix3x4B20b tmp;
    m_Mat.Multiply(&g_BaseMatB20b, &tmp);
    CopyMatToQuatPosB20b(&tmp, m_OutBuf);
    Rebuild();
}

// =============================================================================
// 5. Global short buffer atexit dtor (client.dll:0xc72670, 53 B)
// =============================================================================
struct SGlobalShortBufB20b {
    uint16_t m_nLen;
    uint16_t m_nFlags;
    uint32_t m_nPad;
    void* m_pData;
};
extern SGlobalShortBufB20b g_ShortBufB20b; // src: client.dll:0x11499c8

// src: guess - global short buffer atexit destructor (client.dll:0xc72670)
void AtexitDestroyShortBuf() {
    if (g_ShortBufB20b.m_nFlags > 1) {
        g_pMemAlloc->Free(g_ShortBufB20b.m_pData);
    }
    g_ShortBufB20b.m_pData = nullptr;
}

// =============================================================================
// 6-7. Global CUtlVector atexit dtors (0xc72ee0, 82 B; 0xc72f40, 82 B)
// =============================================================================
struct SGlobalVecB20b {
    int32_t m_nSize;       // +0x00
    int32_t m_nPad;        // +0x04
    CUtlMemB20b<uint8_t> m_Mem; // +0x08

    void DestroyElements(); // src: client.dll:0x296b80
    ~SGlobalVecB20b() {
        DestroyElements();
    }
};
extern SGlobalVecB20b g_GlobalVecA_B20b; // src: client.dll:0x114bbc8
extern SGlobalVecB20b g_GlobalVecB_B20b; // src: client.dll:0x114bc68

// src: guess - global vector atexit destructor A (client.dll:0xc72ee0)
void AtexitDestroyVecA() {
    g_GlobalVecA_B20b.~SGlobalVecB20b();
}

// src: guess - global vector atexit destructor B (client.dll:0xc72f40)
void AtexitDestroyVecB() {
    g_GlobalVecB_B20b.~SGlobalVecB20b();
}

// =============================================================================
// 8. Global Steam callback listener atexit dtor (client.dll:0xc74d70, 106 B)
// =============================================================================
class IUIUnregB20b {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0;
    virtual void UnregisterListener(void* pObj) = 0; // slot 47 (+0x178)
};
extern IUIUnregB20b* g_pUIEngineB20b; // src: client.dll:0x1121670

// src: RTTI (.?AV?$CCallbackImpl@$00@@)
template <int size>
class CCallbackImpl {
public:
    virtual void Run(void* pvParam) = 0;
    virtual ~CCallbackImpl() {
        if (m_nCallbackFlags & 1) {
            SteamAPI_UnregisterCallback(this);
        }
    }
    uint8_t m_nCallbackFlags; // +0x08
    int32_t m_iCallback;      // +0x0c
};

struct SCallbackSubB20b {
    uint8_t m_Opaque[0x28]; // RULE-EXCEPTION: filler-member, opaque callback member
    void Destroy();         // src: client.dll:0x3178e0
};

struct CSteamListenerB20b : public CCallbackImpl<1> {
    void Run(void* pvParam) override;
    uint8_t m_Opaque10[0x10]; // +0x10..+0x20 // RULE-EXCEPTION: filler-member, opaque listener state
    SCallbackSubB20b m_Sub;   // +0x20..+0x48
    uint8_t m_bUnused48;      // +0x48
    bool m_bRegistered;       // +0x49
};
extern CSteamListenerB20b g_SteamListenerB20b; // src: client.dll:0x1197850

// src: guess - global Steam callback listener atexit destructor (client.dll:0xc74d70)
void AtexitDestroySteamListener() {
    if (g_SteamListenerB20b.m_bRegistered) {
        if (g_pUIEngineB20b) {
            g_pUIEngineB20b->UnregisterListener(&g_SteamListenerB20b);
        }
        g_SteamListenerB20b.m_bRegistered = false;
    }
    g_SteamListenerB20b.m_Sub.Destroy();
    g_SteamListenerB20b.CCallbackImpl<1>::~CCallbackImpl();
}

// =============================================================================
// 9. Global 2-element array atexit dtor (client.dll:0xc75630, 138 B)
// =============================================================================
struct SArrayElemB20b {
    uint8_t m_Head[0x08];       // +0x00 // RULE-EXCEPTION: filler-member, opaque element prefix
    CUtlMemB20b<uint8_t> m_Mem; // +0x08
    uint8_t m_Tail[0x18];       // +0x18..+0x30 // RULE-EXCEPTION: filler-member, opaque element tail

    void CleanupA(); // src: client.dll:0x60d490
    void CleanupB(); // src: client.dll:0x610030
    ~SArrayElemB20b() {
        CleanupA();
        CleanupB();
    }
};
static_assert(sizeof(SArrayElemB20b) == 0x30, "SArrayElemB20b size");
extern SArrayElemB20b g_ElemArray2B20b[2]; // src: client.dll:0x11534f0

// src: guess - global 2-element array atexit destructor (client.dll:0xc75630)
void AtexitDestroyElemArray2() {
    SArrayElemB20b* p = g_ElemArray2B20b + 2;
    for (size_t i = 2; i != 0; ) {
        --p;
        --i;
        p->~SArrayElemB20b();
    }
}

// =============================================================================
// 10. Global resource handle atexit dtor (client.dll:0xc75990, 128 B)
// =============================================================================
struct SResourceBindingB20b {
    uint8_t m_Opaque00[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque binding prefix
    uint8_t m_nFlags;         // +0x10
    uint8_t m_Pad11[3];       // RULE-EXCEPTION: filler-member, alignment pad
    int32_t m_nPad14;
    long m_nRefCount;         // +0x18
};

class IResourceSystemB20b {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void DestroyBinding(SResourceBindingB20b* pBinding) = 0; // slot 2 (+0x10)
    virtual void v03() = 0;
    virtual void UnregisterBinding(SResourceBindingB20b* pBinding, int nArg, SResourceBindingB20b** ppHandle) = 0; // slot 4 (+0x20)
};
extern IResourceSystemB20b* g_pResourceSystemB20b; // src: client.dll:0x111bc68
extern SResourceBindingB20b* g_pGlobalBindingB20b; // src: client.dll:0x11520b8

// src: guess - global resource handle atexit destructor (client.dll:0xc75990)
void AtexitDestroyGlobalBinding() {
    if (g_pGlobalBindingB20b && g_pResourceSystemB20b) {
        if (g_pGlobalBindingB20b->m_nFlags & 0x20) {
            g_pResourceSystemB20b->UnregisterBinding(g_pGlobalBindingB20b, 2, &g_pGlobalBindingB20b);
        }
        _InterlockedDecrement(&g_pGlobalBindingB20b->m_nRefCount);
        if (g_pResourceSystemB20b) {
            if (g_pGlobalBindingB20b->m_nRefCount == 0) {
                g_pResourceSystemB20b->DestroyBinding(g_pGlobalBindingB20b);
            }
        }
        g_pGlobalBindingB20b = nullptr;
    }
}

// =============================================================================
// 11. Global tagged pointer holder atexit dtor (client.dll:0xc71500, 106 B)
// =============================================================================
struct STaggedInnerB20b {
    void* m_pData;  // +0x00
    void* m_pOwner; // +0x08
    void ReleaseData(); // src: client.dll:0x9cb140
};
static_assert(sizeof(STaggedInnerB20b) == 0x10, "STaggedInnerB20b size");

namespace google {
namespace protobuf {
// src: RTTI (.?AVMessageLite@protobuf@google@@)
class MessageLite {
public:
    virtual ~MessageLite() {}
};
} // namespace protobuf
} // namespace google

// src: RTTI (.?AVCMsgGCToClientEventInfo_Currency@@)
class CMsgGCToClientEventInfo_Currency : public google::protobuf::MessageLite {
public:
    ~CMsgGCToClientEventInfo_Currency() override {
        uintptr_t u = m_uTagged;
        if (u & 1) {
            STaggedInnerB20b* p = reinterpret_cast<STaggedInnerB20b*>(u & ~uintptr_t(1));
            if (p && !p->m_pOwner) {
                if (p->m_pData) {
                    p->ReleaseData();
                }
                operator delete(p, sizeof(STaggedInnerB20b));
            }
        }
        m_uTagged = 0;
    }
    uintptr_t m_uTagged; // +0x08
};
extern CMsgGCToClientEventInfo_Currency g_TaggedHolderB20b; // src: client.dll:0x1194458

// src: guess - global tagged pointer holder atexit destructor (client.dll:0xc71500)
void AtexitDestroyTaggedHolder() {
    g_TaggedHolderB20b.~CMsgGCToClientEventInfo_Currency();
}

// =============================================================================
// 12. Global CUtlVector purge + free atexit dtor (client.dll:0xc703b0, 135 B)
// =============================================================================
struct SGlobalVecPurgeB20b {
    int32_t m_nSize;            // +0x00
    int32_t m_nPad;             // +0x04
    CUtlMemB20b<uint8_t> m_Mem; // +0x08

    void DestructAll(); // src: client.dll:0x76a30
    void Purge() {
        DestructAll();
        m_nSize = 0;
        if ((m_Mem.m_nGrowSize & 0xc0000000) == 0) {
            if (m_Mem.m_pMemory) {
                g_pMemAlloc->Free(m_Mem.m_pMemory);
                m_Mem.m_pMemory = nullptr;
            }
            m_Mem.m_nAllocCount = 0;
        }
    }
    ~SGlobalVecPurgeB20b() {
        Purge();
    }
};
extern SGlobalVecPurgeB20b g_GlobalVecPurgeB20b; // src: client.dll:0x10a8238

// src: guess - global vector purge+free atexit destructor (client.dll:0xc703b0)
void AtexitDestroyVecPurge() {
    g_GlobalVecPurgeB20b.~SGlobalVecPurgeB20b();
}

// =============================================================================
// 13. Global hash table atexit dtor (client.dll:0xc73710, 140 B)
// =============================================================================
struct SHashSlotB20b {
    int32_t m_nHash;
    int32_t m_nVal;
};

struct SGlobalHashB20b {
    CUtlMemB20b<SHashSlotB20b> m_Mem; // +0x00
    int32_t m_nCount;                 // +0x10

    void RemoveAll() {
        int32_t nRemaining = m_nCount;
        SHashSlotB20b* pMem = m_Mem.m_pMemory;
        if (nRemaining != 0) {
            for (int32_t i = m_Mem.m_nAllocCount - 1; i >= 0; --i) {
                if (pMem[i].m_nHash >= 0) {
                    pMem[i].m_nHash = static_cast<int32_t>(0x80000000u);
                    if (--nRemaining == 0) {
                        break;
                    }
                }
            }
            m_nCount = 0;
        }
    }
    ~SGlobalHashB20b() {
        RemoveAll();
    }
};
extern SGlobalHashB20b g_GlobalHashB20b; // src: client.dll:0x10ab9d8

// src: guess - global hash table atexit destructor (client.dll:0xc73710)
void AtexitDestroyHash() {
    g_GlobalHashB20b.~SGlobalHashB20b();
}

// =============================================================================
// 14. Global scoped object atexit dtor (client.dll:0xc75380, 121 B)
// =============================================================================
class IDeletableB20b {
public:
    virtual ~IDeletableB20b() = 0;
};

struct SInnerContainerB20b {
    void* m_pBase;             // +0x00
    void* m_pAlloc;            // +0x08
    uint8_t m_Opaque10[0x08];  // +0x10 // RULE-EXCEPTION: filler-member, opaque container tail
    IDeletableB20b* m_pOwned;  // +0x18

    void Clear(); // src: client.dll:0x27f300
    ~SInnerContainerB20b() {
        Clear();
        if (m_pAlloc) {
            g_pMemAlloc->Free(m_pAlloc);
            m_pAlloc = nullptr;
        }
        m_pBase = nullptr;
    }
};

struct SGlobalScopedB20b {
    bool m_bActive;               // +0x00
    uint8_t m_Pad01[7];           // RULE-EXCEPTION: filler-member, alignment pad
    SInnerContainerB20b m_Inner;  // +0x08

    ~SGlobalScopedB20b() {
        if (m_bActive) {
            m_bActive = false;
            m_Inner.Clear();
            delete m_Inner.m_pOwned;
            m_Inner.m_pOwned = nullptr;
        }
    }
};
extern SGlobalScopedB20b g_GlobalScopedB20b; // src: client.dll:0x1151e48

// src: guess - global scoped object atexit destructor (client.dll:0xc75380)
void AtexitDestroyScoped() {
    g_GlobalScopedB20b.~SGlobalScopedB20b();
}
