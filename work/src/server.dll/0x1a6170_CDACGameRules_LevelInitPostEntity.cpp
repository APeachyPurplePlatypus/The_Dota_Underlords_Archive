// src: RTTI (.?AVCDACGameRules@@, vtable server.dll:0xccd868);
//      RTTI (.?AVCModifierFactoryDictionary@@, server.dll:0xdba6d8 via modifier_factory_dictionary.h);
//      RTTI (.?AVCMsgClientToServerInitData@@, server.dll:0xe749e0 via dac_gamemessages.pb.h);
//      public SDK g_pSoundEnt (server.dll:0x12ba960), g_pNetworkSystem (server.dll:0x12544e0);
//      Steamworks SDK ISteamNetworkingSockets::CreatePollGroup (slot 24);
//      disasm (server.dll:0x1a6170..0x1a62e0, 368 B).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-
//         /Iwork/include /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE

#include <stddef.h>
#include <stdint.h>

#include "dac_gamemessages.pb.h"
#include "source2/interfaces/inetworksystem.h"
#include "source2/modifier_factory_dictionary.h"
#include "source2/server_dac_gamerules_w20.h"
#include "source2/steamnetworkingtypes.h"
#include "source2/tier1/utlmap.h"

class CSoundEnt;
extern CSoundEnt* g_pSoundEnt; // src: server.dll:0x12ba960; public Source SDK soundent.cpp
void Server_RemoveEntity(CEntitySystem* pEntitySystem, CSoundEnt* pEntity); // src: server.dll:0xb2b7e0

// src: disasm server.dll:0x2a88d0 (CGameMsgMgr singleton layout up to m_hNetPollGroup at +0x78)
struct CGameMsgMgrNetInit {
    CUtlMap<uint32_t, void*, int, CDefLess<uint32_t>> m_mapConnections; // +0x00..+0x30
    CUtlVector<void*> m_vecPending;                                     // +0x30..+0x48
    CUtlMap<uint32_t, void*, int, CDefLess<uint32_t>> m_mapChannels;    // +0x48..+0x78
    HSteamNetPollGroup m_hNetPollGroup;                                 // +0x78
};
static_assert(offsetof(CGameMsgMgrNetInit, m_hNetPollGroup) == 0x78, "CGameMsgMgrNetInit::m_hNetPollGroup");
CGameMsgMgrNetInit* GetGameMsgMgr(); // src: server.dll:0x2a88d0

// src: guess - server.dll:0x2a4f70 registers / initializes modifier definitions
void DAC_InitModifierSystem();

// src: guess - server.dll:0x1a6170 (368 B)
void CDACGameRules::LevelInitPostEntity()
{
    CGameMsgMgrNetInit* pMsgMgr = GetGameMsgMgr();
    if (g_pNetworkSystem->GetSteamNetworkingSockets()) {
        pMsgMgr->m_hNetPollGroup =
            g_pNetworkSystem->GetSteamNetworkingSockets()->CreatePollGroup();
    }
    if (g_pSoundEnt) {
        Server_RemoveEntity(g_pEntitySystem, g_pSoundEnt);
        g_pSoundEnt = nullptr;
    }
    GetModifierFactoryDictionary();
    DAC_InitModifierSystem();
    if (m_bIsTestMode) {
        const CMsgClientToServerInitData& initData =
            *reinterpret_cast<const CMsgClientToServerInitData*>(m_OpaqueInitData);
        if (initData.has_load_save_file()) {
            LoadSaveGameFile(initData.load_save_file().c_str());
        } else {
            StartDefaultTestMatch();
        }
    }
}
