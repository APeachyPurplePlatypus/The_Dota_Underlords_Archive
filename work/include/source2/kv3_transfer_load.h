#pragma once
// The typed loaders of "CKV3TransferLoadContext": one member, one array element or one vector of a KeyValues3 table
// src: str and mac552 __PRETTY_FUNCTION__ "static void CKV3TransferValHelper<EUnitKeyword, void>::LoadValue(CKV3TransferLoadContext *,
//      const KeyValues3 *, TProtoEnum &)"; disasm server.dll:0xc0340..0xc7494 (the member loaders), 0xba2f00 (a vector),
//      0xba2c80 (the elements of a vector of structures); str "Stack depth limit hit (%d)". guess: names but for the ones above

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <type_traits>

#ifndef SOURCE2_ENTITY_MATH_TYPES_DEFINED // define it if the entity headers come first
#include "mathlib_types.h"
#include "color.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#endif
#include "kv3_transfer_load_context.h"
#include "tier1/kv3.h"
#include "tier1/utlmemory.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

enum { KV3_TYPE_NULL = 1, KV3_TYPE_BOOL, KV3_TYPE_INT, KV3_TYPE_UINT, KV3_TYPE_DOUBLE, KV3_TYPE_STRING, KV3_TYPE_ARRAY = 8 };
enum { MAX_KV3_LOAD_DEPTH = 64 };

void* KV3Load_AllocElements(CKV3TransferLoadContext* pContext, uint32_t nElementSize, int nCount); // src: server.dll:0xb63910
void KV3Load_String(const KeyValues3* pValue, CUtlString* pOut);                                    // src: server.dll:0xb5ef20
bool KV3_ReadFloats(const KeyValues3* pValue, int nCount, float* pOut);                             // src: server.dll:0xb5f0c0 guess: name
bool KV3_ReadInts(const KeyValues3* pValue, int nCount, int* pOut);                                 // src: server.dll:0xb5f450 guess: name
extern "C" __declspec(dllimport) int64_t V_atoi64(const char* pszText);                               // imp:tier0.dll

// The scalar conversions. src: server.dll:0xc71b0 (the float one, out of line), inlined in the member loaders
template <class T> T KV3_GetNumber(const KeyValues3* pValue) {
    uint8_t nType = pValue->GetType();
    if (nType == KV3_TYPE_BOOL) return static_cast<T>(pValue->m_bValue);
    if (nType == KV3_TYPE_INT) return static_cast<T>(pValue->m_nInt64);
    if (nType == KV3_TYPE_UINT) return static_cast<T>(pValue->m_nValue);
    if (nType == KV3_TYPE_DOUBLE) return static_cast<T>(pValue->m_flDouble);
    if (nType == KV3_TYPE_STRING) return static_cast<T>(V_atofloat64(pValue->GetString("")));
    return static_cast<T>(0);
}
template <> inline int64_t KV3_GetNumber<int64_t>(const KeyValues3* pValue) {
    uint8_t nType = pValue->GetType();
    if (nType == KV3_TYPE_BOOL) return pValue->m_bValue;
    if (nType == KV3_TYPE_INT) return pValue->m_nInt64;
    if (nType == KV3_TYPE_UINT) return static_cast<int64_t>(pValue->m_nValue);
    if (nType == KV3_TYPE_DOUBLE) return static_cast<int64_t>(pValue->m_flDouble);
    if (nType == KV3_TYPE_STRING) return V_atoi64(pValue->GetString(""));
    return 0;
}
template <> inline uint32_t KV3_GetNumber<uint32_t>(const KeyValues3* pValue) { return static_cast<uint32_t>(KV3_GetNumber<int64_t>(pValue)); }
template <> inline uint8_t KV3_GetNumber<uint8_t>(const KeyValues3* pValue) { return static_cast<uint8_t>(KV3_GetNumber<int>(pValue)); }

// src of the parameter order: server.dll:0xc7260 (float; recorded as ConvertKV3ToFloat), 0xc2070 (EDACLobbyTeam); the mac build
// has the value before the result
template <class T, class Enable = void> struct CKV3TransferValHelper {
    static void LoadValue(CKV3TransferLoadContext* pContext, T& out, const KeyValues3* pValue);
};
template <class T, class Enable> void CKV3TransferValHelper<T, Enable>::LoadValue(CKV3TransferLoadContext* pContext, T& out, const KeyValues3* pValue) {
    out = KV3_GetNumber<T>(pValue);
}

template <> struct CKV3TransferValHelper<bool, void> {
    static void LoadValue(CKV3TransferLoadContext* pContext, bool& out, const KeyValues3* pValue) { out = pValue->GetBool(); }
};

template <> struct CKV3TransferValHelper<CUtlString, void> {
    static void LoadValue(CKV3TransferLoadContext* pContext, CUtlString& out, const KeyValues3* pValue) { KV3Load_String(pValue, &out); }
};

template <class T> struct KV3LoadStructHelper;
// Which of the two loops reads the elements of a vector
template <class T> struct KV3LoadHelperBase {
    typedef typename std::conditional<std::is_base_of<KV3LoadStructHelper<T>, CKV3TransferValHelper<T> >::value, KV3LoadStructHelper<T>,
                                      CKV3TransferValHelper<T> >::type Type;
};

struct KV3LoadArrayIterator {
    explicit KV3LoadArrayIterator(const KeyValues3* pArray)
        : m_ppElements(const_cast<KeyValues3*>(pArray)->GetArrayBase()), m_nCount(pArray->GetArrayElementCount()), m_nIndex(0) {}
    bool IsValid() const {
        if (m_nIndex == m_nCount)
            return false;
        return true;
    }
    bool GetCurrent(const KeyValues3*& pOut) const {
        if (m_nIndex == m_nCount)
            return false;
        pOut = m_ppElements[m_nIndex];
        return true;
    }
    KeyValues3* Get() const { return m_ppElements[m_nIndex]; }
    void Next() { ++m_nIndex; }

