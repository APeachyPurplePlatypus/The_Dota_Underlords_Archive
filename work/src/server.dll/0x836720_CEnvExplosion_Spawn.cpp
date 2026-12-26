// src: RTTI .?AVCEnvExplosion@@ slot 7; public Source SDK game/server/explode.cpp CEnvExplosion::Spawn.
#include <string.h>
#include "source2/server_env_explosion.h"
#include "source2/server_entity_effects.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);
bool EntityKeyValues_HasKey(const CEntityKeyValues* pKeyValues, uint32_t nKey);   // src: server.dll:0xb38060
void EntityKeyValues_RemoveKey(CEntityKeyValues* pKeyValues, uint32_t nKey);      // src: server.dll:0xb38390
void Server_BaseEntitySpawn(CBaseEntity* pSelf, const CEntityKeyValues* pKeyValues); // src: server.dll:0x7d94a0
void Server_SetMoveType(CBaseEntity* pSelf, int nMoveType, int nMoveCollide);     // src: server.dll:0x7d8f10

enum { EXPLOSION_TYPE_COUNT = 16 }; // guess: name
extern const char* const g_pszExplosionTypes[]; // src: server.dll:0xedf2b0; guess: name

inline void RejectBoundsKey(CBaseEntity* pEntity, CEntityKeyValues* pKeyValues, uint32_t nKey) {
    if (EntityKeyValues_HasKey(pKeyValues, nKey)) {
        const char* pszName = pEntity->m_pEntity->m_designerName ? pEntity->m_pEntity->m_designerName : "";
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName);
        EntityKeyValues_RemoveKey(pKeyValues, nKey);
    }
}

// guess: name
inline int ExplosionTypeFromName(const char* pszName) {
    if (static_cast<int>(strlen(pszName)) != 0) {
        for (int i = 0; i < EXPLOSION_TYPE_COUNT; ++i) {
            const char* pszType = g_pszExplosionTypes[i];
            if (pszName == pszType || !strcmp(pszName, pszType))
                return i;
        }
    }
    return 0;
}

// server.dll:0x836720 (384 B)
void CEnvExplosion::Spawn(CEntityKeyValues* pKeyValues) {
    RejectBoundsKey(this, pKeyValues, 0xb20e433du);
    RejectBoundsKey(this, pKeyValues, 0x158de25fu);
    Server_BaseEntitySpawn(this, pKeyValues);

    AddEffects(this, EF_NODRAW);
    Server_SetMoveType(this, 0, 0);

    m_nExplosionType = ExplosionTypeFromName(m_iszExplosionType.m_pString ? m_iszExplosionType.m_pString : "");
    m_iCustomDamageType = -1;
}
