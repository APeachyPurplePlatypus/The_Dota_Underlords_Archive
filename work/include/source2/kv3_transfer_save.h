#pragma once
// The typed savers: one member of a class, written to the KeyValues3 table of the context
// src: str "Double-save to Member '%s'", "Stack depth limit hit (%d)", "CKV3TransferValHelper<enum EUnitKeyword,void>::SaveValue";
//      server.dll:0xb87e0, 0xc0f60. guess: the other names

#include "kv3_transfer_load.h"
#include "tier1/utlhashmaplarge.h"

// src: mac552 __PRETTY_FUNCTION__ "void CDACPlayerState::KV3TransferPreSave(CKV3TransferSaveContext *) const"
// guess: the relation of the two contexts. The savers use the stack of values, the error text and the fields +0x58, +0x60 and +0x78 of
// the load context through the same functions (server.dll:0xb63a40, 0xb63940, 0xb63b30).
class CKV3TransferSaveContext : public CKV3TransferLoadContext {};

bool SaveUnsupportedKV3Class(void* pErrCtx, KeyValues3* pKV, int32_t eMode, const char* pszClassName); // src: server.dll:0xb63970
void KV3_WriteInts(KeyValues3* pValue, int nCount, const int* pValues);                                 // src: server.dll:0xb634b0 guess: name


enum { KV3_SAVE_CLASS = 1, KV3_SAVE_POLYMORPHIC_CLASS, KV3_SAVE_VALUE }; // the modes of 0xb63970: an empty table, or null for a value that writes itself. guess: names
enum { MAX_KV3_CLASS_NAME = 256 };

// A second save of the same member is an error
inline KeyValues3* KV3Save_CreateMember(CKV3TransferSaveContext* pContext, CKV3MemberName name) {
    int nBucket = -1;
    KeyValues3* pMember = reinterpret_cast<KeyValues3*>(pContext->m_pRoot)->FindMember(CKV3MemberName(name.m_nHash, name.m_pszName), &nBucket);
    if (pMember) {
        pContext->SetError("Double-save to Member '%s'", name.m_pszName);
        return pMember;
    }
    return reinterpret_cast<KeyValues3*>(pContext->m_pRoot)->SetMemberNull(CKV3MemberName(name.m_nHash, name.m_pszName));
}

inline void KV3Save_ChangeType(KeyValues3* pValue, uint8_t nType) {
    if (pValue->m_nTypeEx != nType)
        pValue->ChangeType(nType);
}
inline void KV3Save_SetInt64(KeyValues3* pValue, int64_t nNumber) {
    KV3Save_ChangeType(pValue, KV3_TYPE_INT);
    pValue->m_nInt64 = nNumber;
}
inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, int nNumber) {
    KV3Save_SetInt64(pValue, nNumber);
}
inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, uint32_t nNumber) {
    KV3Save_SetInt64(pValue, nNumber);
}
inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, uint8_t nNumber) {
    KV3Save_SetInt64(pValue, nNumber);
}
inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, bool bFlag) {
    KV3Save_ChangeType(pValue, KV3_TYPE_BOOL);
    pValue->m_bValue = bFlag;
}
inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, float flNumber) {
    KV3Save_ChangeType(pValue, KV3_TYPE_DOUBLE);
    pValue->m_flDouble = flNumber;
}

// guess: a class is written to a table of its members; a class that writes itself as one value has KV3_SAVE_VALUE here
template <class T> struct KV3SaveClassMode { enum { Value = KV3_SAVE_CLASS }; };

template <class T> void KV3Save_Class(CKV3TransferSaveContext* pContext, T* const& pObject, KeyValues3* pValue) {
    if (!pObject) {
        KV3Save_ChangeType(pValue, KV3_TYPE_NULL);
        return;
    }
    char szClassName[MAX_KV3_CLASS_NAME];
    if (!SaveUnsupportedKV3Class(pContext, pValue, KV3SaveClassMode<T>::Value, szClassName))
        return;
    pContext->PushValue(reinterpret_cast<CDAC_KV3Value*>(pValue));
    if (pContext->m_Stack.Count() < MAX_KV3_LOAD_DEPTH)
        pObject->KV3TransferSave(pContext);
    else
        pContext->SetError("Stack depth limit hit (%d)", pContext->m_Stack.Count());
    pContext->PopValue();
    if (!pContext->m_bSuccess)
        KV3Save_ChangeType(pValue, KV3_TYPE_NULL);
}

