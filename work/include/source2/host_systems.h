#pragma once
// src: host.dll:0x1c4fe0, 0x1e5fb0..0x1e7230, 0x1eda20, 0x1f07c0 (host.dll standalone system classes)
// Reconstructed Source 2 header: host_systems.h (standalone host.dll header).

#include <stddef.h>
#include <stdint.h>
#include "tier1/kv3.h"

typedef void* (*HostCreateInterfaceFn)(const char* pName, int* pReturnCode);

extern "C" {
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);                                 // src: imp:tier0.dll!_V_strncpy
__declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);                         // src: imp:tier0.dll!V_snprintf
__declspec(dllimport) extern int LOG_GENERAL;                                                                     // src: imp:tier0.dll!LOG_GENERAL
__declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int nChannelID, int eSeverity);                         // src: imp:tier0.dll!LoggingSystem_IsChannelEnabled
__declspec(dllimport) int LoggingSystem_Log(int nChannelID, int eSeverity, const char* pMessageFormat, ...);      // src: imp:tier0.dll!LoggingSystem_Log
}

void ConnectSchemaModuleBase(HostCreateInterfaceFn* pFactoryList, int nFactoryCount);                  // src: host.dll:0x2a7b10
void DisconnectSchemaModuleHost();                                                                     // src: host.dll:0x2a7b50
void UnregisterSchemaEntriesHost(void* pEntries, int nCount);                                          // src: host.dll:0x2a7ba0
void DisconnectTier1Libraries();                                                                       // src: host.dll:0x2a38b0
void ReconnectInterfacesHost(HostCreateInterfaceFn factory, const char* pInterfaceName);               // src: host.dll:0x27c230
void ReconnectGameInterfaceHost(HostCreateInterfaceFn factory, const char* pInterfaceName, int nType); // src: host.dll:0x27bba0
void HookUpConfigValuesHost();                                                                         // src: host.dll:0x2a36f0
void ConVar_RegisterHost(int nCVarFlag, void* pCallback);                                              // src: host.dll:0x2a2b00
void ConVar_UnregisterHost();                                                                          // src: host.dll:0x2a2c30
void RegisterGameInterfacesA();                                                                        // src: host.dll:0x27b6d0
void RegisterGameInterfacesB();                                                                        // src: host.dll:0x27b630
void UnregisterGameInterfacesA();                                                                      // src: host.dll:0x27b680
void UnregisterGameInterfacesB();                                                                      // src: host.dll:0x27b720
void DisconnectGameInterfacesHost();                                                                   // src: host.dll:0x27bae0
bool InitAllGameSystemsHost();                                                                         // src: host.dll:0x1e8630
void ShutdownGameSystemEventDispatcher(void* pDispatcher);                                             // src: host.dll:0x1e9f60
void InitHostSchemaDescriptors();                                                                      // src: host.dll:0x1f03e0

extern void* g_pConfigValueRegistryHost;      // src: host.dll:0x3a7d10
extern void* g_pCVarHost;                     // src: host.dll:0x3a7c88
extern uint8_t g_GameSystemEventDispatcher;   // src: host.dll:0x3b5c40
extern int g_nRegisteredGameSystems;          // src: host.dll:0x39a6c8
extern uint16_t* g_pGameSystemShutdownOrder;  // src: host.dll:0x3b5c00
extern int LOG_GAMESYSTEM_HOST;               // src: host.dll:0x3b5b4c
extern bool g_bGameSystemsLoopActive;         // src: host.dll:0x3b762c
extern int g_nGameSystemsLoopCount;           // src: host.dll:0x39a718
extern const char* g_pszGenderTokens[];       // src: host.dll:0x33de80
extern int g_nHostSchemaRegistrationPhase;    // src: host.dll:0x3b765c
extern uint8_t g_HostSchemaModuleDesc;        // src: host.dll:0x3b5a00
extern const uint8_t g_HostSchemaTypeInfoA;   // src: host.dll:0x33fde8
extern const uint8_t g_HostSchemaTypeInfoB;   // src: host.dll:0x33fc58
extern const uint8_t g_HostSchemaClassInfo;   // src: host.dll:0x33fc80

class ISchemaSystemHost {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void RegisterTypeScopeA(const char* pszDll, const char* pszScope, void* pDesc, int nVer, const void* pInfo) = 0;                 // +0x100 (slot 32)
    virtual void RegisterTypeScopeB(const char* pszDll, const char* pszScope, void* pDesc, int nVer, const void* pInfo) = 0;                 // +0x108 (slot 33)
    virtual bool RegisterClassBindings(const char* pszDll, const char* pszScope, void* pDesc, int nVer, const void* pInfo, void* pExtra) = 0; // +0x110 (slot 34)
    virtual void FinishRegistration(const void* pInfo) = 0;                                                                                  // +0x118 (slot 35)
};

class CSchemaRegistration_host {
public:
    bool ProcessRegistrationPhase(ISchemaSystemHost* pSchemaSystem, int nPhase, void* pExtra); // src: host.dll:0x1f07c0 (272B)
};

class IGameSystemHost {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Shutdown() = 0; // +0x10
};

struct GameSystemSlot_t {
    IGameSystemHost* m_pSystem; // +0x00
    uint64_t m_nFlags;          // +0x08
};
static_assert(sizeof(GameSystemSlot_t) == 0x10, "GameSystemSlot_t size");

