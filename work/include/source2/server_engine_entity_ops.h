#pragma once
// src: RTTI (CBasePlayer, CScriptTriggerOnce, CScriptTriggerMultiple, CTriggerMultiple,
//            CInfoDynamicShadowHint, CPostProcessingVolume, CSkyboxReference,
//            CEntityClientsideModelModifier, CDecal, CTalentFactoryDictionary, CEconWearable,
//            CEnvDOFController in server.dll);
//      schema (work/schemas/server.dll.json: CTriggerMultiple 0x808, CScriptTriggerOnce 0x818,
//              CScriptTriggerMultiple 0x818, CSkyboxReference 0x448, CDecal 0x450);
//      str ("player_activate", "userid", "replace_animations", "portrait_activity",
//           "Warning! Can't specify mins/maxs for point entities! (%s)\n");
//      imp (tier0.dll!Warning);
//      reads server_entities.h, server_trigger.h, server_postprocessing.h,
//            client_entity_clientside_model_modifier.h, modifier_factory_dictionary.h,
//            server_econ_wearable.h read-only.
// Standalone Source 2 server engine & entity operations header.

#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "server_trigger.h"
#include "server_postprocessing.h"
#include "client_entity_clientside_model_modifier.h"
#include "modifier_factory_dictionary.h"

extern "C" {
__declspec(dllimport) void Warning(const char* pszFmt, ...); // src: imp:tier0.dll!Warning
}

// ---- Shared server engine & entity helpers ----
void Server_AngleVectors(const QAngle& angles, Vector* pForward, Vector* pRight, Vector* pUp); // src: server.dll:0xb88db0
void Server_CollisionSetSolidBounds(CCollisionProperty* pProp, CEntityKeyValues* pKV, int32_t nSolidType, const Vector& mins, const Vector& maxs); // src: server.dll:0x804110
void Server_BaseTriggerInitTrigger(CBaseTrigger* pTrigger, CEntityKeyValues* pKV);             // src: server.dll:0x96f220
void Server_BaseTriggerPostInit(CBaseTrigger* pTrigger, CEntityKeyValues* pKV);                // src: server.dll:0x96f7c0
void Server_TriggerMultiTouch(CBaseEntity* pSelf, CBaseEntity* pOther);                        // src: server.dll:0x973fe0
uint8_t Server_BaseTriggerPassesFilters(CBaseTrigger* pTrigger, CBaseEntity* pOther);          // src: server.dll:0x96fd50
void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode);                                  // src: server.dll:0x0b49a0
CBasePlayer* Server_PlayerByUserId(int32_t nUserId);                                           // src: server.dll:0x988f30
int Server_Strcmp(const char* a, const char* b);                                               // src: server.dll:0xc1ecb0
void Server_DecalStaticInit(CBaseEntity* pDecal);                                              // src: server.dll:0x795340
void Server_DecalThinkStub();                                                                  // src: server.dll:0x095180
bool Server_EntityKVHasKey(CEntityKeyValues* pKV, uint32_t nKeyHash);                          // src: server.dll:0xb38060
void Server_EntityKVRemoveKey(CEntityKeyValues* pKV, uint32_t nKeyHash);                       // src: server.dll:0xb38390
void Server_BaseEntitySpawnKV(CBaseEntity* pEnt, CEntityKeyValues* pKV);                       // src: server.dll:0x7d94a0
void Server_BaseEntitySetThinkSimple(CBaseEntity* pEnt, void* pfnThink, const char* pszCtx);   // src: server.dll:0x7d8f10

struct CFactorySymResult {
    uint16_t m_Id;
    CFactorySymResult() : m_Id(0xFFFFu) {}
};

class CFactorySymbolTableLookup : public CUtlFactorySymbolTable {
public:
    CFactorySymResult Find(const char* pszName); // src: server.dll:0xbe9410
};

class ITalentFactory {
public:
    virtual void* Create() = 0; // slot 0 (+0x00)
};

extern CEntityHandle g_hSkyboxReference; // src: server.dll:0x11fa548

// ---- 1. CBasePlayerOps (base CBasePlayer in server_entities.h) ----
class CBasePlayerOps : public CBasePlayer {
public:
    float CalcRoll(const QAngle& angles, const Vector& velocity, float rollangle, float rollspeed); // server.dll:0x7ee070 (168 B)
};

// ---- 2. CTriggerMultipleOps (schema server.dll.json: sizeof 0x808, 1 field, base CBaseTrigger) ----
class CTriggerMultipleOps : public CBaseTrigger {
public:
    void Spawn(CEntityKeyValues* pKV);              // server.dll:0x973f70 (97 B)
    bool PassesTriggerFilters(CBaseEntity* pOther); // server.dll:0x974280 (19 B)

