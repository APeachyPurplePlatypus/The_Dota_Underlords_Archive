// src: RTTI (.?AVCDAC_UI_NonoGram_Puzzle@@) + str "file://{resources}/layout/dac_ui_nonogram_puzzle.xml"
// client.dll:0x197240 (406 B) - CDAC_UI_NonoGram_Puzzle::CDAC_UI_NonoGram_Puzzle
#define PANORAMA_GAME_INLINE_NEW
#include "include/p5_dac_ui_panels.h"
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlstring.h"

struct IUIPanelLayoutFindView {
    panorama::IUIPanel* FindChildInLayoutFile(const char* pszID) {
        using Fn = panorama::IUIPanel* (*)(IUIPanelLayoutFindView*, const char*);
        return (*reinterpret_cast<Fn**>(this))[48](this, pszID); // slot 48 (+0x180)
    }
};

extern panorama::CPanoramaSymbol g_Event_NonoGram_10a8fb8; // src: client.dll:0x10a8fb8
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

// src: guess - second call site representing the 9 shipped callers of 0x10ef80
ChallengeIDRet_t QueryWeeklyChallengeID_Caller(CDACChallengeMgr* pMgr) {
    return pMgr->GetWeeklyChallengeID();
}

// guess: self-zeroing uint16_t challenge id member
class DACChallengeID_t {
public:
    DACChallengeID_t() : m_nValue(0) {}
    uint16_t m_nValue;
};
static_assert(sizeof(DACChallengeID_t) == 2, "DACChallengeID_t size");

class CDAC_UI_NonoGram_Puzzle : public panorama::CPanel2D {
public:
    CDAC_UI_NonoGram_Puzzle(panorama::CPanel2D* pParent, const char* pchPanelID);
    virtual ~CDAC_UI_NonoGram_Puzzle() override;

    bool OnEvent10a8fb8();                 // src: client.dll:0x198020
    void LoadChallenge(uint16_t nChallengeID); // src: client.dll:0x1974f0

    panorama::CPanel2D* m_pPuzzleContainer; // +0x20 child "PuzzleContainer"
    panorama::CPanel2D* m_pRowHeaders;      // +0x28 child "RowHeaders"
    panorama::CPanel2D* m_pColumnHeaders;   // +0x30 child "ColumnHeaders"
    panorama::CPanel2D* m_pSolvedPicture;   // +0x38 child "SolvedPicture"
    CUtlString m_strField40;                // +0x40
    CUtlString m_strField48;                // +0x48
    int32_t m_nLastRow;                     // +0x50
    int32_t m_nLastColumn;                  // +0x54
    DACChallengeID_t m_ChallengeID;         // +0x58
};
static_assert(offsetof(CDAC_UI_NonoGram_Puzzle, m_ChallengeID) == 0x58, "m_ChallengeID");
static_assert(sizeof(CDAC_UI_NonoGram_Puzzle) == 0x60, "CDAC_UI_NonoGram_Puzzle size");

CDAC_UI_NonoGram_Puzzle::CDAC_UI_NonoGram_Puzzle(panorama::CPanel2D* pParent, const char* pchPanelID)
    : panorama::CPanel2D(pParent, pchPanelID)
    , m_pPuzzleContainer(nullptr)
    , m_pRowHeaders(nullptr)
    , m_pColumnHeaders(nullptr)
    , m_pSolvedPicture(nullptr)
    , m_strField40("")
    , m_strField48("")
{
    m_nLastRow = -1;
    m_nLastColumn = -1;
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_nonogram_puzzle.xml", false, false);
    RegisterEventHandler(g_Event_NonoGram_10a8fb8, this, this, &CDAC_UI_NonoGram_Puzzle::OnEvent10a8fb8);
    panorama::IUIPanel* pChild;
    pChild = reinterpret_cast<IUIPanelLayoutFindView*>(m_pPanel)->FindChildInLayoutFile("PuzzleContainer");
    m_pPuzzleContainer = pChild ? static_cast<panorama::CPanel2D*>(pChild->ClientPtr()) : nullptr;
    pChild = reinterpret_cast<IUIPanelLayoutFindView*>(m_pPanel)->FindChildInLayoutFile("RowHeaders");
    m_pRowHeaders = pChild ? static_cast<panorama::CPanel2D*>(pChild->ClientPtr()) : nullptr;
    pChild = reinterpret_cast<IUIPanelLayoutFindView*>(m_pPanel)->FindChildInLayoutFile("ColumnHeaders");
    m_pColumnHeaders = pChild ? static_cast<panorama::CPanel2D*>(pChild->ClientPtr()) : nullptr;
    pChild = reinterpret_cast<IUIPanelLayoutFindView*>(m_pPanel)->FindChildInLayoutFile("SolvedPicture");
    m_pSolvedPicture = pChild ? static_cast<panorama::CPanel2D*>(pChild->ClientPtr()) : nullptr;
    if (!g_pSingletonGuard_1131b20)
        InitSingleton_10c150();
    m_ChallengeID.m_nValue = g_pSingletonGuard_1131b20->GetWeeklyChallengeID().m_nValue;
    LoadChallenge(m_ChallengeID.m_nValue);
}
