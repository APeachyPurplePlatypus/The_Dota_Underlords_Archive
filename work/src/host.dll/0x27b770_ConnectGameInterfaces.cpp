// src: src/game/gameinterfaces/gameinterfaces.cpp (`host.dll:0x27b770`, `server.dll:0xb59b10`, `client.dll:0xaa64c0`; 865 B 4-ch x3 = 2,595 B)
// Reconstructed Source 2 Translation Unit: gameinterfaces/gameinterfaces.cpp (ConnectGameInterfaces)
// Canonical recipe: area=tier1 (`14.29.30148`, `--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#include "source2/tier1/utlmemory.h"
#include "source2/tier1/tier1_appinterfaces.h"

static ConnectedInterfaceEntry_t s_GameConnectedInterfaces[9]; // src: host.dll:0x3a7bd0
static int s_nGameConnectGeneration;                           // src: host.dll:0x3a7c70
static int s_nGameRegCount;                                    // src: host.dll:0x3a7c74
static int s_nGameConnectionMode;                              // src: host.dll:0x3a7c78

static const char* const kGameInterfacesFile = "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\gameinterfaces\\gameinterfaces.cpp";

void ConnectGameInterfaces(CreateInterfaceFn* pFactoryList, int nFactoryCount, int nMode) { // src: str "ConnectGameInterfaces" (host.dll:0x27b770, 865 B 4-ch x3)
    if (s_nGameConnectionMode != 0 && s_nGameConnectionMode != nMode) {
        UTL_ERROR(kGameInterfacesFile, 0xa7, "ConnectGameInterfaces",
                  "APPSYSTEM: In ConnectGameInterfaces(), tried to use different connection modes!\n");
    }
    s_nGameConnectionMode = nMode;

    if (s_nGameRegCount < 0) {
        UTL_ERROR(kGameInterfacesFile, 0xad, "ConnectGameInterfaces",
                  "APPSYSTEM: In ConnectGameInterfaces(), s_nRegistrationCount is %d!\n", s_nGameRegCount);
    }

    if (s_nGameRegCount == 0) {
        for (int i = 0; i < nFactoryCount; ++i) {
            for (int j = 0; j < V_ARRAYSIZE(s_GameInterfaceRegs); ++j) {
                if ((s_GameInterfaceRegs[j].m_nModeMask & nMode) == 0) {
                    continue;
                }
                void** ppGlobal = s_GameInterfaceRegs[j].m_ppGlobal;
                CreateInterfaceFn factory = pFactoryList[i];
                if (*ppGlobal == nullptr) {
                    const char* pszName = s_GameInterfaceRegs[j].m_pszName;
                    *ppGlobal = factory(pszName, nullptr);
                    if (*ppGlobal != nullptr) {
                        ConnectedInterfaceEntry_t& reg = s_GameConnectedInterfaces[s_nGameRegCount];
                        ++s_nGameRegCount;
                        reg.m_nConnectGeneration = s_nGameConnectGeneration;
                        reg.m_ppGlobal = ppGlobal;
                    }
                }
            }
        }
    } else {
        for (int i = 0; i < nFactoryCount; ++i) {
            for (int j = 0; j < V_ARRAYSIZE(s_GameInterfaceRegs); ++j) {
                if ((s_GameInterfaceRegs[j].m_nModeMask & nMode) == 0) {
                    continue;
                }
                CreateInterfaceFn factory = pFactoryList[i];
                void** ppGlobal = s_GameInterfaceRegs[j].m_ppGlobal;
                *ppGlobal = factory(s_GameInterfaceRegs[j].m_pszName, nullptr);
                bool bFound = false;
                for (int k = 0; k < s_nGameRegCount; ++k) {
                    if (s_GameConnectedInterfaces[k].m_ppGlobal == ppGlobal) {
                        s_GameConnectedInterfaces[k].m_ppGlobal = ppGlobal;
                        bFound = true;
                    }
                }
                if (!bFound && *ppGlobal != nullptr) {
                    ConnectedInterfaceEntry_t& reg = s_GameConnectedInterfaces[s_nGameRegCount];
                    reg.m_ppGlobal = ppGlobal;
                    reg.m_nConnectGeneration = s_nGameConnectGeneration;
                    ++s_nGameRegCount;
                }
            }
        }
    }

    switch (nMode) {
        case 1:
            for (int i = 0; i < V_ARRAYSIZE(s_GameInterfaceAliases); ++i) {
                *s_GameInterfaceAliases[i].m_ppShared = *s_GameInterfaceAliases[i].m_ppMode1;
            }
            break;
        case 2:
            for (int i = 0; i < V_ARRAYSIZE(s_GameInterfaceAliases); ++i) {
                *s_GameInterfaceAliases[i].m_ppShared = *s_GameInterfaceAliases[i].m_ppMode2;
            }
            break;
        default:
            break;
    }

    ++s_nGameConnectGeneration;
}
