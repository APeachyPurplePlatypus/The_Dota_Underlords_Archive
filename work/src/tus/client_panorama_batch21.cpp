// Reconstructed Source 2 client.dll batch 21 (gem-w1, r15)
// Canonical recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* pStr1, const char* pStr2); // src: tier0.dll!V_stricmp_fast
__declspec(dllimport) int64_t V_atoi64(const char* pStr);                       // src: tier0.dll!V_atoi64
}

class IMemAllocB21 {
public:
    virtual void v00() = 0;
    virtual void* Alloc(size_t nSize) = 0; // slot 1 (+0x08)
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void Free(void* pMem) = 0;     // slot 5 (+0x28)
};
extern "C" __declspec(dllimport) IMemAllocB21* g_pMemAlloc; // src: tier0.dll!g_pMemAlloc

void operator delete(void* p, size_t nSize); // src: client.dll:0xacbeb0

class __declspec(dllimport) CThreadMutex {
public:
    ~CThreadMutex(); // src: tier0.dll!??1CThreadMutex@@QEAA@XZ
private:
    uint64_t m_Words[7]; // 0x38 bytes
};

template <typename T>
struct CUtlMemB21 {
    T* m_pMemory;          // +0x00
    int32_t m_nAllocCount; // +0x08
    int32_t m_nGrowSize;   // +0x0c

    void Purge() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }

    ~CUtlMemB21() {
        Purge();
    }
};

// =============================================================================
// 1. Global CUtlLinkedList + CThreadMutex atexit dtor (client.dll:0xc72740, 219 B)
// =============================================================================
struct SLinkedNodeB21 {
    uint64_t m_Payload;  // +0x00
    uint16_t m_Previous; // +0x08
    uint16_t m_Next;     // +0x0a
    uint32_t m_Reserved; // +0x0c
};
static_assert(sizeof(SLinkedNodeB21) == 0x10, "SLinkedNodeB21 size");

struct SGlobalLinkedListB21 {
    CThreadMutex m_Mutex;               // +0x00 (0x10a9b98)
    CUtlMemB21<SLinkedNodeB21> m_Memory;// +0x38 (0x10a9bd0)
    uint16_t m_Head;                    // +0x48 (0x10a9be0)
    uint16_t m_Tail;                    // +0x4a (0x10a9be2)
    uint16_t m_FirstFree;               // +0x4c (0x10a9be4)
    uint16_t m_NumElements;             // +0x4e (0x10a9be6)
    uint16_t m_TotalElements;           // +0x50 (0x10a9be8)
    uint16_t m_LastAlloc;               // +0x52 (0x10a9bea)

    void RemoveAll() {
        if (m_LastAlloc == 0xffff) {
            return;
        }
        uint16_t i = m_Head;
        if (i != 0xffff) {
            uint16_t next;
            do {
                SLinkedNodeB21& node = m_Memory.m_pMemory[i];
                next = node.m_Next;
                node.m_Previous = i;
                node.m_Next = (next == 0xffff) ? m_FirstFree : next;
                i = next;
            } while (i != 0xffff);
        }
        if (m_Head != 0xffff) {
            m_FirstFree = m_Head;
        }
        m_Head = 0xffff;
        m_Tail = 0xffff;
        m_NumElements = 0;
    }

    ~SGlobalLinkedListB21() {
        RemoveAll();
    }
};
static_assert(offsetof(SGlobalLinkedListB21, m_Memory) == 0x38, "m_Memory");
static_assert(offsetof(SGlobalLinkedListB21, m_LastAlloc) == 0x52, "m_LastAlloc");

extern SGlobalLinkedListB21 g_LinkedListB21; // src: client.dll:0x10a9b98

// src: guess - global mutexed linked-list atexit destructor (client.dll:0xc72740)
void AtexitDestroyGlobalLinkedList() {
    g_LinkedListB21.~SGlobalLinkedListB21();
}

// =============================================================================
// 2. CEnvCubemapFogSystem atexit dtor (client.dll:0xc72930, 244 B)
// =============================================================================
class IGameEventManager2B21 {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void RemoveListener(void* pListener) = 0; // slot 5 (+0x28)
};
extern IGameEventManager2B21* g_pGameEventManager2B21; // src: client.dll:0x118d6a0

class IGameSystem {
public:
    virtual ~IGameSystem() {}
    uint64_t m_SystemState; // +0x08
};

class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class CGameEventListener : public IGameEventListener2 {
public:
    bool m_bRegisteredForEvents; // +0x08
    virtual ~CGameEventListener() {
        if (m_bRegisteredForEvents) {
            if (g_pGameEventManager2B21) {
                g_pGameEventManager2B21->RemoveListener(this);
            }
            m_bRegisteredForEvents = false;
        }
    }
};

struct SUtlVecB21 {
    int32_t m_nSize;             // +0x00
    int32_t m_nReserved;         // +0x04
    CUtlMemB21<uint8_t> m_Memory;// +0x08

