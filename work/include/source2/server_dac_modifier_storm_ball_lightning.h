#pragma once
// src: RTTI (.?AVCDAC_Modifier_Storm_Spirit_Ball_Lightning@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      str ("modifier_spiritbrother");
//      reads server_dac_modifier_lc_duel_ally.h read-only.
// Standalone Source 2 server CDAC_Modifier_Storm_Spirit_Ball_Lightning header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_jull_happyhour.h"

namespace DACStormBallLightningDetail {

void* ModifierMgrFindByName(CDAC_ModifierManager* pMgr, const char* pszName, CBaseEntity* pCaster); // src: server.dll:0x298c50
void SpiritBrotherTrigger(void* pModifier, bool bFlag);                                              // src: server.dll:0x3436e0

} // namespace DACStormBallLightningDetail

// ---- CDAC_Modifier_Storm_Spirit_Ball_Lightning (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_Storm_Spirit_Ball_Lightning : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x15f270 (slot 68)
    void OnDestroy();         // server.dll:0x15f4a0 (136 B)
};
static_assert(sizeof(CDAC_Modifier_Storm_Spirit_Ball_Lightning) == 0x840, "size");
