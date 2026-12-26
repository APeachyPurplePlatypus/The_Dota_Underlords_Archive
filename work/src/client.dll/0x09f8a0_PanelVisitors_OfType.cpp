// CDAC_DB_Page_Achievements event handler 0x9f8a0 and the call operators of the panel type filter (std::function<bool(CPanel2D*)>
// over the lambda of VisitPanelsOfType) for the four panel types that shipped code filters by.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "../../include/source2/client_panel_visitors.h"

using panorama::CPanel2D;
using panorama::CPanoramaSymbol;

// src: RTTI .?AVCDAC_UI_AchievementPanel@@; panel type "DACAchievementPanel" (registration stub client.dll:0x3b00, factory 0x9f200)
class CDAC_UI_AchievementPanel : public CPanel2D {
public:
    static CPanoramaSymbol GetStaticPanelType() { return s_symPanelType; } // guess: name
    void Update(); // src: client.dll:0x0a00e0 // guess: name

    static CPanoramaSymbol s_symPanelType; // src: client.dll:0x10a85c4 // guess: name
};

// src: RTTI .?AVCDAC_UI_CityCrawl_Challenge@@; panel type "DACUICityCrawlChallenge" (stub 0xb5f0, factory 0x117e00)
class CDAC_UI_CityCrawl_Challenge : public CPanel2D {
public:
    static CPanoramaSymbol GetStaticPanelType() { return s_symPanelType; } // guess: name

    static CPanoramaSymbol s_symPanelType; // src: client.dll:0x10a8b18 // guess: name
};

// src: RTTI .?AVCDAC_UI_ParticleScenePanel@@; panel type "DACParticleScenePanel" (stub 0x153d0, factory 0x1a3010)
class CDAC_UI_ParticleScenePanel : public CPanel2D {
public:
    static CPanoramaSymbol GetStaticPanelType() { return s_symPanelType; } // guess: name

    static CPanoramaSymbol s_symPanelType; // src: client.dll:0x10a8fe4 // guess: name
};

// src: RTTI .?AVCDAC_UI_Popup_Synergy@@; panel type "DACPopupSynergy" (stub 0x195b0, no factory)
class CDAC_UI_Popup_Synergy : public CPanel2D {
public:
    static CPanoramaSymbol GetStaticPanelType() { return s_symPanelType; } // guess: name

    static CPanoramaSymbol s_symPanelType; // src: client.dll:0x10a9248 // guess: name
};

// src: RTTI .?AVCDAC_DB_Page_Achievements@@ (vtable client.dll:0xd0dac8); its constructor 0x9f030 registers the handler
class CDAC_DB_Page_Achievements : public CPanel2D {
public:
    bool OnAchievementsUpdated(); // src: client.dll:0x09f8a0 // guess: name
    void UpdateProgress();        // src: client.dll:0x09f9e0 // guess: name (str "Achievement_%d", "Claimable", "Claimed")
};

// client.dll:0x09f8a0
bool CDAC_DB_Page_Achievements::OnAchievementsUpdated()
{
    ForEachDescendantOfType<CDAC_UI_AchievementPanel>(this, [](CDAC_UI_AchievementPanel* pAchievement) {
        pAchievement->Update();
        return true;
    });
    UpdateProgress();
    return true;
}

// The other filters: used by 0x09dbe3 (city crawl page), 0x199f50 (notifications) and 0x1c3cb0 (synergy popup).
template PanelVisitor_t VisitPanelsOfType(const std::function<bool(CDAC_UI_CityCrawl_Challenge*)>& fnVisit);
template PanelVisitor_t VisitPanelsOfType(const std::function<bool(CDAC_UI_ParticleScenePanel*)>& fnVisit);
template PanelVisitor_t VisitPanelsOfType(const std::function<bool(CDAC_UI_Popup_Synergy*)>& fnVisit);
