// src: RTTI (.?AVCDAC_UI_Weekly_Challenge@@) + str "file://{resources}/layout/dac_ui_weekly_challenge.xml"
// client.dll:0x23dca0 (965 B) - CDAC_UI_Weekly_Challenge::CDAC_UI_Weekly_Challenge
#define PANORAMA_GAME_INLINE_NEW
#include "include/p5_dac_ui_panels.h"
#include "source2/tier1/utlmap.h"

struct IUIPanelLayoutFindView {
    panorama::IUIPanel* FindChildInLayoutFile(const char* pszID) {
        using Fn = panorama::IUIPanel* (*)(IUIPanelLayoutFindView*, const char*);
        return (*reinterpret_cast<Fn**>(this))[48](this, pszID); // slot 48 (+0x180)
    }
};

extern panorama::CPanoramaSymbol g_Event_WC_10a9694; // src: client.dll:0x10a9694
extern panorama::CPanoramaSymbol g_Event_WC_10a9698; // src: client.dll:0x10a9698
extern panorama::CPanoramaSymbol g_Event_WC_10a969c; // src: client.dll:0x10a969c
extern panorama::CPanoramaSymbol g_Event_WC_10a96a4; // src: client.dll:0x10a96a4
extern panorama::CPanoramaSymbol g_Event_WC_10a96a8; // src: client.dll:0x10a96a8
extern panorama::CPanoramaSymbol g_Event_WC_10a96ac; // src: client.dll:0x10a96ac
extern panorama::CPanoramaSymbol g_Event_WC_10a96a0; // src: client.dll:0x10a96a0
extern panorama::CPanoramaSymbol g_Event_WC_10a8f90; // src: client.dll:0x10a8f90
extern panorama::CPanoramaSymbol g_Event_WC_10a8b08; // src: client.dll:0x10a8b08
extern panorama::CPanoramaSymbol g_Event_WC_10a8900; // src: client.dll:0x10a8900
extern panorama::CPanoramaSymbol g_Event_WC_10a8b0c; // src: client.dll:0x10a8b0c

extern void InitSingleton_10c150(); // src: client.dll:0x10c150

// guess: 16-bit challenge id returned via hidden out parameter (non-trivial ctor) in 0x10ef80
struct ChallengeIDRet_t {
    ChallengeIDRet_t() : m_nValue(0) {}
    uint16_t m_nValue;
};

struct WeeklyChallengeEntry_t {
    uint16_t m_nChallengeID;
    uint16_t m_nFlags;
    void* m_pData;
};

extern bool WeeklyChallengeLessFunc(const uint16_t& a, const uint16_t& b); // src: guess
extern uint16_t g_nCurrentWeekKey_1199548; // src: client.dll:0x1199548
extern void PopulateWeeklyChallenges(CUtlMap<uint16_t, WeeklyChallengeEntry_t>* pMap); // src: guess

struct CDACChallengeMgr {
    ChallengeIDRet_t GetWeeklyChallengeID();
};
extern CDACChallengeMgr* g_pSingletonGuard_1131b20; // src: client.dll:0x1131b20

// src: guess - model of client.dll:0x10ef80 whose /GL WPO strips unused this (rcx)
ChallengeIDRet_t CDACChallengeMgr::GetWeeklyChallengeID() {
    static CUtlMap<uint16_t, WeeklyChallengeEntry_t> s_map(0, 0, &WeeklyChallengeLessFunc);
    ChallengeIDRet_t ret;
    if (s_map.Count() == 0)
        PopulateWeeklyChallenges(&s_map);
    unsigned short idx = s_map.Find(g_nCurrentWeekKey_1199548);
    if (idx != s_map.InvalidIndex())
        ret.m_nValue = s_map.Element(idx).m_nChallengeID;
    return ret;
}

// src: guess - second call site representing the shipped callers of 0x10ef80
ChallengeIDRet_t QueryWeeklyChallengeID_Caller(CDACChallengeMgr* pMgr) {
    return pMgr->GetWeeklyChallengeID();
}

// guess: weekly challenge state block (+0x38..+0x78)
class DACChallengeID_t {
public:
    DACChallengeID_t() : m_nValue(0) {}
    uint16_t m_nValue;
};
static_assert(sizeof(DACChallengeID_t) == 2, "DACChallengeID_t size");

struct WeeklyChallengeStats_t {
    uint32_t m_nField0;
    uint32_t m_nField4;
    uint32_t m_nField8;
    uint32_t m_nFieldC;
    uint32_t m_nUninit10;
    WeeklyChallengeStats_t() : m_nField0(0), m_nField4(0), m_nField8(0), m_nFieldC(0) {}
};

struct WeeklyChallengeState_t {
    void* m_pField0;
    void* m_pField8;
    int32_t m_nField10;
    void* m_pField18;
    void* m_pField20;
    WeeklyChallengeState_t() : m_pField0(nullptr), m_pField8(nullptr), m_nField10(0), m_pField18(nullptr), m_pField20(nullptr) {}
};

class CDAC_UI_Weekly_Challenge : public panorama::CPanel2D {
public:
    CDAC_UI_Weekly_Challenge(panorama::CPanel2D* pParent, const char* pchPanelID);
    virtual ~CDAC_UI_Weekly_Challenge() override;

