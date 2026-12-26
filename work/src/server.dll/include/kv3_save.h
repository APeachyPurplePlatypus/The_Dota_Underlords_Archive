#pragma once
// KV3 save-side helpers shared by the DAC game-mode / player-component SaveToKV3 serializers
// (server.dll 0x0b5af0..0x0c66c0, 0x1a3e70, 0x20f970..0x2a25e0).
// src: str "Double-save to Member '%s'" (server.dll .rdata 0xc9cfe8)
// The archive layout is DACMLBot::CKV3BotArchive (work/include/source2/server_dac_ml_bot.h): m_pRootKV at +0x60.
#include "source2/server_dac_ml_bot.h"

// src: server.dll:0xb63b30 (archive error report, printf-style: pArchive, format, one %s argument)
void FUN_b63b30(DACMLBot::CKV3BotArchive* pArchive, const char* pszFmt, const char* pszMember);
// src: server.dll:0xb62b20 = ?SetMemberNull@KeyValues3@@QEAAPEAU1@AEBUCKV3MemberName@@@Z (host.dll KV3 core)
KeyValues3* FUN_b62b20(KeyValues3* pTable, const CKV3MemberName& name);

// src: server.dll:0xb621b0 = ?SetArrayLength@KeyValues3@@QEAAXHE@Z (nElements, element sub-type)
void FUN_b621b0(KeyValues3* pArray, int nElements, uint8_t nSubType);

// Find-or-create one member of the archive root table; a second save of the same member is an error.
inline KeyValues3* KV3Save_NewMember(DACMLBot::CKV3BotArchive* pArchive, uint32_t nHash, const char* pszName) {
    int32_t nBucket = -1;
    KeyValues3* pMember = pArchive->m_pRootKV->FindMember(CKV3MemberName(nHash, pszName), &nBucket);
    if (pMember) {
        FUN_b63b30(pArchive, "Double-save to Member '%s'", pszName);
        return pMember;
    }
    return FUN_b62b20(pArchive->m_pRootKV, CKV3MemberName(nHash, pszName));
}

// Value setters: force the member to the value's type, then store (typeEx 2 = bool, 3 = int64).
inline void KV3Save_SetBool(KeyValues3* pKV, bool bVal) {
    if (pKV->m_nTypeEx != 2) {
        pKV->ChangeType(2);
    }
    pKV->m_bValue = bVal;
}
inline void KV3Save_SetInt64(KeyValues3* pKV, int64_t nVal) {
    if (pKV->m_nTypeEx != 3) {
        pKV->ChangeType(3);
    }
    pKV->m_nInt64 = nVal;
}
inline void KV3Save_SetUInt64(KeyValues3* pKV, uint64_t nVal) {
    if (pKV->m_nTypeEx != 3) {
        pKV->ChangeType(3);
    }
    pKV->m_nValue = nVal;
}
