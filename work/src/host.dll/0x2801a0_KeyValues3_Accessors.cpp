// src: host.dll:0x2801a0, 0x280660, 0x280a20, 0x280e30, 0x280ef0, 0x280fc0, 0x281260, 0x2827b0 (KeyValues3 accessors, 3-DLL shared, MSVC 14.36 /Ob3)
// Source 2 Tier1 KeyValues3 member accessors, value deletion, and type/array helpers across host.dll, server.dll, and client.dll.

#include <stdint.h>
#include <stddef.h>

void operator delete(void* pMem, size_t nSize) noexcept;

class Color {
public:
    uint8_t m_rgba[4];
    Color() {}
    Color(int r, int g, int b, int a = 255) {
        m_rgba[0] = (uint8_t)r;
        m_rgba[1] = (uint8_t)g;
        m_rgba[2] = (uint8_t)b;
        m_rgba[3] = (uint8_t)a;
    }
};

class Vector {
public:
    float x, y, z;
};

struct Vector4D {
    float x, y, z, w;
    Vector4D() {}
    Vector4D(const Vector4D& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

struct CKV3MemberName {
    uint32_t m_nHash;
    const char* m_pszName;

    CKV3MemberName(const CKV3MemberName& other)
        : m_nHash(other.m_nHash), m_pszName(other.m_pszName) {}
};

template <class T>
struct CUtlMemory {
    T* m_pMemory;
    int m_nAllocationCount;
    uint32_t m_nGrowSize;
};

template <class T, int MAX_SIZE>
struct CUtlMemoryFixedGrowable : public CUtlMemory<T> {
    T m_pFixedMemory[MAX_SIZE];
};

template <class T, int MAX_SIZE>
struct CUtlVectorFixedGrowable {
    int m_Size;
    CUtlMemoryFixedGrowable<T, MAX_SIZE> m_Memory;
};

struct CUtlBufferStorage {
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

struct KeyValues3;
struct CKeyValues3Context;
struct CKV3MetaDataBlock;

struct CKV3Array {
    CKeyValues3Context* m_pContext;
    int m_nCount;
    int m_nReserved;
    KeyValues3** m_pElements;
};

struct CKV3Table {
    CKeyValues3Context* m_pContext;
    void* m_pHashTable;
    CUtlVectorFixedGrowable<uint32_t, 8> m_vecKeyHashes;
    int m_nValueCount;
    int m_nValueReserved;
    KeyValues3** m_pValues;

    int FindMemberIndex(CKV3MemberName name, int& nHint) const;
};

struct KeyValues3 {
    union {
        uint64_t m_nTypeAndMeta;
        struct {
            uint64_t m_bStandalone : 1;
            uint64_t m_bHasMeta : 1;
            uint64_t m_nTypeEx : 8;
            uint64_t m_nSubType : 8;
            uint64_t m_nFlags : 8;
            uint64_t m_nClusterIndex : 6;
            uint64_t m_nHigh : 32;
        };
    };
    union {
        uint64_t m_nValue;
        const char* m_pszString;
        char m_szShortString[8];
        CKV3Table* m_pTable;
        CKV3Array* m_pArray;
    };

    void InitType();
    void Free(int bClearSubValues);
    void InitFrom(const KeyValues3* pOther);
    void ParseString(const char* pszVal);
    bool CompareValue(const KeyValues3* pOther, int nFlags);
    void EnsureUnpackedArray();
    bool GetFloatArrayValues(int nCount, float* pOut) const;
    bool GetIntArrayValues(int nCount, int* pOut) const;

    KeyValues3() {
        m_nValue = 0;
        m_nTypeAndMeta = (m_nTypeAndMeta & 0xFFFFFFFFFC000007ULL) | 5ULL;
        InitType();
    }
    ~KeyValues3() {
        Free(0);
    }

    uint8_t GetType() const { return (uint8_t)(m_nTypeEx & 0xF); }
    uint8_t GetTypeEx() const { return (uint8_t)m_nTypeEx; }
    CKV3Table* GetTable() const { return GetType() == 9 ? m_pTable : nullptr; }

    const char* GetStringInternal() const {
        uint8_t t = GetTypeEx();
        if (t == 6 || t == 0x26)
            return m_pszString;
        if (t == 0x16)
            return m_szShortString;
        return "";
    }

    inline CKeyValues3Context* GetContext() const;

    KeyValues3* FindMember(CKV3MemberName name) const {
        int nHint = -1;
        if (GetType() != 9)
            return nullptr;
        int idx = m_pTable->FindMemberIndex(name, nHint);
        if (idx == -1)
            return nullptr;
        return GetTable()->m_pValues[idx];
    }

    KeyValues3* FindMemberRef(const CKV3MemberName& name) const {
        int nHint = -1;
        if (GetType() != 9)
            return nullptr;
        int idx = m_pTable->FindMemberIndex(name, nHint);
        if (idx == -1)
            return nullptr;
        return GetTable()->m_pValues[idx];
    }

    Vector GetVector(const Vector& defaultVal) const {
        Vector v;
        if (GetFloatArrayValues(3, &v.x))
            return v;
        return defaultVal;
    }

    Vector4D GetVector4D(const Vector4D& defaultVal) const {
        Vector4D v;
        if (GetFloatArrayValues(4, &v.x))
            return v;
        return defaultVal;
    }

    bool CompareToString(const char* pszVal);
    void DeleteValue(KeyValues3* pVal);
    Color GetMemberColor(CKV3MemberName name, const Color& defaultColor) const;
    Vector GetMemberVector(const CKV3MemberName& name, const Vector& defaultVal) const;
    const char* GetMemberStringPtr(CKV3MemberName name, const char* pszDefault) const;
    Vector4D GetMemberVector4D(CKV3MemberName name, const Vector4D& defaultVal) const;
    Color GetColor(const Color& defaultColor) const;
    KeyValues3** GetArrayElements();
};

struct CKV3ValueCluster {
    CKeyValues3Context* m_pContext;
    uint64_t m_nUsedMask;
    KeyValues3 m_Values[63];
    CKV3MetaDataBlock* m_pMetaData;
    CKV3ValueCluster* m_pPrev;
};

struct CKeyValues3Context {
    CKeyValues3Context* m_pRootContext;
    CUtlBufferStorage m_BinaryData;
    CKV3ValueCluster m_InlineCluster;
    CUtlVectorFixedGrowable<CKV3ValueCluster*, 8> m_vecClusters;
    CKV3ValueCluster* m_pActiveCluster;

    void FreeValueFromPool(
        KeyValues3* pVal,
        CKV3ValueCluster* pInlineCluster,
        CUtlVectorFixedGrowable<CKV3ValueCluster*, 8>* pClusters,
        CKV3ValueCluster** ppActiveCluster);
};

static_assert(sizeof(KeyValues3) == 0x10, "KeyValues3 size");
static_assert(sizeof(CUtlBufferStorage) == 0x40, "CUtlBufferStorage size");
static_assert(sizeof(CKV3ValueCluster) == 0x410, "CKV3ValueCluster size");
static_assert(offsetof(CKV3Table, m_pValues) == 0x50, "CKV3Table::m_pValues");
static_assert(offsetof(CKeyValues3Context, m_InlineCluster) == 0x48, "m_InlineCluster");
static_assert(offsetof(CKeyValues3Context, m_vecClusters) == 0x458, "m_vecClusters");
static_assert(offsetof(CKeyValues3Context, m_pActiveCluster) == 0x4b0, "m_pActiveCluster");

inline CKeyValues3Context* KeyValues3::GetContext() const {
    if (m_bStandalone)
        return nullptr;
    uint64_t nIdx = m_nClusterIndex;
    CKV3ValueCluster* pCluster = (CKV3ValueCluster*)(this - (nIdx + 1));
    if (!pCluster)
        return nullptr;
    return pCluster->m_pContext;
}

bool KeyValues3::CompareToString(const char* pszVal) {
    KeyValues3 tmp;
    tmp.InitFrom(this);
    tmp.ParseString(pszVal);
    return CompareValue(&tmp, 0);
}

void KeyValues3::DeleteValue(KeyValues3* pVal) {
    CKeyValues3Context* pCtx = GetContext();
    if (pCtx) {
        pCtx->FreeValueFromPool(pVal, &pCtx->m_InlineCluster, &pCtx->m_vecClusters, &pCtx->m_pActiveCluster);
    } else if (pVal) {
        pVal->Free(0);
        operator delete(pVal, sizeof(KeyValues3));
    }
}

Color KeyValues3::GetMemberColor(CKV3MemberName name, const Color& defaultColor) const {
    KeyValues3* pMember = FindMember(name);
    if (pMember) {
        return pMember->GetColor(defaultColor);
    }
    return defaultColor;
}

Vector KeyValues3::GetMemberVector(const CKV3MemberName& name, const Vector& defaultVal) const {
    KeyValues3* pMember = FindMemberRef(name);
    if (pMember) {
        return pMember->GetVector(defaultVal);
    }
    return defaultVal;
}

const char* KeyValues3::GetMemberStringPtr(CKV3MemberName name, const char* pszDefault) const {
    KeyValues3* pMember = FindMember(name);
    if (pMember && pMember->GetType() == 6) {
        return pMember->GetStringInternal();
    }
    return pszDefault;
}

Vector4D KeyValues3::GetMemberVector4D(CKV3MemberName name, const Vector4D& defaultVal) const {
    KeyValues3* pMember = FindMember(name);
    if (pMember) {
        return pMember->GetVector4D(defaultVal);
    }
    return defaultVal;
}

Color KeyValues3::GetColor(const Color& defaultColor) const {
    int vals[4];
    if (GetIntArrayValues(4, vals)) {
        Color res(vals[0], vals[1], vals[2], vals[3]);
        return res;
    }
    if (GetIntArrayValues(3, vals)) {
        Color res(vals[0], vals[1], vals[2], 255);
        return res;
    }
    return defaultColor;
}

KeyValues3** KeyValues3::GetArrayElements() {
    EnsureUnpackedArray();
    if (GetTypeEx() == 8) {
        return m_pArray->m_pElements;
    }
    return nullptr;
}
