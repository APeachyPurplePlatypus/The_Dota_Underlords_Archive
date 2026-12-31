#pragma once
// src: RTTI (.?AVCDACInput@@, .?AVCClientInput@@, .?AVIInputHandler@@ in client.dll)
//      str "DACInput" @ 0xe36e60
//      imp steam_api64.dll!SteamInternal_ContextInit
// Canonical Source 2 CDACInput header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>
#include "tier1/utlvector.h"
#include "tier1/utlmap.h"

struct DACTutorialDef_State; // RTTI .?AUDACTutorialDef_State@@

class IDacSteamInput {
public:
    virtual bool Init(bool bExplicitlyCallRunFrame);         // slot 0 (+0x00)
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual uint64_t GetActionSetHandle(const char* pszName); // slot 9 (+0x48)
};

struct CDacSteamInputCtx {
    IDacSteamInput* m_pInput;
};

extern "C" __declspec(dllimport) CDacSteamInputCtx* SteamInternal_ContextInit(void* pContextInitData);
extern uint8_t g_DacSteamInputContextInit; // src: client.dll:0x107f430

inline IDacSteamInput* DacSteamInput() {
    return SteamInternal_ContextInit(&g_DacSteamInputContextInit)->m_pInput;
}

class IInputHandler {
public:
    virtual int32_t OnInputEvent(const void* pEvent, int32_t nFlags); // slot 0 (+0x00)
};

class IDacInputService {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual void RegisterHandler(const char* pszName, int32_t nPriority, IInputHandler* pHandler); // slot 23 (+0xb8)
    virtual void UnregisterHandler(IInputHandler* pHandler);                                       // slot 24 (+0xc0)
    // slot 25 (+0xc8) guess: name and parameters; queues a console command (client.dll:0x293b90 passes 5, the text, 0, 0)
    virtual void AddCommandText(int32_t nTarget, const char* pszCommand, int32_t nArg3, int32_t nArg4);
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31();
    // slot 32 (+0x100) guess: name and parameters; binds a console command to a key, "" frees it (client.dll:0x6bc070, 0x202f70)
    virtual void SetKeyBinding(int32_t nButtonCode, int32_t nSplitScreenSlot, const char* pszBinding, bool bUnk4);
};

struct CDacInputEventSlot {
    void* m_pObject;
    void* m_pCallback;
};

class IDacInputUIEngine {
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
    virtual void RegisterEventHandler(uint16_t* pSym, CDacInputEventSlot* pSlot);   // slot 45 (+0x168)
    virtual void UnregisterEventHandler(uint16_t* pSym, CDacInputEventSlot* pSlot); // slot 46 (+0x170)
};

class IDacInputPanelState {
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
    virtual void v55(); virtual void v56();
    virtual bool IsVisible(); // slot 57 (+0x1c8)
};

class IDacInputPanel {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27();
    virtual IDacInputPanelState* GetRootPanel(); // slot 28 (+0xe0)
};

namespace panorama { class CPanel2D; }
struct CDacInputRootHolder {
    void* m_pReserved00;      // +0x00
    IDacInputPanel* m_pPanel; // +0x08
    uint8_t m_Opaque10[0x118];               // +0x10..+0x128 // RULE-EXCEPTION: filler-member, the members of the HUD, see client_panorama_social_hud_handlers.h
    class panorama::CPanel2D* m_pUnk128;     // +0x128 a child panel that the camera manager updates (client.dll:0x63b46a)
};

struct CDacInputSub428 {
    void Reset(); // src: client.dll:0x662870
};

class CUserCmd;
struct CVerifiedUserCmd;

// src: guess - one entry per Windows mouse setting, client.dll:0x82a66d
struct MouseParam_t {
    int original;
    int value;
    bool force;
};

struct kbutton_t;

// src: client.dll:0x82a890, key map cleanup at +0x148 also called by CDACInput::Shutdown.
struct CDacInputSub148 : CUtlMap<const char*, kbutton_t*, int> {
    void Reset(); // src: client.dll:0x6b0b70
};
extern kbutton_t in_jlook; // src: client.dll:0x11421c0
void InitControllerCommands(); // src: guess - registers iv_sprint and related commands, client.dll:0x8265a0

extern IDacInputService* g_pDacInputService;       // src: client.dll:0x111bf38
extern IDacInputUIEngine* g_pDacInputUIEngine;     // src: client.dll:0x1121670
extern uint16_t g_DacInputEventSym;                // src: client.dll:0x10a8f10
extern uint8_t g_DacInputEventHandlerFn;           // src: client.dll:0x64ef10
extern bool g_bDacInputDirectMode;                 // src: client.dll:0x115a347
extern CDacInputRootHolder* g_pDacInputRootHolder; // src: client.dll:0x1131c08

