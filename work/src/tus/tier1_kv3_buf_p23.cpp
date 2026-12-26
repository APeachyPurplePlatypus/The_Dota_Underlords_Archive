// Reconstructed Source 2 Translation Unit: tier1_kv3_buf_p23.cpp
// src: server.dll:0xb73010, 0xb63970, 0xba3880 &
//      client.dll:0xabfe30, 0xab15b0, 0xaf2930.
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include "source2/tier1_kv3_buf_p23.h"

int ConvertRemoveBentNormalData(CKV3FormatConversionContext* pCtx) {
    KeyValues3* pRoot = pCtx->m_pRoot;
    if (pRoot->GetType() == 8u) {
        for (int i = pRoot->GetArrayElementCount() - 1; i >= 0; --i) {
            KeyValues3* pElem = pRoot->GetArrayElementChecked(i);
            if (IsKV3ObjectOfClass(pElem, "BentNormalData")) {
                pRoot->ArrayRemoveElements(i, 1);
            } else {
                RemoveKV3ObjectsOfClass(pElem, "BentNormalData");
            }
        }
    }
    for (int i = pRoot->GetMemberCount() - 1; i >= 0; --i) {
        KeyValues3* pMember = pRoot->GetMemberByIndex(i);
        if (IsKV3ObjectOfClass(pMember, "BentNormalData")) {
            pRoot->RemoveMember(i);
        } else {
            RemoveKV3ObjectsOfClass(pMember, "BentNormalData");
        }
    }
    return 1;
}

bool SaveUnsupportedKV3Class(void* pErrCtx, KeyValues3* pKV, int32_t eMode, const char* pszClassName) {
    if (eMode == 2) {
        SetKV3ToEmptyTable(pKV);
        pKV->SetMemberString(CKV3MemberName(0x2b234708u, "_class"), pszClassName);
        return true;
    }
    if (eMode == 3) {
        pKV->SetToNull();
        return true;
    }
    if (eMode == 1) {
        SetKV3ToEmptyTable(pKV);
        return true;
    }
    ReportKV3SaveError(pErrCtx, "Failed to save unsupported class");
    pKV->SetToNull();
    return false;
}

void CKV3TextConfigLoader::LoadFromText(const char* pszText) {
    KeyValues3 kv(1);
    LoadKV3FromTextDefaultFormat(&kv, nullptr, pszText, g_KV3DefaultTextFormat, "");
    ApplyKV3(&kv);
}