extern GameSystemSlot_t* g_pGameSystemSlots; // src: host.dll:0x39a688

class CGameSystem2HostHook {
public:
    int Init();                    // src: host.dll:0x1e6080 (57B)
    void Shutdown();               // src: host.dll:0x1e60c0 (95B)
    void LoopActivateAllSystems(); // src: host.dll:0x1e61a0 (456B, 5 chunks)
    void LoopDeactivate();         // src: host.dll:0x1e6370 (144B)
};

class CSource2HostBase {
public:
    virtual void Slot0() = 0;
    int32_t m_nSchemaEntryCount; // +0x08
    int32_t m_nPad0c;            // +0x0c
    void* m_pSchemaEntries;      // +0x10
    void* m_pReserved3;          // +0x18
    int m_nSchemaConnectCount;   // +0x20

    void Reconnect(HostCreateInterfaceFn factory, const char* pInterfaceName); // src: host.dll:0x1c4fe0 (90B)
    void Disconnect();                                                         // src: host.dll:0x1c5040 (56B)
    int Init();                                                                // src: host.dll:0x1eda20 (58B)
    void Shutdown();                                                           // src: host.dll:0x1eda60 (33B)
};
static_assert(offsetof(CSource2HostBase, m_pSchemaEntries) == 0x10, "CSource2HostBase::m_pSchemaEntries offset");
static_assert(offsetof(CSource2HostBase, m_nSchemaConnectCount) == 0x20, "CSource2HostBase::m_nSchemaConnectCount offset");

class CSaveRestoreDataMgr {
public:
    virtual void Slot0() = 0;
    CUtlVectorKV3<void*> m_vecEntries; // +0x08
    int m_nSchemaConnectCount;         // +0x20
    uint64_t m_nReserved;              // +0x28

    void Disconnect();                                                           // src: host.dll:0x1e5fb0 (56B)
    void Reconnect(HostCreateInterfaceFn factory, const char* pszInterfaceName); // src: host.dll:0x1e5ff0 (51B)
};
static_assert(offsetof(CSaveRestoreDataMgr, m_nSchemaConnectCount) == 0x20, "CSaveRestoreDataMgr::m_nSchemaConnectCount offset");
static_assert(sizeof(CSaveRestoreDataMgr) == 0x30, "CSaveRestoreDataMgr size");

struct FootstepSurfaceEntry_t {
    uint64_t m_KeyFields[4]; // +0x00..0x1F
    uint8_t m_SurfaceData;   // +0x20
};
static_assert(offsetof(FootstepSurfaceEntry_t, m_SurfaceData) == 0x20, "FootstepSurfaceEntry_t::m_SurfaceData offset");

struct CHostFootstepKV3;
struct CHostFootstepUtlString;
struct CHostFootstepUtlBuffer;
class ISurfacePropertiesMgrHost;

bool LoadKV3FromBufferHost(CHostFootstepKV3* pRoot, CHostFootstepUtlString* pErr,
                           CHostFootstepUtlBuffer* pBuf, const void* pFmt, const char* pszName); // src: host.dll:0x2870e0
bool LoadFootstepModelSurfaceProps(void* pDest, CHostFootstepKV3* pKV, ISurfacePropertiesMgrHost* pMgr); // src: host.dll:0x29b7b0

class CHostUtils {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual uint8_t GetActorGender(const char* pszModel) = 0;                                             // +0x58 (slot 11)
    virtual uint16_t MapGenderToToken(uint8_t nGender) = 0;                                               // +0x60 (slot 12)
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void FixupGenderedString(uint8_t eGender, const char* pszIn, char* pszOut, int nOutLen);      // +0x88 (slot 17), src: host.dll:0x1e6690 (311B)

    uint8_t m_OpaquePrefix[0x148]; // RULE-EXCEPTION: filler-member, opaque prefix before m_nFootstepTables at +0x150
    int32_t m_nFootstepTables;     // +0x150
    void** m_ppFootstepTables;     // +0x158
    int32_t m_nFootstepAlloc;      // +0x160
    int32_t m_nFootstepGrow;       // +0x164
    int32_t m_nLastChangeCounter;  // +0x168

    void InitGenderData();                                                                                // src: host.dll:0x1e6820
    FootstepSurfaceEntry_t* FindFootstepEntry(const char* pszName, bool* pbNotFound);                     // src: host.dll:0x1e6d40

    int Init();                                                                                           // src: host.dll:0x1e6650 (62B)
    void FixupGenderedStringForActor(const char* pszModel, const char* pszIn, char* pszOut, int nOutLen); // src: host.dll:0x1e67d0 (67B)
    const char* GetActorGenderString(const char* pszModel);                                               // src: host.dll:0x1e6d00 (29B)
    void UpdateFootstepSurfaceProperties(ISurfacePropertiesMgrHost* pMgr);                                // src: host.dll:0x1e6f00 (676B, 5 chunks)
    void* GetFootstepSurfaceData(const char* pszName);                                                    // src: host.dll:0x1e71b0 (125B)
};
static_assert(offsetof(CHostUtils, m_nFootstepTables) == 0x150, "CHostUtils::m_nFootstepTables offset");
static_assert(offsetof(CHostUtils, m_nLastChangeCounter) == 0x168, "CHostUtils::m_nLastChangeCounter offset");