extern void* DacInputGetPanelHandle(void* pObj); // src: client.dll:0x074420

class CClientInput {
public:
    virtual ~CClientInput();
    virtual void Init();      // slot 1 (+0x08), src: client.dll:0x82a3c0
    virtual void Shutdown();  // slot 2 (+0x10), src: client.dll:0x82a890
    virtual void LevelInit(); // slot 3 (+0x18), public SDK name (iinput.h); empty, called by client.dll:0x73ba45
    void ClearCommandBuffers();
    void InitMouse(); // src: public SDK in_mouse.cpp

    // src: guess - input.h names where the Windows initialization agrees with the SDK.
    bool m_fMouseInitialized;
    bool m_fMouseActive;
    bool m_fMouseIntercepting;
    bool m_fMouseParmsValid;
    bool m_fRestoreSPI;
    CUserCmd* m_pCommands;
    uint8_t m_Opaque18[8]; // RULE-EXCEPTION: filler-member, unknown fields before accumulated motion
    float m_flAccumulatedMouseX;
    float m_flAccumulatedMouseY;
    uint8_t m_Opaque28[0x14]; // RULE-EXCEPTION: filler-member, unknown mouse state before joystick flag
    bool m_bJoystickInitialized;
    uint8_t m_Opaque3D[0x2b]; // RULE-EXCEPTION: filler-member, unknown input fields before verified commands
    CVerifiedUserCmd* m_pVerifiedCommands;
    uint8_t m_Opaque70[0xb0]; // RULE-EXCEPTION: filler-member, unknown input fields before mouse parameters
    MouseParam_t m_MouseParams[3];
    CDacInputSub148 m_KeyList;
    void* m_pInputContext;
    uint8_t m_Opaque180[0x10]; // RULE-EXCEPTION: filler-member, unknown tail before IInputHandler
};
static_assert(sizeof(CClientInput) == 0x190, "CClientInput size");

class CDACInput : public CClientInput, public IInputHandler {
public:
    uint8_t m_unSpoofPlayerSlot;     // +0x198 guess: name (sent as spoof_player_slot by SendPlayerOrder; 0 = none)
    bool m_bCanSendUnits;            // +0x199 guess: name (tested before a unit is sent to the teammate, client.dll:0x15aa93, 0x15adaf)
    uint8_t m_Opaque19a[0x0e];       // +0x19a..+0x1a8 // RULE-EXCEPTION: filler-member, opaque CDACInput fields before m_pUnitHighlight
    struct CDACUnitHighlight_t* m_pUnitHighlight; // +0x1a8 guess: name and type (its effect ends with the item placement, client.dll:0x16bf2a)
    int32_t m_nSelectedUnit;         // +0x1b0 guess: name (entity index; the sandbox orders act on it)
    int32_t m_nHoveredUnit;          // +0x1b4 guess: name (entity index or -1; used when no unit is selected)
    uint8_t m_Opaque1b8[0x38];       // +0x1b8..+0x1f0 // RULE-EXCEPTION: filler-member, opaque CDACInput fields before m_nDraggedShopUnit
    int32_t m_nDraggedShopUnit;      // +0x1f0 guess: name (-1 without one; client.dll:0x1fc1d6)
    int32_t m_nDraggedShopSlot;      // +0x1f4 guess: name (index in shop_units; client.dll:0x1fc1e4)
    uint8_t m_Opaque1f8[0x18];       // +0x1f8..+0x210 // RULE-EXCEPTION: filler-member, opaque CDACInput fields before m_nInputMode
    int32_t m_nInputMode;            // +0x210 guess: name (see SetInputMode)
    uint8_t m_Opaque214[0x214];      // +0x214..+0x428 // RULE-EXCEPTION: filler-member, opaque CDACInput fields before m_Sub428 (+0x428)
    CDacInputSub428 m_Sub428;        // +0x428
    uint8_t m_Opaque429[0x4f];       // +0x429..+0x478 // RULE-EXCEPTION: filler-member, opaque CDACInput fields before m_aActionNames (+0x478)
    const char* m_aActionNames[10];  // +0x478..+0x4c8
    uint8_t m_Opaque4C8[0x10];       // +0x4c8..+0x4d8 // RULE-EXCEPTION: filler-member, opaque CDACInput gap before m_aActionHandles (+0x4d8)
    uint64_t m_aActionHandles[10];   // +0x4d8..+0x528
    int32_t m_nHighlightedKeyword;   // +0x528 guess: name (HighlightUnitsWithKeyword)
    CUtlVector<int32_t> m_vecOverlays; // +0x530 guess: name (kinds of the open full-screen overlays: the round start is 2)

