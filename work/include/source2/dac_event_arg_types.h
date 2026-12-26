#pragma once
// Id-typed panorama event arguments of the game UI and the argument-parser overloads their events use.
// src: RTTI .?AV?$CUIEvent1@VPlayerSlot_t@@@panorama@@, .?AV?$CUIEvent1@VUnderlordID_t@@@panorama@@,
//      .?AV?$CUIEvent1@VMatchID_t@@@panorama@@; the parsers of those events (client.dll:0xc6fe0, 0xdda70, 0x12fbf0 ...)
//      call client.dll:0xaf4490 (one-byte ids) and client.dll:0xaf4b30 (64-bit id).
// Owner: p12 (work/notes/shared-header-changes.md).
#include "client_panorama_uievent_factories.h"
#include "dac_shareddefs.h"
#include "panorama_event_parse.h"

// src: RTTI .?AVMatchID_t@@ (host.dll schema atomic, 8 bytes); zero-initialised like the other strong ids.
class MatchID_t {
public:
    MatchID_t() : m_Value(0) {}
    uint64_t m_Value; // guess: member name (same as UnderlordID_t::m_Value)
};
static_assert(sizeof(MatchID_t) == 8, "MatchID_t size");

namespace panorama {
// Folded overloads (coordinator ruling 2026-11-29 on linker-folded identical bodies): the bodies are identical code to
// the `unsigned char*` / `uint64_t*` overloads recorded at these addresses (work/src/client.dll/0xaf4490_panorama_ParseEventArg.cpp)
// and the linker kept one copy of each.
bool ParseEventArg(PlayerSlot_t* pOut, IUIPanel* pPanel, const char* pchText, const char** ppchEnd);  // src: client.dll:0xaf4490 (alias of the unsigned char* overload)
bool ParseEventArg(UnderlordID_t* pOut, IUIPanel* pPanel, const char* pchText, const char** ppchEnd); // src: client.dll:0xaf4490 (alias of the unsigned char* overload)
bool ParseEventArg(MatchID_t* pOut, IUIPanel* pPanel, const char* pchText, const char** ppchEnd);     // src: client.dll:0xaf4b30 (alias of the uint64_t* overload)
} // namespace panorama
