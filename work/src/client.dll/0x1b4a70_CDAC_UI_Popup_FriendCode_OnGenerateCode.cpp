// src: job "CDAC_UI_Popup_FriendCode::OnGenerateCode::Get"
#define SOURCE2_NO_GLOBAL_DELETE // the destructor of the job calls the sized operator delete (client.dll:0xacbeb0)
#include "../../include/source2/client_dac_play_controller.h"
#include "../../include/source2/client_ui_popup_friend_code.h"
#include "../../include/source2/gcsdk_job_lambda.h"

// The capture default is kept although nothing is captured: a lambda without one also gets a conversion to a function
// pointer, which calls the body a second time, and the body then stays a call in slot 7 of the job.
// The controller is fetched and not read: the called method does not use it.
// client.dll:0x1b4a70
bool CDAC_UI_Popup_FriendCode::OnGenerateCode() {
    m_eState = 0;
    UpdateDisplay();
    GCSDK::StartLambdaJobDelayed("CDAC_UI_Popup_FriendCode::OnGenerateCode::Get", [=] {
        DACPlayController();
        YieldingRequestFriendCode();
    });
    return true;
}
