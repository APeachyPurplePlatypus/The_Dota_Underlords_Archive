// src: RTTI (.?AVCDecal@@ in server.dll);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n", "Can't find decal %s\n");
//      public Source SDK 2013 game/server/world.cpp (CDecal::Spawn).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_engine_entity_ops.h"
#include "source2/server_entity_key_values.h"
#include "source2/interfaces/ivengineserver2.h"
#include "source2/game_entity_of_handle.h"

static const uint32_t KEY_MINS = 0xb20e433du;    // MurmurHash2Lower("mins")
static const uint32_t KEY_MAXS = 0x158de25fu;    // MurmurHash2Lower("maxs")
static const uint32_t KEY_TEXTURE = 0x60af6688u; // MurmurHash2Lower("texture")
static const uint32_t SF_DECAL_NOTINDEATHMATCH = 0x800u; // public Source SDK 2013 world.cpp
static const int16_t FIELD_TYPE_CSTRING = 0x1e;          // FIELD_CSTRING (30)

// src: public Source SDK baseentity.h (CBaseEntity::HasSpawnFlags)
inline bool HasSpawnFlags(const CBaseEntity* pEntity, uint32_t nFlags) {
    return (pEntity->m_spawnflags & nFlags) != 0;
}

// server.dll:0x794a00 (422 B)
void CDecalOps::Spawn(CEntityKeyValues* pKV) {
    if (Server_EntityKVHasKey(pKV, KEY_MINS)) {
        const char* pszClass = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszClass);
        Server_EntityKVRemoveKey(pKV, KEY_MINS);
    }
    if (Server_EntityKVHasKey(pKV, KEY_MAXS)) {
        const char* pszClass = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszClass);
        Server_EntityKVRemoveKey(pKV, KEY_MAXS);
    }
    Server_BaseEntitySpawnKV(this, pKV);

    if (Server_EntityKVHasKey(pKV, KEY_TEXTURE)) {
        const CEntityKeyValues::KeyValueInfo_t& kv = GetEntityKeyValue(pKV, KEY_TEXTURE);
        const char* pszTexture = (kv.m_nType == FIELD_TYPE_CSTRING) ? static_cast<const char*>(kv.m_pValue) : nullptr;
        m_nTexture = engine->GetDecalIndexForName(pszTexture);
        if (m_nTexture < 0) {
            Warning("Can't find decal %s\n", pszTexture);
        }
    }

    if (m_nTexture < 0 || (gpGlobals->m_nMaxClients > 1 && HasSpawnFlags(this, SF_DECAL_NOTINDEATHMATCH))) {
        Server_RemoveEntity(g_pGameEntitySystem, this);
    }
}
