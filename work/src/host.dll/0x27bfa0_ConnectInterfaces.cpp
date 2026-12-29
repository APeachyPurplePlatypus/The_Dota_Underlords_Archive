// src: src/interfaces/interfaces.cpp (`host.dll:0x27bfa0`, `server.dll:0xb5a2d0`, `client.dll:0xaa6cf0`; 581 B 3-ch x3 = 1,743 B)
// Reconstructed Source 2 Translation Unit: interfaces/interfaces.cpp (ConnectInterfaces)
// Canonical recipe: area=tier1 (`14.29.30148`, `--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#include "source2/tier1/utlmemory.h"
#include "source2/tier1/tier1_appinterfaces.h"

static ConnectedInterfaceEntry_t s_ConnectedInterfaces[0x87]; // src: host.dll:0x3a8100
static int s_nConnectGeneration;                              // src: host.dll:0x3a80ec
static int s_nRegistrationCount;                              // src: host.dll:0x3a80f0

static const char* const kInterfacesFile = "C:\\buildworker\\dac_rel_win64\\build\\src\\interfaces\\interfaces.cpp";

void ConnectInterfaces(CreateInterfaceFn* pFactoryList, int nFactoryCount) { // src: str "ConnectInterfaces" (host.dll:0x27bfa0, 581 B 3-ch x3)
    if (s_nRegistrationCount < 0) {
        UTL_ERROR(kInterfacesFile, 0x1db, "ConnectInterfaces",
                  "APPSYSTEM: In ConnectInterfaces(), s_nRegistrationCount is %d!\n", s_nRegistrationCount);
    }

    if (s_nRegistrationCount == 0) {
        for (int i = 0; i < nFactoryCount; ++i) {
            for (int j = 0; j < V_ARRAYSIZE(s_InterfaceRegs); ++j) {
                void** ppGlobal = s_InterfaceRegs[j].m_ppGlobal;
                CreateInterfaceFn factory = pFactoryList[i];
                if (*ppGlobal == nullptr) {
                    const char* pszName = s_InterfaceRegs[j].m_pszName;
                    *ppGlobal = factory(pszName, nullptr);
                    if (*ppGlobal != nullptr) {
                        ConnectedInterfaceEntry_t& reg = s_ConnectedInterfaces[s_nRegistrationCount];
                        ++s_nRegistrationCount;
                        reg.m_nConnectGeneration = s_nConnectGeneration;
                        reg.m_ppGlobal = ppGlobal;
                    }
                }
            }
        }
    } else {
        for (int i = 0; i < nFactoryCount; ++i) {
            for (int j = 0; j < V_ARRAYSIZE(s_InterfaceRegs); ++j) {
                CreateInterfaceFn factory = pFactoryList[i];
                void** ppGlobal = s_InterfaceRegs[j].m_ppGlobal;
                *ppGlobal = factory(s_InterfaceRegs[j].m_pszName, nullptr);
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
        }
    }

    ++s_nConnectGeneration;
    RunSortedAppInitList();
}
