// src: RTTI (`??_7CProtobufBinding@?$CNetMessagePB@$0?0VToolEvent_*@@$0L@$00$0A@@@6B@`,
//      14 tool-event netmsg registration functions in server.dll @ 0x412350, 0x76e190..0x76e790
//      and 14 twins in client.dll @ 0x2d33d0, 0x778e10..0x779410).
// Area: engine | Canonical recipe: 14.29.30037 --profile valve (0 extra flags, 0 /d2).
// Reconstructed Source 2 GameToolEvents net-message lazy registration TU.

#include <stddef.h>
#include <stdint.h>

class INetworkMessageInternal;
class IProtobufBinding;

class IGameEventSystem {
public:
    virtual void DestructorPlaceholder() = 0;
    virtual void Init() = 0;
    virtual void Shutdown() = 0;
    virtual void PostInit() = 0;
    virtual void PreShutdown() = 0;
    virtual void Update() = 0;
    virtual void Clear() = 0;
    virtual void OnConnect() = 0;
    virtual void OnDisconnect() = 0;
    virtual void OnLevelInit() = 0;
    virtual void OnLevelShutdown() = 0;
    virtual void RegisterEvent(INetworkMessageInternal* pDesc) = 0; // +0x58
};

class INetworkMessages {
public:
    virtual void DestructorPlaceholder() = 0;
    virtual void RegisterNetworkCategory() = 0;
    virtual INetworkMessageInternal* FindOrCreateNetMessage(
        int nGroup,
        const IProtobufBinding* pBinding,
        int nMessageSize,
        const void* pProto,
        bool bReliable,
        bool bRegister) = 0; // +0x10
};

extern IGameEventSystem* g_pGameEventSystem;
extern INetworkMessages* g_pNetworkMessages;

template <int MessageSize>
struct CToolEventNetMessageBinding {
    static const IProtobufBinding* s_pBinding;
    static INetworkMessageInternal* s_pRegisteredHandle;
    static INetworkMessageInternal* s_pCachedDescriptor;

    static INetworkMessageInternal* ResolveDescriptor(INetworkMessages* pNetworkMessages) {
        if (!s_pCachedDescriptor) {
            s_pCachedDescriptor = pNetworkMessages->FindOrCreateNetMessage(
                -1,
                reinterpret_cast<const IProtobufBinding*>(&s_pBinding),
                MessageSize,
                nullptr,
                true,
                true);
        }
        return s_pCachedDescriptor;
    }

    static bool Register() {
        IGameEventSystem* pEventSystem = g_pGameEventSystem;
        if (pEventSystem) {
            if (!s_pRegisteredHandle) {
                s_pRegisteredHandle = ResolveDescriptor(g_pNetworkMessages);
            }
            pEventSystem->RegisterEvent(s_pRegisteredHandle);
        }
        return true;
    }
};

// Shipped sizeof(T) values for the 14 Source 2 gametoolevents.proto messages:
//   0x18: RestartMapToolEvent (0x76e610), DestroyAllEntitiesToolEvent (0x76e690)
//   0x20: ToolEvent_SFMRecordingStateChanged (0x412350), ToolEvent_GetEntityInfo (0x76e190),
//         ToolEvent_GetEntityInputs (0x76e290), ToolEvent_SFMToolActiveStateChanged (0x76e410),
//         SpawnEntityToolEventResult (0x76e510), DestroyEntityToolEvent (0x76e590)
//   0x28: SpawnEntityToolEvent (0x76e490), TraceRayServerToolEvent (0x76e710)
//   0x30: ToolEvent_GetEntityInputsResult (0x76e310), ToolEvent_FireEntityInput (0x76e390)
//   0x38: ToolTraceRayResult (0x76e790)
//   0x48: ToolEvent_GetEntityInfoResult (0x76e210)
template bool CToolEventNetMessageBinding<0x18>::Register();
template bool CToolEventNetMessageBinding<0x20>::Register();
template bool CToolEventNetMessageBinding<0x28>::Register();
template bool CToolEventNetMessageBinding<0x30>::Register();
template bool CToolEventNetMessageBinding<0x38>::Register();
template bool CToolEventNetMessageBinding<0x48>::Register();
