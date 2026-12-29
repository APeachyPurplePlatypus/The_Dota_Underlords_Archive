// CEntityKeyValues typed value setters (`CEntityKeyValues::SetValue<T>`).
// src: str `"Attempted to set attribute %s as if it was a non-attribute key!\n"`
//      (server.dll:0xcc9330, client.dll:0xd06cd0); layout in work/include/source2/entity_common.h.
// Verified byte-identical on MSVC 14.29.30148 --profile valve /Ob3 /fp:fast across server.dll & client.dll:
//   - Scalar / handle / color / string / pool-allocated vector & angle overloads in game TUs
//     (CUtlLeanVector::AddToTail called out of line: server.dll 0x1fc8a0, 0x1fca50, 0x208b50,
//      0x208d30, 0x20a730, 0x22e960, 0x2ddb50, 0x415fc0, 0x416170; client.dll 0x088680,
//      0x088830, 0x0889d0, 0x089570, 0x089750, 0x08e0f0, 0x193fa0, 0x1ffdf0, 0x5d5c90, 0x5d5e40,
//      0x634e20, 0x635a90, 0x8848d0).
//   - Entity2 static-lib overloads where AddToTail() inlines around out-of-line AddToTailGetPtr()
//     (server.dll 0xb35aa0, 0xb35c50, 0xb35df0, 0xb36390, 0xb365a0).

#include "../../include/source2/entity_common.h"
#include "../../include/source2/entity_handle_parts.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

// src: server.dll:0x1253a40 / 0xbed8f0 (CUtlScratchMemoryPool::Alloc backing entity key-value payloads)
//      and server.dll:0xb36c00 / client.dll:0xa62050 (out-of-line scratch allocator wrapper)
class CEntityKeyValuesScratchPool {
public:
    void* Alloc(uint32_t nSize, uint32_t nAlign);
    __declspec(noinline) // noinline: shipped game TUs call entity2's out-of-line allocator wrapper
    static void* AllocScratch(int nSize);
};
extern CEntityKeyValuesScratchPool* g_pEntityKeyValuesPool;

// src: public Source 2 fieldtype_t IDs observed in CEntityKeyValues::Set* & SerializeKeys
//      (client.dll:0xa62d10 switch on KeyValueInfo_t::m_nType).
enum EEntityKVFieldType : int16_t {
    EKV_FIELD_FLOAT32 = 1,
    EKV_FIELD_VECTOR = 3,
    EKV_FIELD_INT32 = 5,
    EKV_FIELD_BOOLEAN = 6,
    EKV_FIELD_CHARACTER = 8,
    EKV_FIELD_COLOR32 = 9,
    EKV_FIELD_EHANDLE = 0x0d,
    EKV_FIELD_UTLSYMBOLLARGE = 0x1a,
    EKV_FIELD_VECTOR4D = 0x1b,
    EKV_FIELD_UINT64_RESOURCE = 0x1c,
    EKV_FIELD_CSTRING = 0x1e,
    EKV_FIELD_UINT64 = 0x21,
    EKV_FIELD_FLOAT64 = 0x22,
    EKV_FIELD_UINT32 = 0x25,
    EKV_FIELD_QANGLE = 0x27,
};

struct EKVColor32_t {
    uint32_t m_rgba;
};

struct EKVVector3_t {
    float x, y, z;
    EKVVector3_t(const EKVVector3_t& o) : x(o.x), y(o.y), z(o.z) {}
};

struct EKVQAngle_t {
    float x, y, z;
    EKVQAngle_t(const EKVQAngle_t& o) : x(o.x), y(o.y), z(o.z) {}
};

