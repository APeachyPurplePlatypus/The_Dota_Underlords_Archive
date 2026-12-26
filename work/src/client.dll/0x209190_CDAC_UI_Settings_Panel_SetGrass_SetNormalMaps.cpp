// client.dll CDAC_UI_Settings_Panel video-option handlers (events "DACSetGrass" / "DACSetNormalMaps").
// src: RTTI .?AVCDAC_UI_Settings_Panel@@; str "r_grass_quality", "r_dota_normal_maps".
// The convars are function-local ConVarRef statics set through the public SDK inline setters
// ConVarRef::SetValue(int) / SetValue(bool) (tier1/convar.h).
#include "../../include/source2/client_ui_settings_panel.h"
using namespace panorama;

// src: client.dll:0x209190 (165 B); event "DACSetGrass"
bool CDAC_UI_Settings_Panel::OnSetGrass() {
    static ConVarRef r_grass_quality("r_grass_quality");
    bool bGrass = m_pGrassToggle->m_pPanel->IsSelected();
    r_grass_quality.SetValue(bGrass ? 2 : 0);
    SaveSettings();
    return true;
}

// src: client.dll:0x209240 (165 B); event "DACSetNormalMaps"
bool CDAC_UI_Settings_Panel::OnSetNormalMaps() {
    static ConVarRef r_dota_normal_maps("r_dota_normal_maps");
    r_dota_normal_maps.SetValue(m_pNormalMapToggle->m_pPanel->IsSelected());
    SaveSettings();
    return true;
}
