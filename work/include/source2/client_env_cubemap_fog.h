#pragma once
// src: RTTI (.?AVC_EnvCubemapFog@@, .?AVC_BaseEntity@@ in client.dll)
//      schema (work/schemas/client.dll.json C_EnvCubemapFog, sizeof 1288, 11 fields)
// Canonical Source 2 C_EnvCubemapFog header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class C_EnvCubemapFog;

struct CCubemapFogManager {
    uint8_t m_Opaque00[0x28];    // +0x00..+0x28 // RULE-EXCEPTION: filler-member, opaque cubemap fog manager prefix before fog vector (+0x28)
    CUtlVector<C_EnvCubemapFog*> m_Fogs; // +0x28..+0x40

    // src: inlined into C_EnvCubemapFog::PostDataUpdate (client.dll:0x2728c0) and UpdateOnRemove (0x2729f0); guess: names
    void AddFogEntity(C_EnvCubemapFog* pFog) {
        for (int i = 0; i < m_Fogs.Count(); ++i) {
            if (m_Fogs[i] == pFog) {
                return;
            }
        }
        m_Fogs.AddToTail(pFog);
    }

    void RemoveFogEntity(C_EnvCubemapFog* pFog) {
        for (int i = 0; i < m_Fogs.Count(); ++i) {
            if (m_Fogs[i] == pFog) {
                m_Fogs.FastRemove(i);
                return;
            }
        }
    }
};
static_assert(offsetof(CCubemapFogManager, m_Fogs) == 0x28, "CCubemapFogManager::m_Fogs");
static_assert(sizeof(CCubemapFogManager) == 0x40, "CCubemapFogManager size");

extern CCubemapFogManager* g_pCubemapFogManager; // src: client.dll:0x1161e58

extern void CubemapFog_EntityInstanceSpawn(CEntityInstance* pEnt, CEntityKeyValues* pKV); // src: client.dll:0xa69540
extern void CubemapFog_BaseEntityPostDataUpdate(C_BaseEntity* pEnt, DataUpdateType_t updateType); // src: client.dll:0x7c6d60
extern void CubemapFog_BaseEntityUpdateOnRemove(C_BaseEntity* pEnt);                      // src: client.dll:0x7c56c0

class C_EnvCubemapFog : public C_BaseEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    float m_flEndDistance = 0.0f;         // +0x04d8 (1240)
    float m_flStartDistance = 0.0f;       // +0x04dc (1244)
    float m_flFogFalloffExponent = 0.0f;  // +0x04e0 (1248)
    float m_flFogHeightWidth = 0.0f;      // +0x04e4 (1252)
    float m_flFogHeightStart = 0.0f;      // +0x04e8 (1256)
    float m_flFogHeightExponent = 0.0f;   // +0x04ec (1260)
    float m_flLODBias = 0.0f;             // +0x04f0 (1264)
    bool m_bActive = false;                // +0x04f4 (1268)
    bool m_bStartDisabled = false;         // +0x04f5 (1269)
    uint8_t m_nAlign4F6[2];        // +0x04f6..+0x04f8
    uint64_t m_hFogCubemapTexture = 0; // +0x04f8 (1272)
    bool m_bFirstTime = true;             // +0x0500 (1280)
    uint8_t m_nAlign501[7];        // +0x0501..+0x0508

    void OnSpawn(CEntityKeyValues* pKV); // src: client.dll:0x2727d0
    void PostDataUpdate(DataUpdateType_t updateType); // slot 8, src: client.dll:0x2728c0
    void UpdateOnRemove() override;      // slot 10, src: client.dll:0x2729f0
};
static_assert(offsetof(C_EnvCubemapFog, m_flEndDistance) == 0x4d8, "C_EnvCubemapFog::m_flEndDistance");
static_assert(offsetof(C_EnvCubemapFog, m_bActive) == 0x4f4, "C_EnvCubemapFog::m_bActive");
static_assert(offsetof(C_EnvCubemapFog, m_hFogCubemapTexture) == 0x4f8, "C_EnvCubemapFog::m_hFogCubemapTexture");
static_assert(offsetof(C_EnvCubemapFog, m_bFirstTime) == 0x500, "C_EnvCubemapFog::m_bFirstTime");
static_assert(sizeof(C_EnvCubemapFog) == 1288, "C_EnvCubemapFog size");
