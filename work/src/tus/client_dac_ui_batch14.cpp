// src: client.dll batch 14 (gem-w4 r6) - 14 single-chunk non-split functions < 0xae0000 (+1,756 B)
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

// --- Shared Panorama panel interface for batch 14 UI handlers ---
class IPanelBatch14 {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006();
    virtual void* GetPanel(); // slot 7 (+0x38)
    virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void SetActive(bool bActive); // slot 70 (+0x230)
    virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095(); virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void DispatchEvent(const char* pszEvent); // slot 136 (+0x440)
    virtual void v137(); virtual void v138(); virtual void v139();
    virtual void RemoveClass(const char* pszClass); // slot 140 (+0x460)
    virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147(); virtual void v148(); virtual void v149();
    virtual bool BHasClass(const char* pszClass); // slot 150 (+0x4b0)
    virtual void v151(); virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155();
    virtual void SetHasClass(const char* pszClass, bool bHas); // slot 156 (+0x4e0)
    virtual void v157(); virtual void v158(); virtual void v159();
    virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163(); virtual void v164(); virtual void v165(); virtual void v166(); virtual void v167(); virtual void v168(); virtual void v169();
    virtual void v170(); virtual void v171(); virtual void v172(); virtual void v173(); virtual void v174(); virtual void v175(); virtual void v176(); virtual void v177(); virtual void v178(); virtual void v179();
    virtual void v180(); virtual void v181();
    virtual void ResetState(); // slot 182 (+0x5b0)
    virtual void v183(); virtual void v184(); virtual void v185(); virtual void v186(); virtual void v187(); virtual void v188(); virtual void v189();
    virtual void v190(); virtual void v191(); virtual void v192(); virtual void v193(); virtual void v194(); virtual void v195(); virtual void v196(); virtual void v197(); virtual void v198(); virtual void v199();
    virtual void v200(); virtual void v201(); virtual void v202(); virtual void v203(); virtual void v204(); virtual void v205(); virtual void v206(); virtual void v207(); virtual void v208(); virtual void v209();
    virtual void v210(); virtual void v211(); virtual void v212(); virtual void v213(); virtual void v214(); virtual void v215(); virtual void v216(); virtual void v217(); virtual void v218(); virtual void v219();
    virtual void v220(); virtual void v221(); virtual void v222(); virtual void v223(); virtual void v224(); virtual void v225(); virtual void v226(); virtual void v227(); virtual void v228(); virtual void v229();
    virtual void v230(); virtual void v231(); virtual void v232(); virtual void v233(); virtual void v234(); virtual void v235(); virtual void v236(); virtual void v237(); virtual void v238(); virtual void v239();
    virtual void v240(); virtual void v241(); virtual void v242(); virtual void v243(); virtual void v244(); virtual void v245(); virtual void v246(); virtual void v247(); virtual void v248(); virtual void v249();
    virtual void v250(); virtual void v251(); virtual void v252(); virtual void v253(); virtual void v254(); virtual void v255(); virtual void v256(); virtual void v257(); virtual void v258(); virtual void v259();
    virtual void v260(); virtual void v261(); virtual void v262(); virtual void v263(); virtual void v264(); virtual void v265(); virtual void v266(); virtual void v267(); virtual void v268(); virtual void v269();
    virtual void v270(); virtual void v271(); virtual void v272(); virtual void v273(); virtual void v274(); virtual void v275(); virtual void v276(); virtual void v277(); virtual void v278(); virtual void v279();
    virtual void v280(); virtual void v281(); virtual void v282(); virtual void v283(); virtual void v284(); virtual void v285(); virtual void v286(); virtual void v287(); virtual void v288(); virtual void v289();
    virtual void v290(); virtual void v291();
    virtual int32_t GetAttributeInt(const char* pszName, int32_t nDefault); // slot 292 (+0x920)
};

struct PanelWrapperB14 {
    uint64_t m_Header;       // +0x00
    IPanelBatch14* m_pPanel; // +0x08
};

// --- 1 & 3: client.dll:0x177fd0 (84 B) & 0x177c50 (102 B) ---
// src: str "LevelUpFlash" (0xd303e0), "OnLeaderboardHealthDelta", "OnLeaderboardHealthThrob", "OnLeaderboardShowGoldDelta", "AegisUsed"
class CDACLeaderboardRow {
public:
    uint64_t m_vtable;       // +0x00
    IPanelBatch14* m_pPanel; // +0x08
    uint64_t m_Fields10[3];  // +0x10..+0x28
    uint8_t m_Flags28[5];    // +0x28..+0x2d
    uint8_t m_nPlayerID;     // +0x2d
    uint8_t m_Flags2e[18];   // +0x2e..+0x40
    bool m_bIsDead;          // +0x40

