#pragma once
// src: RTTI (.?AVCDAC_DB_Page_Challenge_World_Map@@ in client.dll:0x0a7c30)
// Canonical Source 2 CDAC_DB_Page_Challenge_World_Map header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "client_dac_ui_underlord_scene_panel.h" // CDAC_UI_ScenePanel
#include "client_entities.h"
#include "client_sound_guid.h"
#include "client_ui_page.h"
#include "tier0_memalloc.h"
#include "client_panorama_uievent_factories_ext.h" // EventID_t, EventCurrencyID_t

class IWorldMapSoundSystem {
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
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65();
    virtual void StopSoundEvent(CWorldMapSoundGuid hGuid, float flFadeTime); // slot 66 (+0x210)
};

extern IWorldMapSoundSystem* g_pWorldMapSoundSystem; // src: client.dll:0x111bd30

// The camera of the map, 0x328 bytes from zeroed memory. guess: every name in this class.
class CChallengeMapCamera {
public:
    static void* operator new(size_t nSize) {
        void* pMem = g_pMemAlloc->Alloc(nSize);
        if (pMem)
            memset(pMem, 0, nSize);
        return pMem;
    }
    CChallengeMapCamera();                     // src: client.dll:0xa6d30
    void SetScene(CDAC_UI_ScenePanel* pScene); // src: client.dll:0xa3220
    void MoveTo(Vector vTarget, float flUnk1, float flUnk2, float flUnk3, void* pUnk4, float flUnk5); // src: client.dll:0xa4830

    uint8_t m_Opaque00[0x328]; // RULE-EXCEPTION: filler-member, opaque camera state
};
static_assert(sizeof(CChallengeMapCamera) == 0x328, "CChallengeMapCamera size");

class CDAC_DB_Page_Challenge_World_Map : public CDAC_DB_Page {
public:
    void OnPageShown(); // src: client.dll:0xb13a0; guess: name
    CDAC_UI_ScenePanel* m_pScenePanel; // +0x028 guess: name (its spawn group and map name: client.dll:0xabe16)
    uint8_t m_Opaque30[0x30];      // +0x030..+0x060 // RULE-EXCEPTION: filler-member, opaque page fields
    bool m_bUnk60;                 // +0x060 cleared when the camera goes to the intro nodes
    uint8_t m_Opaque61[0x33];      // +0x061..+0x094 // RULE-EXCEPTION: filler-member, opaque page fields
    bool m_bUnk94;                 // +0x094 cleared when the event currency changes
    uint8_t m_Opaque95[0x19f];     // +0x095..+0x234 // RULE-EXCEPTION: filler-member, opaque page fields
    bool m_bUnk234;                // +0x234 set when the scene is loaded
    bool m_bCurrencyChanged;       // +0x235 guess: name (set when the event currency changes)
    uint8_t m_Opaque236[0xaa];     // +0x236..+0x2e0 // RULE-EXCEPTION: filler-member, opaque page fields before the camera (+0x2e0)
    CChallengeMapCamera* m_pCamera; // +0x2e0 made when the scene is loaded
    CWorldMapSoundGuid m_hSound;   // +0x2e8
    uint32_t m_nReserved2EC;       // +0x2ec
    int32_t m_nIntroState;         // +0x2f0 guess: name (2 when the intro video is over)
    int32_t m_nUnk2F4;             // +0x2f4
    uint32_t m_nActiveZone;        // +0x2f8
    uint8_t m_Opaque2FC[0x14];     // +0x2fc..+0x310 // RULE-EXCEPTION: filler-member, opaque page state before flags (+0x310)
    uint16_t m_nHoverStateFlags;   // +0x310
    uint8_t m_nAlign312;           // +0x312
    bool m_bAudioActive;           // +0x313
    bool m_bUnk314;                // +0x314 set when the scene is loaded

    bool OnChallengeMapVideoOver();   // src: client.dll:0x0b16f0 event "DACChallengeMapVideoOver"
    void SetCameraIntroStep(int nStep); // src: client.dll:0x0a67b0; guess: name
    bool OnEventCurrencyUpdated(EventID_t nEventID, EventCurrencyID_t nCurrencyID); // src: client.dll:0x0a8db0 event "DACEventCurrencyUpdated"
    void ResetMapAudioState(); // src: client.dll:0x0a7c30
    bool OnEventDataUpdated(EventID_t nEventID); // src: client.dll:0xa8a10 event "DACEventDataUpdated"
    void UpdateZones();                          // src: client.dll:0xa7c90; guess: name
    bool OnScenePanelSpawnGroupLoaded(uint32_t nSpawnGroup); // src: client.dll:0xabe10 event "DACScenePanelSpawnGroupLoaded"
    bool OnCityCrawlCompleteEverything();        // src: client.dll:0xb2a50 event "DACCityCrawlCompleteEverything"
    void CompleteZone(int nZone);                // src: client.dll:0xb1e50; guess: name
    bool OnZoomToIntroNodes();                   // src: client.dll:0xb1760 event "DACChallengeMapZoomToIntroNodes"
    bool OnPlayFireworkAtEntity(uint16_t nZone); // src: client.dll:0xb0400 event "DACChallengeMapPlayFireworkAtEntity"
    C_BaseEntity* FindZoneEntity(int nZone);     // src: client.dll:0xac200; guess: name
    C_BaseEntity* FindNodeEntity(uint16_t nNode);// src: client.dll:0xac0b0; guess: name
    void UpdateMapState();                       // src: client.dll:0xb2aa0; guess: name
};
static_assert(offsetof(CDAC_DB_Page_Challenge_World_Map, m_bCurrencyChanged) == 0x235, "m_bCurrencyChanged");
static_assert(offsetof(CDAC_DB_Page_Challenge_World_Map, m_hSound) == 0x2e8, "m_hSound");
static_assert(offsetof(CDAC_DB_Page_Challenge_World_Map, m_nActiveZone) == 0x2f8, "m_nActiveZone");
static_assert(offsetof(CDAC_DB_Page_Challenge_World_Map, m_nHoverStateFlags) == 0x310, "m_nHoverStateFlags");
static_assert(offsetof(CDAC_DB_Page_Challenge_World_Map, m_bAudioActive) == 0x313, "m_bAudioActive");
