// src: client.dll batch 15 (gem-w4 r7) - 18 single-chunk 139 B CDAC_UI_* factories < 0xae0000 (+2,502 B)
// Compiled with canonical game recipe:
//   --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void v00();
    virtual void* Alloc(size_t nSize); // slot 1 (+0x08)
    virtual void* Realloc(void* pMem, size_t nSize);
    virtual void Free(void* pMem);
};
extern "C" {
__declspec(dllimport) extern IMemAlloc* g_pMemAlloc; // src: client.dll:imp:tier0.dll!g_pMemAlloc
}

inline void* operator new(size_t nSize) noexcept { return g_pMemAlloc->Alloc(nSize); }
inline void operator delete(void* pMem) noexcept { g_pMemAlloc->Free(pMem); }

class IPanelBatch15 {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006();
    virtual void* GetPanel(); // slot 7 (+0x38)
};

// src: RTTI .?AVCDAC_UI_AvatarImage@@ (client.dll:0x113400, ctor 0x113490, size 0xa8)
class CDAC_UI_AvatarImage {
public:
    CDAC_UI_AvatarImage(void* pParentPanel, void* pContext);
    uint64_t m_Body[0xa8 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0xa8 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_UI_Banner_Paintin@@ (client.dll:0x1145b0, ctor 0x114be0, size 0x60)
class CDAC_UI_Banner_Paintin {
public:
    CDAC_UI_Banner_Paintin(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x60 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x60 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_UI_MiniProfile@@ (client.dll:0x186960, ctor 0x186d50, size 0x68)
class CDAC_UI_MiniProfile {
public:
    CDAC_UI_MiniProfile(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x68 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x68 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_UI_NonoGram_Puzzle@@ (client.dll:0x1971b0, ctor 0x197240, size 0x60)
class CDAC_UI_NonoGram_Puzzle {
public:
    CDAC_UI_NonoGram_Puzzle(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x60 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x60 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_UI_NotificationContainer@@ (client.dll:0x199250, ctor 0x1992e0, size 0xb0)
class CDAC_UI_NotificationContainer {
public:
    CDAC_UI_NotificationContainer(void* pParentPanel, void* pContext);
    uint64_t m_Body[0xb0 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0xb0 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_UI_Notifications@@ (client.dll:0x19f0e0, ctor 0x19f170, size 0x50)
class CDAC_UI_Notifications {
public:
    CDAC_UI_Notifications(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x50 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x50 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_UI_ParticleProgressBar@@ (client.dll:0x1a1cc0, ctor 0x1a1d50, size 0x50)
class CDAC_UI_ParticleProgressBar {
public:
    CDAC_UI_ParticleProgressBar(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x50 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x50 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_UI_Poster_BattlePass_Level@@ (client.dll:0x1d3950, ctor 0x1d39e0, size 0x30)
class CDAC_UI_Poster_BattlePass_Level {
public:
    CDAC_UI_Poster_BattlePass_Level(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x30 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x30 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_UI_PostGame_Stats_Overview@@ (client.dll:0x1d5710, ctor 0x1d57a0, size 0xc0)
class CDAC_UI_PostGame_Stats_Overview {
public:
    CDAC_UI_PostGame_Stats_Overview(void* pParentPanel, void* pContext);
    uint64_t m_Body[0xc0 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0xc0 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_UI_PuzzleHistogram@@ (client.dll:0x1d6c20, ctor 0x1d72a0, size 0xd8)
class CDAC_UI_PuzzleHistogram {
public:
    CDAC_UI_PuzzleHistogram(void* pParentPanel, void* pContext);
    uint64_t m_Body[0xd8 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0xd8 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_UI_Puzzle_Shop@@ (client.dll:0x1db5c0, ctor 0x1dc2b0, size 0xe0)
class CDAC_UI_Puzzle_Shop {
public:
    CDAC_UI_Puzzle_Shop(void* pParentPanel, void* pContext);
    uint64_t m_Body[0xe0 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0xe0 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_UI_RewardItemScenePanel@@ (client.dll:0x1e21e0, ctor 0x1e2270, size 0x168)
class CDAC_UI_RewardItemScenePanel {
public:
    CDAC_UI_RewardItemScenePanel(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x168 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x168 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_UI_RoundOverScreen@@ (client.dll:0x1e5fc0, ctor 0x1e6b60, size 0x158)
class CDAC_UI_RoundOverScreen {
public:
    CDAC_UI_RoundOverScreen(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x158 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x158 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_UI_RoundStart@@ (client.dll:0x1ea800, ctor 0x1eb2a0, size 0x58)
class CDAC_UI_RoundStart {
public:
    CDAC_UI_RoundStart(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x58 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x58 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_UI_ScenePanel@@ (client.dll:0x1ecdd0, ctor 0x1ecea0, size 0x88)
class CDAC_UI_ScenePanel {
public:
    CDAC_UI_ScenePanel(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x88 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x88 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_UI_Scoreboard@@ (client.dll:0x1f45e0, ctor 0x1f4b30, size 0x100)
class CDAC_UI_Scoreboard {
public:
    CDAC_UI_Scoreboard(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x100 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x100 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_UI_SettingsEnumDropDown@@ (client.dll:0x1fd150, ctor 0x1fd7e0, size 0x70)
class CDAC_UI_SettingsEnumDropDown {
public:
    CDAC_UI_SettingsEnumDropDown(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x70 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x70 (only ctor factory is matched here)
};

// src: RTTI .?AVCDAC_UI_SettingsKeyBinder@@ (client.dll:0x202600, ctor 0x202840, size 0x58)
class CDAC_UI_SettingsKeyBinder {
public:
    CDAC_UI_SettingsKeyBinder(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x58 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x58 (only ctor factory is matched here)
};

CDAC_UI_AvatarImage* CreateDAC_UI_AvatarImage(void* pContext, IPanelBatch15* pParent) { // src: RTTI - client.dll:0x113400
    return new CDAC_UI_AvatarImage(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_Banner_Paintin* CreateDAC_UI_Banner_Paintin(void* pContext, IPanelBatch15* pParent) { // src: RTTI - client.dll:0x1145b0
    return new CDAC_UI_Banner_Paintin(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_MiniProfile* CreateDAC_UI_MiniProfile(void* pContext, IPanelBatch15* pParent) { // src: RTTI - client.dll:0x186960
    return new CDAC_UI_MiniProfile(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_NonoGram_Puzzle* CreateDAC_UI_NonoGram_Puzzle(void* pContext, IPanelBatch15* pParent) { // src: RTTI - client.dll:0x1971b0
    return new CDAC_UI_NonoGram_Puzzle(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_NotificationContainer* CreateDAC_UI_NotificationContainer(void* pContext, IPanelBatch15* pParent) { // src: RTTI - client.dll:0x199250
    return new CDAC_UI_NotificationContainer(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_Notifications* CreateDAC_UI_Notifications(void* pContext, IPanelBatch15* pParent) { // src: RTTI - client.dll:0x19f0e0
    return new CDAC_UI_Notifications(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_ParticleProgressBar* CreateDAC_UI_ParticleProgressBar(void* pContext, IPanelBatch15* pParent) { // src: RTTI - client.dll:0x1a1cc0
    return new CDAC_UI_ParticleProgressBar(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_Poster_BattlePass_Level* CreateDAC_UI_Poster_BattlePass_Level(void* pContext, IPanelBatch15* pParent) { // src: RTTI - client.dll:0x1d3950
    return new CDAC_UI_Poster_BattlePass_Level(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_PostGame_Stats_Overview* CreateDAC_UI_PostGame_Stats_Overview(void* pContext, IPanelBatch15* pParent) { // src: RTTI - client.dll:0x1d5710
    return new CDAC_UI_PostGame_Stats_Overview(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_PuzzleHistogram* CreateDAC_UI_PuzzleHistogram(void* pContext, IPanelBatch15* pParent) { // src: RTTI - client.dll:0x1d6c20
    return new CDAC_UI_PuzzleHistogram(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_Puzzle_Shop* CreateDAC_UI_Puzzle_Shop(void* pContext, IPanelBatch15* pParent) { // src: RTTI - client.dll:0x1db5c0
    return new CDAC_UI_Puzzle_Shop(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_RewardItemScenePanel* CreateDAC_UI_RewardItemScenePanel(void* pContext, IPanelBatch15* pParent) { // src: RTTI - client.dll:0x1e21e0
    return new CDAC_UI_RewardItemScenePanel(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_RoundOverScreen* CreateDAC_UI_RoundOverScreen(void* pContext, IPanelBatch15* pParent) { // src: RTTI - client.dll:0x1e5fc0
    return new CDAC_UI_RoundOverScreen(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_RoundStart* CreateDAC_UI_RoundStart(void* pContext, IPanelBatch15* pParent) { // src: RTTI - client.dll:0x1ea800
    return new CDAC_UI_RoundStart(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_ScenePanel* CreateDAC_UI_ScenePanel(void* pContext, IPanelBatch15* pParent) { // src: RTTI - client.dll:0x1ecdd0
    return new CDAC_UI_ScenePanel(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_Scoreboard* CreateDAC_UI_Scoreboard(void* pContext, IPanelBatch15* pParent) { // src: RTTI - client.dll:0x1f45e0
    return new CDAC_UI_Scoreboard(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_SettingsEnumDropDown* CreateDAC_UI_SettingsEnumDropDown(void* pContext, IPanelBatch15* pParent) { // src: RTTI - client.dll:0x1fd150
    return new CDAC_UI_SettingsEnumDropDown(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_SettingsKeyBinder* CreateDAC_UI_SettingsKeyBinder(void* pContext, IPanelBatch15* pParent) { // src: RTTI - client.dll:0x202600
    return new CDAC_UI_SettingsKeyBinder(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}
