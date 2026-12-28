// src: RTTI .?AVCDAC_UI_Hud@@ (called by the handlers client.dll:0x1567f0 and 0x156850 and by 0x152710); str "host_timescale",
//      "decrease_timescale", "increase_timescale", "HalveTimescaleButton", "DoubleTimescaleButton"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/panorama_dialogvars_p22.h"
#include "source2/tier1/convar.h"
#include "source2/tier1/fmtstr.h"

const float k_flMinTimescale = 0.01f; // guess: name
const float k_flMaxTimescale = 10.0f; // guess: name

// client.dll:0x154bd0 (455 B)
void CDAC_UI_Hud::UpdateTimescaleButtons() {
    ConVarRef host_timescale("host_timescale");
    CUtlString strDecreased(CFmtStr("%.2g", host_timescale.GetFloat() * 0.5f));
    CUtlString strIncreased(CFmtStr("%.2g", host_timescale.GetFloat() * 2.0f));
    panorama::CPanel2DDialogVarOps* pDialogVars = static_cast<panorama::CPanel2DDialogVarOps*>(static_cast<panorama::CPanel2D*>(this));
    pDialogVars->SetDialogVariable("decrease_timescale", strDecreased);
    pDialogVars->SetDialogVariable("increase_timescale", strIncreased);

    panorama::CPanel2D* pHalveButton = FindChildInLayoutFileRequired("HalveTimescaleButton");
    panorama::CPanel2D* pDoubleButton = FindChildInLayoutFileRequired("DoubleTimescaleButton");
    pHalveButton->m_pPanel->SetEnabled(host_timescale.GetFloat() * 0.5f >= k_flMinTimescale);
    pDoubleButton->m_pPanel->SetEnabled(host_timescale.GetFloat() * 2.0f <= k_flMaxTimescale);
}