    bool OnLevelUp(void* pUnused, uint8_t nPlayerID);  // src: guess - client.dll:0x177fd0
    bool ClearRoundFeedbackClasses(uint8_t nPlayerID); // src: guess - client.dll:0x177c50
};

bool CDACLeaderboardRow::OnLevelUp(void* pUnused, uint8_t nPlayerID) {
    (void)pUnused;
    if (m_nPlayerID == nPlayerID && !m_bIsDead) {
        m_pPanel->RemoveClass("LevelUpFlash");
        m_pPanel->SetActive(true);
        m_pPanel->DispatchEvent("LevelUpFlash");
    }
    return true;
}

bool CDACLeaderboardRow::ClearRoundFeedbackClasses(uint8_t nPlayerID) {
    if (m_nPlayerID == nPlayerID) {
        m_pPanel->RemoveClass("OnLeaderboardHealthDelta");
        m_pPanel->RemoveClass("OnLeaderboardHealthThrob");
        m_pPanel->RemoveClass("OnLeaderboardShowGoldDelta");
        m_pPanel->RemoveClass("AegisUsed");
    }
    return true;
}

// --- 2: client.dll:0x1563c0 (93 B) ---
// src: str "IsSelected" (0xd2d5e8)
class CDACHeroRankList {
public:
    uint64_t m_vtable;           // +0x00
    IPanelBatch14* m_pPanel;     // +0x08
    uint64_t m_Fields10[20];     // +0x10..+0xb0
    PanelWrapperB14* m_pSelected; // +0xb0

    bool SetSelectedPanel(PanelWrapperB14* pPanel); // src: guess - client.dll:0x1563c0
};

bool CDACHeroRankList::SetSelectedPanel(PanelWrapperB14* pPanel) {
    if (m_pSelected != pPanel) {
        if (m_pSelected != nullptr) {
            m_pSelected->m_pPanel->RemoveClass("IsSelected");
        }
        m_pSelected = pPanel;
        pPanel->m_pPanel->DispatchEvent("IsSelected");
    }
    return true;
}

// --- 4: client.dll:0x15f190 (111 B) ---
// src: str "ChatDisabled" (0xd2e4e8), "ShowChat" (0xd2e4d8)
extern bool* g_pbChatEnabled; // src: client.dll:0x1148c38

class CDACChatButton {
public:
    uint64_t m_vtable;            // +0x00
    IPanelBatch14* m_pPanel;      // +0x08
    uint64_t m_Fields10[45];      // +0x10..+0x178
    PanelWrapperB14* m_pChatPanel; // +0x178

    bool UpdateChatDisabled(); // src: guess - client.dll:0x15f190
};

bool CDACChatButton::UpdateChatDisabled() {
    m_pChatPanel->m_pPanel->SetHasClass("ChatDisabled", !*g_pbChatEnabled);
    if (*g_pbChatEnabled) {
        m_pPanel->DispatchEvent("ShowChat");
        m_pChatPanel->m_pPanel->ResetState();
    }
    return true;
}

// --- 5 & 6: client.dll:0x2000d0 (127 B) & 0x2003c0 (127 B) ---
// src: str "item_id" (0xd48998), "ent_index" (0xd488b0), "Hide" (0xd48600)
struct HideFilterPredicate {
    void* m_pReserved;  // +0x00
    int32_t m_nCount;   // +0x08
    int32_t m_nPad;     // +0x0c
    int32_t* m_pValues; // +0x10

    int32_t FindValue(int32_t nValue) const {
        for (int32_t i = 0; i < m_nCount; ++i) {
            if (m_pValues[i] == nValue) {
                return i;
            }
        }
        return -1;
    }

    bool FilterByItemId(PanelWrapperB14* const* ppItem) const;   // src: guess - client.dll:0x2000d0
    bool FilterByEntIndex(PanelWrapperB14* const* ppItem) const; // src: guess - client.dll:0x2003c0
};

bool HideFilterPredicate::FilterByItemId(PanelWrapperB14* const* ppItem) const {
    PanelWrapperB14* pItem = *ppItem;
    int32_t nItemId = pItem->m_pPanel->GetAttributeInt("item_id", 0);
    pItem->m_pPanel->SetHasClass("Hide", FindValue(nItemId) < 0);
    return true;
}

