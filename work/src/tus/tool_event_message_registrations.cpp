// Registration of the messages of gametoolevents.proto with the tool event system, the same 14 functions in client.dll and server.dll. The message of each function is
// the one in the RTTI of the binding object it passes (CNetMessagePB<-1, <message>, 11, 1, 0>::CProtobufBinding).
#include "source2/interfaces/itoolgamesimulationdispatcher.h"
#include "gametoolevents.pb.h"

// guess: names of the template and its members; one set of statics per message type.
template <class TMessage>
struct CToolEventMessageRegistration {
    static IProtobufBinding s_Binding;
    static INetworkMessageInternal* s_pDescriptor;
    static INetworkMessageInternal* s_pEvent;

    static INetworkMessageInternal* GetDescriptor(INetworkMessages* pNetworkMessages) {
        if (!s_pDescriptor)
            s_pDescriptor = pNetworkMessages->FindOrCreateNetMessage(-1, &s_Binding, sizeof(TMessage), nullptr, true, true);
        return s_pDescriptor;
    }

    static bool Register() {
        auto* pToolEventSystem = g_pToolEventSystem;
        if (pToolEventSystem) {
            if (!s_pEvent)
                s_pEvent = GetDescriptor(g_pNetworkMessages);
            pToolEventSystem->RegisterEvent(s_pEvent);
        }
        return true;
    }
};

template bool CToolEventMessageRegistration<ToolEvent_SFMRecordingStateChanged>::Register(); // src: client.dll:0x2d33d0, server.dll:0x412350
template bool CToolEventMessageRegistration<ToolEvent_GetEntityInfo>::Register(); // src: client.dll:0x778e10, server.dll:0x76e190
template bool CToolEventMessageRegistration<ToolEvent_GetEntityInfoResult>::Register(); // src: client.dll:0x778e90, server.dll:0x76e210
template bool CToolEventMessageRegistration<ToolEvent_GetEntityInputs>::Register(); // src: client.dll:0x778f10, server.dll:0x76e290
template bool CToolEventMessageRegistration<ToolEvent_GetEntityInputsResult>::Register(); // src: client.dll:0x778f90, server.dll:0x76e310
template bool CToolEventMessageRegistration<ToolEvent_FireEntityInput>::Register(); // src: client.dll:0x779010, server.dll:0x76e390
template bool CToolEventMessageRegistration<ToolEvent_SFMToolActiveStateChanged>::Register(); // src: client.dll:0x779090, server.dll:0x76e410
template bool CToolEventMessageRegistration<SpawnEntityToolEvent>::Register(); // src: client.dll:0x779110, server.dll:0x76e490
template bool CToolEventMessageRegistration<SpawnEntityToolEventResult>::Register(); // src: client.dll:0x779190, server.dll:0x76e510
template bool CToolEventMessageRegistration<DestroyEntityToolEvent>::Register(); // src: client.dll:0x779210, server.dll:0x76e590
template bool CToolEventMessageRegistration<RestartMapToolEvent>::Register(); // src: client.dll:0x779290, server.dll:0x76e610
template bool CToolEventMessageRegistration<DestroyAllEntitiesToolEvent>::Register(); // src: client.dll:0x779310, server.dll:0x76e690
template bool CToolEventMessageRegistration<TraceRayServerToolEvent>::Register(); // src: client.dll:0x779390, server.dll:0x76e710
template bool CToolEventMessageRegistration<ToolTraceRayResult>::Register(); // src: client.dll:0x779410, server.dll:0x76e790
