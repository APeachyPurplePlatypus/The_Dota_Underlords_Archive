#pragma once
// src: RTTI (.?AVCTriggerSoundscape@@, .?AVCEnvSoundscapeTriggerable@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CTriggerSoundscape 0x808 [3 fields], base CBaseTrigger);
//      reads server_trigger.h read-only.
// Standalone Source 2 server CTriggerSoundscape header.

#include <stddef.h>
#include <stdint.h>

#include "server_trigger.h"

// ---- CEnvSoundscapeTriggerable (schema server.dll.json: sizeof 0x4c8, 0 fields, base CEnvSoundscape 0x4c8 [8 fields]) ----
class CEnvSoundscapeTriggerable : public CPointEntity {
public:
    virtual ~CEnvSoundscapeTriggerable();

    CEntityOutput m_OnPlay;                // +0x440..+0x468 (CEnvSoundscape)
    float m_flRadius;                      // +0x468
    uint32_t m_nAlign46c;                  // +0x46c
    const char* m_soundscapeName;          // +0x470
    int32_t m_soundscapeIndex;             // +0x478
    int32_t m_soundscapeEntityListId;      // +0x47c
    const char* m_positionNames[8];        // +0x480..+0x4c0
    CBaseHandle m_hProxySoundscape;        // +0x4c0
    bool m_bDisabled;                      // +0x4c4
    uint8_t m_nAlign4c5[3];                // +0x4c5..+0x4c8
};
static_assert(offsetof(CEnvSoundscapeTriggerable, m_OnPlay) == 0x440, "CEnvSoundscapeTriggerable::m_OnPlay");
static_assert(offsetof(CEnvSoundscapeTriggerable, m_soundscapeName) == 0x470, "CEnvSoundscapeTriggerable::m_soundscapeName");
static_assert(offsetof(CEnvSoundscapeTriggerable, m_hProxySoundscape) == 0x4c0, "CEnvSoundscapeTriggerable::m_hProxySoundscape");
static_assert(sizeof(CEnvSoundscapeTriggerable) == 0x4c8, "CEnvSoundscapeTriggerable size");

class CSoundscapeByNameIterator {
public:
    CSoundscapeByNameIterator(
        CBaseEntity* pStart,
        const char* const* ppName,
        CBaseEntity* pSearchingEnt,
        CBaseEntity* pActivator,
        CBaseEntity* pCaller,
        void* pExtra,
        int32_t nFlags); // src: server.dll:0xb1ca70
    CBaseEntity* Next(); // src: server.dll:0xb2a500

    uint64_t m_aIterFields[8]; // +0x00..+0x40
};
static_assert(sizeof(CSoundscapeByNameIterator) == 0x40, "CSoundscapeByNameIterator size");

void Server_TriggerSoundscapeBaseSpawn(CBaseEntity* pSelf, CEntityKeyValues* pKV);        // src: server.dll:0x96f220
void Server_TriggerSoundscapeInitTrigger(CBaseEntity* pSelf, CEntityKeyValues* pKV);      // src: server.dll:0x96f7c0
void Server_TriggerSoundscapeThink();                                                     // src: server.dll:0x95fc40
void Server_TriggerSoundscapeBaseActivate(CBaseEntity* pSelf, int32_t nActivateType);     // src: server.dll:0x96f490

// ---- CTriggerSoundscape (schema server.dll.json: sizeof 0x808, 3 fields, base CBaseTrigger) ----
class CTriggerSoundscape : public CBaseTrigger {
public:
    void Spawn(CEntityKeyValues* pKV);         // server.dll:0x95fac0 (156 B)
    void Activate(int32_t nActivateType);      // server.dll:0x95fb60 (209 B)

    CBaseHandle m_hSoundscape;      // +0x7e0
    uint32_t m_nAlign7e4;           // +0x7e4
    const char* m_SoundscapeName;   // +0x7e8
    CUtlVectorRaw m_spectators;     // +0x7f0..+0x808
};
static_assert(offsetof(CTriggerSoundscape, m_hSoundscape) == 0x7e0, "CTriggerSoundscape::m_hSoundscape");
static_assert(offsetof(CTriggerSoundscape, m_SoundscapeName) == 0x7e8, "CTriggerSoundscape::m_SoundscapeName");
static_assert(offsetof(CTriggerSoundscape, m_spectators) == 0x7f0, "CTriggerSoundscape::m_spectators");
static_assert(sizeof(CTriggerSoundscape) == 0x808, "CTriggerSoundscape size");
