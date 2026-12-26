// src: RTTI ToolEvent_GetEntityInputsResult_t at server vftable 0xeeea58.
// The registration at 0x75d522 stores the receiver and callback after the message.
#include "source2/interfaces/itoolgamesimulationdispatcher.h"
#include "gametoolevents.pb.cc"

extern IProtobufBinding g_GetEntityInputsResultBinding; // 0x117cc48, 0x1083868
extern INetworkMessageInternal* g_pGetEntityInputsResultDescriptor; // 0x12b36b0, 0x118d860
extern INetworkMessageInternal* g_pGetEntityInputsResultEvent; // 0x12b3728, 0x118da10

struct ToolEvent_GetEntityInputsResult_t : ToolEvent_GetEntityInputsResult {
    void* receiver;
    int (*callback)(void*, const ToolEvent_GetEntityInputs&, ToolEvent_GetEntityInputsResult&);

    void OnGetEntityInputs(const ToolEvent_GetEntityInputs& request);
};

// src: guess - dispatch a reply only if the entity input query handler returns 1.
void ToolEvent_GetEntityInputsResult_t::OnGetEntityInputs(const ToolEvent_GetEntityInputs& request) {
    Clear();
    if (callback(receiver, request, *this) == 1) {
        auto* dispatcher = g_pToolEventSystem;
        if (!g_pGetEntityInputsResultEvent) {
            auto* messages = g_pNetworkMessages;
            if (!g_pGetEntityInputsResultDescriptor) {
                g_pGetEntityInputsResultDescriptor = messages->FindOrCreateNetMessage(
                    -1, &g_GetEntityInputsResultBinding, sizeof(ToolEvent_GetEntityInputsResult), nullptr, false, true);
            }
            g_pGetEntityInputsResultEvent = g_pGetEntityInputsResultDescriptor;
        }
        dispatcher->PostEvent(g_pGetEntityInputsResultEvent, this);
    }
}
