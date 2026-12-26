// src: host.dll:0x283430, 0x283650, 0x283e00, 0x284200, 0x2842d0, 0x284600, 0x284840, 0x284970, 0x284b70, 0x284d40, 0x284da0, 0x285630, 0x285730 (KeyValues3 high-level mutators & table-member setters, 3-DLL shared, MSVC 14.29.30037 /Ob3)
// Source 2 Tier1 KeyValues3 move, string-parse, array/table reset, member removal, and table-member setters.

#include "kv3_core_common.h"

extern "C" {
__declspec(dllimport) int64_t V_atoi64(const char* str);
__declspec(dllimport) uint64_t V_atoui64(const char* str);
__declspec(dllimport) double V_atofloat64(const char* str);
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
__declspec(dllimport) int V_atoi(const char* str);
}

void KeyValues3::MoveFrom(KeyValues3* pSrc) {
    if (pSrc->GetContext() != GetContext()) {
        CopyFrom(pSrc);
        pSrc->SetTypeEx(1);
        return;
    }
    uint8_t eType = (uint8_t)pSrc->m_nTypeEx;
    if (eType == 9) {
        SetTypeEx(1);
        m_nTypeEx = 9;
        m_nValue = pSrc->m_nValue;
        pSrc->m_nValue = 0;
        pSrc->m_nTypeEx = 1;
        return;
    }
    if (eType == 8) {
        SetTypeEx(1);
        m_nTypeEx = 8;
        m_nValue = pSrc->m_nValue;
        pSrc->m_nValue = 0;
        pSrc->SetTypeEx(1);
    } else if (eType == 7) {
        SetTypeEx(1);
        m_nTypeEx = 7;
        m_nValue = pSrc->m_nValue;
        pSrc->m_nValue = 0;
        pSrc->SetTypeEx(1);
    } else if (eType == 0x37) {
        SetToNull();
        m_nTypeEx = 0x37;
        m_nValue = pSrc->m_nValue;
        pSrc->m_nValue = 0;
        pSrc->SetToNull();
    } else {
        CopyFrom(pSrc);
        pSrc->SetToNull();
    }
}

void KeyValues3::ParseFromString(const char* pszVal) {
    const char* psz = pszVal ? pszVal : "";
    uint8_t eType = GetType();
    if (eType == 1) {
        return;
    }
    if (eType == 8) {
        CUtlStringList vecStrings(psz, " ");
        int nCount = vecStrings.Count();
        SetArrayLengthInline(nCount, 1);
        for (int i = 0; i < nCount; ++i) {
            char** ppStrings = vecStrings.m_pMemory;
            GetArrayElement(i)->ParseFromString(ppStrings[i]);
        }
        return;
    }
    if (eType == 3) {
        int64_t nVal = V_atoi64(psz);
        SetTypeEx(3);
        m_nValue = (uint64_t)nVal;
        return;
    }
    if (eType == 4) {
        SetInt64((int64_t)V_atoui64(psz));
        return;
    }
    if (eType == 5) {
        SetDouble(V_atofloat64(psz));
        return;
    }
    if (eType == 6) {
        SetString(psz);
        return;
    }
    if (eType == 7) {
        SetBinaryBlob(psz, (int)strlen(psz) + 1);
        return;
    }
    if (eType == 2) {
        if (V_stricmp_fast(psz, "true") == 0) {
            SetBool(true);
        } else if (V_stricmp_fast(psz, "false") == 0) {
            SetBool(false);
        } else {
            SetBool(V_atoi(psz) != 0);
        }
    }
}

bool KeyValues3::RemoveMember(const CKV3MemberName& name) {
    if (GetType() != 9) {
        return false;
    }
    CKV3Table* pTable = (CKV3Table*)m_nValue;
    int nBucket = -1;
    CKV3MemberName key;
    key.m_nHash = name.m_nHash;
    key.m_pszName = name.m_pszName;
    int nIdx = pTable->FindMember(key, &nBucket);
    if (nIdx == -1) {
        return false;
    }
    pTable->RemoveMemberAt(this, nIdx);
    return true;
}

void KeyValues3::SetArrayLength(int nNewLen, uint8_t eDefaultTypeEx) {
    SetArrayLengthInline(nNewLen, eDefaultTypeEx);
}

