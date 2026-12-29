#pragma once
// src: RTTI (.?AVCEnvSoundscape@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CEnvSoundscape 0x4c8 [8 fields], base CServerOnlyEntity 0x440);
//      str ("Found soundscape entity \"%s\" with no soundscape name.\n");
//      imp (tier0.dll!DevMsg);
//      reads server_entities.h read-only.
// Standalone Source 2 server CEnvSoundscape header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "server_soundscape_system.h"

__declspec(dllimport) void DevMsg(const char* pMsg, ...);
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);
bool IsDedicatedServer(); // src: server.dll:0xbfefc0

void Server_SoundscapeBasePrecache(CBaseEntity* pSelf);              // src: server.dll:0xb19690
const char* Server_SoundscapeIdentityDebugName(CEntityIdentity* pId); // src: server.dll:0xb155d0

// ---- CEnvSoundscape (schema server.dll.json: sizeof 0x4c8, 8 fields, base CServerOnlyEntity 0x440) ----
class CEnvSoundscape : public CServerOnlyEntity {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7, server.dll:0x95eaa0
    void Activate(int nActivateType); // src: guess - base activation followed by soundscape registration (0x95eb20)
    void UpdateOnRemove() override; // slot 10, server.dll:0x95eb40
    void DrawDebugGeometryOverlays(uint64_t nDebugBits) override; // slot 13, server.dll:0x95ebb0; public Source SDK soundscape.cpp
    void Precache(); // server.dll:0x95eae0 (61 B)

    // src: Source SDK game/server/soundscape.cpp (data description names "InputEnable" / "InputDisable" /
    //      "InputToggleEnabled" next to the three bodies)
    void InputEnable(inputdata_t& inputdata);        // server.dll:0x95df50
    void InputDisable(inputdata_t& inputdata);       // server.dll:0x95df90
    void InputToggleEnabled(inputdata_t& inputdata); // server.dll:0x95dfd0
    bool IsEnabled() const { return !m_bDisabled && g_pGameRules->AllowSoundscapes(); }
    void Disable() { m_bDisabled = true; }
    void Enable() { m_bDisabled = false; }

    CEntityOutput m_OnPlay;               // +0x440..+0x468
    float m_flRadius;                     // +0x468
    alignas(8) CUtlSymbolLarge m_soundscapeName; // +0x470
    int32_t m_soundscapeIndex;            // +0x478
    int32_t m_soundscapeEntityListId;     // +0x47c
    CUtlSymbolLarge m_positionNames[8];   // +0x480..+0x4c0
    CBaseHandle m_hProxySoundscape;       // +0x4c0
    bool m_bDisabled;                     // +0x4c4
};
static_assert(offsetof(CEnvSoundscape, m_OnPlay) == 0x440, "CEnvSoundscape::m_OnPlay");
static_assert(offsetof(CEnvSoundscape, m_flRadius) == 0x468, "CEnvSoundscape::m_flRadius");
static_assert(offsetof(CEnvSoundscape, m_soundscapeName) == 0x470, "CEnvSoundscape::m_soundscapeName");
static_assert(offsetof(CEnvSoundscape, m_soundscapeIndex) == 0x478, "CEnvSoundscape::m_soundscapeIndex");
static_assert(offsetof(CEnvSoundscape, m_positionNames) == 0x480, "CEnvSoundscape::m_positionNames");
static_assert(offsetof(CEnvSoundscape, m_hProxySoundscape) == 0x4c0, "CEnvSoundscape::m_hProxySoundscape");
static_assert(offsetof(CEnvSoundscape, m_bDisabled) == 0x4c4, "CEnvSoundscape::m_bDisabled");
static_assert(sizeof(CEnvSoundscape) == 0x4c8, "CEnvSoundscape size");

void BaseEntityActivate(CBaseEntity* pSelf, int nActivateType); // server.dll:0x7d06f0
