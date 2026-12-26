// src: guess - std::function callbacks visiting KeyValues3* entries and accumulating
//      or assigning integer values via KV3_GetNumber<int> and KeyValues3::FindMember.
//      Siblings of 0x1fdb90_ItemRemoval_Callback.cpp (same std::function<void(int, KeyValues3*)> signature).
#include <functional>

#include "source2/kv3_transfer_load.h"

typedef std::function<void(int, KeyValues3*)> KV3SlotVisitor_t;

extern CKV3MemberName g_KV3MemberSingle;

static inline KeyValues3* FindKV3Member(KeyValues3* pValue, CKV3MemberName name)
{
    int nBucket = -1;
    return pValue->FindMember(name, &nBucket);
}

// server.dll:0x1fd450
KV3SlotVisitor_t MakeKV3IntSumVisitor(int& nTotal)
{
    return [&nTotal](int, KeyValues3* pValue) {
        nTotal += KV3_GetNumber<int>(pValue);
    };
}

// server.dll:0x1fd510
KV3SlotVisitor_t MakeKV3IntAssignVisitor(int& nOut)
{
    return [&nOut](int, KeyValues3* pValue) {
        nOut = KV3_GetNumber<int>(pValue);
    };
}

// server.dll:0x1fd790
KV3SlotVisitor_t MakeKV3MemberIntSumVisitor(int& nTotal)
{
    return [&nTotal](int, KeyValues3* pValue) {
        KeyValues3* pMember = FindKV3Member(pValue, g_KV3MemberSingle);
        nTotal += KV3_GetNumber<int>(pMember);
    };
}
