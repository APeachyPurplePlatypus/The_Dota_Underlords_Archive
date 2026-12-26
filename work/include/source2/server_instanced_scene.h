#pragma once
// src: RTTI (.?AVCInstancedSceneEntity@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CInstancedSceneEntity 0x9f8 [6 fields], base CSceneEntity 0x8e0);
//      reads server_entities.h read-only.
// Standalone Source 2 server CInstancedSceneEntity header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

extern void* g_pInstancedSceneEntitySystem; // src: server.dll:0x12538a0

CBaseEntity* Server_SceneEntityFindNamedEntity(CSceneEntity* pSelf, const char* pszName, CBaseEntity* pSearch, bool bAllowWildcard, bool bForceFind); // src: server.dll:0x941eb0
void Server_InstancedSceneRemoveEntity(void* pEntitySystem, CBaseEntity* pEntity);                         // src: server.dll:0xb2b7e0

// ---- CInstancedSceneEntity (schema server.dll.json: sizeof 0x9f8, 6 fields, base CSceneEntity 0x8e0) ----
class CInstancedSceneEntity : public CSceneEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    void OnLoaded() override; // slot 210, server.dll:0x945d90
    // public Source SDK sceneentity.cpp
    void OnRestore() override;                             // slot 17, server.dll:0x945c40 (146 B)
    void DoThink(float frametime) override;                // slot 212, server.dll:0x9458a0
    void StartPlayback() override;                         // slot 218, server.dll:0x945870
    float GetPostSpeakDelay() override;                    // slot 253, server.dll:0x944980
    CBaseFlex* FindNamedActor(const char* name) override;  // slot 254, server.dll:0x945a80

    // src: RTTI - primary vtable at server.dll:0xf80638, after CSceneEntity slots 0..260.
    // src: guess - delay accessors named for the schema fields they load or store.
    virtual CBaseEntity* FindNamedEntitySimple(const char* pszName); // server.dll:0x945b60 (216 B)
    virtual void SetPostSpeakDelay(float delay); // slot 262, server.dll:0x944990
    virtual float GetPreDelay();                 // slot 263, server.dll:0x9449a0
    virtual void SetPreDelay(float delay);       // slot 264, server.dll:0x9449b0

    float EstimateLength() override;                         // slot 252, server.dll:0x945ce0 (161 B)

    CBaseHandle m_hOwner;            // +0x8e0
    bool m_bHadOwner;                // +0x8e4
    float m_flPostSpeakDelay;        // +0x8e8
    float m_flPreDelay;              // +0x8ec
    char m_szInstanceFilename[260];  // +0x8f0
    bool m_bIsBackground;            // +0x9f4
};
static_assert(offsetof(CInstancedSceneEntity, m_hOwner) == 0x8e0, "CInstancedSceneEntity::m_hOwner");
static_assert(offsetof(CInstancedSceneEntity, m_bHadOwner) == 0x8e4, "CInstancedSceneEntity::m_bHadOwner");
static_assert(offsetof(CInstancedSceneEntity, m_flPreDelay) == 0x8ec, "CInstancedSceneEntity::m_flPreDelay");
static_assert(offsetof(CInstancedSceneEntity, m_szInstanceFilename) == 0x8f0, "CInstancedSceneEntity::m_szInstanceFilename");
static_assert(offsetof(CInstancedSceneEntity, m_bIsBackground) == 0x9f4, "CInstancedSceneEntity::m_bIsBackground");
static_assert(sizeof(CInstancedSceneEntity) == 0x9f8, "CInstancedSceneEntity size");
