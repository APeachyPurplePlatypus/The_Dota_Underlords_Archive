#pragma once
// src: schema (work/schemas/server.dll.json: CDAC_Underlord_Thinker 0x448, base CBaseEntity 0x440);
//      RTTI (.?AVCDAC_Underlord_Thinker@@ in server.dll);
//      reads server_entities.h read-only (shared header is frozen).
#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/server_entities.h"

class CEntityKeyValues;

// ---- CDAC_Underlord_Thinker (schema: sizeof 0x448, base CBaseEntity) ----
class CDAC_Underlord_Thinker : public CBaseEntity {
public:
    void FUN_0039de40(CEntityKeyValues* pKV); // server.dll:0x39de40 (337 B, chained, PostSpawn override)

    void* m_pModifierManager; // +0x440
};
static_assert(sizeof(CDAC_Underlord_Thinker) == 0x448, "CDAC_Underlord_Thinker size");

extern CUtlVector<CDAC_Underlord_Thinker*> g_vecUnderlordThinkers; // src: server.dll:0x1276b38

