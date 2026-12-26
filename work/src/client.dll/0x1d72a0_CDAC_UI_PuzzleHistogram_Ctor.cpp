// src: RTTI (.?AVCDAC_UI_PuzzleHistogram@@) + str "file://{resources}/layout/dac_ui_puzzle_histogram.xml"
// client.dll:0x1d72a0 (575 B) - CDAC_UI_PuzzleHistogram::CDAC_UI_PuzzleHistogram
#define PANORAMA_GAME_INLINE_NEW
#include "include/p5_dac_ui_panels.h"
#include "source2/tier1/utlhashmaplarge.h"

extern panorama::CPanoramaSymbol g_Event_DACPuzzleHistogramDataUpdated; // src: client.dll:0x10a9260
extern panorama::CPanoramaSymbol g_Event_DACPuzzleHistogramSelectTab;   // src: client.dll:0x10a9264
extern panorama::CPanoramaSymbol g_Event_SteamLeaderboardUpdated;       // src: client.dll:0x10ae1c0

// Event symbol g_Event_DACMatchStateChanged declared in p5_dac_ui_panels.h (client.dll:0x10a8f10).

// Out-of-line CUtlHashMapLarge<int32_t, bool>::InsertInternal (client.dll:0x1ff150).
extern template int32_t CUtlHashMapLarge<int32_t, bool>::InsertInternal(
    const int32_t& key, const bool& insert, EUtlHashMapInsertMode eMode);

// guess: struct name; self-zeroing adjacent pair (+0x20, +0x24) matching shipped store order before m_mapTabData.
struct PuzzleHistSelection {
    PuzzleHistSelection() : m_unPuzzleID(0), m_nSelectedTab(0) {}
    uint32_t m_unPuzzleID;   // +0x00 (puzzle_leaderboard_*_%u)
    int32_t m_nSelectedTab;  // +0x04 (1=NetWorth, 2=Duration, 3=Survival, 4=Units)
};

class CDAC_UI_PuzzleHistogram : public panorama::CPanel2D {
public:
    CDAC_UI_PuzzleHistogram(panorama::CPanel2D* pParent, const char* pchPanelID);
    virtual ~CDAC_UI_PuzzleHistogram() override;

    bool OnDataUpdated();              // src: client.dll:0x1d8b90
    bool OnSelectTab();                // src: client.dll:0x1d8ba0
    bool OnSteamLeaderboardUpdated();  // src: client.dll:0x1d8c10
    bool OnMatchStateChanged();        // src: client.dll:0x1d8cc0

    PuzzleHistSelection m_Selection;                // +0x20..+0x28
    CUtlHashMapLarge<int32_t, bool> m_mapTabData;   // +0x28..+0x80 (guess: name; shares dtor 0x0b8940)
    CUtlHashMapLarge<int32_t, bool> m_mapTabDirty;  // +0x80..+0xd8 (guess: name; Insert 1..4 -> true via 0x1ff150)
};
static_assert(sizeof(CDAC_UI_PuzzleHistogram) == 0xd8, "CDAC_UI_PuzzleHistogram size");

CDAC_UI_PuzzleHistogram::CDAC_UI_PuzzleHistogram(panorama::CPanel2D* pParent, const char* pchPanelID)
    : panorama::CPanel2D(pParent, pchPanelID)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_puzzle_histogram.xml", false, false);
    RegisterForUnhandledEvent(g_Event_DACPuzzleHistogramDataUpdated, this, &CDAC_UI_PuzzleHistogram::OnDataUpdated);
    RegisterForUnhandledEvent(g_Event_DACPuzzleHistogramSelectTab, this, &CDAC_UI_PuzzleHistogram::OnSelectTab);
    RegisterForUnhandledEvent(g_Event_SteamLeaderboardUpdated, this, &CDAC_UI_PuzzleHistogram::OnSteamLeaderboardUpdated);
    RegisterForUnhandledEvent(g_Event_DACMatchStateChanged, this, &CDAC_UI_PuzzleHistogram::OnMatchStateChanged);
    m_mapTabDirty.Insert(1, true);
    m_mapTabDirty.Insert(2, true);
    m_mapTabDirty.Insert(3, true);
    m_mapTabDirty.Insert(4, true);
}