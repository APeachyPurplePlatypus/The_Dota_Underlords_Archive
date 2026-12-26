// src: RTTI .?AVCDAC_UI_Main@@ (event handler registered in client.dll:0x178ed0 for "DACToggleInvisibleMode");
//      str "dac_invisible_mode", "DACToggleInvisibleMode"
#include "source2/client_ui_main.h"
#include "source2/interfaces/ivengineclient2.h"
#include "source2/tier1/convar.h"

extern ConVar dac_invisible_mode; // src: str "dac_invisible_mode", client.dll:0x1149940

// src: guess - CDAC_UI_Main::OnToggleInvisibleMode (client.dll:0x1825f0)
bool CDAC_UI_Main_OnToggleInvisibleMode(CDAC_UI_Main* pMain) {
    (void)pMain;
    g_pEngineClient->SetClientWindowFocused(dac_invisible_mode.GetBool());
    return true;
}