struct EKVVector4_t {
    float x, y, z, w;
    EKVVector4_t(const EKVVector4_t& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

// Game-TU setter instantiations (AddToTail called out of line: server.dll 0x209f10 / 0x20a600).
class CEntityKeyValuesGameSetters : public CEntityKeyValues {
public:
    int FindKeyIndex(uint32_t nKeyHash) {
        for (int i = 0; i < m_Keys.m_nCount; ++i) {
            if (m_Keys[i] == nKeyHash) {
                return i;
            }
        }
        return -1;
    }

    template <typename T, int16_t kType>
    static void AssignScalarValue(KeyValueInfo_t& kv, T val) {
        kv.Clear();
        kv.m_nType = kType;
        *(T*)&kv.m_nValue64 = val;
    }

    static void AssignInt32Value(KeyValueInfo_t& kv, int32_t val) {
        kv.Clear();
        kv.m_nType = EKV_FIELD_INT32;
        kv.m_nValue = val;
    }

    static void AssignEntityValue(KeyValueInfo_t& kv, CEntityInstance* pEntity) {
        kv.Clear();
        kv.m_nType = EKV_FIELD_EHANDLE;
        kv.m_nValue = HandleFromEntity(pEntity).m_Index;
    }

    static void AssignStringValue(KeyValueInfo_t& kv, const char* psz) {
        kv.Clear();
        kv.m_nType = EKV_FIELD_CSTRING;
        if (psz) {
            int nLen = (int)strlen(psz) + 1;
            void* pBuf = CEntityKeyValuesScratchPool::AllocScratch(nLen);
            kv.m_pValue = pBuf;
            memcpy(pBuf, psz, nLen);
            kv.m_nFlags |= 1;
        }
    }

    template <typename T, int16_t kType>
    void SetScalarValue(CUtlStringToken key, const T& value) {
        if (m_nLockCount > 0) {
            return;
        }
        int nIdx = FindKeyIndex(key.m_nHashCode);
        if (nIdx >= 0) {
            if (m_Values[nIdx].m_pszKeyName != nullptr) {
                Warning("Attempted to set attribute %s as if it was a non-attribute key!\n", m_Values[nIdx].m_pszKeyName);
                return;
            }
            AssignScalarValue<T, kType>(m_Values[nIdx], value);
        } else {
            int nNew = m_Keys.BaseClass::AddToTail();
            m_Keys[nNew] = key.m_nHashCode;
            m_Values.AddToTail();
            AssignScalarValue<T, kType>(m_Values[nNew], value);
            m_Values[nNew].m_pszKeyName = nullptr;
        }
    }

    template <typename T, int16_t kType>
    void SetPoolVectorValue(CUtlStringToken key, const T& value) {
        if (m_nLockCount > 0) {
            return;
        }
        int nIdx = FindKeyIndex(key.m_nHashCode);
        if (nIdx >= 0) {
            if (m_Values[nIdx].m_pszKeyName != nullptr) {
                Warning("Attempted to set attribute %s as if it was a non-attribute key!\n", m_Values[nIdx].m_pszKeyName);
                return;
            }
            KeyValueInfo_t& kv = m_Values[nIdx];
            kv.Clear();
            kv.m_nType = kType;
            T* pMem = (T*)CEntityKeyValuesScratchPool::AllocScratch((int)sizeof(T));
            kv.m_pValue = pMem;
            ::new (pMem) T(value);
            kv.m_nFlags |= 1;
            return;
        }
        int nNew = m_Keys.BaseClass::AddToTail();
        m_Keys[nNew] = key.m_nHashCode;
        m_Values.AddToTail();
        KeyValueInfo_t& kv = m_Values[nNew];
        kv.Clear();
        kv.m_nType = kType;
        T* pMem = (T*)CEntityKeyValuesScratchPool::AllocScratch((int)sizeof(T));
        kv.m_pValue = pMem;
        ::new (pMem) T(value);
        kv.m_nFlags |= 1;
        m_Values[nNew].m_pszKeyName = nullptr;
    }

    void SetUInt8AsInt32(CUtlStringToken key, const uint8_t& value);
    void SetCStringValue(CUtlStringToken key, const char* value);
    void SetUtlStringValue(CUtlStringToken key, const CUtlString& value);
    void SetEntityValue(CUtlStringToken key, CEntityInstance* const& pEntity);
};

void CEntityKeyValuesGameSetters::SetUInt8AsInt32(CUtlStringToken key, const uint8_t& value) {
    if (m_nLockCount > 0) {
        return;
    }
    int nIdx = FindKeyIndex(key.m_nHashCode);
    if (nIdx >= 0) {
        if (m_Values[nIdx].m_pszKeyName != nullptr) {
            Warning("Attempted to set attribute %s as if it was a non-attribute key!\n", m_Values[nIdx].m_pszKeyName);
            return;
        }
        AssignInt32Value(m_Values[nIdx], value);
    } else {
        int nNew = m_Keys.BaseClass::AddToTail();
        m_Keys[nNew] = key.m_nHashCode;
        m_Values.AddToTail();
        AssignInt32Value(m_Values[nNew], value);
        m_Values[nNew].m_pszKeyName = nullptr;
    }
}

void CEntityKeyValuesGameSetters::SetCStringValue(CUtlStringToken key, const char* value) {
    if (m_nLockCount > 0) {
        return;
    }
    int nIdx = FindKeyIndex(key.m_nHashCode);
    if (nIdx >= 0) {
        if (m_Values[nIdx].m_pszKeyName != nullptr) {
            Warning("Attempted to set attribute %s as if it was a non-attribute key!\n", m_Values[nIdx].m_pszKeyName);
            return;
        }
        AssignStringValue(m_Values[nIdx], value);
    } else {
        int nNew = m_Keys.BaseClass::AddToTail();
        m_Keys[nNew] = key.m_nHashCode;
        m_Values.AddToTail();
        AssignStringValue(m_Values[nNew], value);
        m_Values[nNew].m_pszKeyName = nullptr;
    }
}

void CEntityKeyValuesGameSetters::SetUtlStringValue(CUtlStringToken key, const CUtlString& value) {
    if (m_nLockCount > 0) {
        return;
    }
    int nIdx = FindKeyIndex(key.m_nHashCode);
    if (nIdx >= 0) {
        if (m_Values[nIdx].m_pszKeyName != nullptr) {
            Warning("Attempted to set attribute %s as if it was a non-attribute key!\n", m_Values[nIdx].m_pszKeyName);
            return;
        }
        AssignStringValue(m_Values[nIdx], value.Get());
    } else {
        int nNew = m_Keys.BaseClass::AddToTail();
        m_Keys[nNew] = key.m_nHashCode;
        m_Values.AddToTail();
        AssignStringValue(m_Values[nNew], value.Get());
        m_Values[nNew].m_pszKeyName = nullptr;
    }
}

// server.dll:0x9361f0 (558 B), client.dll:0x982250 (558 B)
// src: guess - entity pointer overload of CEntityKeyValues::SetValue (stores FIELD_EHANDLE via HandleFromEntity)
void CEntityKeyValuesGameSetters::SetEntityValue(CUtlStringToken key, CEntityInstance* const& pEntity) {
    if (m_nLockCount > 0) {
        return;
    }
    int nIdx = FindKeyIndex(key.m_nHashCode);
    if (nIdx >= 0) {
        if (m_Values[nIdx].m_pszKeyName != nullptr) {
            Warning("Attempted to set attribute %s as if it was a non-attribute key!\n", m_Values[nIdx].m_pszKeyName);
            return;
        }
        AssignEntityValue(m_Values[nIdx], pEntity);
    } else {
        int nNew = m_Keys.BaseClass::AddToTail();
        m_Keys[nNew] = key.m_nHashCode;
        m_Values.AddToTail();
        AssignEntityValue(m_Values[nNew], pEntity);
        m_Values[nNew].m_pszKeyName = nullptr;
    }
}

// Entity2 static-lib setter instantiations: AddToTailGetPtr() is out of line (server.dll 0x209de0 / 0x20a4d0)
// so AddToTail() inlines its `return m_nCount - 1` directly into SetValue (server.dll 0xb35aa0..0xb365a0).
template <class T, int N, class I = short>
class CUtlLeanVectorFixedGrowableOolPtr : public CUtlLeanVectorFixedGrowableBase<T, N, I> {
public:
    __declspec(noinline) // noinline: shipped entity2 TU calls out-of-line AddToTailGetPtr (server.dll:0x209de0)
    T* AddToTailGetPtr();
    I AddToTail() {
        AddToTailGetPtr();
        return this->m_nCount - 1;
    }
    T& operator[](int i) { return this->Base()[i]; }
};

template <class T, class I = short>
class CUtlLeanVectorOolPtr : public CUtlLeanVectorBase<T, I> {
public:
    __declspec(noinline) // noinline: shipped entity2 TU calls out-of-line AddToTailGetPtr (server.dll:0x20a4d0)
    T* AddToTailGetPtr();
    I AddToTail() {
        AddToTailGetPtr();
        return this->m_nCount - 1;
    }
    T& operator[](int i) { return this->Base()[i]; }
};

class CEntityKeyValuesLibSetters {
public:
    CUtlLeanVectorFixedGrowableOolPtr<uint32_t, 9, short> m_Keys;
    CUtlLeanVectorOolPtr<CEntityKeyValues::KeyValueInfo_t, short> m_Values;
    CUtlScratchMemoryPool m_MemoryPool;
    EntityComplexKeyListElem_t* m_pComplexKeys;
    int16_t m_nRefCount;
    int16_t m_nLockCount;

    int FindKeyIndex(uint32_t nKeyHash) {
        for (int i = 0; i < m_Keys.m_nCount; ++i) {
            if (m_Keys[i] == nKeyHash) {
                return i;
            }
        }
        return -1;
    }

    template <typename T, int16_t kType>
    static void AssignScalarValue(CEntityKeyValues::KeyValueInfo_t& kv, T val) {
        kv.Clear();
        kv.m_nType = kType;
        *(T*)&kv.m_nValue64 = val;
    }

    template <typename T, int16_t kType>
    void SetScalarValue(CUtlStringToken key, const T& value) {
        if (m_nLockCount > 0) {
            return;
        }
        int nIdx = FindKeyIndex(key.m_nHashCode);
        if (nIdx >= 0) {
            if (m_Values[nIdx].m_pszKeyName != nullptr) {
                Warning("Attempted to set attribute %s as if it was a non-attribute key!\n", m_Values[nIdx].m_pszKeyName);
                return;
            }
            AssignScalarValue<T, kType>(m_Values[nIdx], value);
        } else {
            int nNew = m_Keys.AddToTail();
            m_Keys[nNew] = key.m_nHashCode;
            m_Values.AddToTail();
            AssignScalarValue<T, kType>(m_Values[nNew], value);
            m_Values[nNew].m_pszKeyName = nullptr;
        }
    }

    template <typename T, int16_t kType>
    void SetDirectPoolVectorValue(CUtlStringToken key, const T& value) {
        if (m_nLockCount > 0) {
            return;
        }
        int nIdx = FindKeyIndex(key.m_nHashCode);
        if (nIdx >= 0) {
            if (m_Values[nIdx].m_pszKeyName != nullptr) {
                Warning("Attempted to set attribute %s as if it was a non-attribute key!\n", m_Values[nIdx].m_pszKeyName);
                return;
            }
            CEntityKeyValues::KeyValueInfo_t& kv = m_Values[nIdx];
            kv.Clear();
            kv.m_nType = kType;
            T* pMem = (T*)g_pEntityKeyValuesPool->Alloc((uint32_t)sizeof(T), (uint32_t)sizeof(T));
            kv.m_pValue = pMem;
            ::new (pMem) T(value);
            kv.m_nFlags |= 1;
            return;
        }
        int nNew = m_Keys.AddToTail();
        m_Keys[nNew] = key.m_nHashCode;
        m_Values.AddToTail();
        CEntityKeyValues::KeyValueInfo_t& kv = m_Values[nNew];
        kv.Clear();
        kv.m_nType = kType;
        T* pMem = (T*)g_pEntityKeyValuesPool->Alloc((uint32_t)sizeof(T), (uint32_t)sizeof(T));
        kv.m_pValue = pMem;
        ::new (pMem) T(value);
        kv.m_nFlags |= 1;
        m_Values[nNew].m_pszKeyName = nullptr;
    }
};
static_assert(offsetof(CEntityKeyValuesLibSetters, m_Values) == 0x28, "CEntityKeyValuesLibSetters::m_Values");
static_assert(offsetof(CEntityKeyValuesLibSetters, m_nLockCount) == 0x52, "CEntityKeyValuesLibSetters::m_nLockCount");

// Explicit instantiations — game TU overloads
template void CEntityKeyValuesGameSetters::SetScalarValue<CEntityHandle, EKV_FIELD_EHANDLE>(CUtlStringToken, const CEntityHandle&);
template void CEntityKeyValuesGameSetters::SetScalarValue<int32_t, EKV_FIELD_INT32>(CUtlStringToken, const int32_t&);
template void CEntityKeyValuesGameSetters::SetScalarValue<uint32_t, EKV_FIELD_UINT32>(CUtlStringToken, const uint32_t&);
template void CEntityKeyValuesGameSetters::SetScalarValue<bool, EKV_FIELD_BOOLEAN>(CUtlStringToken, const bool&);
template void CEntityKeyValuesGameSetters::SetScalarValue<float, EKV_FIELD_FLOAT32>(CUtlStringToken, const float&);
template void CEntityKeyValuesGameSetters::SetScalarValue<uint64_t, EKV_FIELD_UINT64>(CUtlStringToken, const uint64_t&);
template void CEntityKeyValuesGameSetters::SetScalarValue<uint64_t, EKV_FIELD_UINT64_RESOURCE>(CUtlStringToken, const uint64_t&);
template void CEntityKeyValuesGameSetters::SetScalarValue<EKVColor32_t, EKV_FIELD_COLOR32>(CUtlStringToken, const EKVColor32_t&);
template void CEntityKeyValuesGameSetters::SetPoolVectorValue<EKVVector3_t, EKV_FIELD_VECTOR>(CUtlStringToken, const EKVVector3_t&);
template void CEntityKeyValuesGameSetters::SetPoolVectorValue<EKVQAngle_t, EKV_FIELD_QANGLE>(CUtlStringToken, const EKVQAngle_t&);

// Explicit instantiations — entity2 static-lib overloads
template void CEntityKeyValuesLibSetters::SetScalarValue<uint8_t, EKV_FIELD_CHARACTER>(CUtlStringToken, const uint8_t&);
template void CEntityKeyValuesLibSetters::SetScalarValue<double, EKV_FIELD_FLOAT64>(CUtlStringToken, const double&);
template void CEntityKeyValuesLibSetters::SetScalarValue<uint64_t, EKV_FIELD_UTLSYMBOLLARGE>(CUtlStringToken, const uint64_t&);
template void CEntityKeyValuesLibSetters::SetScalarValue<EKVColor32_t, EKV_FIELD_COLOR32>(CUtlStringToken, const EKVColor32_t&);
template void CEntityKeyValuesLibSetters::SetDirectPoolVectorValue<EKVVector4_t, EKV_FIELD_VECTOR4D>(CUtlStringToken, const EKVVector4_t&);
