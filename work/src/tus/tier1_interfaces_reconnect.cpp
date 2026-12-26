// src: src/interfaces/interfaces.cpp & src/game/gameinterfaces/gameinterfaces.cpp (`host.dll:0x27bba0` 3-ch, `0x27c230` — 3-DLL shared)
// Reconstructed Source 2 Translation Unit: tier1/interfaces_reconnect.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include <string.h>
#include "../../include/source2/tier1/utlmemory.h"
#include "../../include/source2/tier1/tier1_appinterfaces.h"

static ConnectedInterfaceEntry_t s_ConnectedInterfaces[0x87];      // src: host.dll:0x3a8100
static int s_nConnectGeneration;                                   // src: host.dll:0x3a80ec
static int s_nRegistrationCount;                                   // src: host.dll:0x3a80f0

static ConnectedInterfaceEntry_t s_GameConnectedInterfaces[9];     // src: host.dll:0x3a7bd0
static int s_nGameConnectGeneration;                               // src: host.dll:0x3a7c70
static int s_nGameRegCount;                                        // src: host.dll:0x3a7c74
static int s_nGameConnectionMode;                                  // src: host.dll:0x3a7c78

static const char* const kGameInterfacesFile = "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\gameinterfaces\\gameinterfaces.cpp";

void ReconnectGameInterface(CreateInterfaceFn factory, const char* pszInterfaceName, int nMode) { // src: host.dll:0x27bba0 (586B 3-ch x3)
    if (s_nGameConnectionMode != 0 && s_nGameConnectionMode != nMode) {
        UTL_ERROR(kGameInterfacesFile, 0xe9, "ReconnectGameInterface",
                  "APPSYSTEM: In ReconnectGameInterface(), tried to use different connection modes!\n");
    }
    s_nGameConnectionMode = nMode;

    for (int i = 0; i < V_ARRAYSIZE(s_GameInterfaceRegs); ++i) {
        if (pszInterfaceName != nullptr && strcmp(s_GameInterfaceRegs[i].m_pszName, pszInterfaceName) != 0) {
            continue;
        }
        if ((s_GameInterfaceRegs[i].m_nModeMask & nMode) == 0) {
            continue;
        }
        void** ppGlobal = s_GameInterfaceRegs[i].m_ppGlobal;
        *ppGlobal = factory(s_GameInterfaceRegs[i].m_pszName, nullptr);
        bool bFound = false;
        for (int k = 0; k < s_nGameRegCount; ++k) {
            if (s_GameConnectedInterfaces[k].m_ppGlobal == ppGlobal) {
                s_GameConnectedInterfaces[k].m_ppGlobal = ppGlobal;
                bFound = true;
            }
        }
        if (!bFound && *ppGlobal != nullptr) {
            s_GameConnectedInterfaces[s_nGameRegCount].m_ppGlobal = ppGlobal;
            s_GameConnectedInterfaces[s_nGameRegCount].m_nConnectGeneration = s_nGameConnectGeneration;
            ++s_nGameRegCount;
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
}

void ReconnectInterfaces(CreateInterfaceFn factory, const char* pszInterfaceName) { // src: host.dll:0x27c230 (236B x3)
    for (int i = 0; i < V_ARRAYSIZE(s_InterfaceRegs); ++i) {
        if (pszInterfaceName != nullptr && strcmp(s_InterfaceRegs[i].m_pszName, pszInterfaceName) != 0) {
            continue;
        }
        void** ppGlobal = s_InterfaceRegs[i].m_ppGlobal;
        *ppGlobal = factory(s_InterfaceRegs[i].m_pszName, nullptr);
        bool bFound = false;
        for (int k = 0; k < s_nRegistrationCount; ++k) {
            if (s_ConnectedInterfaces[k].m_ppGlobal == ppGlobal) {
                s_ConnectedInterfaces[k].m_ppGlobal = ppGlobal;
                bFound = true;
            }
        }
        if (!bFound && *ppGlobal != nullptr) {
            s_ConnectedInterfaces[s_nRegistrationCount].m_ppGlobal = ppGlobal;
            s_ConnectedInterfaces[s_nRegistrationCount].m_nConnectGeneration = s_nConnectGeneration;
            ++s_nRegistrationCount;
        }
    }
    RunSortedAppInitList();
}