    int32_t HandleDirectInput(const void* pEvent, int32_t nFlags); // src: client.dll:0x6512f0
    int32_t HandleGameInput(const void* pEvent, int32_t nFlags);   // src: client.dll:0x651bf0
    // guess: name; switches the input mode kept at +0x210 and posts the matching UI events (same declaration as the
    //        recorded 0x1573c0_CDAC_UI_Hud_EventSchemaHandlers.cpp)
    void SetInputMode(int nMode, bool bOnlyIfChanged);             // src: client.dll:0x64f1a0
    // src: guess - builds CMsgPlayerOrder at client.dll:0x654ab0. The third explicit
    // argument (r9) is eliminated, and its original type remains unknown.
    void SendPlayerOrder(int order, bool flag, int reserved, int param1, int param2,
                         int param3, int param4, int param5);

    // guess: name; sends the tutorial state's name to the server
    void RequestTutorialState(const DACTutorialDef_State* pState); // src: client.dll:0x654280

    // guess: name; shows the keyword on the local player's board units and keeps it at +0x528
    void HighlightUnitsWithKeyword(int32_t nKeyword);              // src: client.dll:0x65b8c0

    // guess: name; removes the keyword effect from all visible units
    void ClearUnitKeywordHighlight();                              // src: client.dll:0x65ba00

    // guess: name; the item in the slot of this player is dragged at a screen position
    void UpdateItemDrag(class PlayerSlot_t nPlayerSlot, int32_t nItemSlot, float flX, float flY); // src: client.dll:0x655f40

    // guess: name; the unit under the cursor or the controller, -1 for none
    void SetHoveredUnit(int nEntIndex, bool bForce); // src: client.dll:0x655c70

    // guess: names of the order functions (the values are those of EPlayerOrder)
    void StepForward(); // src: client.dll:0x653bf0
    void PauseGame();   // src: client.dll:0x653d60
    void ResumeGame();  // src: client.dll:0x653ed0
    void LoadShareCode(const class CUtlString& strShareCode); // src: client.dll:0x654040
#ifdef PROTOBUF_dac_5fgamemessages_2eproto__INCLUDED
    // An order may be sent for another player when bAllowSpoof is set and the game allows it.
    void SendPlayerOrder(CMsgPlayerOrder& msg, bool bAllowSpoof); // src: client.dll:0x654980
    // No shipped code reads or sets nUnused (work/notes/client.dll-0x654ab0.md). nParam6 is inferred: the frame of the function has room
    // for one more parameter than it reads, and the message has a param6 that no order sets.
    void SendPlayerOrder(EPlayerOrder eOrder, bool bAllowSpoof, int32_t nUnused, int32_t nParam1, int32_t nParam2, int32_t nParam3,
                         int32_t nParam4, int32_t nParam5, int32_t nParam6); // src: client.dll:0x654ab0
#endif

    void Init() override;     // src: client.dll:0x64f040
    void Shutdown() override; // src: client.dll:0x64fb70
    int32_t OnInputEvent(const void* pEvent, int32_t nFlags) override;
};
static_assert(offsetof(CDACInput, m_bCanSendUnits) == 0x199, "CDACInput::m_bCanSendUnits");
static_assert(offsetof(CDACInput, m_nSelectedUnit) == 0x1b0, "CDACInput::m_nSelectedUnit");
static_assert(offsetof(CDACInput, m_nDraggedShopUnit) == 0x1f0, "CDACInput::m_nDraggedShopUnit");
static_assert(offsetof(CDACInput, m_nInputMode) == 0x210, "CDACInput::m_nInputMode");
static_assert(offsetof(CDACInput, m_Sub428) == 0x428, "CDACInput::m_Sub428");
static_assert(offsetof(CDACInput, m_aActionNames) == 0x478, "CDACInput::m_aActionNames");
static_assert(offsetof(CDACInput, m_aActionHandles) == 0x4d8, "CDACInput::m_aActionHandles");
static_assert(offsetof(CDACInput, m_vecOverlays) == 0x530, "CDACInput::m_vecOverlays");

extern CDACInput g_DACInput; // src: client.dll:0x1158aa0 (vtable 0xe2e5c8 stored by the static constructor 0x64e720) // guess: name