    ~SUtlVecB21() {
        m_nSize = 0;
        m_Memory.Purge();
    }
};

class CFogMemberB21 {
public:
    uint64_t m_Data;
    ~CFogMemberB21(); // src: client.dll:0x2864a0
};

class CEnvCubemapFogSystem : public IGameSystem, public CGameEventListener {
public:
    uint64_t m_Reserved20;      // +0x20 (0x10aa150)
    SUtlVecB21 m_Vec;           // +0x28 (0x10aa158)
    CFogMemberB21 m_Member;     // +0x40 (0x10aa170)

    virtual ~CEnvCubemapFogSystem() {}
};
static_assert(offsetof(CEnvCubemapFogSystem, m_Vec) == 0x28, "m_Vec");
static_assert(offsetof(CEnvCubemapFogSystem, m_Member) == 0x40, "m_Member");

extern CEnvCubemapFogSystem g_EnvCubemapFogSystem; // src: client.dll:0x10aa130

// src: RTTI - CEnvCubemapFogSystem atexit destructor (client.dll:0xc72930)
void AtexitDestroyEnvCubemapFogSystem() {
    g_EnvCubemapFogSystem.~CEnvCubemapFogSystem();
}

// =============================================================================
// 3. CDefaultResponseSystem atexit dtor (client.dll:0xc754b0, 214 B)
// =============================================================================
class IResponseSystem {
public:
    virtual ~IResponseSystem() {}
};

class IRefCountedInnerB21 {
public:
    virtual ~IRefCountedInnerB21() {}       // slot 0 (+0x00)
    virtual bool ShouldDelete();            // slot 1 (+0x08)
};

class CRefCountedObjB21 : public IRefCountedInnerB21 {
public:
    long volatile m_nRefCount;     // +0x08 // volatile: interlocked refcount decrement

    void Release() {
        if (_InterlockedExchangeAdd(&m_nRefCount, -1) == 1) {
            if (ShouldDelete()) {
                delete static_cast<IRefCountedInnerB21*>(this);
            }
        }
    }
};

struct SRefCountedWrapperB21 {
    uint64_t m_Reserved00;         // +0x00
    CRefCountedObjB21 m_Inner;     // +0x08 (+0x10 is refcount)

    void Release() {
        m_Inner.Release();
    }
};

struct SRespSubObjB21 {
    uint64_t m_First;
    uint64_t m_Second;
    ~SRespSubObjB21(); // src: client.dll:0xbf5240
};
static_assert(sizeof(SRespSubObjB21) == 0x10, "SRespSubObjB21 size");

struct SRespHandleB21 {
    void* m_pData;
    void Destroy(); // src: client.dll:0xaf4d00
};

class CRespMemberB21 {
public:
    uint64_t m_Field0;
    uint64_t m_Field1;
    uint64_t m_Field2;
    uint64_t m_Field3;
    uint64_t m_Field4;
    uint64_t m_Field5;
    ~CRespMemberB21(); // src: client.dll:0x2d3860
};

class CDefaultResponseSystem : public IGameSystem, public IResponseSystem {
public:
    uint64_t m_Reserved18;         // +0x18 (0x10ae668)
    uint64_t m_Reserved20;         // +0x20 (0x10ae670)
    CRespMemberB21 m_Member;       // +0x28 (0x10ae678)
    SRespSubObjB21* m_pSubObj;     // +0x58 (0x10ae6a8)
    SRespHandleB21 m_Handle;       // +0x60 (0x10ae6b0)
    SRefCountedWrapperB21* m_pRefObj; // +0x68 (0x10ae6b8)

    virtual ~CDefaultResponseSystem() {
        if (m_pRefObj) {
            m_pRefObj->Release();
            m_pRefObj = nullptr;
        }
        SRespSubObjB21* pSubObj = m_pSubObj;
        if (pSubObj) {
            pSubObj->~SRespSubObjB21();
            operator delete(pSubObj, sizeof(SRespSubObjB21));
        }
        m_pSubObj = nullptr;
        if (m_Handle.m_pData) {
            m_Handle.Destroy();
        }
    }
};
static_assert(offsetof(CDefaultResponseSystem, m_Member) == 0x28, "m_Member");
static_assert(offsetof(CDefaultResponseSystem, m_pSubObj) == 0x58, "m_pSubObj");
static_assert(offsetof(CDefaultResponseSystem, m_Handle) == 0x60, "m_Handle");
static_assert(offsetof(CDefaultResponseSystem, m_pRefObj) == 0x68, "m_pRefObj");

extern CDefaultResponseSystem g_DefaultResponseSystem; // src: client.dll:0x10ae650

// src: RTTI - CDefaultResponseSystem atexit destructor (client.dll:0xc754b0)
void AtexitDestroyDefaultResponseSystem() {
    g_DefaultResponseSystem.~CDefaultResponseSystem();
}

// =============================================================================
// 4. Point-to-segment sphere intersection (client.dll:0xae45d0, 233 B)
// =============================================================================
struct Vec3B21 {
    float x, y, z;
};