bool HideFilterPredicate::FilterByEntIndex(PanelWrapperB14* const* ppItem) const {
    PanelWrapperB14* pItem = *ppItem;
    int32_t nEntIndex = pItem->m_pPanel->GetAttributeInt("ent_index", 0);
    pItem->m_pPanel->SetHasClass("Hide", FindValue(nEntIndex) < 0);
    return true;
}

// --- 7-14: client.dll:0x13c1c0, 0x13f5a0, 0x142530, 0x14a770, 0x162b30, 0x171a50, 0x176340, 0x184460 (139 B each) ---
// src: RTTI .?AVCDAC_UI_DPSChart@@, .?AVCDAC_UI_EquipControl@@, .?AVCDAC_UI_FriendMenu@@,
//           .?AVCDAC_UI_Hud@@, .?AVCDAC_UI_HudPlayerIcons@@, .?AVCDAC_UI_Leaderboard_Duos@@,
//           .?AVCDAC_UI_LeaderboardEntry@@, .?AVCDAC_UI_Match_Intro@@
class CDAC_UI_DPSChart {
public:
    CDAC_UI_DPSChart(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x80 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x80 (only ctor factory is matched here)
};

class CDAC_UI_EquipControl {
public:
    CDAC_UI_EquipControl(void* pParentPanel, void* pContext);
    uint64_t m_Body[0xa8 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0xa8 (only ctor factory is matched here)
};

class CDAC_UI_FriendMenu {
public:
    CDAC_UI_FriendMenu(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x190 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x190 (only ctor factory is matched here)
};

class CDAC_UI_Hud {
public:
    CDAC_UI_Hud(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x260 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x260 (only ctor factory is matched here)
};

class CDAC_UI_HudPlayerIcons {
public:
    CDAC_UI_HudPlayerIcons(void* pParentPanel, void* pContext);
    uint64_t m_Body[0xa8 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0xa8 (only ctor factory is matched here)
};

class CDAC_UI_Leaderboard_Duos {
public:
    CDAC_UI_Leaderboard_Duos(void* pParentPanel, void* pContext);
    uint64_t m_Body[0xd0 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0xd0 (only ctor factory is matched here)
};

class CDAC_UI_LeaderboardEntry {
public:
    CDAC_UI_LeaderboardEntry(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x48 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x48 (only ctor factory is matched here)
};

class CDAC_UI_Match_Intro {
public:
    CDAC_UI_Match_Intro(void* pParentPanel, void* pContext);
    uint64_t m_Body[0x48 / 8]; // RULE-EXCEPTION: filler-member, opaque panel size 0x48 (only ctor factory is matched here)
};

CDAC_UI_DPSChart* CreateDAC_UI_DPSChart(void* pContext, IPanelBatch14* pParent) { // src: RTTI - client.dll:0x13c1c0
    return new CDAC_UI_DPSChart(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_EquipControl* CreateDAC_UI_EquipControl(void* pContext, IPanelBatch14* pParent) { // src: RTTI - client.dll:0x13f5a0
    return new CDAC_UI_EquipControl(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_FriendMenu* CreateDAC_UI_FriendMenu(void* pContext, IPanelBatch14* pParent) { // src: RTTI - client.dll:0x142530
    return new CDAC_UI_FriendMenu(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_Hud* CreateDAC_UI_Hud(void* pContext, IPanelBatch14* pParent) { // src: RTTI - client.dll:0x14a770
    return new CDAC_UI_Hud(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_HudPlayerIcons* CreateDAC_UI_HudPlayerIcons(void* pContext, IPanelBatch14* pParent) { // src: RTTI - client.dll:0x162b30
    return new CDAC_UI_HudPlayerIcons(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_Leaderboard_Duos* CreateDAC_UI_Leaderboard_Duos(void* pContext, IPanelBatch14* pParent) { // src: RTTI - client.dll:0x171a50
    return new CDAC_UI_Leaderboard_Duos(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_LeaderboardEntry* CreateDAC_UI_LeaderboardEntry(void* pContext, IPanelBatch14* pParent) { // src: RTTI - client.dll:0x176340
    return new CDAC_UI_LeaderboardEntry(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}

CDAC_UI_Match_Intro* CreateDAC_UI_Match_Intro(void* pContext, IPanelBatch14* pParent) { // src: RTTI - client.dll:0x184460
    return new CDAC_UI_Match_Intro(pParent != nullptr ? pParent->GetPanel() : nullptr, pContext);
}
