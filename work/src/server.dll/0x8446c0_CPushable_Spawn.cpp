// src: RTTI (.?AVCPushable@@ in server.dll, vtable slot 7);
//      schema (work/schemas/server.dll.json via server_pushable.h & server_breakable.h);
//      public Source SDK 2013 game/server/func_break.cpp (CPushable::Spawn, SF_PUSH_BREAKABLE = 128).
// Reconstructed CPushable::Spawn (server.dll:0x8446c0, 270 B).

#include <stdint.h>

#include "source2/fieldtype.h"
#include "source2/server_entity_key_values.h"
#include "source2/server_entity_motion.h"
#include "source2/server_pushable.h"

static constexpr uint32_t SF_PUSH_BREAKABLE_BIT = 7u; // SF_PUSH_BREAKABLE (0x80)
static constexpr uint32_t KEY_HASH_MODEL = 0xc8bfbc06u;

static inline const char* GetEntityKeyValueString(const CEntityKeyValues* pKV, uint32_t nKeyHash, const char* pszDefault) {
    const CEntityKeyValues::KeyValueInfo_t& kv = GetEntityKeyValue(const_cast<CEntityKeyValues*>(pKV), nKeyHash);
    if (kv.m_nType == FIELD_CSTRING) {
        const char* pszVal = static_cast<const char*>(kv.m_pValue);
        if (pszVal && pszVal[0] != '\0') {
            return pszVal;
        }
    }
    return pszDefault;
}

// server.dll:0x8446c0 (270 B)
void CPushable::Spawn(const CEntityKeyValues* pKeyValues) {
    if (static_cast<bool>((m_spawnflags >> SF_PUSH_BREAKABLE_BIT) & 1u)) {
        BaseClass::Spawn(pKeyValues);
        return;
    }

    CBaseEntity::Spawn(pKeyValues);
    CollisionProp_SetSolid(&m_Collision, 6);
    EntitySetMoveType(this, 7, 0);

    const char* pszSafePath = GetEntityKeyValueString(pKeyValues, KEY_HASH_MODEL, "");
    const char* pszModel = pszSafePath;
    if (!pszSafePath) {
        pszSafePath = "";
    }
    SetModel(*pszSafePath ? pszModel : "");
    Server_ModelEntityApplyKeyValues(this, pKeyValues);
    CreateVPhysics();
}
