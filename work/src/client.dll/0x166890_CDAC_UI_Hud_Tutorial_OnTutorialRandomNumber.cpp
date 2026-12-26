// src: event "DACTutorialRandomNumber" (type client.dll:0x10a8dc4; handler stored at 0x165f42); str "RandomNumber", "%d"
#include "include/cdac_ui_hud_tutorial.h"
#include "source2/tier1/fmtstr.h"

extern "C" __declspec(dllimport) int32_t RandomInt(int32_t iLow, int32_t iHigh); // src: imp:vstdlib.dll!RandomInt

// client.dll:0x166890
bool CDAC_UI_Hud_Tutorial::OnTutorialRandomNumber(int nMax) {
    OnTutorialTrigger("RandomNumber", CFmtStr("%d", RandomInt(0, nMax)));
    return true;
}
