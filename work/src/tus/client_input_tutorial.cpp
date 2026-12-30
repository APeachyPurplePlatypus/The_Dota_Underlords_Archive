// src: guess - client.dll:0x654280 sends the tutorial state's name as an EPlayerOrder_GoToTutorialState.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "dac_gamemessages.pb.h"
#include "source2/client_dac_input.h"
#include "source2/dac_definitions.h"

void CDACInput::RequestTutorialState(const DACTutorialDef_State* state) {
    if (!state)
        return;

    CMsgPlayerOrder order;
    order.set_order(EPlayerOrder_GoToTutorialState);
    order.set_string_param1(state->m_pszName);
    SendPlayerOrder(order, true);
}

#include "../client.dll/0x654980_CDACInput_SendPlayerOrder.cpp"
#include "../client.dll/0x654ab0_CDACInput_SendPlayerOrder.cpp"
