// src: host.dll:0x280cb0 (KeyValues3::GetMemberInt; imp:tier0.dll!V_atofloat64; 3-DLL shared across host.dll, server.dll, client.dll)
// Reconstructed Source 2 Translation Unit: kv3lib/kv3_value.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/kv3.h"

static inline int GetIntFromValue(const KeyValues3* pVal, int nDefault) {
    uint8_t eType = pVal->GetType();
    if (eType == 2) {
        return (int)pVal->m_bValue;
    }
    if (eType == 3) {
        return (int)pVal->m_nInt64;
    }
    if (eType == 4) {
        return (int)pVal->m_nValue;
    }
    if (eType == 5) {
        return (int)pVal->m_flDouble;
    }
    if (eType == 6) {
        return (int)V_atofloat64(pVal->GetStringRaw());
    }
    return nDefault;
}

int KeyValues3::GetMemberInt(const CKV3MemberName& name, int nDefault) const { // src: host.dll:0x280cb0 (332B x3)
    const KeyValues3* pMember = FindMemberScoped(name);
    if (!pMember) {
        return nDefault;
    }
    return GetIntFromValue(pMember, 0);
}
