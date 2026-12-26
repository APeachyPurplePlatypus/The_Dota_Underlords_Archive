// FUN_0017eb90; src: str "https://underlords.com/feedback/?l=%s", "open"; registered by the CDAC_UI_Main constructor
//      (client.dll:0x178ed0, RegisterForUnhandledEvent with event symbol 0x10a8ea8) as a handler without arguments.
#include "../../include/source2/client_platform_env_helpers.h"
#include "../../include/source2/panorama/iuiengine.h"
#include "../../include/source2/panorama/iuilocalization.h"
#include "../../include/source2/tier1/fmtstr.h"

// guess: name. Opens the feedback web page for the current UI language in the system browser.
bool DACOpenFeedbackPage()
{
    CFmtStrN<256> strURL("https://underlords.com/feedback/?l=%s", panorama::UIEngine()->UILocalize()->GetLanguage());
    ThreadShellExecuteEx("open", strURL, nullptr, nullptr);
    return true;
}
