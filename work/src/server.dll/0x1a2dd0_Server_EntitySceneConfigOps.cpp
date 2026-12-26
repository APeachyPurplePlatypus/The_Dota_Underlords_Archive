// src: RTTI (CGameConfigurationDAC, CBaseEntity, CGameSceneNode, CSceneEntity,
//            CDAC_Modifier_TrollWarlord_Fervor in server.dll);
//      str ("hostname", "cl_clock_unhook", "SteamClient020");
//      imp (tier0.dll!Plat_GetComputerName, steam_api64.dll!SteamInternal_CreateInterface).
// Reconstructed Source 2 server entity, scene-node, game-config & modifier ops (8 functions, 454 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /Iwork/include`).

#include "include/w30_entity_scene_config_ops.h"

using ServerEntitySceneConfigDetail::CServerConVarRef;
using ServerEntitySceneConfigDetail::ServerBaseConfigInit;
using ServerEntitySceneConfigDetail::ServerConfigInitSubsystem;
using ServerEntitySceneConfigDetail::ServerSceneNodeUpdateWorldSpace;

// server.dll:0x1a2dd0 (157 B)
int CGameConfigurationDACServerOps::Init() {
    int nRet = ServerBaseConfigInit(this);
    if (nRet != 1) {
        return nRet;
    }
    OnPostBaseInit();
    ServerConfigInitSubsystem();

    CServerConVarRef hostname("hostname");
    const char* pszHost = hostname.m_pParentConVar->m_pszString;
    if (*pszHost == 0) {
        const char* pszName = Plat_GetComputerName();
        hostname.m_pConVar->SetValue(pszName);
    }

    CServerConVarRef clock("cl_clock_unhook");
    clock.m_pConVar->SetValue(1);
    return 1;
}

// server.dll:0x3a9510 (34 B)
const Vector& CBaseEntityOriginOps::GetAbsOrigin() {
    CGameSceneNode* pNode = m_pGameSceneNode;
    ServerSceneNodeUpdateWorldSpace(pNode);
    return pNode->m_vecAbsOrigin;
}

// server.dll:0x3a9540 (35 B)
float CBaseEntityOriginOps::GetAbsScale() {
    CGameSceneNode* pNode = m_pGameSceneNode;
    ServerSceneNodeUpdateWorldSpace(pNode);
    return pNode->m_flAbsScale;
}

// server.dll:0x0a2290 (119 B)
Vector CBaseEntityOriginOps::EyePositionImpl() {
    const Vector& vAbs = GetAbsOrigin();
    const Vector& vOffset = GetViewOffset();
    Vector vResult;
    vResult.x = vAbs.x + vOffset.x;
    vResult.y = vAbs.y + vOffset.y;
    vResult.z = vAbs.z + vOffset.z;
    return vResult;
}

// server.dll:0x0b4950 (24 B)
void* CGameSceneNodeServerOps::GetNodeToWorld() {
    ServerSceneNodeUpdateWorldSpace(this);
    return &m_mNodeToWorld;
}

// server.dll:0x0e5480 (23 B, exact-refs)
bool CDAC_Modifier_TrollWarlord_FervorOps::IsHidden() {
    return GetStackCount() == 0;
}

// server.dll:0x93e2c0 (31 B, exact-refs)
void CSceneEntityPauseOps::InputPause() {
    PausePlayback();
    m_bPausedViaInput = true;
}

// server.dll:0x44dca0 (31 B, exact-refs)
void Server_InitSteamClientInterface(void** ppOutClient) {
    *ppOutClient = SteamInternal_CreateInterface("SteamClient020");
}
