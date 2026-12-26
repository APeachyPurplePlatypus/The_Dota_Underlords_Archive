// src: RTTI .?AV?$CUIPanelEvent1@Vitem_definition_index_t@@@panorama@@ (vtable client.dll:0xd129f0),
//      .?AV?$CUIPanelEvent2@W4EUnitKeyword@@VPlayerSlot_t@@@panorama@@ (0xd3a3d0),
//      .?AV?$CUIPanelEvent1@VPlayerSlot_t@@@panorama@@ (0xd4de48). Clone is slot 6 of each vtable.
// Clone of three panel events of the game; the bodies are the templates of panorama_event.h.
#include "../../include/source2/client_panorama_uievent_factories_ext.h"

namespace panorama {

template class CUIPanelEvent1<item_definition_index_t>;       // Clone client.dll:0x0e8530
template class CUIPanelEvent2<EUnitKeyword, PlayerSlot_t>;    // Clone client.dll:0x1c9f00
template class CUIPanelEvent1<PlayerSlot_t>;                  // Clone client.dll:0x224900

} // namespace panorama
