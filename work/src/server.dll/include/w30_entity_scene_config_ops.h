#pragma once
// src: RTTI (CGameConfigurationDAC, CBaseEntity, CGameSceneNode, CSceneEntity,
//            CDAC_Modifier_TrollWarlord_Fervor in server.dll);
//      str ("hostname", "cl_clock_unhook", "SteamClient020");
//      imp (tier0.dll!Plat_GetComputerName, steam_api64.dll!SteamInternal_CreateInterface);
//      reads frozen work/include/source2/ headers read-only.
// Standalone Source 2 server entity, scene-node, game-config & modifier operations header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/game_config_dac.h"
#include "source2/server_entities.h"
#include "source2/server_dac_modifier_batrider_napalm.h"

extern "C" {
__declspec(dllimport) const char* Plat_GetComputerName();
__declspec(dllimport) void* SteamInternal_CreateInterface(const char* pszVersion);
}

namespace ServerEntitySceneConfigDetail {

// Authentic Source 2 ConCommandBase + ConVar layout matching frozen server_entities.h ConVar (+0x48 m_pszString)
// with virtual SetValue overloads at slots 1..3 (+0x08 int, +0x10 float, +0x18 const char*).
class IServerConVar {
public:
    virtual void Vf0();                  // +0x00
    virtual void SetValue(const char*);  // +0x18 (MSVC reverses overload order in vtable)
    virtual void SetValue(float);        // +0x10
    virtual void SetValue(int);          // +0x08

    IServerConVar* m_pNext;              // +0x08
    bool m_bRegistered;                  // +0x10
    const char* m_pszName;               // +0x18
    const char* m_pszHelpString;         // +0x20
    uint64_t m_nFlags;                   // +0x28
    void* m_pChangeCallback;             // +0x30
    IServerConVar* m_pParent;            // +0x38
    const char* m_pszDefaultValue;       // +0x40
    const char* m_pszString;             // +0x48
};
static_assert(offsetof(IServerConVar, m_pParent) == 0x38, "IServerConVar::m_pParent");
static_assert(offsetof(IServerConVar, m_pszString) == 0x48, "IServerConVar::m_pszString");

class CServerConVarRef {
public:
    CServerConVarRef(const char* pszName); // src: server.dll:0xbdb030
    ~CServerConVarRef();                   // src: server.dll:0xbdb1b0

    IServerConVar* m_pConVar;              // +0x00
    IServerConVar* m_pParentConVar;        // +0x08
};
static_assert(sizeof(CServerConVarRef) == 0x10, "CServerConVarRef size");

int ServerBaseConfigInit(CBaseConfiguration* pSelf);         // src: server.dll:0x3d62b0
void ServerConfigInitSubsystem();                            // src: server.dll:0x6edfb0
void ServerSceneNodeUpdateWorldSpace(CGameSceneNode* pNode); // src: server.dll:0x0b49a0

} // namespace ServerEntitySceneConfigDetail

// ---- 1. CGameConfigurationDACServerOps (inherits frozen CGameConfigurationDAC) ----
class CGameConfigurationDACServerOps : public CGameConfigurationDAC {
public:
    int Init(); // server.dll:0x1a2dd0 (157 B)
};
static_assert(sizeof(CGameConfigurationDACServerOps) == sizeof(CGameConfigurationDAC), "CGameConfigurationDACServerOps size");

// ---- 2. CBaseEntityOriginOps (inherits frozen CBaseEntity) ----
class CBaseEntityOriginOps : public CBaseEntity {
public:
    const Vector& GetAbsOrigin();  // server.dll:0x3a9510 (34 B)
    float GetAbsScale();           // server.dll:0x3a9540 (35 B)
    Vector EyePositionImpl();      // server.dll:0x0a2290 (119 B)
};
static_assert(sizeof(CBaseEntityOriginOps) == sizeof(CBaseEntity), "CBaseEntityOriginOps size");

// ---- 3. CGameSceneNodeServerOps (inherits frozen CGameSceneNode) ----
class CGameSceneNodeServerOps : public CGameSceneNode {
public:
    void* GetNodeToWorld(); // server.dll:0x0b4950 (24 B)
};
static_assert(sizeof(CGameSceneNodeServerOps) == sizeof(CGameSceneNode), "CGameSceneNodeServerOps size");

// ---- 4. CDAC_Modifier_TrollWarlord_FervorOps (inherits frozen CDACModifierStackBase) ----
class CDAC_Modifier_TrollWarlord_FervorOps : public DACBatriderNapalmDetail::CDACModifierStackBase {
public:
    bool IsHidden(); // server.dll:0x0e5480 (23 B, exact-refs)
};
static_assert(sizeof(CDAC_Modifier_TrollWarlord_FervorOps) == sizeof(DACBatriderNapalmDetail::CDACModifierStackBase), "FervorOps size");

// ---- 5. CSceneEntityPauseOps (inherits frozen CSceneEntity) ----
class CSceneEntityPauseOps : public CSceneEntity {
public:
    void InputPause(); // server.dll:0x93e2c0 (31 B, exact-refs)
};
static_assert(sizeof(CSceneEntityPauseOps) == sizeof(CSceneEntity), "CSceneEntityPauseOps size");

// ---- 6. SteamClient interface init helper ----
void Server_InitSteamClientInterface(void** ppOutClient); // server.dll:0x44dca0 (31 B, exact-refs)
