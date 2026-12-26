#pragma once
// src: str `C:\buildworker\dac_rel_win64\build\src\kv3lib\kv3format_manager.cpp`;
//      host.dll:0x27dae0..0x295fff (KeyValues3 core, CKV3StringPool, CKV3FormatManager, CKV3TreeIterator; 3-DLL shared)
// Shared Source 2 Tier1 / kv3lib header.

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <new>

#define SOURCE2_NO_GLOBAL_NEW
#include "../tier0_memalloc.h"
#include "utlstring.h"

extern "C" {
__declspec(dllimport) int Plat_IsInDebugSession(int);                                                               // src: imp:tier0.dll!Plat_IsInDebugSession
__declspec(dllimport) void Plat_UUIDToString(const void* pUUID, char* pOutBuf, size_t nBufLen);                     // src: imp:tier0.dll!Plat_UUIDToString
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);                                           // src: imp:tier0.dll!V_stricmp_fast
__declspec(dllimport) double V_atofloat64(const char* pStr);                                                        // src: imp:tier0.dll!V_atofloat64
__declspec(dllimport) int64_t V_atoi64(const char* pStr);                                                         // src: imp:tier0.dll!V_atoi64
__declspec(dllimport) uint64_t V_atoui64(const char* pStr);                                                       // src: imp:tier0.dll!V_atoui64
__declspec(dllimport) void RegisterStringToken(uint32_t nHash, const char* pszStr, bool bCaseSensitive, bool bStore); // src: imp:vstdlib.dll!RegisterStringToken
}
__declspec(dllimport) const char* V_stristr_fast(const char* pStr, const char* pSearch); // src: imp:tier0.dll!?V_stristr_fast@@YAPEBDPEBD0@Z

// The three value types below are also defined, token for token, by the entity headers (client_entities.h, pulled in by
// server_entities.h / server_gamemodes.h). A translation unit that includes those headers first defines
// SOURCE2_ENTITY_MATH_TYPES_DEFINED before this header so that game code can use KeyValues3 next to the entity classes
// (first user: CDAC_GM_Tutorial slot 42, server.dll:0x220190). Without the macro this header is unchanged.
#ifndef SOURCE2_ENTITY_MATH_TYPES_DEFINED
class Vector {
public:
    float x, y, z;
    bool operator!=(const Vector& other) const; // src: client.dll:0x090880
};
static_assert(sizeof(Vector) == 12, "Vector size");
#endif // SOURCE2_ENTITY_MATH_TYPES_DEFINED

bool operator==(const Vector& a, const Vector& b); // src: host.dll:0x297970

extern Vector vec3_origin; // src: client.dll:0x111d0b0

#ifndef SOURCE2_ENTITY_MATH_TYPES_DEFINED
class QAngle {
public:
    float x, y, z;
};
static_assert(sizeof(QAngle) == 12, "QAngle size");
#endif // SOURCE2_ENTITY_MATH_TYPES_DEFINED

extern const QAngle vec3_angle; // src: host.dll:0x3a8998

struct Vector4D {
    float x, y, z, w;
    Vector4D() = default;
    Vector4D(float fx, float fy, float fz, float fw) : x(fx), y(fy), z(fz), w(fw) {}
};
static_assert(sizeof(Vector4D) == 16, "Vector4D size");

#ifndef SOURCE2_ENTITY_MATH_TYPES_DEFINED
class Color {
public:
    uint8_t r, g, b, a;
    Color() {
        r = 0;
        g = 0;
        b = 0;
        a = 0;
    }
    Color(int rr, int gg, int bb, int aa) {
        r = static_cast<uint8_t>(rr);
        g = static_cast<uint8_t>(gg);
        b = static_cast<uint8_t>(bb);
        a = static_cast<uint8_t>(aa);
    }
};
static_assert(sizeof(Color) == 4, "Color size");
#endif // SOURCE2_ENTITY_MATH_TYPES_DEFINED

namespace kv3_mem {
int UtlMemory_CalcNewAllocationCount(int nAllocationCount, int nGrowSize, int nNewSize, int nBytesItem);
void* UtlMemory_Realloc(void* pMemory, bool bWasAllocated, size_t nNewSizeBytes, size_t nOldSizeBytes);
}

uint32_t MurmurHash2(const char* pszStr, uint32_t nSeed);
uint32_t MurmurHash2Bytes(const void* pKey, int nLen, uint32_t nSeed);
extern bool g_bTrackStringTokens;

// ---- KV3 allocator containers (unsigned grow-size flags for exact bts/and mask codegen) ----
template <class T>
class CUtlMemoryKV3 {
public:
    enum {
        EXTERNAL_BUFFER_MARKER = 0x40000000u,
        EXTERNAL_CONST_BUFFER_MARKER = 0x80000000u,
        GROW_MASK = 0x3FFFFFFFu,
        EXTERNAL_FLAGS = 0xC0000000u
    };

    T* m_pMemory;
    int m_nAllocationCount;
    uint32_t m_nGrowSize;

