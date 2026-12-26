// src: host.dll:0x27dae0, 0x27dbe0, 0x27ecb0, 0x27efe0..0x27f3e0, 0x280390..0x285880 (Source 2 Tier1 KeyValues3 core types & inline helpers)
// Shared KeyValues3 value, cluster, context, array, table, and iterator definitions for 3-DLL KV3 reconstruction.
#pragma once

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <new>

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/tier0_memalloc.h"

extern "C" {
__declspec(dllimport) int Plat_IsInDebugSession(int);
}

namespace tier1_mem {
int UtlMemory_CalcNewAllocationCount(int nAllocationCount, int nGrowSize, int nNewSize, int nBytesItem);
void* UtlMemory_Realloc(void* pMemory, bool bWasAllocated, size_t nNewSizeBytes, size_t nOldSizeBytes);
}

template <class T, class I = int>
class CUtlMemory {
public:
    enum {
        EXTERNAL_BUFFER_MARKER = 0x40000000,
        EXTERNAL_CONST_BUFFER_MARKER = 0x80000000,
        GROW_MASK = 0x3FFFFFFF,
        EXTERNAL_FLAGS = 0xC0000000
    };

    T* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;

    CUtlMemory() = default;
    CUtlMemory(T* pMem, int nAlloc)
        : m_pMemory(pMem), m_nAllocationCount(nAlloc), m_nGrowSize((int)EXTERNAL_CONST_BUFFER_MARKER) {}
    ~CUtlMemory() { Purge(); }

    bool IsExternallyAllocated() const { return (m_nGrowSize & EXTERNAL_FLAGS) != 0; }

