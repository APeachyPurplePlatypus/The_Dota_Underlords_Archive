// src: RTTI CRenderGameSystem, vtable slot 11 in server.dll and client.dll.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_rendergamesystem.h"
#include "source2/soundopgamesystem.h"

struct INetworkMessageInternal;
struct IProtobufBinding;

// src: guess - tool-event registration at server.dll:0x412350 uses this same binding.
struct IToolEventNetworkMessages {
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual INetworkMessageInternal* FindOrCreateNetMessage(int group, IProtobufBinding* binding,
        int size, const void* prototype, bool reliable, bool registerMessage) = 0;
};

// The registration pair server:0x412350 / client:0x2d33d0 references all five
// globals. Tool events use a separate dispatcher with the same listener ABI.
extern ISoundOpGameEventSystem* g_pToolEventSystem; // 0x1254290 / 0x111bb90
extern IToolEventNetworkMessages* g_pToolEventNetworkMessages; // 0x12544f0 / 0x111bdf0
extern IProtobufBinding g_SFMRecordingBinding; // 0x1161d30 / 0x10649d8
extern INetworkMessageInternal* g_pSFMRecordingDescriptor; // 0x12a9680 / 0x1184038
extern INetworkMessageInternal* g_pSFMRecordingEvent; // 0x12a96b8 / 0x11840a0

// src: guess - the callback at server:0x401dc0 / client:0x2c4d00 copies the
// recording flag from the message into the render system at +0x13e.
void CRenderGameSystem::UnregisterRecordingListener() {
    auto* events = g_pToolEventSystem;
    if (events) {
        CUtlSlot* listener = this;
        SoundOpEventDelegate_t callback(this, reinterpret_cast<void*>(&OnRecordingStateChanged));
        if (!g_pSFMRecordingEvent) {
            auto* messages = g_pToolEventNetworkMessages;
            if (!g_pSFMRecordingDescriptor) {
                g_pSFMRecordingDescriptor = messages->FindOrCreateNetMessage(
                    -1, &g_SFMRecordingBinding, 32, nullptr, false, true);
            }
            g_pSFMRecordingEvent = g_pSFMRecordingDescriptor;
        }
        events->UnregisterEventListener(listener, callback, g_pSFMRecordingEvent);
    }
}
