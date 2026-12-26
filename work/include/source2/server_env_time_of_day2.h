#pragma once
// src: RTTI (.?AVCEnvTimeOfDay2@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CEnvTimeOfDay2 0x15b0 [15 fields], base CBaseEntity 0x440);
//      reads server_entities.h read-only.
// Standalone Source 2 server CEnvTimeOfDay2 header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "server_entities.h"
#include "time_of_day_dynamic.h"

namespace EnvTimeOfDay2Detail {

struct CTimeOfDayDynamicParamList {
    HSCRIPT m_hScriptScope;           // +0x000 (0x10c0) scope that RunTimeOfDayCommand searches (server.dll:0x3bd1d0)
    uint64_t m_aHead08[3];            // +0x008
    uint64_t m_aStaticKeyValues[150]; // +0x020 (0x10e0) a CTimeOfDayStaticKeyValues, 0x4b0 bytes (server.dll:0x3ba5b0, 0x3b95f0)
    void* m_hStaticKeyValuesScope;    // +0x4d0 (0x1590) script scope of the static key values; guess: name
    uint64_t m_nTail4d8;              // +0x4d8
};
static_assert(sizeof(CTimeOfDayDynamicParamList) == 0x4e0, "CTimeOfDayDynamicParamList size");

void BaseEntityActivate(CBaseEntity* pSelf, int32_t nActivateType); // src: server.dll:0x7d06f0

} // namespace EnvTimeOfDay2Detail

class CEnvTimeOfDay2;
struct CCommandContext;
struct CCommand;
extern CEnvTimeOfDay2* g_pActiveEnvTimeOfDay2; // src: server.dll:0x12a7920

// ---- CEnvTimeOfDay2 (schema server.dll.json: sizeof 0x15b0, 15 fields, base CBaseEntity 0x440) ----
class CEnvTimeOfDay2 : public CBaseEntity {
public:
    void Activate(int32_t nActivateType); // server.dll:0x3bda40 (27 B)
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7, server.dll:0x3bdb10 (231 B)

    // src: str "RunTimeOfDayCommand"; member of this class by its callers 0x3be960 and 0x3bdc00 and the client twin client.dll:0x27ceb0
    void RunTimeOfDayCommand(const CCommandContext& context, const CCommand& args); // server.dll:0x3bd1d0 (425 B)

    // src: script binding names "GetFloat" / "GetVector" in the class description builder server.dll:0x3bc7b0
    //      (stored field types: string token + default -> value)
    float GetFloat(struct CUtlStringToken tok, float flDefault);          // server.dll:0x3b88b0
    Vector GetVector(struct CUtlStringToken tok, const Vector& vDefault); // server.dll:0x3b88f0

    CEntityOutput m_OnSunrise;        // +0x440
    CEntityOutput m_OnSunset;         // +0x468
    CEntityOutput m_OnDayBegin;       // +0x490
    CEntityOutput m_OnDayEnd;         // +0x4b8
    CEntityOutput m_OnNightBegin;     // +0x4e0
    CEntityOutput m_OnNightEnd;       // +0x508
    CEntityOutput m_OnDuskBegin;      // +0x530
    CEntityOutput m_OnDuskEnd;        // +0x558
    CEntityOutput m_OnDawnBegin;      // +0x580
    CEntityOutput m_OnDawnEnd;        // +0x5a8
    CEntityOutput m_OnMidDay;         // +0x5d0
    CEntityOutput m_OnMidNight;       // +0x5f8
    CTimeOfDayDynamicKeys m_DynamicKeys;           // +0x620..+0x6a8
    CTimeOfDayDynamicValuesVector m_DynamicValues; // +0x6a8..+0x10b8
    float m_flTimeLastUpdate;         // +0x10b8
    uint32_t m_nUpdatePad10bc;        // +0x10bc
    EnvTimeOfDay2Detail::CTimeOfDayDynamicParamList m_DynamicState; // +0x10c0..+0x15a0
    void* m_pPrimarySkySceneObjects[1];   // +0x15a0
    void* m_pSecondarySkySceneObjects[1]; // +0x15a8
};
static_assert(offsetof(CEnvTimeOfDay2, m_OnSunrise) == 0x440, "m_OnSunrise");
static_assert(offsetof(CEnvTimeOfDay2, m_DynamicKeys) == 0x620, "m_DynamicKeys");
static_assert(offsetof(CEnvTimeOfDay2, m_DynamicValues) == 0x6a8, "m_DynamicValues");
static_assert(offsetof(CEnvTimeOfDay2, m_flTimeLastUpdate) == 0x10b8, "m_flTimeLastUpdate");
static_assert(offsetof(CEnvTimeOfDay2, m_DynamicState) == 0x10c0, "m_DynamicState");
static_assert(offsetof(CEnvTimeOfDay2, m_pPrimarySkySceneObjects) == 0x15a0, "m_pPrimarySkySceneObjects");
static_assert(offsetof(CEnvTimeOfDay2, m_pSecondarySkySceneObjects) == 0x15a8, "m_pSecondarySkySceneObjects");
static_assert(sizeof(CEnvTimeOfDay2) == 0x15b0, "CEnvTimeOfDay2 size");
