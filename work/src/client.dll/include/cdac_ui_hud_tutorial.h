#pragma once
// CDAC_UI_Hud_Tutorial, the HUD panel that shows the tutorial's messages.
// src: RTTI .?AVCDAC_UI_Hud_Tutorial@@ (vtable client.dll:0xd28e98; bases CUI_Root, CGameEventListener at +0x20),
//      .?AV?$CConCommandMemberAccessor@VCDAC_UI_Hud_Tutorial@@@@ (vtable 0xd26fb0; bases ConCommand, ICommandCallback at
//      +0x60, ICommandCompletionCallback at +0x68); constructor (inlined in the factory client.dll:0x165870)
#include "../../../include/source2/client_ui_root.h"
#include "../../../include/source2/client_command_args.h"
#include "../../../include/source2/tier1/convar.h"

#include "../../../include/source2/tier1/utlstring.h"

extern void ConCommand_Unregister(ConCommand* pCmd); // src: client.dll:0xbfadb0

struct KeyValues3;
class CMsgGameModeState;
struct DACTutorialDef_State; // RTTI .?AUDACTutorialDef_State@@

class ICommandCompletionCallback {
public:
    virtual int32_t CommandCompletionCallback(const char* pszPartial, CUtlVector<CUtlString>& commands) = 0;
};

// src: public Source SDK tier1/convar.h CConCommandMemberAccessor (owner and the two member functions follow the bases)
template <class T>
class CConCommandMemberAccessor : public ConCommand, public ICommandCallback, public ICommandCompletionCallback {
public:
    typedef void (T::*FnMemberCommandCallback_t)(const CCommandContext& context, const CCommand& command);
    typedef int32_t (T::*FnMemberCommandCompletionCallback_t)(const char* pszPartial, CUtlVector<CUtlString>& commands);

    CConCommandMemberAccessor(T* owner, const char* name, FnMemberCommandCallback_t callback,
                              const char* help, uint64_t flags = 0, FnMemberCommandCompletionCallback_t completion = nullptr)
        : ConCommand(name, this, help, flags, completion ? this : nullptr),
          m_pOwner(owner), m_Func(callback), m_CompletionFunc(completion) {}

    void CommandCallback(const CCommandContext& context, const CCommand& command) override;
    int32_t CommandCompletionCallback(const char* pszPartial, CUtlVector<CUtlString>& commands) override;

    ~CConCommandMemberAccessor() override { ConCommand_Unregister(this); }

    T* m_pOwner;                                      // +0x70
    FnMemberCommandCallback_t m_Func;                 // +0x78
    FnMemberCommandCompletionCallback_t m_CompletionFunc; // +0x88
};

// guess: member and method names
class CDAC_UI_Hud_Tutorial : public CUI_Root {
public:
    CDAC_UI_Hud_Tutorial(panorama::CPanel2D* pParent, const char* pszID);
    void RegisterEvents(); // src: guess - client.dll:0x165c30 registers the tutorial handlers

    // src: str "dac_tutorial_force_state_by_name", "Force the tutorial into a specific state by name."
    ~CDAC_UI_Hud_Tutorial() override = default; // src: client.dll:0x165ae0
    void ForceStateByName(const CCommandContext& context, const CCommand& args); // src: client.dll:0x165a00
    bool OnGameModeStateReceived(const CMsgGameModeState& msgState); // src: guess - client.dll:0x166230
    bool OnTutorialRandomNumber(int nMax); // src: client.dll:0x166890 (event "DACTutorialRandomNumber", type 0x10a8dc4)
    // Handlers registered by 0x165c30; guess: names, from the event names
    bool OnTutorialShowInstruction(const char* pszToken, float flDuration); // src: client.dll:0x166490 event "DACTutorialShowInstruction"
    bool OnTutorialSetHUDClassEnabled(const char* pszClass, const char* pszPanelID, bool bEnabled); // src: client.dll:0x166680 event "DACTutorialSetHUDClassEnabled"
    bool OnHudUpdate(); // src: client.dll:0x166b40 event "DACHudUpdate"
    bool OnTutorialFinished(); // src: client.dll:0x166110 event "DACTutorialFinished"
    bool OnMatchStateChanged(const struct DACMatchStateChange_t& change); // src: client.dll:0x166770 event "DACMatchStateChanged"
    bool OnSwitchToGame(); // src: client.dll:0x166ab0 event "DACSwitchToGame" (0x10a8f84)
    void UpdateState();             // src: client.dll:0x166d20; guess: name
    void QueuePanoramaEvents(const KeyValues3* events); // src: guess - client.dll:0x166290 reads event strings and delays
    void SendDelayedEvents();       // src: client.dll:0x167540; guess: name
    void UpdateDebugText();         // src: client.dll:0x167690; guess: name (compares +0x108)
    // Handler of a UI event registered by 0x165c30 and called by three other handlers of the panel.
    bool OnTutorialTrigger(const char* pszTrigger, const char* pszTriggerArg); // src: client.dll:0x1668e0
    bool OnTutorialRerollShop(); // src: guess - DACTutorialRerollShop at client.dll:0x1679b0

    struct DelayedEvent_t { // guess: names; 16-byte elements; the destructor 0x165ae0 calls 0xaf4d00 on those whose first word is set
        CUtlString m_strEvent; // +0x00 the text of the UI event (0x1675a0)
        float m_flTime;        // +0x08 when it is sent
        bool m_bSent;          // +0x0c
    };

    CConCommandMemberAccessor<CDAC_UI_Hud_Tutorial> m_ForceStateCommand; // +0x50
    CUtlVector<DelayedEvent_t> m_vecDelayedEvents;                            // +0xe8
    const DACTutorialDef_State* m_pCurrentState;                         // +0x100
    const DACTutorialDef_State* m_pNextState;                            // +0x108 the state found by a trigger (0x166960)
    // src: guess - character-by-character text reveal at 0x166b4f, initialized at 0x1664b6.
    int m_nCharacterBytes;                       // +0x110
    char* m_pNextCharacter;                      // +0x118
    CUtlString m_strVisibleText;                 // +0x120
    double m_flLastUpdate;                       // +0x128
    double m_flLastCharacterTime;                // +0x130
    double m_flLastTextUpdate;                   // +0x138
    double m_flTextDuration;                     // +0x140
    double m_flCharacterInterval;                // +0x148
    // src: str - panel lookups at 0x165f95, 0x165fbe and 0x165fe3.
    panorama::CLabel* m_pRickyText;              // +0x150
    panorama::CLabel* m_pRickyTextHidden;        // +0x158
    panorama::CLabel* m_pDebugTutorialText;      // +0x160
    bool m_bAnimateText;                         // +0x168
};
static_assert(sizeof(CDAC_UI_Hud_Tutorial) == 0x170, "tutorial panel size");
static_assert(offsetof(CDAC_UI_Hud_Tutorial, m_ForceStateCommand) == 0x50, "CDAC_UI_Hud_Tutorial::m_ForceStateCommand");
static_assert(offsetof(CDAC_UI_Hud_Tutorial, m_vecDelayedEvents) == 0xe8, "CDAC_UI_Hud_Tutorial::m_vecDelayedEvents");
static_assert(offsetof(CDAC_UI_Hud_Tutorial, m_pCurrentState) == 0x100, "CDAC_UI_Hud_Tutorial::m_pCurrentState");