    CUtlMemoryKV3() = default;
    CUtlMemoryKV3(T* pMem, int nAlloc)
        : m_pMemory(pMem), m_nAllocationCount(nAlloc), m_nGrowSize(EXTERNAL_CONST_BUFFER_MARKER) {}
    CUtlMemoryKV3(int nGrowSize, int nInitAllocationCount)
        : m_pMemory(nullptr), m_nAllocationCount(0), m_nGrowSize((uint32_t)nGrowSize) {
        if (nInitAllocationCount > 0) {
            m_pMemory = (T*)kv3_mem::UtlMemory_Realloc(
                nullptr, true, (size_t)nInitAllocationCount * sizeof(T), 0);
            m_nAllocationCount = nInitAllocationCount;
        }
    }
    void SetExternalBuffer(T* pMemory, int numElements) {
        m_pMemory = pMemory;
        m_nAllocationCount = numElements;
        m_nGrowSize = EXTERNAL_BUFFER_MARKER;
    }
    void SetExternalBuffer(const T* pMemory, int numElements) {
        Purge();
        m_pMemory = (T*)pMemory;
        m_nAllocationCount = numElements;
        m_nGrowSize = EXTERNAL_CONST_BUFFER_MARKER;
    }
    void Purge() {
        if ((m_nGrowSize & EXTERNAL_FLAGS) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
    ~CUtlMemoryKV3() {
        Purge();
    }

    bool IsExternallyAllocated() const { return (m_nGrowSize & EXTERNAL_FLAGS) != 0; }

    // The early-out tests EXTERNAL_BUFFER_MARKER on the masked flag pair. One source gives both shipped shapes: a
    // vector in memory compiles to `bt [m_nGrowSize],30` plus two later re-reads (host.dll:0x1ecaa0); a
    // scalar-replaced local keeps the masked pair in a register: `and r,0xC0000000; test r,0x7FFFFFFF`, then
    // `test r,r` twice (server.dll:0xb748e0, 0xb6f510, and 218 inline sites in server.dll game code).
    // guess: the spelling of the test (shifting the const marker out); a plain `& EXTERNAL_BUFFER_MARKER`, a
    // `& ~EXTERNAL_CONST_BUFFER_MARKER` mask and the two-compare forms each give only one of the two shapes
    // (work/notes/utlmemory-grow-form-i8d.md).
    void Grow(int num = 1) {
        if (((m_nGrowSize & EXTERNAL_FLAGS) << 1) != 0) {
            return;
        }
        int nAllocationRequested = m_nAllocationCount + num;
        int nNewAllocationCount = kv3_mem::UtlMemory_CalcNewAllocationCount(
            m_nAllocationCount, (int)(m_nGrowSize & GROW_MASK), nAllocationRequested, sizeof(T));
        if (nNewAllocationCount < nAllocationRequested) {
            if (nNewAllocationCount == 0 && (int)(nNewAllocationCount - 1) >= nAllocationRequested) {
                --nNewAllocationCount;
            } else {
                while (nNewAllocationCount < nAllocationRequested) {
                    nNewAllocationCount = (nNewAllocationCount + nAllocationRequested) / 2;
                }
            }
        }
        m_pMemory = (T*)kv3_mem::UtlMemory_Realloc(
            m_pMemory, !IsExternallyAllocated(),
            (size_t)nNewAllocationCount * sizeof(T),
            (size_t)m_nAllocationCount * sizeof(T));
        if (IsExternallyAllocated()) {
            m_nGrowSize &= GROW_MASK;
        }
        m_nAllocationCount = nNewAllocationCount;
    }

    void EnsureCapacity(int num) {
        if (m_nAllocationCount >= num) {
            return;
        }
        uint32_t nExtFlags = m_nGrowSize & EXTERNAL_FLAGS;
        if (nExtFlags != 0 && nExtFlags != EXTERNAL_CONST_BUFFER_MARKER) {
            return;
        }
        m_pMemory = static_cast<T*>(kv3_mem::UtlMemory_Realloc(
            m_pMemory, nExtFlags == 0,
            static_cast<size_t>(num) * sizeof(T),
            static_cast<size_t>(m_nAllocationCount) * sizeof(T)));
        if (IsExternallyAllocated()) {
            m_nGrowSize &= GROW_MASK;
        }
        m_nAllocationCount = num;
    }
};

template <class T, int MAX_SIZE>
class CUtlMemoryFixedGrowableKV3 : public CUtlMemoryKV3<T> {
public:
    alignas(T) uint8_t m_pFixedMemory[MAX_SIZE * sizeof(T)];

    CUtlMemoryFixedGrowableKV3() : CUtlMemoryKV3<T>(0, 0) {
        this->SetExternalBuffer(static_cast<const T*>(nullptr), MAX_SIZE);
        if (((uintptr_t)this & (alignof(T) - 1)) != 0) {
            if (Plat_IsInDebugSession(0)) {
                __debugbreak();
            }
        }
        this->m_pMemory = (T*)m_pFixedMemory;
    }

    void Grow(int num = 1) {
        if (((this->m_nGrowSize & CUtlMemoryKV3<T>::EXTERNAL_FLAGS) << 1) != 0) {
            return;
        }
        int nAllocationRequested = this->m_nAllocationCount + num;
        int nNewAllocationCount = kv3_mem::UtlMemory_CalcNewAllocationCount(
            this->m_nAllocationCount, (int)(this->m_nGrowSize & CUtlMemoryKV3<T>::GROW_MASK), nAllocationRequested, sizeof(T));
        if (nNewAllocationCount < nAllocationRequested) {
            if (nNewAllocationCount == 0 && (int)(nNewAllocationCount - 1) >= nAllocationRequested) {
                --nNewAllocationCount;
            } else {
                while (nNewAllocationCount < nAllocationRequested) {
                    nNewAllocationCount = (nNewAllocationCount + nAllocationRequested) / 2;
                }
            }
        }
        this->m_pMemory = static_cast<T*>(kv3_mem::UtlMemory_Realloc(
            this->m_pMemory, !this->IsExternallyAllocated(),
            static_cast<size_t>(nNewAllocationCount) * sizeof(T),
            static_cast<size_t>(this->m_nAllocationCount) * sizeof(T)));
        if (this->IsExternallyAllocated()) {
            this->m_nGrowSize &= CUtlMemoryKV3<T>::GROW_MASK;
        }
        this->m_nAllocationCount = nNewAllocationCount;
    }

    void Purge() {
        T* pFixed = (T*)m_pFixedMemory;
        if (this->m_nAllocationCount >= 0 && this->m_pMemory != pFixed) {
            if (this->m_pMemory && !this->IsExternallyAllocated()) {
                g_pMemAlloc->Free(this->m_pMemory);
            }
            uint32_t nGrow = this->m_nGrowSize & CUtlMemoryKV3<T>::GROW_MASK;
            this->SetExternalBuffer(pFixed, MAX_SIZE);
            this->m_nGrowSize = nGrow | CUtlMemoryKV3<T>::EXTERNAL_CONST_BUFFER_MARKER;
        }
    }
};

template <class T, class A = CUtlMemoryKV3<T>>
class CUtlVectorKV3 {
public:
    int m_Size;
    A m_Memory;

    CUtlVectorKV3() : m_Size(0), m_Memory() {}
    CUtlVectorKV3(int growSize, int initialCapacity) : m_Size(0), m_Memory(growSize, initialCapacity) {}
    void RemoveAll() {
        for (int i = m_Size - 1; i >= 0; --i) {
            m_Memory.m_pMemory[i].~T();
        }
        m_Size = 0;
    }
    void Purge() {
        RemoveAll();
        m_Memory.Purge();
    }
    ~CUtlVectorKV3() {
        Purge();
    }

    int Count() const { return m_Size; }
    // public SDK CUtlVector STL-compatible members (range-based for): server.dll:0xb6f761 iterates [begin, end)
    T* begin() { return m_Memory.m_pMemory; }
    const T* begin() const { return m_Memory.m_pMemory; }
    T* end() { return m_Memory.m_pMemory + m_Size; }
    const T* end() const { return m_Memory.m_pMemory + m_Size; }
    void EnsureCapacity(int num) { m_Memory.EnsureCapacity(num); }
    T& operator[](int i) { return m_Memory.m_pMemory[i]; }
    const T& operator[](int i) const { return m_Memory.m_pMemory[i]; }

    int AddToTail() {
        int elem = m_Size;
        if (elem == m_Memory.m_nAllocationCount) {
            m_Memory.Grow(1);
        }
        ++m_Size;
        return elem;
    }

    int AddToTail(const T& val) {
        int elem = m_Size;
        if (elem == m_Memory.m_nAllocationCount) {
            m_Memory.Grow(1);
        }
        ++m_Size;
        ::new (&m_Memory.m_pMemory[elem]) T(val);
        return elem;
    }
};

template <class T, int MAX_SIZE>
class CUtlVectorFixedGrowableKV3 : public CUtlVectorKV3<T, CUtlMemoryFixedGrowableKV3<T, MAX_SIZE>> {
public:
    typedef CUtlVectorKV3<T, CUtlMemoryFixedGrowableKV3<T, MAX_SIZE>> BaseClass;
    CUtlVectorFixedGrowableKV3() : BaseClass() {}
};

// tier1 CUtlString (canonical shared declaration, tier1/utlstring.h). CUtlStringKV3 was this header's stand-in for it
// (same layout and inline destructor); the alias stays only until the sources that spell it are converted.
typedef CUtlString CUtlStringKV3;

// ---- KV3 string token / member name ----
static inline uint32_t MakeKV3StringToken(const char* pszName) {
    uint32_t nHash = MurmurHash2(pszName, 0x31415926u);
    if (g_bTrackStringTokens) {
        RegisterStringToken(nHash, pszName, false, true);
    }
    return nHash;
}

// src: host.dll:0x280cb0, 0x28c1e0, 0x28c420, 0x28c8f0, 0x295830, 0x295f00
struct CKV3MemberName {
    uint32_t m_nHash;      // +0x00 MurmurHash2(name, 0x31415926)
    const char* m_pszName; // +0x08

    CKV3MemberName() = default;
    CKV3MemberName(uint32_t nHash, const char* pszName) : m_nHash(nHash), m_pszName(pszName) {}
    CKV3MemberName(const char* pszName) {
        m_nHash = MurmurHash2(pszName, 0x31415926u);
        if (g_bTrackStringTokens) {
            RegisterStringToken(m_nHash, pszName, false, true);
        }
        m_pszName = pszName;
    }
    CKV3MemberName(const CKV3MemberName& other) : m_nHash(other.m_nHash), m_pszName(other.m_pszName) {}
};
static_assert(sizeof(CKV3MemberName) == 0x10, "CKV3MemberName size mismatch");

// Runtime nullable string-key construction (src: host.dll:0x2948b0)
struct CKV3MemberNameChecked {
    uint32_t m_nHash;      // +0x00
    const char* m_pszName; // +0x08

    explicit CKV3MemberNameChecked(const char* pszName) {
        m_nHash = 0;
        if (pszName && pszName[0]) {
            m_nHash = MurmurHash2(pszName, 0x31415926u);
            if (g_bTrackStringTokens) {
                RegisterStringToken(m_nHash, pszName, false, true);
            }
        }
        m_pszName = pszName;
    }
};
static_assert(sizeof(CKV3MemberNameChecked) == 0x10, "CKV3MemberNameChecked size mismatch");

// ---- KeyValues3 value, array, table, context ----
struct CKeyValues3Context;
struct CKV3Array;
struct CKV3Table;
struct CKV3MetaData;
class CUtlBuffer; // tier1/utlbuffer.h (RTTI .?AVCUtlBuffer@@)
class CUtlString; // tier1/utlstring.h

CUtlBuffer* KV3Context_GetBinaryBuffer(CKeyValues3Context* pCtx); // src: host.dll:0x0a0de0

struct KeyValues3;
// Text save without a header into a TEXT_BUFFER CUtlBuffer; sets "Cannot save KV3 text to a non-text buffer!" otherwise
// and tail-calls the flags form with 0. guess: name as the recorded row (real name unknown).
bool SaveKV3TextChecked(const KeyValues3* pKV, CUtlString* pError, CUtlBuffer* pBuf); // src: server.dll:0xb69ad0
// Prints the KV3 text of pKV through Msg in 1 KB pieces (str "Failed to convert KV3 to string; error: %s\n").
void DebugPrintKV3(const KeyValues3* pKV); // src: server.dll:0xb5da80 (name from the public CS2 SDK keyvalues3.h)

// src: host.dll:0x27dae0..0x285880 (verified sizeof 0x10 across host.dll, server.dll, client.dll)
struct KeyValues3 {
    uint64_t m_bStandalone : 1;   // +0x00 bit 0
    uint64_t m_bHasMeta : 1;      // +0x00 bit 1
    uint64_t m_nTypeEx : 8;       // +0x00 bits 2..9
    uint64_t m_nFlags : 16;       // +0x00 bits 10..25
    uint64_t m_nClusterIndex : 6; // +0x00 bits 26..31
    uint64_t m_nArraySubType : 5; // +0x00 bits 32..36
    uint64_t m_nHighRest : 27;    // +0x00 bits 37..63
    union {
        bool m_bValue;
        int64_t m_nInt64;
        double m_flDouble;
        uint64_t m_nValue;
        char m_szShortString[8];
    }; // +0x08

    uint8_t GetTypeEx() const { return (uint8_t)m_nTypeEx; }
    uint8_t GetType() const { return (uint8_t)(m_nTypeEx & 0x0f); }
    CKV3Array* GetArray() const { return (GetType() == 8) ? (CKV3Array*)m_nValue : nullptr; }
    CKV3Table* GetTable() const { return (GetType() == 9) ? (CKV3Table*)m_nValue : nullptr; }

    const char* GetStringRaw() const {
        uint8_t e = GetTypeEx();
        if (e == 6 || e == 0x26) {
            return (const char*)m_nValue;
        }
        if (e == 0x16) {
            return m_szShortString;
        }
        return "";
    }

    void ChangeType(uint8_t eTypeEx);
    void SetToNull() {
        if (m_nTypeEx != 1) {
            ChangeType(1);
        }
    }
    void MakeTable();
    void SetToEmptyTable() {
        if (m_nTypeEx != 1) {
            ChangeType(1);
        }
        MakeTable();
    }
    void MakeArray();
    void SetFlag(uint16_t nFlag, bool bEnable);
    void SetString(const char* pszVal);
    void SetStringResource(const char* pszVal);
    void GetString(CUtlStringKV3* pOut) const;
    explicit KeyValues3(uint8_t nTypeEx);
    // src: server.dll:0xb6f6b2 (CUtlVector<KeyValues3>::AddToTail(const KeyValues3&) inlined in a format conversion:
    //      `KeyValues3(1)` on the new element, then CopyFrom(&src))
    KeyValues3(const KeyValues3& other) : KeyValues3(static_cast<uint8_t>(1)) { CopyFrom(&other); }
    ~KeyValues3();
    void SetBoolFromString(const char* pszVal);
    void SetIntFromString(const char* pszVal);
    void SetDoubleFromString(const char* pszVal);
    bool SetFloatArrayFromString(int nCount, const char* pszVal);
    CKeyValues3Context* GetContext();

    void SetDoubleInline(double flVal) {
        if (m_nTypeEx != 5) {
            ChangeType(5);
        }
        m_flDouble = flVal;
    }

    struct ArrayIter {
        int m_nCount;
        KeyValues3** m_ppElems;
        int m_nIndex;

        bool GetCurrent(KeyValues3*& pOut) const {
            if (m_nIndex == m_nCount) {
                return false;
            }
            pOut = m_ppElems[m_nIndex];
            return true;
        }
        void Advance() { ++m_nIndex; }
    };

    int GetArrayElementCount() const;
    KeyValues3* GetArrayElementChecked(int nIndex);
    KeyValues3** GetArrayBase();
    void SetArrayLength(int nNewLen, uint8_t eDefaultTypeEx);    // src: server.dll:0xb621b0
    void SetFloatArray(int nCount, const float* pFloats);        // src: server.dll:0xb62f50
    KeyValues3* SetMemberNull(const CKV3MemberName& name);       // src: server.dll:0xb62b20
    void SetBinaryBlob(int nBytes);                              // src: server.dll:0xb62da0
    void* GetBinaryBlob();                                       // src: server.dll:0xb5e050; name from the public Source 2 SDK
    KeyValues3* ArrayAddToTail();
    KeyValues3* ArrayInsertBefore(int nIndex);
    KeyValues3* ArrayInsertAfter(int nIndex);
    void ArrayRemoveElements(int nIndex, int nCount);
    ArrayIter GetArrayIter() {
        ArrayIter it;
        it.m_ppElems = GetArrayBase();
        it.m_nCount = GetArrayElementCount();
        it.m_nIndex = 0;
        return it;
    }

    int GetMemberCount() const;
    KeyValues3* GetMemberByIndex(int nIndex);
    // src: public Source 2 SDK tier1/keyvalues3.h (names); server.dll:0xb5e110
    CKV3MemberName GetMemberNameEx(int nIndex) const;
    const char* GetMemberName(int nIndex) const { return GetMemberNameEx(nIndex).m_pszName; }
    bool RemoveMember(int nIndex);
    bool RemoveMember(const CKV3MemberName& name);
    bool RemoveMember(KeyValues3* pMember);
    void CopyFrom(const KeyValues3* pSrc);
    bool IsStringEqual(const char* pszVal) const;
    const char* GetStringWithDefault(const char* pszDefault) const;
    KeyValues3* FindMember(const CKV3MemberName& name, int* pOutBucket);
    KeyValues3* FindMemberVal(CKV3MemberName name) {
        int nBucket = -1;
        return FindMember(CKV3MemberName(name.m_nHash, name.m_pszName), &nBucket);
    }
    KeyValues3* FindMemberStatic(uint32_t nHash, const char* pszName) {
        int nBucket = -1;
        return FindMember(CKV3MemberName(nHash, pszName), &nBucket);
    }
    KeyValues3* FindMemberByName(const char* pszName) {
        uint32_t nHash = MakeKV3StringToken(pszName);
        return FindMemberStatic(nHash, pszName);
    }
    KeyValues3* FindOrCreateMember(const CKV3MemberName& name, bool bExternal);
    KeyValues3* FindOrCreateMember(const CKV3MemberName& name) {
        return FindOrCreateMember(name, false);
    }
    KeyValues3* FindOrCreateMemberChecked(const CKV3MemberNameChecked& name, bool bExternal);
    // Scalar reads (SDK KeyValues3::GetBool/GetInt64/GetUInt64/GetDouble/GetString; out-of-line in kv3lib's KeyValues3 core TU)
    bool GetBool() const;                                 // src: server.dll:0xb5f010 (recorded)
    int64_t GetInt64(int64_t nDefault) const;             // src: inlined by client.dll:0xaaaed0
    uint64_t GetUInt64(uint64_t nDefault) const;          // src: server.dll:0xb5f770 (leaf), inlined by client.dll:0xaab3d0
    double GetDouble() const;                             // src: w244 request (binary-v2 type compaction 0xb6cd50)
    const char* GetString(const char* pszDefault) const;  // src: server.dll:0xb5f740 (leaf)
    int GetMemberInt(const CKV3MemberName& name, int nDefault) const;
    int64_t GetMemberInt64(const CKV3MemberName& name, int64_t nDefault) const;    // src: client.dll:0xaaaed0
    uint64_t GetMemberUInt64(const CKV3MemberName& name, uint64_t nDefault) const; // src: client.dll:0xaab3d0
    int GetMemberIntChecked(const CKV3MemberNameChecked& name, int nDefault) const;
    bool GetMemberBool(const CKV3MemberName& name, bool bDefault) const;
    bool GetMemberBoolChecked(const CKV3MemberNameChecked& name, bool bDefault) const;
    float GetMemberFloat(const CKV3MemberName& name, float flDefault) const;
    float GetMemberFloatChecked(const CKV3MemberNameChecked& name, float flDefault) const;
    const char* GetMemberStringRaw(const CKV3MemberName& name, const char* pszDefault) const;
    void GetMemberString(const CKV3MemberName& name, CUtlStringKV3* pOut, const char* pszDefault) const;
    Vector GetMemberVector(const CKV3MemberName& name, const Vector& vDefault) const;
    QAngle GetMemberQAngle(const CKV3MemberName& name, const QAngle& qDefault) const;
    Color GetMemberColor(const CKV3MemberName& name, const Color& defaultColor) const;
    Vector4D GetMemberVector4D(const CKV3MemberName& name, const Vector4D& defaultVec) const;
    KeyValues3* SetMemberBool(const CKV3MemberName& name, bool bVal);
    KeyValues3* SetMemberInt(const CKV3MemberName& name, int nVal);
    void SetMemberFloat(const CKV3MemberName& name, float flVal);
    void SetMemberFloatArray(const CKV3MemberName& name, int nCount, const float* pValues);
    void SetMemberVectorStatic(uint32_t nHash, const char* pszName, const Vector& v) {
        SetMemberFloatArray(CKV3MemberName(nHash, pszName), 3, &v.x);
    }
    void SetMemberQAngleStatic(uint32_t nHash, const char* pszName, const QAngle& q) {
        SetMemberFloatArray(CKV3MemberName(nHash, pszName), 3, &q.x);
    }
    KeyValues3* SetMemberString(const CKV3MemberName& name, const char* pszVal);
    void SetMemberColor(const CKV3MemberName& name, const Color& color);
    void SetMemberCopy(const CKV3MemberName& name, const KeyValues3* pSrc);
    CKV3MetaData* GetMetaData();

    inline const KeyValues3* FindMemberScoped(CKV3MemberName name) const;
};
static_assert(sizeof(KeyValues3) == 0x10, "KeyValues3 size mismatch");

// src: host.dll:0x27f000..0x280d00 (CKV3TableHashEntry, CKV3TableHashTable, CKV3Table)
struct CKV3TableHashEntry {
    int32_t m_nKey;
    uint32_t m_nHash;
    int32_t m_nMemberIndex;
};
static_assert(sizeof(CKV3TableHashEntry) == 0x0C, "CKV3TableHashEntry size mismatch");

struct CKV3TableHashTable {
    CUtlMemoryKV3<CKV3TableHashEntry> m_Memory;
    int m_nCount;
    int m_nMinSize;
    uint64_t m_nFlags;
};
static_assert(sizeof(CKV3TableHashTable) == 0x20, "CKV3TableHashTable size mismatch");

struct CKV3Table {
    int m_nClusterIndex;                                    // +0x00
    CKV3TableHashTable* m_pHashTable;                       // +0x08
    CUtlVectorFixedGrowableKV3<uint32_t, 8> m_vecKeyHashes; // +0x10
    CUtlVectorFixedGrowableKV3<KeyValues3*, 8> m_vecValues; // +0x48
    CUtlVectorFixedGrowableKV3<const char*, 8> m_vecKeyNames; // +0xA0
    CUtlVectorFixedGrowableKV3<uint8_t, 8> m_vecKeyTypes;   // +0xF8

    ~CKV3Table(); // src: server.dll:0xb5c3a0, host.dll:0x27e200 (called from server.dll:0xb5b6b0 and 0xb6029b)
    KeyValues3* GetMember(int i) { return m_vecValues[i]; }
    int FindMemberVal(CKV3MemberName name, int* pOutBucket);
};
static_assert(offsetof(CKV3Table, m_vecValues) == 0x48, "CKV3Table::m_vecValues offset mismatch");
static_assert(sizeof(CKV3Table) == 0x118, "CKV3Table size mismatch");

inline const KeyValues3* KeyValues3::FindMemberScoped(CKV3MemberName name) const {
    int nIdx;
    {
        int nBucket = -1;
        if (GetType() != 9) {
            return nullptr;
        }
        nIdx = ((CKV3Table*)m_nValue)->FindMemberVal(name, &nBucket);
    }
    if (nIdx == -1) {
        return nullptr;
    }
    return GetTable()->GetMember(nIdx);
}

// ---- CKV3TreeIterator (src: host.dll:0x27d9c0, 0x28d460, 0x293070) ----
struct CKV3TreeIterEntry {
    KeyValues3* m_pKV; // +0x00
    int m_nIndex;      // +0x08
};
static_assert(sizeof(CKV3TreeIterEntry) == 0x10, "CKV3TreeIterEntry size mismatch");

struct CKV3TreeIterator {
    CUtlVectorFixedGrowableKV3<CKV3TreeIterEntry, 4> m_vecStack;

    explicit CKV3TreeIterator(KeyValues3* pRoot);
    bool IsValid() const;
    KeyValues3* Current() const;
    void Advance();
};

// ---- KV3 Format Manager & Conversions (src: src/kv3lib/kv3format_manager.cpp, host.dll:0x28c1e0..0x295fff) ----
struct KV3ID_t {
    uint64_t m_nLow;  // +0x00
    uint64_t m_nHigh; // +0x08

    bool operator==(const KV3ID_t& other) const {
        return memcmp(this, &other, sizeof(KV3ID_t)) == 0;
    }
    bool operator!=(const KV3ID_t& other) const {
        return memcmp(this, &other, sizeof(KV3ID_t)) != 0;
    }
};
static_assert(sizeof(KV3ID_t) == 0x10, "KV3ID_t size mismatch");

struct CKV3FormatInfo {
    const char* m_pszName; // +0x00
    KV3ID_t m_ID;          // +0x08

    CKV3FormatInfo() = default;
    CKV3FormatInfo(const CKV3FormatInfo& other) : m_pszName(other.m_pszName), m_ID(other.m_ID) {}
};
static_assert(sizeof(CKV3FormatInfo) == 0x18, "CKV3FormatInfo size mismatch");

struct CKV3FormatConversionContext {
    CUtlStringKV3 m_sError; // +0x00
    KeyValues3* m_pRoot;    // +0x08

    explicit CKV3FormatConversionContext(KeyValues3* pRoot) : m_pRoot(pRoot) {}
};
static_assert(sizeof(CKV3FormatConversionContext) == 0x10, "CKV3FormatConversionContext size mismatch");

typedef int (*KV3FormatConversionFn_t)(CKV3FormatConversionContext* pCtx);

struct CKV3FormatConversion {
    KV3FormatConversionFn_t m_pfnConvert; // +0x00
    CKV3FormatInfo m_SrcFormat;           // +0x08
    CKV3FormatInfo m_DstFormat;           // +0x20
    bool m_bVisited;                      // +0x38

    CKV3FormatConversion(KV3FormatConversionFn_t pfn, const CKV3FormatInfo& src, const CKV3FormatInfo& dst)
        : m_pfnConvert(pfn), m_SrcFormat(src), m_DstFormat(dst), m_bVisited(false) {}
};
static_assert(sizeof(CKV3FormatConversion) == 0x40, "CKV3FormatConversion size mismatch");

struct CKV3FormatManager {
    CUtlVectorKV3<CKV3FormatConversion*> m_vecConversions;

    bool ConvertFormat(KeyValues3* pKV, const CKV3FormatInfo& srcFmt, const CKV3FormatInfo& dstFmt, CUtlStringKV3* pError); // src: host.dll:0x28bcf0, server.dll:0xb6e0c0, client.dll:0xabaee0
    bool FindConversionPath(CUtlVectorFixedGrowableKV3<CKV3FormatConversion*, 8>& vecPath, const CKV3FormatInfo& srcFmt, const CKV3FormatInfo& dstFmt);
    void RegisterFormatConversion(const CKV3FormatInfo* pSrcFmt, const CKV3FormatInfo* pDstFmt, KV3FormatConversionFn_t pfnConvert);
};

// Shared kv3lib helper functions
void GetKV3FormatDisplayName(const CKV3FormatInfo* pFmt, CUtlStringKV3* pOut);
int FindKV3ArrayElementByClass(KeyValues3* pArray, const char* pszClassName);
int FindKV3ArrayElementByClassEx(KeyValues3* pArray, const char* pszClassName, bool bCreate);
bool IsKV3ObjectOfClass(const KeyValues3* pKV, const char* pszClassName);
void SetKV3ObjectClass(KeyValues3* pKV, const char* pszClassName);
void RemoveKV3ObjectsOfClass(KeyValues3* pVal, const char* pszClassName);

static inline bool IsKV3ClassInList(const KeyValues3* pKV, const char* const* ppClasses, unsigned int nCount) {
    const char* pszClass = pKV->GetMemberStringRaw(CKV3MemberName(0x2b234708u, "_class"), "");
    for (unsigned int i = 0; i < nCount; ++i) {
        if (strcmp(pszClass, ppClasses[i]) == 0) {
            return true;
        }
    }
    return false;
}

// Particle format rule entry (src: host.dll:0x2948b0, .data+0xb10)
struct ParticleRuleEntry_t {
    const char* m_pszClassName;  // +0x00
    const char* m_pszMemberName; // +0x08
    int m_nMode;                 // +0x10 (0=always, 1=bool member match, 2=int member match)
    int m_nExpectedVal;          // +0x14
};
static_assert(sizeof(ParticleRuleEntry_t) == 0x18, "ParticleRuleEntry_t size mismatch");

extern ParticleRuleEntry_t g_ParticleNodeRules[42];

// Format conversion callbacks
int ConvertAnimClassNames(CKV3FormatConversionContext* pCtx);
int ConvertPhysicsFileReference(CKV3FormatConversionContext* pCtx);
int ConvertParticleBehaviorVersion6To8(CKV3FormatConversionContext* pCtx);
int ConvertParticleRenderModelsLooping(CKV3FormatConversionContext* pCtx);
int ConvertPhysicsFileToMeshOrHull(CKV3FormatConversionContext* pCtx);
int ConvertBreakPieceProperties(CKV3FormatConversionContext* pCtx);
int ConvertPropDataRemoveBreakableKeys(CKV3FormatConversionContext* pCtx);
int ConvertPhysicsShapesDefaultProps(CKV3FormatConversionContext* pCtx);
int ConvertBreakPiecePlacementMode(CKV3FormatConversionContext* pCtx);
int ConvertPhysicsFileRecenterOnParentBone(CKV3FormatConversionContext* pCtx);
void ConvertEditorDynamicConfig(KeyValues3* pSrc, KeyValues3* pDst);
int ConvertBodyGroupMeshesToChoices(CKV3FormatConversionContext* pCtx);
int ConvertIKChainToIKChainOld(CKV3FormatConversionContext* pCtx);
int ConvertIKRigsToIKData(CKV3FormatConversionContext* pCtx);
int ConvertWeightListMasterMorphWeight(CKV3FormatConversionContext* pCtx);
int ConvertAnimEventPoweredRagdollPoseControl(CKV3FormatConversionContext* pCtx);
int ConvertAnimationToAnimFile(CKV3FormatConversionContext* pCtx);
int ConvertSequenceMarkupToAnimProxy(CKV3FormatConversionContext* pCtx);
int ConvertMergeBlendListIntoAnimationList(CKV3FormatConversionContext* pCtx);
int ConvertAnimNameToName(CKV3FormatConversionContext* pCtx);
int ConvertParticleDepthFeathering(CKV3FormatConversionContext* pCtx);
bool MatchesParticleNodeRule(const KeyValues3* pKV);
int ConvertAnimSequenceNameToAnimName(CKV3FormatConversionContext* pCtx);
int ConvertAnimDelta(CKV3FormatConversionContext* pCtx);
int ConvertSolveIKChainAnimNode(CKV3FormatConversionContext* pCtx);
int ConvertParticleBehaviorVersion8To9(CKV3FormatConversionContext* pCtx);
int ConvertParticleFitCycleToLifetime(CKV3FormatConversionContext* pCtx);
int ConvertParticlePreEmissionOperators(CKV3FormatConversionContext* pCtx);
int ConvertParticleSetMethod(CKV3FormatConversionContext* pCtx);
int ConvertParticleRenderColorScale(CKV3FormatConversionContext* pCtx);
int ConvertParticleBehaviorVersion0To1(CKV3FormatConversionContext* pCtx);
int ConvertParticleBehaviorVersion2To3(CKV3FormatConversionContext* pCtx);
int ConvertParticleBehaviorVersion3To4(CKV3FormatConversionContext* pCtx);
int ConvertParticleBehaviorVersion4To5(CKV3FormatConversionContext* pCtx);
int ConvertParticleFirstMultipleOverride(CKV3FormatConversionContext* pCtx);
int ConvertParticleBehaviorVersion5To6(CKV3FormatConversionContext* pCtx);
int ConvertParticleInitFromKilledParentParticles(CKV3FormatConversionContext* pCtx);
void SetParticleFloatRemap(KeyValues3* pKV, float flIn0, float flIn1, float flOut0, float flOut1);
void SetParticleFloatControlPointComponent(KeyValues3* pKV, int nControlPoint, int nComponent);
void SetParticleFloatLiteral(KeyValues3* pKV, float flVal);
void SetParticleFloatRandomUniform(KeyValues3* pKV, float flMin, float flMax, const char* pszRandomMode);
int ConvertIKRigToControlRigData(CKV3FormatConversionContext* pCtx);
int ConvertIKDataJointConstraintData(CKV3FormatConversionContext* pCtx);
int ConvertPropDataToBehaviors(CKV3FormatConversionContext* pCtx);
int ConvertGameDataFieldTypes(CKV3FormatConversionContext* pCtx);
int ConvertParticleStopAfterCPDuration(CKV3FormatConversionContext* pCtx);
int ConvertParticleBehaviorVersion9To10(CKV3FormatConversionContext* pCtx);
int ConvertParticleWorldTraceCollisionMode(CKV3FormatConversionContext* pCtx);
int ConvertParticleBehaviorVersion1To2(CKV3FormatConversionContext* pCtx);

// ---- KV3 Binary Unserializers (src: host.dll:0x2899a0..0x28bc00; 3-DLL shared) ----
bool ConvertKV3Format(KeyValues3* pKV, const CKV3FormatInfo& srcFmt, const CKV3FormatInfo& dstFmt, CUtlStringKV3* pError); // src: host.dll:0x28c1b0
bool IsKnownKV3BinaryEncoding(KV3ID_t id);                                                                                   // src: host.dll:0x2891e0
uint32_t DecompressLZSS(const uint8_t* pSrc, uint32_t nSrcLen, uint8_t* pDst, uint32_t nDstLen);                            // src: host.dll:0x2a6f80
int LZ4_decompress_safe(const char* pSrc, char* pDst, int nCompressedSize, int nMaxDecompressedSize);                        // src: host.dll:0x29a980

extern KV3ID_t g_KV3Encoding_BinaryLZ4; // src: host.dll:0x39a270
extern KV3ID_t g_KV3Encoding_BinaryBC1; // src: host.dll:0x39a2d0
extern KV3ID_t g_KV3ID_Null;            // src: host.dll:0x33ac28

struct CKV3BinaryUnserializerV1 {
    CUtlStringKV3* m_pError;     // +0x00
    CUtlBuffer* m_pBuf;          // +0x08
    const char** m_ppStrings;    // +0x10
    uint32_t* m_pStringHashes;   // +0x18
    int m_nStringCount;          // +0x20
    bool m_bExternalStrings;     // +0x24

    CKV3BinaryUnserializerV1(CUtlStringKV3* pError, bool bExternalStrings)
        : m_pError(pError)
        , m_pBuf(nullptr)
        , m_ppStrings(nullptr)
        , m_pStringHashes(nullptr)
        , m_nStringCount(0)
        , m_bExternalStrings(bExternalStrings) {}

    inline bool CheckRemaining(uint32_t nBytes);
    bool UnserializeRoot(KeyValues3* pKV, const KV3ID_t& srcFmtId, const CKV3FormatInfo& dstFmt); // src: host.dll:0x289ae0
};
static_assert(offsetof(CKV3BinaryUnserializerV1, m_bExternalStrings) == 0x24, "CKV3BinaryUnserializerV1 layout mismatch");

bool LoadKV3BinaryV1(KeyValues3* pKV, CUtlStringKV3* pError, CUtlBuffer* pBuf, const CKV3FormatInfo& dstFmt, const char* pszKV3Name); // src: host.dll:0x28a060

struct CKV3BinaryV2Unserializer {
    bool m_bExternal;                                            // +0x00
    bool m_bError;                                               // +0x01
    KeyValues3* m_pRoot;                                         // +0x08
    CUtlStringKV3* m_pError;                                     // +0x10
    void* m_pBuf;                                                // +0x18
    const void* m_pHeader;                                       // +0x20
    const uint8_t* m_pTypesCur;                                  // +0x28
    const uint8_t* m_pTypesEnd;                                  // +0x30
    const uint8_t* m_pBytesCur;                                  // +0x38
    const uint8_t* m_pBytesEnd;                                  // +0x40
    const uint32_t* m_pIntsCur;                                  // +0x48
    const uint32_t* m_pIntsEnd;                                  // +0x50
    const uint64_t* m_pDoublesCur;                               // +0x58
    const uint64_t* m_pDoublesEnd;                               // +0x60
    CUtlVectorFixedGrowableKV3<uint32_t, 256> m_vecStringHashes; // +0x68
    CUtlVectorFixedGrowableKV3<const char*, 256> m_vecStrings;   // +0x480

    void ReadStringTable(); // src: host.dll:0x28b230
};
static_assert(offsetof(CKV3BinaryV2Unserializer, m_vecStringHashes) == 0x68, "CKV3BinaryV2Unserializer::m_vecStringHashes offset mismatch");
static_assert(offsetof(CKV3BinaryV2Unserializer, m_vecStrings) == 0x480, "CKV3BinaryV2Unserializer::m_vecStrings offset mismatch");

// ---- CKV3StringPool (src: host.dll:0x280220, CKeyValues3Context + 0x538; m_pAllocator at +0x48 / ctx+0x580) ----
struct CUtlBlockMemoryNode {
    void* m_pPrev; // +0x00
    char* m_pData; // +0x08
};
static_assert(sizeof(CUtlBlockMemoryNode) == 0x10, "CUtlBlockMemoryNode size mismatch");

struct CUtlBlockMemory {
    int m_nSubShift;                            // +0x00
    int m_nSubMask;                             // +0x04
    int m_nShift;                               // +0x08
    int m_nMask;                                // +0x0C
    int m_nNumBlocks;                           // +0x10
    CUtlMemoryKV3<CUtlBlockMemoryNode> m_Blocks; // +0x18
    int m_nBlockSize;                           // +0x28

    const char* GetPtr(uint32_t nHandle) const {
        int nBlock = (int)(nHandle >> m_nShift);
        if (nBlock < 0 || nBlock >= m_nNumBlocks) {
            return nullptr;
        }
        return m_Blocks.m_pMemory[nBlock].m_pData + (nHandle & (uint32_t)m_nMask);
    }
};
static_assert(offsetof(CUtlBlockMemory, m_Blocks) == 0x18, "CUtlBlockMemory::m_Blocks offset mismatch");

struct CKV3StringPool;

struct CKV3StringPoolFunctor {
    intptr_t m_nOffset; // +0x00 relative byte offset back to owning CKV3StringPool
};

struct CKV3StringPoolEntry {
    int32_t m_nFlagsAndHash; // +0x00
    int32_t m_nIndex;        // +0x04
};
static_assert(sizeof(CKV3StringPoolEntry) == 0x08, "CKV3StringPoolEntry size mismatch");

struct CKV3StringPoolHashTable {
    CUtlMemoryKV3<CKV3StringPoolEntry> m_Memory; // +0x00
    int m_nCount;                                // +0x10
    int m_nMinSize;                              // +0x14
    bool m_bSizeLocked;                          // +0x18
    CKV3StringPoolFunctor m_Eq;                  // +0x20
    CKV3StringPoolFunctor m_Hash;                // +0x28
};
static_assert(sizeof(CKV3StringPoolHashTable) == 0x30, "CKV3StringPoolHashTable size mismatch");

struct CKV3StringPool {
    CKV3StringPoolHashTable m_HashTable;     // +0x00
    CUtlVectorKV3<uint32_t> m_vecStringOffsets; // +0x30
    void* m_pAllocator;                      // +0x48 (ctx+0x580; src: host.dll:0x1bedb0)
    CUtlBlockMemory m_BlockMemory;           // +0x50

    const char* GetStringByIndex(int nIdx) const {
        uint32_t nHandle = m_vecStringOffsets[nIdx];
        return m_BlockMemory.GetPtr(nHandle);
    }

    const char** FindString(const char** pOut, const char* pszStr, int nLen) const;
};
static_assert(offsetof(CKV3StringPool, m_vecStringOffsets) == 0x30, "CKV3StringPool::m_vecStringOffsets offset mismatch");
static_assert(offsetof(CKV3StringPool, m_pAllocator) == 0x48, "CKV3StringPool::m_pAllocator offset mismatch");
static_assert(offsetof(CKV3StringPool, m_BlockMemory) == 0x50, "CKV3StringPool::m_BlockMemory offset mismatch");
