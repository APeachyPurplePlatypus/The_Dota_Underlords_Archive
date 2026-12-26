// src: str "scripts/%s", "read weapon file '%s'\n"; RTTI .?AVGameFileWeaponInfo_t@@ (server.dll:0xef9c20,
//      client.dll:0xe5fd00); public Source SDK game/shared/weapon_parse.cpp (FileWeaponInfo_t, ReadWeaponDataFromFile).
// Authentic /GL LTCG unity group matching:
//   - server.dll:0x7931d0 & client.dll:0x7a0500 (586 B, 3 chunks each = 6 .pdata rows): CWeaponScriptParser::LoadWeaponInfo
//   - server.dll:0x799930 & client.dll:0x7a1c70 (354 B, 1 chunk each = 2 .pdata rows): CUtlRBTree::Insert(node, 0)
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/GL /Ob3 /fp:fast /d2OptimizeMagicStatics-`).

#include "include/weapon_parse_rbtree.h"

// src: server.dll:0x7931d0, client.dll:0x7a0500 (586 B, 3 chunks each)
GameFileWeaponInfo_t* CWeaponScriptParser::LoadWeaponInfo(const char* pszWeaponName, void* pKeyValuesSystem) {
    GameFileWeaponInfo_t* pExisting = m_Lookup.FindCachedWeaponInfo();
    if (pExisting && reinterpret_cast<const uint8_t*>(pExisting)[0x7c] != 0) {
        return pExisting;
    }
    CFmtStr fmtPath("scripts/%s", pszWeaponName);
    if (LoggingSystem_IsChannelEnabled(LOG_WEAPONS, static_cast<LoggingSeverity_t>(0))) {
        LoggingSystem_Log(LOG_WEAPONS, static_cast<LoggingSeverity_t>(0),
                          "read weapon file '%s'\n", fmtPath.Access());
    }
    CWeaponKeyValues kv(pszWeaponName);
    if (!ReadWeaponDataFromFileForSlot(&kv, fmtPath.Access(), pKeyValuesSystem)) {
        return nullptr;
    }
    GameFileWeaponInfo_t* pInfo = new GameFileWeaponInfo_t();
    pInfo->Parse(&kv, pszWeaponName);
    m_WeaponInfos.Insert(pInfo->m_strClassName.Get(), pInfo);
    return pInfo;
}