    void Purge() {
        if (!IsExternallyAllocated()) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    void Grow(int num) {
        if ((m_nGrowSize & EXTERNAL_BUFFER_MARKER) != 0) {
            return;
        }
        int nAllocationRequested = m_nAllocationCount + num;
        int nNewAllocationCount = tier1_mem::UtlMemory_CalcNewAllocationCount(
            m_nAllocationCount, m_nGrowSize & GROW_MASK, nAllocationRequested, sizeof(T));
        if ((int)nNewAllocationCount < nAllocationRequested) {
            if (nNewAllocationCount == 0 && (int)(nNewAllocationCount - 1) >= nAllocationRequested) {
                --nNewAllocationCount;
            } else {
                while ((int)nNewAllocationCount < nAllocationRequested) {
                    nNewAllocationCount = (nNewAllocationCount + nAllocationRequested) / 2;
                }
            }
        }
        m_pMemory = (T*)tier1_mem::UtlMemory_Realloc(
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
        int nFlags = m_nGrowSize & EXTERNAL_FLAGS;
        if ((nFlags & 0x7FFFFFFF) != 0) {
            return;
        }
        m_pMemory = (T*)tier1_mem::UtlMemory_Realloc(
            m_pMemory, nFlags == 0,
            (size_t)num * sizeof(T),
            (size_t)m_nAllocationCount * sizeof(T));
        if (IsExternallyAllocated()) {
            m_nGrowSize &= GROW_MASK;
        }
        m_nAllocationCount = num;
    }
};

template <class T, int MAX_SIZE>
class CUtlMemoryFixedGrowable : public CUtlMemory<T> {
public:
    alignas(T) uint8_t m_pFixedMemory[MAX_SIZE * sizeof(T)];

    CUtlMemoryFixedGrowable() : CUtlMemory<T>(nullptr, MAX_SIZE) {
        if (((uintptr_t)this & (alignof(T) - 1)) != 0) {
            if (Plat_IsInDebugSession(0)) {
                __debugbreak();
            }
        }
        this->m_pMemory = (T*)m_pFixedMemory;
    }
};

template <class T, class A = CUtlMemory<T>>
class CUtlVector {
public:
    int m_Size;
    A m_Memory;

    CUtlVector() : m_Size(0), m_Memory() {}

    int Count() const { return m_Size; }
    T& operator[](int i) { return m_Memory.m_pMemory[i]; }
    const T& operator[](int i) const { return m_Memory.m_pMemory[i]; }
    void EnsureCapacity(int num) { m_Memory.EnsureCapacity(num); }
    int InsertMultipleBefore(int elem, int num);

    int AddToTail() {
        int elem = m_Size;
        if (elem == m_Memory.m_nAllocationCount) {
            m_Memory.Grow(1);
        }
        m_Size++;
        return elem;
    }

    // src: Source SDK tier1/utlvector.h ShiftElementsLeft / RemoveMultiple (bodies as in the SDK; used by
    //      KeyValues3::ArrayRemoveElements host.dll:0x27f1b0 / server.dll:0xb5cef0 / client.dll:0xaa9800)
    void ShiftElementsLeft(int elem, int num = 1) {
        int numToMove = m_Size - elem - num;
        if ((numToMove > 0) && (num > 0)) {
            memmove(&m_Memory.m_pMemory[elem], &m_Memory.m_pMemory[elem + num], numToMove * sizeof(T));
        }
    }

    void RemoveMultiple(int elem, int num) {
        for (int i = elem + num; --i >= elem;) {
            m_Memory.m_pMemory[i].~T();
        }
        ShiftElementsLeft(elem, num);
        m_Size -= num;
    }

    void SetCount(int count) {
        int nDelta = count - m_Size;
        if (nDelta > 0) {
            InsertMultipleBefore(m_Size, nDelta);
        } else if (nDelta < 0) {
            m_Size = count;
        }
    }
};

template <class T, int MAX_SIZE>
class CUtlVectorFixedGrowable : public CUtlVector<T, CUtlMemoryFixedGrowable<T, MAX_SIZE>> {
};

struct CUtlBuffer {
    CUtlMemory<uint8_t> m_Memory;
    int m_nGet;
    int m_nPut;
    uint8_t m_nError;
    uint8_t m_nFlags;
    uint8_t m_nReserved;
    uint8_t m_nAlignmentByte;
    int m_nTab;
    int m_nMaxPut;
    int m_nOffset;
    void* m_pGetOverflowFunc;
    void* m_pPutOverflowFunc;
    int m_nByteswapFlags;
    int m_nBufferFlags;
};
static_assert(sizeof(CUtlBuffer) == 0x40, "CUtlBuffer size");

class CUtlString {
public:
    CUtlString() : m_pString(nullptr) {}
    explicit CUtlString(const char* pValue) : m_pString(nullptr) { Set(pValue); }

    const char* Get() const { return m_pString ? m_pString : ""; }
    void Set(const char* pValue);
    CUtlString& operator=(const char* src); // src: public/tier1/utlstring.h; host.dll:0x280840 calls it
    void Purge();

    char* m_pString;
};
static_assert(sizeof(CUtlString) == 0x08, "CUtlString size");

struct CUtlStringList {
    int m_Size;
    char** m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;

    CUtlStringList(const char* pString, const char* pSeparator);
    ~CUtlStringList();

    int Count() const { return m_Size; }
    char* operator[](int i) { return m_pMemory[i]; }
};
static_assert(sizeof(CUtlStringList) == 0x18, "CUtlStringList size");

struct CKeyValues3Context;
struct CKV3Array;
struct CKV3Table;
struct CKV3ValueCluster;
struct CKV3ArrayCluster;
struct CKV3TableCluster;

struct CKV3MemberName {
    uint32_t m_nHash;
    const char* m_pszName;

    CKV3MemberName() = default;
    CKV3MemberName(uint32_t nHash, const char* pszName) : m_nHash(nHash), m_pszName(pszName) {}
    CKV3MemberName(const CKV3MemberName& other) : m_nHash(other.m_nHash), m_pszName(other.m_pszName) {}
};
static_assert(sizeof(CKV3MemberName) == 0x10, "CKV3MemberName size");

struct KeyValues3 {
    uint64_t m_bStandalone : 1;
    uint64_t m_bHasMeta : 1;
    uint64_t m_nTypeEx : 8;
    uint64_t m_nFlags : 16;
    uint64_t m_nClusterIndex : 6;
    uint64_t m_nArraySubType : 5;
    uint64_t m_nHighRest : 27;
    union {
        bool m_bValue;
        int64_t m_nInt64;
        double m_flDouble;
        uint64_t m_nValue;
        char m_szShortString[8];
    };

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

    KeyValues3() = default;
    explicit KeyValues3(uint8_t eTypeEx) {
        m_bStandalone = 1;
        m_nTypeEx = eTypeEx;
        m_nFlags = 0;
        m_nValue = 0;
        InitType();
    }
    ~KeyValues3() { Free(0); }

    void Free(int bClearSubValues);
    void InitType();
    void CopyFrom(const KeyValues3* pSrc);
    void ConvertToMutableArray();
    void SetArrayLengthImpl(CKV3Array* pArray, int nNewLen, uint8_t eDefaultTypeEx);
    void SetArrayLength(int nNewLen, uint8_t eDefaultTypeEx);
    void ArrayInsertElementsBefore(int nIndex, int nCount);
    void ArrayRemoveElements(int nIndex, int nCount); // src: host.dll:0x27f1b0 / server.dll:0xb5cef0 / client.dll:0xaa9800
    KeyValues3* ArrayInsertElementAfter(int nIndex);
    KeyValues3* ArrayInsertElementBefore(int nIndex);
    void SetBinaryBlob(const void* pData, int nBytes);
    void SetBinaryBlob(int nBytes); // src: server.dll:0xb62da0 (zero-filled blob of nBytes)
    void SetPackedDoubleArray(int nCount, double* pData, int nOwnership);
    void SetFloatArray(int nCount, const float* pFloats);
    bool SetFloatArrayFromString(int nCount, const char* pszVal);
    void SetDoubleFromString(const char* pszVal);
    void SetStringExternal(const char* pszVal);
    void SetToEmptyArray();
    void SetToEmptyTable();
    void SetToEmptyTable(int nReserve);
    void SetToNull();
    void SetBool(bool bVal);
    void SetBoolFromString(const char* pszVal);
    void SetDouble(double flVal);
    void SetInt64(int64_t nVal);
    void SetInt(int nVal);
    void SetIntFromString(const char* pszVal);
    void SetStringFlag(const char* pszVal);
    void SetString(const char* pszVal);
    void SetUInt64(uint64_t nVal);
    void MoveFrom(KeyValues3* pSrc);
    void ParseFromString(const char* pszVal);
    bool RemoveMember(const CKV3MemberName& name);
    bool RemoveMember(int nIndex);
    KeyValues3* FindMember(const CKV3MemberName& name, int* pOutBucket);
    KeyValues3* FindOrCreateMember(const CKV3MemberName& name);
    KeyValues3* GetArrayElementChecked(int nIndex);
    void GetString(CUtlString* pOut) const;
    float GetFloat() const;
    bool GetFloatArray(int nCount, float* pOut) const;
    bool GetBool() const;
    void GetMemberString(const CKV3MemberName& name, CUtlString* pOut, const char* pszDefault) const;
    bool GetMemberBool(const CKV3MemberName& name, bool bDefault) const;
    float GetMemberFloat(const CKV3MemberName& name, float flDefault) const;
    bool GetMemberFloatArray(const CKV3MemberName& name, int nCount, float* pOut) const;
    KeyValues3* SetMemberBool(const CKV3MemberName& name, bool bVal);
    KeyValues3* SetMemberFloat(const CKV3MemberName& name, float flVal);
    KeyValues3* SetMemberInt(const CKV3MemberName& name, int nVal);
    KeyValues3* SetMemberString(const CKV3MemberName& name, const char* pszVal);
    KeyValues3* SetMemberNull(const CKV3MemberName& name);

    uint8_t GetTypeEx() const { return (uint8_t)m_nTypeEx; }
    uint8_t GetType() const { return (uint8_t)(m_nTypeEx & 0x0f); }
    CKV3Array* GetArray() const { return (GetType() == 8) ? (CKV3Array*)m_nValue : nullptr; }
    CKV3Table* GetTable() const { return (GetType() == 9) ? (CKV3Table*)m_nValue : nullptr; }

    inline CKeyValues3Context* GetContext() const;

    void SetTypeEx(uint8_t eTypeEx) {
        if (m_nTypeEx != eTypeEx) {
            Free(0);
            m_nValue = 0;
            m_nTypeEx = eTypeEx;
            InitType();
        }
    }

    void SetBoolInline(bool bVal) {
        SetTypeEx(2);
        m_bValue = bVal;
    }

    void SetFloatInline(float flVal) {
        SetTypeEx(5);
        m_flDouble = (double)flVal;
    }

    void SetDoubleInline(double flVal) {
        SetTypeEx(5);
        m_flDouble = flVal;
    }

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

    inline void SetArrayLengthInline(int nNewLen, uint8_t eDefaultTypeEx);
    inline KeyValues3* GetArrayElement(int nIndex);
    inline KeyValues3* GetArrayElementInline(int nIndex);
    inline ArrayIter GetArrayIter();
    inline KeyValues3* FindMemberValHelper(CKV3MemberName name, int* pOutBucket);
    inline const KeyValues3* FindMemberScoped(CKV3MemberName name) const;
    inline int AddMemberWithKey(CKV3Table* pTable, CKV3MemberName& key, uint32_t nHash, const char* pszName);
    inline int AddMemberWithStaticKey(CKV3Table* pTable, CKV3MemberName& key, uint32_t nHash, const char* pszName);
};
static_assert(sizeof(KeyValues3) == 0x10, "KeyValues3 size");

struct CKV3ValueCluster {
    CKeyValues3Context* m_pContext;
    uint64_t m_nUsedMask;
    KeyValues3 m_Values[63];
    void* m_pMetaData;
    CKV3ValueCluster* m_pNextFree;
};
static_assert(sizeof(CKV3ValueCluster) == 0x410, "CKV3ValueCluster size");

struct CKeyValues3Context {
    CKeyValues3Context* m_pRootContext;
    CUtlBuffer m_BinaryData;
    CKV3ValueCluster m_InlineCluster;
    CUtlVectorFixedGrowable<CKV3ValueCluster*, 8> m_vecClusters;
    CKV3ValueCluster* m_pActiveCluster;
    CUtlVectorFixedGrowable<CKV3ArrayCluster*, 4> m_vecArrayClusters;
    CKV3ArrayCluster* m_pActiveArrayCluster;
    CUtlVectorFixedGrowable<CKV3TableCluster*, 4> m_vecTableClusters;
    CKV3TableCluster* m_pActiveTableCluster;

    void FreeValueFromCluster(
        KeyValues3* pVal,
        CKV3ValueCluster* pInlineCluster,
        CUtlVectorFixedGrowable<CKV3ValueCluster*, 8>* pClusters,
        CKV3ValueCluster** ppFreeListHead);

    KeyValues3* AllocValueFromPool(
        CKV3ValueCluster** ppFreeListHead,
        CUtlVectorFixedGrowable<CKV3ValueCluster*, 8>* pClusters,
        uint8_t* peDefaultTypeEx);

    CKV3Array* AllocArray(
        CKV3ArrayCluster** ppActive,
        CUtlVectorFixedGrowable<CKV3ArrayCluster*, 4>* pClusters);

    CKV3Table* AllocTable(
        CKV3TableCluster** ppActive,
        CUtlVectorFixedGrowable<CKV3TableCluster*, 4>* pClusters);
};
static_assert(offsetof(CKeyValues3Context, m_InlineCluster) == 0x48, "m_InlineCluster");
static_assert(offsetof(CKeyValues3Context, m_vecClusters) == 0x458, "m_vecClusters");
static_assert(offsetof(CKeyValues3Context, m_pActiveCluster) == 0x4B0, "m_pActiveCluster");
static_assert(offsetof(CKeyValues3Context, m_vecArrayClusters) == 0x4B8, "m_vecArrayClusters");
static_assert(offsetof(CKeyValues3Context, m_pActiveArrayCluster) == 0x4F0, "m_pActiveArrayCluster");
static_assert(offsetof(CKeyValues3Context, m_vecTableClusters) == 0x4F8, "m_vecTableClusters");
static_assert(offsetof(CKeyValues3Context, m_pActiveTableCluster) == 0x530, "m_pActiveTableCluster");

struct CKV3Array {
    int m_nClusterIndex;
    CUtlVectorFixedGrowable<KeyValues3*, 4> m_vecElements;

    CKV3Array() : m_nClusterIndex(-1) {}
};
static_assert(offsetof(CKV3Array, m_vecElements) == 0x08, "CKV3Array::m_vecElements");
static_assert(sizeof(CKV3Array) == 0x40, "CKV3Array size");

struct CKV3TableHashEntry {
    int32_t m_nKey;
    uint32_t m_nHash;
    int32_t m_nMemberIndex;
};
static_assert(sizeof(CKV3TableHashEntry) == 0x0C, "CKV3TableHashEntry size");

struct CKV3TableHashTable {
    CUtlMemory<CKV3TableHashEntry> m_Memory;
    int m_nCount;
    int m_nMinSize;
    uint64_t m_nFlags;

    void RemoveAll() {
        int nRemaining = m_nCount;
        if (nRemaining != 0) {
            int nAlloc = m_Memory.m_nAllocationCount;
            CKV3TableHashEntry* pEntries = m_Memory.m_pMemory;
            for (int i = nAlloc - 1; i >= 0; --i) {
                if (pEntries[i].m_nKey >= 0) {
                    pEntries[i].m_nKey = (int32_t)0x80000000u;
                    if (--nRemaining == 0) {
                        break;
                    }
                }
            }
            m_nCount = 0;
        }
    }

    ~CKV3TableHashTable() {
        RemoveAll();
    }
};
static_assert(sizeof(CKV3TableHashTable) == 0x20, "CKV3TableHashTable size");

struct CKV3Table {
    int m_nClusterIndex;
    CKV3TableHashTable* m_pHashTable;
    CUtlVectorFixedGrowable<uint32_t, 8> m_vecKeyHashes;
    CUtlVectorFixedGrowable<KeyValues3*, 8> m_vecValues;
    CUtlVectorFixedGrowable<const char*, 8> m_vecKeyNames;
    CUtlVectorFixedGrowable<uint8_t, 8> m_vecKeyTypes;

    explicit CKV3Table(int nClusterIndex);

    KeyValues3* GetMember(int i) { return m_vecValues[i]; }
    int FindMember(const CKV3MemberName& name, int* pOutBucket);
    int FindMemberVal(CKV3MemberName name, int* pOutBucket);
    int AddMember(KeyValues3* pParent, const CKV3MemberName& name, bool bStaticString);
    void RemoveMemberAt(KeyValues3* pParent, int nIndex);
    void ClearAndReserve(KeyValues3* pParent, int nReserve);
};
static_assert(offsetof(CKV3Table, m_vecKeyHashes) == 0x10, "m_vecKeyHashes");
static_assert(offsetof(CKV3Table, m_vecValues) == 0x48, "m_vecValues");
static_assert(offsetof(CKV3Table, m_vecKeyNames) == 0xA0, "m_vecKeyNames");
static_assert(offsetof(CKV3Table, m_vecKeyTypes) == 0xF8, "m_vecKeyTypes");
static_assert(sizeof(CKV3Table) == 0x118, "CKV3Table size");

struct CKV3TreeIterEntry {
    KeyValues3* m_pKV;
    int m_nIndex;
};
static_assert(sizeof(CKV3TreeIterEntry) == 0x10, "CKV3TreeIterEntry size");

inline CKeyValues3Context* KeyValues3::GetContext() const {
    if (!m_bStandalone) {
        CKV3ValueCluster* pCluster = (CKV3ValueCluster*)(this - (m_nClusterIndex + 1));
        if (pCluster) {
            return pCluster->m_pContext;
        }
    }
    return nullptr;
}

inline void KeyValues3::SetArrayLengthInline(int nNewLen, uint8_t eDefaultTypeEx) {
    ConvertToMutableArray();
    if (GetType() != 8) {
        SetTypeEx(8);
    }
    ConvertToMutableArray();
    SetArrayLengthImpl((CKV3Array*)m_nValue, nNewLen, eDefaultTypeEx);
}

inline KeyValues3* KeyValues3::GetArrayElement(int nIndex) {
    ConvertToMutableArray();
    if (GetType() == 8) {
        CKV3Array* pArr = (CKV3Array*)m_nValue;
        if (nIndex < pArr->m_vecElements.Count()) {
            return pArr->m_vecElements[nIndex];
        }
    }
    return nullptr;
}

inline KeyValues3* KeyValues3::GetArrayElementInline(int nIndex) {
    ConvertToMutableArray();
    CKV3Array* pArr = GetArray();
    if (GetType() == 8 && nIndex >= 0 && nIndex < pArr->m_vecElements.Count()) {
        return pArr->m_vecElements[nIndex];
    }
    return nullptr;
}

inline KeyValues3::ArrayIter KeyValues3::GetArrayIter() {
    ConvertToMutableArray();
    uint8_t eTypeEx = GetTypeEx();
    ArrayIter it;
    if (eTypeEx == 8) {
        CKV3Array* pArr = (CKV3Array*)m_nValue;
        it.m_nCount = pArr->m_vecElements.Count();
        it.m_ppElems = pArr->m_vecElements.m_Memory.m_pMemory;
        it.m_nIndex = 0;
        return it;
    }
    if ((eTypeEx & 0x0f) == 8) {
        it.m_ppElems = nullptr;
        it.m_nCount = (int)m_nArraySubType;
        it.m_nIndex = 0;
        return it;
    }
    it.m_ppElems = nullptr;
    it.m_nCount = 0;
    it.m_nIndex = 0;
    return it;
}

inline KeyValues3* KeyValues3::FindMemberValHelper(CKV3MemberName name, int* pOutBucket) {
    if (GetType() != 9) {
        return nullptr;
    }
    int nIdx = ((CKV3Table*)m_nValue)->FindMemberVal(name, pOutBucket);
    if (nIdx == -1) {
        return nullptr;
    }
    return GetTable()->GetMember(nIdx);
}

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

inline int KeyValues3::AddMemberWithKey(CKV3Table* pTable, CKV3MemberName& key, uint32_t nHash, const char* pszName) {
    key.m_nHash = nHash;
    key.m_pszName = pszName;
    return pTable->AddMember(this, key, false);
}

inline int KeyValues3::AddMemberWithStaticKey(CKV3Table* pTable, CKV3MemberName& key, uint32_t nHash, const char* pszName) {
    key.m_nHash = nHash;
    key.m_pszName = pszName;
    return pTable->AddMember(this, key, true);
}

bool TryParseDouble(const char* psz, double* pOut);
bool IsKV3BinaryV1(const void* pData, int nBytes, int nFlags);
bool LoadKV3BinaryV1(KeyValues3* pOut, CUtlString* pErr, CUtlBuffer* pBuf, const char* pszName, uint64_t nFlags);
bool IsKV3BinaryV2(const void* pData, int nBytes, int nFlags);
bool LoadKV3BinaryV2(KeyValues3* pOut, CUtlString* pErr, CUtlBuffer* pBuf, const char* pszName, uint64_t nFlags);
bool LoadKV3TextSchema(KeyValues3* pOut, CUtlString* pErr, CUtlBuffer* pBuf, const char* pszName, uint64_t nFlags);
bool IsKV3TextLegacy(const void* pData, int nBytes, int nFlags);
bool LoadKV3TextLegacy(KeyValues3* pOut, CUtlString* pErr, const char* pszData, const char* pszName, uint64_t nFlags);
bool LoadKV3(KeyValues3* pOut, CUtlString* pErr, CUtlBuffer* pBuf, const char* pszName, uint64_t nFlags);
