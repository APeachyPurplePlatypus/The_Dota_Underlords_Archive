// src: RTTI (.?AVCDAC_UI_UserName@@, .?AVCDAC_UI_UserControl@@, .?AVCGameEventListener@@, .?AV?$CCallbackImpl@$0BA@@@ in client.dll:0x239c40, 177 B)
//      imp steam_api64.dll!SteamAPI_UnregisterCallback
// Reuses CDAC_UI_UserName from source2/client_ui_user_name.h.

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_ui_user_name.h"

// client.dll:0x239c40 (177 B)
CDAC_UI_UserName::~CDAC_UI_UserName() {}
