// src: host.dll:0x280390, 0x280840, 0x2808f0, 0x280b60, 0x280bf0, 0x2811b0 (KeyValues3 member lookup & typed getters, 3-DLL shared, MSVC 14.29.30037 /Ob3)
// Source 2 Tier1 KeyValues3 FindMember, GetMemberString, GetMemberBool, GetMemberFloat, GetMemberFloatArray, and GetBool.

#include "kv3_core_common.h"

extern "C" {
__declspec(dllimport) double V_atofloat64(const char* str);
}

static inline int GetIntFromValue(const KeyValues3* pSelf, int nDefault) {
    uint8_t eType = pSelf->GetType();
    if (eType == 2) {
        return pSelf->m_bValue ? 1 : 0;
    }
    if (eType == 3) {
        return (int)pSelf->m_nInt64;
    }
    if (eType == 4) {
        return (int)pSelf->m_nInt64;
    }
    if (eType == 5) {
        return (int)pSelf->m_flDouble;
    }
    if (eType == 6) {
        return (int)V_atofloat64(pSelf->GetStringRaw());
    }
    return nDefault;
}

static inline bool GetBoolFromValue(const KeyValues3* pSelf) {
    if (pSelf->GetType() != 2) {
        return GetIntFromValue(pSelf, 0) != 0;
    }
    return pSelf->m_bValue;
}

KeyValues3* KeyValues3::FindMember(const CKV3MemberName& name, int* pOutBucket) {
    return FindMemberValHelper(name, pOutBucket);
}

void KeyValues3::GetMemberString(const CKV3MemberName& name, CUtlString* pOut, const char* pszDefault) const {
    const KeyValues3* pMember = FindMemberScoped(name);
    if (pMember) {
        pMember->GetString(pOut);
    } else {
        *pOut = pszDefault;
    }
}

bool KeyValues3::GetMemberBool(const CKV3MemberName& name, bool bDefault) const {
    const KeyValues3* pMember = FindMemberScoped(name);
    if (pMember) {
        return GetBoolFromValue(pMember);
    }
    return bDefault;
}

float KeyValues3::GetMemberFloat(const CKV3MemberName& name, float flDefault) const {
    const KeyValues3* pMember = FindMemberScoped(name);
    if (pMember) {
        return pMember->GetFloat();
    }
    return flDefault;
}

bool KeyValues3::GetMemberFloatArray(const CKV3MemberName& name, int nCount, float* pOut) const {
    const KeyValues3* pMember = FindMemberScoped(name);
    if (pMember) {
        return pMember->GetFloatArray(nCount, pOut);
    }
    memset(pOut, 0, (size_t)nCount * sizeof(float));
    return false;
}

bool KeyValues3::GetBool() const {
    return GetBoolFromValue(this);
}
