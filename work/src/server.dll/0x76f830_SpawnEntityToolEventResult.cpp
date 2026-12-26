// src: RTTI SpawnEntityToolEventResult_t at server vftable 0xef1c90.
// The registration at 0x75d0dc stores the receiver and callback after the message.
#include "source2/interfaces/itoolgamesimulationdispatcher.h"
#include "gametoolevents.pb.cc"

extern IProtobufBinding g_SpawnEntityResultBinding; // 0x117cc28, 0x10838d8
extern INetworkMessageInternal* g_pSpawnEntityResultDescriptor; // 0x12b36d8, 0x118d808
extern INetworkMessageInternal* g_pSpawnEntityResultEvent; // 0x12b3708, 0x118d948

struct SpawnEntityToolEventResult_t : SpawnEntityToolEventResult {
    void* receiver;
    int (*callback)(void*, const SpawnEntityToolEvent&, SpawnEntityToolEventResult&);

    void OnSpawnEntity(const SpawnEntityToolEvent& request);
};

// src: guess - dispatch a reply only if the spawn handler returns 1.
void SpawnEntityToolEventResult_t::OnSpawnEntity(const SpawnEntityToolEvent& request) {
    Clear();
    if (callback(receiver, request, *this) == 1) {
        auto* dispatcher = g_pToolEventSystem;
        if (!g_pSpawnEntityResultEvent) {
            auto* messages = g_pNetworkMessages;
            if (!g_pSpawnEntityResultDescriptor) {
                g_pSpawnEntityResultDescriptor = messages->FindOrCreateNetMessage(
                    -1, &g_SpawnEntityResultBinding, sizeof(SpawnEntityToolEventResult), nullptr, false, true);
            }
            g_pSpawnEntityResultEvent = g_pSpawnEntityResultDescriptor;
        }
        dispatcher->PostEvent(g_pSpawnEntityResultEvent, this);
    }
}
