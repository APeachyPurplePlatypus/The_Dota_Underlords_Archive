#pragma once
// src: RTTI (.?AVCDAC_DB_Control_Intro_Logo@@, .?AVCDAC_UI_Panorama_Tutorial@@ in client.dll)
//      str ("Hidden" @ 0xd111c8, "PlaybackClass" @ 0xd111a0,
//           "Pineapple" @ 0xd37cc0, "FoodType" @ 0xd37cd0, "WolfPeach" @ 0xd37d78, "Fig" @ 0xd37d84)
//      client.dll:0x09e4a0, 0x1a1c50 (2 exact-refs SwitchClass handlers)
// Canonical Panorama UI SwitchClass panel event handlers.

#include <stddef.h>
#include <stdint.h>

#include "panorama_panel2d.h"

class IPanoramaSwitchClassStringPanel {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095(); virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147(); virtual void v148(); virtual void v149();
    virtual void v150(); virtual void v151(); virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155(); virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
    virtual void SwitchClass(const char* pszSlot, const char* pszClass); // slot 160 (+0x500)
};

// src: RTTI (.?AVCDAC_DB_Control_Intro_Logo@@)
class CDAC_DB_Control_Intro_Logo : public panorama::CPanel2D {
public:
    int32_t m_nPlaybackState; // +0x20 guess: name (0 started, 1 may fade out, 2 fading out, 3 hidden)

    bool OnIntroAnimationStart();   // src: client.dll:0x09e3a0 event "DACIntroAnimationStart"
    bool OnIntroAnimationFadeOut(); // src: client.dll:0x09e420 event "DACIntroAnimationFadeOut"
    bool OnHidePlayback(); // src: client.dll:0x09e4a0
};
static_assert(offsetof(CDAC_DB_Control_Intro_Logo, m_nPlaybackState) == 0x20, "CDAC_DB_Control_Intro_Logo::m_nPlaybackState");

extern panorama::CPanoramaSymbol g_Event_DACClickedPanel; // src: client.dll:0x10a8fdc (str "DACClickedPanel", registered by 0x15310)

// src: RTTI (.?AVCDAC_UI_Panorama_Tutorial@@), vtable client.dll:0xd360b0, sizeof 0x20 (factory 0x1a1950 allocates 0x20)
class CDAC_UI_Panorama_Tutorial : public panorama::CPanel2D {
public:
    // Inline in the panel factory 0x1a1950.
    CDAC_UI_Panorama_Tutorial(panorama::CPanel2D* pParent, const char* pchPanelID) : panorama::CPanel2D(pParent, pchPanelID)
    {
        m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_panorama_tutorial.xml", false, false);
        if (g_pUIEngine)
            g_pUIEngine->RegisterEventHandler(g_Event_DACClickedPanel, this,
                                              panorama::UtlMakeDelegate(this, &CDAC_UI_Panorama_Tutorial::OnSelectFoodType));
    }

    bool OnSelectFoodType(int32_t nFoodType); // src: client.dll:0x1a1c50
};
static_assert(sizeof(CDAC_UI_Panorama_Tutorial) == 0x20, "CDAC_UI_Panorama_Tutorial size");
