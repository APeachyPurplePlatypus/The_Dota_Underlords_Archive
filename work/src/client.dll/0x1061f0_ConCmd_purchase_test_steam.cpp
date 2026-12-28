// src: job "purchase_test_steam", the console command of the same name
#define SOURCE2_NO_GLOBAL_DELETE // the destructor of the job calls the sized operator delete (client.dll:0xacbeb0)
#include "../../include/source2/gcsdk_job_lambda.h"

void TriggerClientShopPopup(int32_t nPopupId, int32_t nMode); // src: client.dll:0x106110

// The capture default is kept although nothing is captured: a lambda without one also gets a conversion to a function
// pointer, which calls the body a second time, and the body then stays a call in slot 7 of the job.
// client.dll:0x1061f0
void ConCmd_purchase_test_steam() {
    GCSDK::StartLambdaJob("purchase_test_steam", [=] { TriggerClientShopPopup(10089, 1); });
}
