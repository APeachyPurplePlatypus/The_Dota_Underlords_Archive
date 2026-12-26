// src: RTTI .?AVCSource2Client@@ slot 40; public Source SDK 2013 game/client/cdll_client_int.cpp CHLClient::View_Fade.
#include "../../include/source2/client_vieweffects.h"

// client.dll:0x81c390 (251 B)
void CSource2Client::View_Fade(ScreenFade_t* pSF)
{
    if (pSF != NULL)
        GetViewEffects()->Fade(*pSF);
}