    KeyValues3** m_ppElements;
    int m_nCount;
    int m_nIndex;
};

// A structure: its value is the root of the context while its members are read
template <class T> struct KV3LoadStructHelper {
    static void LoadValue(CKV3TransferLoadContext* pContext, T& out, const KeyValues3* pValue) {
        pContext->PushValue(reinterpret_cast<CDAC_KV3Value*>(const_cast<KeyValues3*>(pValue)));
        if (pContext->m_Stack.Count() < MAX_KV3_LOAD_DEPTH)
            out.KV3TransferLoad(pContext);
        else
            pContext->SetError("Stack depth limit hit (%d)", pContext->m_Stack.Count());
        pContext->PopValue();
    }
};

template <class T> void KV3Load_ArrayElements(CKV3TransferLoadContext* pContext, const KeyValues3* pArray, int nCount, T* pOut) {
    KV3LoadArrayIterator it(pArray);
    const KeyValues3* pElement;
    for (int nOut = 0; it.GetCurrent(pElement) && nOut < nCount; it.Next()) {
        CKV3TransferValHelper<T>::LoadValue(pContext, pOut[nOut], pElement);
        nOut++;
    }
}

template <class T> void KV3Load_StructElements(CKV3TransferLoadContext* pContext, const KeyValues3* pArray, int nCount, T* pOut) {
    int nOut = 0;
    for (KV3LoadArrayIterator it(pArray); it.IsValid() && nOut < nCount; it.Next()) {
        CKV3TransferValHelper<T>::LoadValue(pContext, pOut[nOut], it.Get());
        nOut++;
    }
}
template <class T, class Enable> inline void KV3Load_Elements(CKV3TransferValHelper<T, Enable>*, CKV3TransferLoadContext* pContext, const KeyValues3* pArray, int nCount, T* pOut) {
    KV3Load_ArrayElements(pContext, pArray, nCount, pOut);
}
template <class T> inline void KV3Load_Elements(KV3LoadStructHelper<T>*, CKV3TransferLoadContext* pContext, const KeyValues3* pArray, int nCount, T* pOut) {
    KV3Load_StructElements(pContext, pArray, nCount, pOut);
}

// The elements move to memory of the context's allocator; the vector copies them out when it has to grow
template <class T> inline void KV3Load_SetContextMemory(CUtlMemory<T, int>& memory, T* pMemory, int nCount, int nAllocated) {
    if (nAllocated < nCount || nCount > memory.m_nAllocationCount)
        return;
    bool bExternal = memory.IsExternallyAllocated();
    T* pOld = memory.m_pMemory;
    if (pOld == pMemory)
        return;
    if (pOld) {
        memcpy(pMemory, pOld, nCount * sizeof(T));
        if (!bExternal)
            g_pMemAlloc->Free(memory.m_pMemory);
    }
    memory.m_pMemory = pMemory;
    memory.m_nAllocationCount = nAllocated;
    memory.m_bConstBuffer = 1;
    memory.m_bExternalBuffer = 0;
}

// guess: the last parameter; the callers pass 0 (server.dll:0xba3314). Here it selects the loop
template <class T> void KV3Load_Vector(CKV3TransferLoadContext* pContext, const KeyValues3* pValue, CUtlVector<T>& out, typename KV3LoadHelperBase<T>::Type* pHelper) {
    int nCount = pValue->GetType() == KV3_TYPE_ARRAY ? pValue->GetArrayElementCount() : 0;
    if (pContext->m_pUnknown58) {
        T* pMemory = static_cast<T*>(KV3Load_AllocElements(pContext, sizeof(T), nCount));
        if (pMemory)
            KV3Load_SetContextMemory(out.m_Memory, pMemory, out.Count(), nCount);
    }
    out.SetCountNonDestructively(nCount);
    if (out.Count() > 0)
        KV3Load_Elements(pHelper, pContext, pValue, out.Count(), out.Base());
}
template <class T> struct CKV3TransferValHelper<CUtlVector<T>, void> {
    static void LoadValue(CKV3TransferLoadContext* pContext, CUtlVector<T>& out, const KeyValues3* pValue) { KV3Load_Vector(pContext, pValue, out, static_cast<typename KV3LoadHelperBase<T>::Type*>(nullptr)); }
};

inline const KeyValues3* KV3Load_FindMember(CKV3TransferLoadContext* pContext, CKV3MemberName name, int* pBucket) {
    return reinterpret_cast<KeyValues3*>(pContext->m_pRoot)->FindMember(name, pBucket);
}

// A missing member reads as null
template <class T> void KV3Load_Member(CKV3TransferLoadContext* pContext, const CKV3MemberName& name, T& out, int* pBucket) {
    if (const KeyValues3* pValue = KV3Load_FindMember(pContext, name, pBucket)) {
        CKV3TransferValHelper<T>::LoadValue(pContext, out, pValue);
    } else {
        KeyValues3 nullValue(static_cast<uint8_t>(KV3_TYPE_NULL));
        CKV3TransferValHelper<T>::LoadValue(pContext, out, &nullValue);
    }
}
template <class T> inline void KV3Load_Member(CKV3TransferLoadContext* pContext, const CKV3MemberName& name, T& out) {
    int nBucket = -1;
    KV3Load_Member(pContext, name, out, &nBucket);
}
