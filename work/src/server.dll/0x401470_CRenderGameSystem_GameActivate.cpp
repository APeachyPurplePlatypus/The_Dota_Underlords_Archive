// src: RTTI CRenderGameSystem, vtable slot 8 in server.dll and client.dll.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_rendergamesystem.h"
#include "source2/soundopgamesystem.h"
#ifdef CLIENT_DLL
#include "source2/interfaces/iscenesystem.h"
#endif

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


// src: public Source SDK bspflags / Quake R_AnimateLight: 256 light styles, 264 = ('m' - 'a') * 22 is the normal light value;
//      the reader client.dll:0x2c3990 subtracts 'a' from the pattern letter
enum { MAX_LIGHTSTYLES = 256, NORMAL_LIGHTSTYLE_VALUE = 264 };
extern int d_lightstylevalue[MAX_LIGHTSTYLES]; // src: server.dll:0x1297ec0, client.dll:0x11810d0 public name

// server.dll:0x401470 (258 B), client.dll:0x2c1d60 (289 B)
void CRenderGameSystem::GameActivate(const EventGameActivate_t& msg) {
#ifdef CLIENT_DLL
    uint32_t nFrame = g_pSceneSystem->GetSceneFrameCounter();
#endif
    auto* events = g_pToolEventSystem;
#ifdef CLIENT_DLL
    m_nFrame13a = m_nFrame13c = nFrame;
#endif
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
        events->RegisterEventListener(listener, callback, g_pSFMRecordingEvent, 0);
    }
    for (int i = 0; i < MAX_LIGHTSTYLES; i++)
        d_lightstylevalue[i] = NORMAL_LIGHTSTYLE_VALUE;
}