// src: guess - tests whether sphere (pCenter, flRadius) intersects capsule segment (pStart, vDir, flSegRadius) (client.dll:0xae45d0)
bool SegmentIntersectsSphereB21(const Vec3B21& vStart, const Vec3B21& vDelta, const Vec3B21& vPoint, float flRadius1, float flRadius2) {
    float dx = vPoint.x - vStart.x;
    float dy = vPoint.y - vStart.y;
    float dz = vPoint.z - vStart.z;
    float flTotalR = flRadius1 + flRadius2;
    float flDot = dy * vDelta.y + dz * vDelta.z + dx * vDelta.x;
    float t = 0.0f;
    if (flDot > 0.0f) {
        float flLenSq = vDelta.x * vDelta.x + vDelta.y * vDelta.y + vDelta.z * vDelta.z;
        if (flDot > flLenSq) {
            t = 1.0f;
        } else {
            t = flDot / flLenSq;
        }
    }
    float cx = vStart.x + vDelta.x * t - vPoint.x;
    float cy = vStart.y + vDelta.y * t - vPoint.y;
    float cz = vStart.z + vDelta.z * t - vPoint.z;
    float flDistSq = cy * cy + cx * cx + cz * cz;
    return flTotalR * flTotalR >= flDistSq;
}

// =============================================================================
// 5. Matrix columns -> quat/pos transform helper (client.dll:0xae5b00, 143 B)
// =============================================================================
struct Matrix3x4B21 {
    float m[3][4];
    void Multiply(const Matrix3x4B21* pOther, Matrix3x4B21* pOut); // src: client.dll:0xad80a0
};

extern Matrix3x4B21 g_BaseMatB21;                                      // src: client.dll:0x104a988
extern void CopyMatToQuatPosB21(const Matrix3x4B21* pMat, void* pOut); // src: client.dll:0xada1e0

// src: guess - populates matrix from basis columns + origin, multiplies by base matrix, converts to output transform (client.dll:0xae5b00)
void BuildTransformFromBasisB21(void* pOut, Matrix3x4B21* pMat, const Vec3B21& vOrigin, const Vec3B21& vCol0, const Vec3B21& vCol1, const Vec3B21& vCol2) {
    pMat->m[0][0] = vCol0.x;
    pMat->m[1][0] = vCol0.y;
    pMat->m[2][0] = vCol0.z;
    pMat->m[0][1] = vCol1.x;
    pMat->m[1][1] = vCol1.y;
    pMat->m[2][1] = vCol1.z;
    pMat->m[0][2] = vCol2.x;
    pMat->m[1][2] = vCol2.y;
    pMat->m[2][2] = vCol2.z;
    pMat->m[0][3] = vOrigin.x;
    pMat->m[1][3] = vOrigin.y;
    pMat->m[2][3] = vOrigin.z;
    Matrix3x4B21 tmp;
    pMat->Multiply(&g_BaseMatB21, &tmp);
    CopyMatToQuatPosB21(&tmp, pOut);
}

// =============================================================================
// 6. Variant-to-enum-or-int parser (client.dll:0xaea0e0, 250 B)
// =============================================================================
struct SScriptVariantB21 {
    uint8_t m_RawType;   // +0x00 (bits 2..5)
    uint64_t m_RawValue; // +0x08

    uint8_t GetType() const { return (m_RawType >> 2) & 0xf; }
    const char* AsString(const char* pDefault) const; // src: client.dll:0xaac060

    int64_t AsInt64() const {
        uint8_t t = GetType();
        if (t == 2) {
            return static_cast<uint8_t>(m_RawValue);
        }
        if (t == 3 || t == 4) {
            return static_cast<int64_t>(m_RawValue);
        }
        if (t == 5) {
            return static_cast<int64_t>(*reinterpret_cast<const double*>(&m_RawValue));
        }
        if (t == 6) {
            return V_atoi64(AsString(""));
        }
        return 0;
    }
};

struct SEnumEntryB21 {
    int32_t m_nValue;    // +0x00
    int32_t m_nReserved; // +0x04
    const char* m_pName; // +0x08
    uint64_t m_Extra;    // +0x10
};
static_assert(sizeof(SEnumEntryB21) == 0x18, "SEnumEntryB21 size");

extern SEnumEntryB21 g_EnumTableB21[5]; // src: client.dll:0x104b760

// src: guess - parses variant as named enum value (defaulting to 1) or integer (client.dll:0xaea0e0)
void ParseEnumOrIntVariantB21(void* /*pCtx*/, int32_t* pOut, const SScriptVariantB21* pVar) {
    if (pVar->GetType() == 6) {
        const char* pStr = pVar->AsString("");
        for (size_t i = 0; i < 5; ++i) {
            if (V_stricmp_fast(g_EnumTableB21[i].m_pName, pStr) == 0) {
                *pOut = g_EnumTableB21[i].m_nValue;
                return;
            }
        }
        *pOut = 1;
    }
    *pOut = static_cast<int32_t>(pVar->AsInt64());
}
