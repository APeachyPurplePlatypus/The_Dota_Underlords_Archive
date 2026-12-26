// src: RTTI (.?AVCDAC_UI_MatchOverScreen@@, .?AV?$CConCommandMemberAccessor@VCDAC_UI_MatchOverScreen@@@@, .?AVCPanel2D@panorama@@) + str "dac_show_match_over_screen", "Show the game match over screen", "file://{resources}/layout/dac_ui_match_over.xml"
// client.dll:0x186220 (388 B) - CreatePanel_CDAC_UI_MatchOverScreen
#define PANORAMA_GAME_INLINE_NEW
#include "include/p5_dac_ui_panels.h"
#include "source2/legacy/concommand.h"

extern panorama::CPanoramaSymbol g_SymMatchOverEvt0; // client.dll:0x10a8ef0
extern panorama::CPanoramaSymbol g_SymMatchOverEvt1; // client.dll:0x10a8ef4

class ICommandCallback {
public:
    virtual void CommandCallback(const CCommandContext& context, const CCommand& command) = 0;
};

class ICommandCompletionCallback {
public:
    virtual int CommandCompletionCallback(const char* pPartial, CUtlVector<CUtlString>& commands) = 0;
};

template <class T>
class CConCommandMemberAccessor : public ConCommand, public ICommandCallback, public ICommandCompletionCallback {
public:
    CConCommandMemberAccessor(T* pOwner, const char* pName,
                              void (T::*pfnCallback)(const CCommand&),
                              const char* pHelpString = 0, uint64_t flags = 0,
                              int (T::*pfnCompletionCallback)(const char*, CUtlVector<CUtlString>&) = 0)
        : ConCommand(pName, this, pHelpString, flags, pfnCompletionCallback ? this : nullptr)
    {
        m_pfnCompletionCallback = pfnCompletionCallback;
        m_pfnCommandCallback = pfnCallback;
        m_pOwner = pOwner;
    }

    virtual ~CConCommandMemberAccessor() override;
    virtual void CommandCallback(const CCommandContext& context, const CCommand& command) override {
        (m_pOwner->*m_pfnCommandCallback)(command);
    }
    virtual int CommandCompletionCallback(const char* pPartial, CUtlVector<CUtlString>& commands) override {
        return m_pfnCompletionCallback ? (m_pOwner->*m_pfnCompletionCallback)(pPartial, commands) : 0;
    }

    T* m_pOwner;
    void (T::*m_pfnCommandCallback)(const CCommand&);
    int (T::*m_pfnCompletionCallback)(const char*, CUtlVector<CUtlString>&);
};

class CDAC_UI_MatchOverScreen : public panorama::CPanel2D {
public:
    CDAC_UI_MatchOverScreen(panorama::CPanel2D* pParent, const char* pchPanelID);
    virtual ~CDAC_UI_MatchOverScreen() override;

    void ShowMatchOverScreen(const CCommand& args); // client.dll:0x186440
    bool OnMatchOverEvent0();                       // client.dll:0x186510
    bool OnMatchOverEvent1();                       // client.dll:0x186530

    CConCommandMemberAccessor<CDAC_UI_MatchOverScreen> m_CmdShowMatchOver; // +0x20..+0xa7
};
static_assert(sizeof(CDAC_UI_MatchOverScreen) == 0xa8, "CDAC_UI_MatchOverScreen size");

inline CDAC_UI_MatchOverScreen::CDAC_UI_MatchOverScreen(panorama::CPanel2D* pParent, const char* pchPanelID)
    : panorama::CPanel2D(pParent, pchPanelID)
    , m_CmdShowMatchOver(this, "dac_show_match_over_screen", &CDAC_UI_MatchOverScreen::ShowMatchOverScreen, "Show the game match over screen", 2)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_match_over.xml", false, false);
    RegisterForUnhandledEvent(g_SymMatchOverEvt0, this, &CDAC_UI_MatchOverScreen::OnMatchOverEvent0);
    RegisterForUnhandledEvent(g_SymMatchOverEvt1, this, &CDAC_UI_MatchOverScreen::OnMatchOverEvent1);
}

panorama::CPanel2D* CreatePanel_CDAC_UI_MatchOverScreen(const char* pchPanelID, panorama::IUIPanel* pParent) {
    return new CDAC_UI_MatchOverScreen(pParent ? static_cast<panorama::CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}
