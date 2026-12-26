// src: RTTI .?AV?$CUIEvent1/2/3@... of four Panorama events that carry a protobuf message (client.dll), slot 0.
// Recipe: panorama area, 14.29.30148 valve /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
void operator delete(void* pMem, size_t nSize) noexcept;
#include "dac_gamemessages.pb.h"
#include "source2/panorama_event.h"

class PlayerSlot_t {
public:
    PlayerSlot_t() : m_nSlot(0) {}
    uint8_t m_nSlot;
};

namespace panorama {

// A message argument is passed by reference and the event keeps its own copy (constructor client.dll:0x18a840).
template <typename MESSAGE>
struct CUIEventArgTraits<const MESSAGE&> {
    using StorageType = MESSAGE;
    static const MESSAGE& ToArg(const MESSAGE& message) { return message; }
    static const MESSAGE& ToInit(const MESSAGE& message) { return message; }
    static void Clear(MESSAGE&) {}
};

template class CUIEvent1<const CMsgServerToClientChatMsg&>;                // client.dll:0x18c1d0
template class CUIEvent1<const CMsgCombatDebugSnapshot&>;                 // client.dll:0x247780
template class CUIEvent2<PlayerSlot_t, const CMsgPlayerCombatResult&>;       // client.dll:0x18c220
template class CUIEvent3<PlayerSlot_t, const CMsgPlayerCombatResult&, bool>; // client.dll:0x18bd60

} // namespace panorama
