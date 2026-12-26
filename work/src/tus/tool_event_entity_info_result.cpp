// server.dll:0x76f790 (152 B)
// src: RTTI .?AVToolEvent_GetEntityInfoResult@@ (vtable server.dll:0xeee990, stored at 0x75d3cb); the same reply object as
//      server.dll/0x76f830_SpawnEntityToolEventResult.cpp for the request ToolEvent_GetEntityInfo. The registration at 0x75d3d5 stores
//      the receiver and the callback after the message.
#include "source2/interfaces/itoolgamesimulationdispatcher.h"
#include "gametoolevents.pb.cc"

extern IProtobufBinding g_GetEntityInfoResultBinding;             // src: server.dll:0x117cc38
extern INetworkMessageInternal* g_pGetEntityInfoResultDescriptor; // src: server.dll:0x12b36c0
extern INetworkMessageInternal* g_pGetEntityInfoResultEvent;      // src: server.dll:0x12b3738

// guess: names of the type, its members and the function, after the recorded sibling
struct GetEntityInfoToolEventResult_t : ToolEvent_GetEntityInfoResult {
    void* receiver;
    int (*callback)(void*, const ToolEvent_GetEntityInfo&, ToolEvent_GetEntityInfoResult&);

    void OnGetEntityInfo(const ToolEvent_GetEntityInfo& request);
};

// Sends the reply if the handler answered the request
void GetEntityInfoToolEventResult_t::OnGetEntityInfo(const ToolEvent_GetEntityInfo& request) {
    Clear();
    if (callback(receiver, request, *this) == 1) {
        auto* dispatcher = g_pToolEventSystem;
        if (!g_pGetEntityInfoResultEvent) {
            auto* messages = g_pNetworkMessages;
            if (!g_pGetEntityInfoResultDescriptor) {
                g_pGetEntityInfoResultDescriptor = messages->FindOrCreateNetMessage(
                    -1, &g_GetEntityInfoResultBinding, sizeof(ToolEvent_GetEntityInfoResult), nullptr, false, true);
            }
            g_pGetEntityInfoResultEvent = g_pGetEntityInfoResultDescriptor;
        }
        dispatcher->PostEvent(g_pGetEntityInfoResultEvent, this);
    }
}
