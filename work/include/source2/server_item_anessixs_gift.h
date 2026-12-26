#pragma once
// src: RTTI (.?AVCDAC_Item_AnessixsGift@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Item_AnessixsGift 0x590 [0 fields], base CDAC_Ability 0x538; its members +0x538..+0x578
//      are those of CDAC_Item: constructor in server.dll:0x354890);
//      reads server_abilities.h & server_entities.h read-only.
// Standalone Source 2 server CDAC_Item_AnessixsGift game header.

#include <stddef.h>
#include <stdint.h>

#include "server_abilities.h"
#include "dac_item_dtors.h"
#include "tier1/utlstring.h"

struct CAnessixModifierKV;

void Server_AnessixKVSetString(CAnessixModifierKV* pKV, const char* pszKey, const char* pszVal);   // src: server.dll:0xbe8220

// ---- CDAC_Item_AnessixsGift (schema server.dll.json: sizeof 0x590, base CDAC_Ability 0x538) ----
class CDAC_Item_AnessixsGift : public CDAC_Item {
public:
    void AppendKeywordKV(CAnessixModifierKV* pKV); // server.dll:0x34df00 (181 B)

    CUtlVector<CUtlString> m_vecKeywords; // +0x578 src: item key "keyword_to_add"
};
static_assert(offsetof(CDAC_Item_AnessixsGift, m_vecKeywords) == 0x578, "AnessixsGift::m_vecKeywords");
static_assert(sizeof(CDAC_Item_AnessixsGift) == 0x590, "CDAC_Item_AnessixsGift size");
