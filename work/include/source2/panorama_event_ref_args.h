#pragma once
// Event arguments given by const reference (protobuf messages): the event keeps its own copy.
// src: client.dll:0x1884f0 (CUIEvent3<PlayerSlot_t, const CMsgPlayerCombatResult&, bool>: the message is constructed in the
//      event and copied into it); the same form as in client.dll:0x086f40. guess: the wrapper form.
#include "panorama_event.h"

namespace panorama {

template <typename T>
struct CUIEventArgTraits<const T&> {
    using StorageType = T;
    static const T& ToArg(const T& v) { return v; }
    static const T& ToInit(const T& v) { return v; }
    static void Clear(T&) {}
};

} // namespace panorama
