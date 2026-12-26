// src: client.dll:0xaaaed0 (321 B) KeyValues3::GetMemberInt64 (imp:tier0.dll!V_atoi64; table lookup through
//      CKV3Table::FindMemberVal client.dll:0xaaa480); kv3lib KeyValues3 core, client.dll 0xaa8000-0xab0000.
//      GetInt64 is the scalar reader of the same core TU (SDK KeyValues3::GetInt64); the member getter inlines it.
//      One getter per file, like work/src/tus/kv3_value.cpp (GetMemberInt): with two getters in one TU the
//      FindMemberScoped lookup stays out of line.
// Canonical recipe: area=tier1 (14.29.30037, --profile valve, /fp:fast).

#include "../../include/source2/tier1/kv3.h"

int64_t KeyValues3::GetInt64(int64_t nDefault) const {
    uint8_t eType = GetType();
    if (eType == 2) {
        return m_bValue;
    }
    if (eType == 3) {
        return m_nInt64;
    }
    if (eType == 4) {
        return (int64_t)m_nValue;
    }
    if (eType == 5) {
        return (int64_t)m_flDouble;
    }
    if (eType == 6) {
        return V_atoi64(GetStringRaw());
    }
    return nDefault;
}

int64_t KeyValues3::GetMemberInt64(const CKV3MemberName& name, int64_t nDefault) const {
    const KeyValues3* pMember = FindMemberScoped(name);
    if (!pMember) {
        return nDefault;
    }
    return pMember->GetInt64(0);
}