KeyValues3* KeyValues3::SetMemberBool(const CKV3MemberName& name, bool bVal) {
    uint32_t nHash = name.m_nHash;
    const char* pszName = name.m_pszName;
    if (GetType() != 9) {
        SetTypeEx(9);
    }
    CKV3Table* pTable = GetTable();
    int nBucket = -1;
    CKV3MemberName key = { nHash, pszName };
    int nIdx = pTable->FindMember(key, &nBucket);
    KeyValues3* pMember = GetTable()->GetMember(nIdx != -1 ? nIdx : AddMemberWithKey(pTable, key, nHash, pszName));
    pMember->SetTypeEx(2);
    pMember->m_bValue = bVal;
    return pMember;
}

KeyValues3* KeyValues3::SetMemberFloat(const CKV3MemberName& name, float flVal) {
    uint32_t nHash = name.m_nHash;
    const char* pszName = name.m_pszName;
    if (GetType() != 9) {
        SetTypeEx(9);
    }
    CKV3Table* pTable = GetTable();
    int nBucket = -1;
    CKV3MemberName key = { nHash, pszName };
    int nIdx = pTable->FindMember(key, &nBucket);
    KeyValues3* pMember = GetTable()->GetMember(nIdx != -1 ? nIdx : AddMemberWithKey(pTable, key, nHash, pszName));
    pMember->SetTypeEx(5);
    pMember->m_flDouble = (double)flVal;
    return pMember;
}

KeyValues3* KeyValues3::SetMemberInt(const CKV3MemberName& name, int nVal) {
    uint32_t nHash = name.m_nHash;
    const char* pszName = name.m_pszName;
    if (GetType() != 9) {
        SetTypeEx(9);
    }
    CKV3Table* pTable = GetTable();
    int nBucket = -1;
    CKV3MemberName key = { nHash, pszName };
    int nIdx = pTable->FindMember(key, &nBucket);
    KeyValues3* pMember = GetTable()->GetMember(nIdx != -1 ? nIdx : AddMemberWithKey(pTable, key, nHash, pszName));
    pMember->SetTypeEx(3);
    pMember->m_nInt64 = nVal;
    return pMember;
}

KeyValues3* KeyValues3::SetMemberString(const CKV3MemberName& name, const char* pszVal) {
    uint32_t nHash = name.m_nHash;
    const char* pszName = name.m_pszName;
    if (GetType() != 9) {
        SetTypeEx(9);
    }
    CKV3Table* pTable = GetTable();
    int nBucket = -1;
    CKV3MemberName key = { nHash, pszName };
    int nIdx = pTable->FindMember(key, &nBucket);
    KeyValues3* pMember = GetTable()->GetMember(nIdx != -1 ? nIdx : AddMemberWithKey(pTable, key, nHash, pszName));
    pMember->SetString(pszVal);
    return pMember;
}

KeyValues3* KeyValues3::SetMemberNull(const CKV3MemberName& name) {
    uint32_t nHash = name.m_nHash;
    const char* pszName = name.m_pszName;
    if (GetType() != 9) {
        SetTypeEx(9);
    }
    CKV3Table* pTable = GetTable();
    int nBucket = -1;
    CKV3MemberName key = { nHash, pszName };
    int nIdx = pTable->FindMember(key, &nBucket);
    KeyValues3* pMember = GetTable()->GetMember(nIdx != -1 ? nIdx : AddMemberWithKey(pTable, key, nHash, pszName));
    pMember->SetTypeEx(1);
    return pMember;
}

void KeyValues3::SetToEmptyArray() {
    SetTypeEx(8);
    ConvertToMutableArray();
    SetArrayLengthImpl((CKV3Array*)m_nValue, 0, 1);
}

void KeyValues3::SetToEmptyTable() {
    SetTypeEx(9);
    ((CKV3Table*)m_nValue)->ClearAndReserve(this, 0);
}

void KeyValues3::SetIntFromString(const char* pszVal) {
    if (!pszVal || !pszVal[0]) {
        SetTypeEx(3);
        m_nValue = 0;
        return;
    }
    if (pszVal[0] == '-') {
        int64_t nVal = V_atoi64(pszVal);
        SetTypeEx(3);
        m_nValue = (uint64_t)nVal;
        return;
    }
    if (pszVal[0] == '+') {
        ++pszVal;
        if (!pszVal[0]) {
            SetInt(0);
            return;
        }
    }
    uint64_t nVal = V_atoui64(pszVal);
    if (nVal > 0x7FFFFFFFFFFFFFFFULL) {
        SetUInt64(nVal);
    } else {
        SetInt64((int64_t)nVal);
    }
}

void KeyValues3::SetStringFlag(const char* pszVal) {
    SetString(pszVal);
    uint16_t nFlags = (uint16_t)m_nFlags;
    m_nFlags = (uint16_t)(nFlags | 1);
}
