#pragma once
// src: RTTI (.?AVCDACClientGCSystem@@, .?AVCGCClientSystem@@, .?AVIMobileEventListener@@,
//            .?AVISharedObjectListener@GCSDK@@ in client.dll)
//      str "Client received destruction of lobby %llu while connected to lobby %llu\n" @ 0xe35100,
//          "Lobby %llu for Match %llu destroyed\n" @ 0xe35150
//      imp steam_api64.dll!SteamInternal_ContextInit,
//          tier0.dll!UnregisterAssertionFailureListener,
//          tier0.dll!UnregisterMobileEventListener,
//          tier0.dll!Msg, tier0.dll!Warning
// Canonical Source 2 CDACClientGCSystem header
// (reads gc_client_system.h & panorama_event.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "gc_client_system.h"
#include "econ_item.h"
#include "gcsdk_shared_object_cache.h"
#include "gcsdk_shared_object_listener.h"
#include "panorama_event.h"

extern "C" {
__declspec(dllimport) void UnregisterAssertionFailureListener(void* pListener);
__declspec(dllimport) void UnregisterMobileEventListener(IMobileEventListener* pListener);
__declspec(dllimport) void Msg(const char* pMsg, ...);
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

class IDacGCSteamUtils {
public:
    virtual void v00(); virtual void v01();
    virtual int32_t GetConnectedUniverse(); // slot 2 (+0x10)
};

struct CDacGCSteamUtilsCtx {
    IDacGCSteamUtils* m_pUtils;
};

extern "C" __declspec(dllimport) CDacGCSteamUtilsCtx* SteamInternal_ContextInit(void* pContextInitData);
extern uint8_t g_DacGCSteamUtilsContextInit; // src: client.dll:0x1052d50
extern int32_t g_nDacCachedUniverse;         // src: client.dll:0x118e7f8

inline IDacGCSteamUtils* DacGCSteamUtils() {
    return SteamInternal_ContextInit(&g_DacGCSteamUtilsContextInit)->m_pUtils;
}

class IDacGCUIEngine {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50();
    virtual void DispatchEventAsync(float flDelay, panorama::IUIEvent* pEvent); // slot 51 (+0x198)
};

// src: schema atomic DACLobbyID_t (host.dll). guess: member name, as in its sibling value classes
class DACLobbyID_t {
public:
    DACLobbyID_t() : m_Value(0) {}
    explicit DACLobbyID_t(uint64_t nValue) : m_Value(nValue) {}
    uint64_t m_Value;
};

class IDacGCSharedObject : public GCSDK::CSharedObject {
public:

    uint8_t m_Opaque08[0x04];  // +0x08..+0x0c // RULE-EXCEPTION: filler-member, opaque CSharedObject prefix before sync version fields (+0x0c)
    uint16_t m_nSyncA;         // +0x0c
    uint16_t m_nSyncB;         // +0x0e
    uint8_t m_Opaque10[0x14];  // +0x10..+0x24 // RULE-EXCEPTION: filler-member, opaque CSharedObject gap before the lobby fields
    uint32_t m_unCompatibilityVersion; // +0x24 these and +0x4c, +0x50: names of CClientReconnectInfo, which client.dll:0x6443a0 fills from them
    uint64_t m_ulServerSteamID;        // +0x28
    uint64_t m_ulLobbyID;      // +0x30
    uint64_t m_ulMatchID;      // +0x38
    int32_t m_nField40;        // +0x40
    int32_t m_eState;          // +0x44 guess: name (the lobby in state 1 stops the updates of the game, client.dll:0x644ce2)
    int32_t m_nField48;        // +0x48
    uint32_t m_unUDPConnectIP;   // +0x4c
    uint32_t m_unUDPConnectPort; // +0x50
    uint8_t m_Opaque54[0x1c];  // +0x54..+0x70 // RULE-EXCEPTION: filler-member, opaque party/lobby SO gap before cached values (+0x70)
    uint64_t m_nCache70;       // +0x70
    uint64_t m_nCache78;       // +0x78
    int32_t m_nCache80;        // +0x80
    float m_flCache84;         // +0x84
};
static_assert(offsetof(IDacGCSharedObject, m_nSyncA) == 0x0c, "IDacGCSharedObject::m_nSyncA");
static_assert(offsetof(IDacGCSharedObject, m_ulLobbyID) == 0x30, "IDacGCSharedObject::m_ulLobbyID");
static_assert(offsetof(IDacGCSharedObject, m_nCache70) == 0x70, "IDacGCSharedObject::m_nCache70");
static_assert(offsetof(IDacGCSharedObject, m_flCache84) == 0x84, "IDacGCSharedObject::m_flCache84");

class CDacGCSystemBase : public CGCClientSystem {
public:
    uint8_t m_Opaque38[0x2bc]; // +0x38..+0x2f4 // RULE-EXCEPTION: filler-member, opaque CGCClientSystem body before m_eConnectionStatus
    int32_t m_eConnectionStatus; // +0x2f4 GCConnectionStatus, str "gc_status" (client.dll:0x69b518)
    uint8_t m_Opaque2f8[0x34]; // +0x2f8..+0x32c // RULE-EXCEPTION: filler-member, opaque CGCClientSystem body before m_unClientVersion
    uint32_t m_unClientVersion; // +0x32c guess: name (0 until it is known; written with the cache file, client.dll:0x646d4c)
    uint8_t m_Opaque330[0x80]; // +0x330..+0x3b0 // RULE-EXCEPTION: filler-member, opaque CGCClientSystem body before GCSDK::ISharedObjectListener (+0x3b0)
};
static_assert(sizeof(CDacGCSystemBase) == 0x3b0, "CDacGCSystemBase size");

extern bool g_bDacAssertListenerRegistered;  // src: client.dll:0x115c110
extern uint8_t g_DacAssertListener;          // src: client.dll:0x10aedf0
extern IDacGCUIEngine* g_pDacGCUIEngine;     // src: client.dll:0x1121670
extern CUIEventType g_DacLobbyDestroyedEvt;  // src: client.dll:0x10aeca8

class item_definition_index_t;
class DACEquipSubSlot_t;
enum EDACGlobalLoadoutSlot : int;

class CDACClientGCSystem : public CDacGCSystemBase, public GCSDK::ISharedObjectListener {
public:
    // guess: name. Expanded in client.dll:0x0f9140 and 0x1557d0.
    DACLobbyID_t GetLobbyID() const { return m_pLobby ? DACLobbyID_t(m_pLobby->m_ulLobbyID) : DACLobbyID_t(); }
    // guess: name. The sub slot is a class here: only then the default one goes through eax (client.dll:0x1d439b).
    bool BYieldingEquipLoadout(item_definition_index_t unItemDefIndex, EDACGlobalLoadoutSlot eLoadoutSlot, DACEquipSubSlot_t unSubSlot); // src: client.dll:0x648610
    void SaveSOCache(GCSDK::CGCClientSharedObjectCache* pCache, uint32_t unVersion, const char* pszFileName); // src: client.dll:0x936e40; guess: name
    CEconItem* FindEquippedItem(uint32_t unClass, uint16_t unSlot); // src: client.dll:0x6462f0; guess: name
    void OnLobbyCreated(IDacGCSharedObject* pObject, bool bJoin);   // src: client.dll:0x645d90 str "Lobby %llu for Match %llu created\n"; guess: name
    void UpdateJoinedLobby(bool bUnk);                              // src: client.dll:0x644da0; guess: name

    uint8_t m_Opaque3B8[0x48];       // +0x3b8..+0x400 // RULE-EXCEPTION: filler-member, opaque CDACClientGCSystem fields before m_pLobby (+0x400)
    IDacGCSharedObject* m_pLobby;    // +0x400 (+0x50 from ISharedObjectListener)
    uint8_t m_Opaque408[0x20];       // +0x408..+0x428 // RULE-EXCEPTION: filler-member, opaque CDACClientGCSystem fields before m_bFlag428 (+0x428)
    bool m_bFlag428;                 // +0x428
    int32_t m_eWalletCurrency;       // +0x42c src: client.dll:0xe61e3 (currency of a formatted price); initial value 0xff; guess: name
    uint8_t m_Opaque430[0x54];       // +0x430..+0x484 // RULE-EXCEPTION: filler-member, opaque CDACClientGCSystem fields before m_unCompatibilityVersion
    uint32_t m_unCompatibilityVersion; // +0x484 guess: name (compared with that field of CClientReconnectInfo, client.dll:0x644cf7)
    uint8_t m_Opaque488[0x44];       // +0x488..+0x4cc // RULE-EXCEPTION: filler-member, opaque CDACClientGCSystem fields before m_bField4CC
    bool m_bField4CC;                // +0x4cc read when a lobby is created (client.dll:0x645eaf)
    void* m_pField4D0;               // +0x4d0

    void CleanupDACState();                                         // src: client.dll:0x646ca0
    void OnItemCacheChanged();                                      // src: client.dll:0x648540
    void OnTourneyDestroyed(IDacGCSharedObject* pObj);              // src: client.dll:0x645b90
    void ClearLobbyState(int32_t nReason);                          // src: client.dll:0x644580
    // Tells Steam whether it may update the app now. guess: name (an older guess, the body has nothing of the rich presence)
    void UpdateRichPresence();                                      // src: client.dll:0x644cb0
    bool ConnectToGame(class CSteamID steamIDServer, const struct netadr_s& adrServer); // src: client.dll:0x645290 str "CDACClientGCSystem::ConnectToGame"
    uint32_t GetAccountCredits();                                   // src: client.dll:0x645130 (text of "dac_user_credits"); guess: name

    void OnLobbyDestroyed(IDacGCSharedObject* pObject) {
        if (!m_pLobby || pObject->m_ulLobbyID != m_pLobby->m_ulLobbyID) {
            Warning(
                "Client received destruction of lobby %llu while connected to lobby %llu\n",
                pObject->m_ulLobbyID,
                m_pLobby ? m_pLobby->m_ulLobbyID : 0ull);
            return;
        }
        Msg("Lobby %llu for Match %llu destroyed\n", m_pLobby->m_ulLobbyID, m_pLobby->m_ulMatchID);
        IDacGCUIEngine* pUI = g_pDacGCUIEngine;
        uint64_t ulLobbyID = pObject->m_ulLobbyID;
        pUI->DispatchEventAsync(
            0.0f,
            new panorama::CUIEvent1<uint64_t>(g_DacLobbyDestroyedEvt, nullptr, ulLobbyID));
        m_pLobby = nullptr;
        m_pField4D0 = nullptr;
        m_bFlag428 = false;
        ClearLobbyState(0);
        UpdateRichPresence();
    }

    int32_t GetSteamUniverse();
    void Shutdown();
    void SODestroyed(GCSDK::CSOID owner, const GCSDK::CSharedObject* pObject, int32_t eEvent) override;
};
static_assert(offsetof(CDACClientGCSystem, m_pLobby) == 0x400, "CDACClientGCSystem::m_pLobby");
static_assert(offsetof(CDACClientGCSystem, m_bFlag428) == 0x428, "CDACClientGCSystem::m_bFlag428");
static_assert(offsetof(CDACClientGCSystem, m_eWalletCurrency) == 0x42c, "CDACClientGCSystem::m_eWalletCurrency");
static_assert(offsetof(CDACClientGCSystem, m_pField4D0) == 0x4d0, "CDACClientGCSystem::m_pField4D0");

void SaveReconnectInfo(const IDacGCSharedObject* pLobby); // src: client.dll:0x6443a0 (writes "reconnect.dat"); guess: name

extern CDACClientGCSystem g_DACClientGCSystem; // src: client.dll:0x11570b0 str "CDACClientGCSystem" (0x341ee)
