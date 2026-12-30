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

#include "0x654ab0_CDACInput_SendPlayerOrder.cpp"
