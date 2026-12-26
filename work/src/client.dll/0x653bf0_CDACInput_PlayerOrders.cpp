// src: RTTI .?AVCDACInput@@, .?AVCMsgPlayerOrder@@; str "sv_cheats"
// The generated constructors are expanded across files, so the source is linked with the whole generated file:
// --protobuf-obj dac_gamemessages (matching New() of CMsgPlayerOrder: client.dll 0x363010, 0x3719e0, server.dll 0x485e40, 0x4933e0)
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "dac_gamemessages.pb.h"
#include "source2/client_dac_input.h"
#include "source2/client_game_message_handlers.h"
#include "source2/tier1/utlstring.h"

// client.dll:0x653bf0
void CDACInput::StepForward() {
    CMsgPlayerOrder msg;
    msg.set_order(EPlayerOrder_StepForward);
    SendPlayerOrder(msg, false);
}

// client.dll:0x653d60
void CDACInput::PauseGame() {
    CMsgPlayerOrder msg;
    msg.set_order(EPlayerOrder_PauseGame);
    SendPlayerOrder(msg, false);
}

// client.dll:0x653ed0
void CDACInput::ResumeGame() {
    CMsgPlayerOrder msg;
    msg.set_order(EPlayerOrder_ResumeGame);
    SendPlayerOrder(msg, false);
}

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