    CEntityIOOutput m_OnTrigger; // +0x7e0..+0x808
};
static_assert(offsetof(CTriggerMultipleOps, m_OnTrigger) == 0x7e0, "CTriggerMultipleOps::m_OnTrigger");
static_assert(sizeof(CTriggerMultipleOps) == 0x808, "CTriggerMultipleOps size");

// ---- 3. CScriptTriggerOnceOps (schema server.dll.json: sizeof 0x818, 1 field, base CTriggerMultiple) ----
class CScriptTriggerOnceOps : public CTriggerMultipleOps {
public:
    void Spawn(CEntityKeyValues* pKV); // server.dll:0x9745f0 (179 B)

    Vector m_vExtent; // +0x808
};
static_assert(offsetof(CScriptTriggerOnceOps, m_vExtent) == 0x808, "CScriptTriggerOnceOps::m_vExtent");
static_assert(sizeof(CScriptTriggerOnceOps) == 0x818, "CScriptTriggerOnceOps size");

// ---- 4. CScriptTriggerMultipleOps (schema server.dll.json: sizeof 0x818, 1 field, base CTriggerMultiple) ----
class CScriptTriggerMultipleOps : public CTriggerMultipleOps {
public:
    void Spawn(CEntityKeyValues* pKV); // server.dll:0x973e20 (191 B)

    Vector m_vExtent; // +0x808
};
static_assert(offsetof(CScriptTriggerMultipleOps, m_vExtent) == 0x808, "CScriptTriggerMultipleOps::m_vExtent");
static_assert(sizeof(CScriptTriggerMultipleOps) == 0x818, "CScriptTriggerMultipleOps size");

// ---- 5. CPointEntitySpawnOps (base CBaseEntity in server_entities.h) ----
class CPointEntitySpawnOps : public CBaseEntity {
public:
    void SpawnPointNoBounds(CEntityKeyValues* pKV); // server.dll:0x81cd10 (189 B)
};

// ---- 6. CInfoDynamicShadowHintOps (base CInfoDynamicShadowHint in server_entities.h) ----
class CInfoDynamicShadowHintOps : public CInfoDynamicShadowHint {
public:
    bool IsInRange(const Vector& vPos); // server.dll:0x0aa880 (128 B)
};

// ---- 7. CPostProcessingVolumeOps (base CPostProcessingVolume in server_postprocessing.h) ----
class CPostProcessingVolumeOps : public CPostProcessingVolume {
public:
    void FireGameEvent(IGameEvent* pEvent) override; // server.dll:0x3d4190 (112 B)
};

// ---- 8. CSkyboxReferenceOps (schema server.dll.json: sizeof 0x448, 2 fields, base CBaseEntity) ----
class CSkyboxReferenceOps : public CBaseEntity {
public:
    void Spawn(); // server.dll:0x94b590 (98 B)

    uint32_t m_worldGroupId;  // +0x440
    CBaseHandle m_hSkyCamera; // +0x444
};
static_assert(offsetof(CSkyboxReferenceOps, m_worldGroupId) == 0x440, "CSkyboxReferenceOps::m_worldGroupId");
static_assert(sizeof(CSkyboxReferenceOps) == 0x448, "CSkyboxReferenceOps size");

// ---- 9. CEntityClientsideModelModifierOps (base CEntityClientsideModelModifier) ----
class CEntityClientsideModelModifierOps : public CEntityClientsideModelModifier {
public:
    void InitFromKV(); // server.dll:0x9d8560 (88 B)
};

// ---- 10. CDecalOps (schema server.dll.json: sizeof 0x450, 3 fields, base CBaseEntity) ----
class CDecalOps : public CBaseEntity {
public:
    void Spawn(CEntityKeyValues* pKV); // src: server.dll:0x794a00 (422 B)
    void Spawn(); // server.dll:0x794bb0 (85 B)
    void TriggerDecal(CBaseEntity* pActivator, CBaseEntity* pCaller, int useType, float value); // src: server.dll:0x795140 (data description name)
    void StaticDecal(); // server.dll:0x795340 (334 B; data description name)
    // guess: name and parameters. The entity under the decal; server.dll:0x794c80
    CBaseEntity* FindDecalTarget(Vector* pPosition, Vector* pNormal, Vector* pDirection, bool bStatic);

    int32_t m_nTexture;      // +0x440
    bool m_bLowPriority;     // +0x444
    uint64_t m_entityName;   // +0x448
};
static_assert(offsetof(CDecalOps, m_entityName) == 0x448, "CDecalOps::m_entityName");
static_assert(sizeof(CDecalOps) == 0x450, "CDecalOps size");

// ---- 11. CTalentFactoryLookupOps (base CTalentFactoryDictionary in modifier_factory_dictionary.h) ----
class CTalentFactoryLookupOps : public CTalentFactoryDictionary {
public:
    void* CreateTalent(const char* pszClassName); // server.dll:0x2a4e60 (71 B)
};
