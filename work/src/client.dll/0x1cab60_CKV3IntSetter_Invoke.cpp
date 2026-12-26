// src: guess - std::_Func_impl / virtual functor extracting int via KV3_GetNumber<int> (client.dll:0x1cab60, 139 B);
//      calls KeyValues3::GetString (0xaac060) and imp:tier0.dll!V_atofloat64.

#include "source2/kv3_transfer_load.h"

// src: guess - virtual functor storing a KeyValues3 scalar as int32 into captured pointer
class CKV3IntSetter {
public:
    virtual void Invoke(const KeyValues3* const& pValue);
    int32_t* m_pOut; // +0x08
};
static_assert(offsetof(CKV3IntSetter, m_pOut) == 0x08, "CKV3IntSetter::m_pOut");

void CKV3IntSetter::Invoke(const KeyValues3* const& pValue) {
    *m_pOut = KV3_GetNumber<int32_t>(pValue);
}