    bool OnEvent10a9694(); // src: client.dll:0x23e180
    bool OnEvent10a9698(); // src: client.dll:0x23fad0
    bool OnEvent10a969c(); // src: client.dll:0x23fd40
    bool OnEvent10a96a4(); // src: client.dll:0x23ffc0
    bool OnEvent10a96a8(); // src: client.dll:0x240490
    bool OnEvent10a96ac(); // src: client.dll:0x2406d0
    bool OnEvent10a96a0(); // src: client.dll:0x2405f0
    bool OnEvent10a8f90(); // src: client.dll:0x2409a0
    bool OnEvent10a8b08(); // src: client.dll:0x240db0 (ICF)
    bool OnEvent10a8900(); // src: client.dll:0x240db0 (ICF)
    bool OnEvent10a8b0c(); // src: client.dll:0x240db0 (ICF)
    void LoadChallenge(uint16_t nChallengeID); // src: client.dll:0x242270

    panorama::CPanel2D* m_pPuzzleHistogram;      // +0x20 child "PuzzleHistogram"
    panorama::CLabel* m_pTimeRemainingLabel;     // +0x28 child "TimeRemainingLabel"
    panorama::CPanel2D* m_pNonoGramPuzzle;       // +0x30 child "NonoGramPuzzle"
    DACChallengeID_t m_ChallengeID;              // +0x38
    WeeklyChallengeStats_t m_Stats;              // +0x3c..+0x50
    WeeklyChallengeState_t m_State;              // +0x50..+0x78
};
static_assert(offsetof(CDAC_UI_Weekly_Challenge, m_ChallengeID) == 0x38, "m_ChallengeID");
static_assert(offsetof(CDAC_UI_Weekly_Challenge, m_Stats) == 0x3c, "m_Stats");
static_assert(offsetof(CDAC_UI_Weekly_Challenge, m_State) == 0x50, "m_State");
static_assert(sizeof(CDAC_UI_Weekly_Challenge) == 0x78, "CDAC_UI_Weekly_Challenge size");

CDAC_UI_Weekly_Challenge::CDAC_UI_Weekly_Challenge(panorama::CPanel2D* pParent, const char* pchPanelID)
    : panorama::CPanel2D(pParent, pchPanelID)
    , m_pPuzzleHistogram(nullptr)
    , m_pTimeRemainingLabel(nullptr)
    , m_pNonoGramPuzzle(nullptr)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_weekly_challenge.xml", false, false);
    RegisterForUnhandledEvent(g_Event_WC_10a9694, this, &CDAC_UI_Weekly_Challenge::OnEvent10a9694);
    RegisterForUnhandledEvent(g_Event_WC_10a9698, this, &CDAC_UI_Weekly_Challenge::OnEvent10a9698);
    RegisterForUnhandledEvent(g_Event_WC_10a969c, this, &CDAC_UI_Weekly_Challenge::OnEvent10a969c);
    RegisterForUnhandledEvent(g_Event_WC_10a96a4, this, &CDAC_UI_Weekly_Challenge::OnEvent10a96a4);
    RegisterForUnhandledEvent(g_Event_WC_10a96a8, this, &CDAC_UI_Weekly_Challenge::OnEvent10a96a8);
    RegisterForUnhandledEvent(g_Event_WC_10a96ac, this, &CDAC_UI_Weekly_Challenge::OnEvent10a96ac);
    RegisterForUnhandledEvent(g_Event_WC_10a96a0, this, &CDAC_UI_Weekly_Challenge::OnEvent10a96a0);
    RegisterForUnhandledEvent(g_Event_WC_10a8f90, this, &CDAC_UI_Weekly_Challenge::OnEvent10a8f90);
    RegisterForUnhandledEvent(g_Event_WC_10a8b08, this, &CDAC_UI_Weekly_Challenge::OnEvent10a8b08);
    RegisterForUnhandledEvent(g_Event_WC_10a8900, this, &CDAC_UI_Weekly_Challenge::OnEvent10a8900);
    RegisterForUnhandledEvent(g_Event_WC_10a8b0c, this, &CDAC_UI_Weekly_Challenge::OnEvent10a8b0c);
    panorama::IUIPanel* pChild;
    pChild = reinterpret_cast<IUIPanelLayoutFindView*>(m_pPanel)->FindChildInLayoutFile("PuzzleHistogram");
    m_pPuzzleHistogram = pChild ? static_cast<panorama::CPanel2D*>(pChild->ClientPtr()) : nullptr;
    pChild = reinterpret_cast<IUIPanelLayoutFindView*>(m_pPanel)->FindChildInLayoutFile("NonoGramPuzzle");
    m_pNonoGramPuzzle = pChild ? static_cast<panorama::CPanel2D*>(pChild->ClientPtr()) : nullptr;
    pChild = reinterpret_cast<IUIPanelLayoutFindView*>(m_pPanel)->FindChildInLayoutFile("TimeRemainingLabel");
    m_pTimeRemainingLabel = dynamic_cast<panorama::CLabel*>(pChild ? static_cast<panorama::CPanel2D*>(pChild->ClientPtr()) : nullptr);
    if (!g_pSingletonGuard_1131b20)
        InitSingleton_10c150();
    LoadChallenge(g_pSingletonGuard_1131b20->GetWeeklyChallengeID().m_nValue);
}
