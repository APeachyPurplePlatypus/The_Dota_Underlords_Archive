// src: RTTI (.?AVCMessage@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_message.h);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n");
//      imp (tier0.dll!Warning);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CMessage methods (2 RVAs / 353 B):
//   Use   (0x82ef70, 39 B)
//   Spawn (0x82eaa0, 314 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_message.h"

// server.dll:0x82ef70 (39 B)
void CMessage::Use() {
    CMessageInputData inputData;
    inputData.m_nValueMeta = 0;
    inputData.m_nValueData = 0;
    inputData.m_pActivator = nullptr;
    inputData.m_pCaller = nullptr;
    InputShowMessage(inputData);
}

// server.dll:0x82eaa0 (314 B)
void CMessage::Spawn(CEntityKeyValues* pKV) {
    if (pKV->HasKey(0xb20e433du)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        Server_MessageRemoveKVKey(pKV, 0xb20e433du);
    }
    if (pKV->HasKey(0x158de25fu)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        Server_MessageRemoveKVKey(pKV, 0x158de25fu);
    }
    CBaseEntity::Spawn(pKV);
    Server_MessageSetMoveType(this, 0, 0);
    switch (m_MessageAttenuation) {
    case 0:
    default:
        m_Radius = 60.0f;
        break;
    case 1:
        m_Radius = 1.25f;
        break;
    case 2:
        m_Radius = 0.8f;
        break;
    case 3:
        m_Radius = 0.0f;
        break;
    }
    m_MessageAttenuation = 0;
    float flVolume = static_cast<float>(static_cast<double>(m_MessageVolume) * 0.1);
    m_MessageVolume = flVolume;
    if (!(flVolume > 0.0f)) {
        m_MessageVolume = 1.0f;
    }
}
