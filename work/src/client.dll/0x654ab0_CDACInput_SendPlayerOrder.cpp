// src: RTTI .?AVCDACInput@@ and .?AVCMsgPlayerOrder@@
#include "dac_gamemessages.pb.h"
#include "source2/client_dac_input.h"

// client.dll:0x654ab0
void CDACInput::SendPlayerOrder(EPlayerOrder eOrder, bool bAllowSpoof, int32_t nUnused, int32_t nParam1, int32_t nParam2, int32_t nParam3,
                                int32_t nParam4, int32_t nParam5, int32_t nParam6) {
    CMsgPlayerOrder msg;
    msg.set_order(eOrder);
    if (nParam1)
        msg.set_param1(nParam1);
    if (nParam2)
        msg.set_param2(nParam2);
    if (nParam3)
        msg.set_param3(nParam3);
    if (nParam4)
        msg.set_param4(nParam4);
    if (nParam5)
        msg.set_param5(nParam5);
    SendPlayerOrder(msg, bAllowSpoof);
}
