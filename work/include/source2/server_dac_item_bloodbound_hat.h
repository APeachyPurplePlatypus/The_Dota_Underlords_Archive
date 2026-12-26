#pragma once
// src: RTTI (.?AVCDAC_Item_BloodboundHat@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Item_BloodboundHat 0x5c0 [0 fields], base CDAC_Item 0x578);
//      str ("health_bonus", "synergy_priority", "keyword_to_add");
//      reads dac_ability_item_dtors.h, dac_item_dtors.h, and server_entities.h read-only.
// Standalone Source 2 server CDAC_Item_BloodboundHat ops header (zero ODR with dac_ability_item_dtors.h).

#include <stddef.h>
#include <stdint.h>

#include "dac_ability_item_dtors.h"

class KeyValues;

struct CBloodboundUtlString {
    char* m_pString;
};
static_assert(sizeof(CBloodboundUtlString) == 0x08, "CBloodboundUtlString size");

const CBloodboundUtlString& Server_GetEmptyUtlString();                          // src: server.dll:0xbdd280
void Server_UtlStringSet(CBloodboundUtlString* pDst, const char* pszSrc);        // src: server.dll:0xbddc80
void Server_UtlStringPurge(CBloodboundUtlString* pStr);                          // src: server.dll:0xbdd1b0
void Server_BloodboundKVSetInt(KeyValues* pKV, const char* pszKey, int32_t nVal); // src: server.dll:0xbe8010
void Server_BloodboundKVSetString(KeyValues* pKV, const char* pszKey, const char* pszVal); // src: server.dll:0xbe8220

// ---- CDAC_Item_BloodboundHatOps (derives frozen CDAC_Item_BloodboundHat sizeof 0x5c0 read-only) ----
class CDAC_Item_BloodboundHatOps : public CDAC_Item_BloodboundHat {
public:
    void PopulateIntrinsicModifierKV(KeyValues* pKV); // server.dll:0x236b40 (327 B)
};
static_assert(sizeof(CDAC_Item_BloodboundHatOps) == 0x5c0, "CDAC_Item_BloodboundHatOps size");
