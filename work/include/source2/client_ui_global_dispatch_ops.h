#pragma once
// src: disasm (client.dll:0x0b0d60, 0x1a7ce0, 0x125e30, 0x1b6700, 0x1b6720, 0x0d60b0, 0x0bda40, 0x0cd110, 0x0f4920, 0x15f170)
// Client UI global service & panel event dispatchers (0 filler arrays, 0 pad virtuals, 0 ODR).

#include <stdint.h>

#include "dac_event_ids.h" // EventClaimID_t

class CMsgClientToGCEventClaimResponse; // dac_gcmessages_client.pb.h

class CClientUILobbyService {
public:
    void SelectLobbyItem(uint16_t nItemId); // src: client.dll:0x10db60
    // Sends CMsgClientToGCEventClaim and waits for the answer (called from jobs only). guess: name
    bool ClaimEventReward(EventClaimID_t nClaimID, CMsgClientToGCEventClaimResponse* pResponse); // src: client.dll:0x10f7a0
};

extern void* g_pClientUILobbyServiceState;             // src: client.dll:0x1131b20
extern CClientUILobbyService* g_pClientUILobbyService; // src: client.dll:0x1131b28
void EnsureClientUILobbyServiceInitialized();          // src: client.dll:0x10c150
inline CClientUILobbyService* ClientUILobbyService() { // guess: name; expanded in 239 functions
    if (!g_pClientUILobbyServiceState)
        EnsureClientUILobbyServiceInitialized();
    return g_pClientUILobbyService;
}

extern uint64_t g_ClientUIOptionConVarTarget; // src: client.dll:0x114a9e0
void SetClientUIOptionBool(void* pTarget, int32_t nValue); // src: client.dll:0xbfad70

class CClientUIBoardPanelInstance {
public:
    void SetBoardViewMode(int32_t nMode); // src: client.dll:0x0f9360
};

CClientUIBoardPanelInstance* GetClientUIBoardPanelInstance(); // src: client.dll:0x0f8230
void TriggerClientUIBoardActionA();                           // src: client.dll:0x0fa380
void TriggerClientUIBoardActionB();                           // src: client.dll:0x0fa7e0
void DispatchClientUIDerefTarget(void* pTarget);              // src: client.dll:0x0a00e0

class CClientUIGlobalDispatchPanel {
public:
    void RefreshAfterOptionToggle();                     // src: client.dll:0x1a6c30
    void ApplyToggleFlag(int32_t nFlag);                 // src: client.dll:0x0d5d50
    void ApplySecondaryIndex(int32_t nIndex);            // src: client.dll:0x0cd130
    void ResetDisplayModeA(int32_t nMode);               // src: client.dll:0xaff0b0
    void ResetDisplayModeB(int32_t nMode);               // src: client.dll:0x155a90

    bool OnSelectLobbyItem(uint16_t nItemId);            // src: client.dll:0x0b0d60
    bool OnToggleInvertedOption(bool bEnabled);          // src: client.dll:0x1a7ce0
    bool OnResetBoardViewMode();                         // src: client.dll:0x125e30
    bool OnTriggerBoardActionA();                        // src: client.dll:0x1b6700
    bool OnTriggerBoardActionB();                        // src: client.dll:0x1b6720
    bool OnApplyForwardedFlag(void* pUnused, bool bVal); // src: client.dll:0x0d60b0
    bool OnDispatchPointerTarget(void* const* ppTarget); // src: client.dll:0x0bda40
    bool OnApplySecondaryIndex(void* pUnused, int32_t nIndex); // src: client.dll:0x0cd110
    bool OnResetDisplayModeA();                          // src: client.dll:0x0f4920
    bool OnResetDisplayModeB();                          // src: client.dll:0x15f170
};
