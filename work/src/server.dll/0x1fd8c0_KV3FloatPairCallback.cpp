// src: guess - std::function callback visiting KeyValues3* entries and accumulating
//      a pair of float member values via KeyValues3::FindMember and KV3_GetNumber<float>.
//      Sibling of 0x1fd450_KV3IntCallbacks.cpp (same std::function<void(int, KeyValues3*)> signature).
#include <functional>

#include "source2/kv3_transfer_load.h"

typedef std::function<void(int, KeyValues3*)> KV3SlotVisitor_t;

extern CKV3MemberName g_KV3MemberFloatFirst;
extern CKV3MemberName g_KV3MemberFloatSecond;

static inline KeyValues3* FindKV3Member(KeyValues3* pValue, CKV3MemberName name)
{
    int nBucket = -1;
    return pValue->FindMember(name, &nBucket);
}

// server.dll:0x1fd8c0
KV3SlotVisitor_t MakeKV3MemberFloatPairSumVisitor(float& flFirst, float& flSecond)
{
    return [&flFirst, &flSecond](int, KeyValues3* pValue) {
        KeyValues3* pFirst = FindKV3Member(pValue, g_KV3MemberFloatFirst);
        KeyValues3* pSecond = FindKV3Member(pValue, g_KV3MemberFloatSecond);
        flFirst += KV3_GetNumber<float>(pFirst);
        flSecond += KV3_GetNumber<float>(pSecond);
    };
}
