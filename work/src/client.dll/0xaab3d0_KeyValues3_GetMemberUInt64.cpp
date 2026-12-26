// src: client.dll:0xaab3d0 (368 B) KeyValues3::GetMemberUInt64 (imp:tier0.dll!V_atoui64; table lookup through
//      CKV3Table::FindMemberVal client.dll:0xaaa480); kv3lib KeyValues3 core, client.dll 0xaa8000-0xab0000.
//      GetUInt64 (server.dll:0xb5f770) is the scalar reader of the same core TU; the member getter inlines it.
//      One getter per file, like work/src/tus/kv3_value.cpp (GetMemberInt).
// Canonical recipe: area=tier1 (14.29.30037, --profile valve, /fp:fast).

#include "../../include/source2/tier1/kv3.h"

uint64_t KeyValues3::GetUInt64(uint64_t nDefault) const {
    uint8_t eType = GetType();
    if (eType == 2) {
        return m_bValue;
    }
    if (eType == 3) {
        return (uint64_t)m_nInt64;
    }
    if (eType == 4) {
        return m_nValue;
    }
    if (eType == 5) {
        return (uint64_t)m_flDouble;
    }
    if (eType == 6) {
        return V_atoui64(GetStringRaw());
    }
    return nDefault;
}

uint64_t KeyValues3::GetMemberUInt64(const CKV3MemberName& name, uint64_t nDefault) const {
    const KeyValues3* pMember = FindMemberScoped(name);
    if (!pMember) {
        return nDefault;
    }
    return pMember->GetUInt64(0);
}