// The bytes that the loader will ask its context for, in steps of 16
inline void KV3Save_CountVectorMemory(CKV3TransferSaveContext* pContext, uint32_t nBytes) {
    reinterpret_cast<uint64_t&>(pContext->m_pUnknown58) += (nBytes + 15) & ~15u;
}

template <class T> void KV3Save_Elements(CKV3TransferSaveContext* pContext, KeyValues3* pArray, int nCount, const T* pElements) {
    pArray->SetArrayLength(nCount, 1);
    for (KV3LoadArrayIterator it(pArray); it.IsValid(); it.Next()) {
        KV3Save_Value(pContext, it.Get(), *pElements);
        ++pElements;
    }
}
template <class T> inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const CUtlVector<T>& vector) {
    KV3Save_CountVectorMemory(pContext, vector.Count() * sizeof(T));
    KV3Save_Elements(pContext, pValue, vector.Count(), vector.Base());
}

// A pointer to a class with virtual functions: the name of its class is a member of the table
// src: str "Failed to determine polymorphic class name"; server.dll:0xc12e0, 0xbcd00
template <class T> inline void KV3Save_PolymorphicClass(CKV3TransferSaveContext* pContext, T* const& pObject, KeyValues3* pValue) {
    if (!pObject) {
        KV3Save_ChangeType(pValue, KV3_TYPE_NULL);
        return;
    }
    char szClassName[MAX_KV3_CLASS_NAME];
    if (!KV3Save_GetClassName(pObject, szClassName)) {
        pContext->SetError("Failed to determine polymorphic class name");
    } else {
        if (!SaveUnsupportedKV3Class(pContext, pValue, KV3_SAVE_POLYMORPHIC_CLASS, szClassName))
            return;
        pContext->PushValue(reinterpret_cast<CDAC_KV3Value*>(pValue));
        if (pContext->m_Stack.Count() < MAX_KV3_LOAD_DEPTH)
            pObject->SaveToKV3(pContext);
        else
            pContext->SetError("Stack depth limit hit (%d)", pContext->m_Stack.Count());
        pContext->PopValue();
        if (pContext->m_bSuccess)
            return;
    }
    KV3Save_ChangeType(pValue, KV3_TYPE_NULL);
}

// A fixed vector asks for no memory
template <class T, size_t MAX_SIZE> inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const CUtlVectorFixed<T, MAX_SIZE>& vector) {
    KV3Save_Elements(pContext, pValue, vector.Count(), vector.Base());
}
template <size_t MAX_SIZE> inline void KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const CUtlVectorFixed<int, MAX_SIZE>& vector) {
    KV3_WriteInts(pValue, vector.Count(), vector.Base());
}

// A map is an array of pairs, each an array of the key and the value. src: server.dll:0xc4600
template <class K, class T> void KV3Save_Map(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const CUtlHashMapLarge<K, T>& map) {
    pValue->SetArrayLength(map.Count(), 1);
    int nPair = 0;
    for (int i = 0; i < map.MaxElement(); ++i) {
        if (!map.IsValidIndex(i))
            continue;
        KeyValues3* pPair = pValue->GetArrayElementChecked(nPair++);
        const K& key = map.Key(i);
        const T& element = map.Element(i);
        pPair->SetArrayLength(2, 1);
        KV3Save_Value(pContext, pPair->GetArrayElementChecked(0), key);
        KV3Save_Value(pContext, pPair->GetArrayElementChecked(1), element);
    }
}

template <class T> void KV3Save_Member(CKV3TransferSaveContext* pContext, const CKV3MemberName& name, const T& value) {
    KeyValues3* pMember = KV3Save_CreateMember(pContext, name);
    KV3Save_Value(pContext, pMember, value);
}
