// Two maps of the server's CDACGameRules: the destructors of their trees
// src: ~CDACGameRules (server.dll:0x1a4dc0) passes the members at +0x240 and +0x270; the stored names of the maps are in the NewNode
//      functions that the users of these members call (server.dll:0x1c5aa0 -> 0x1eff60, 0x1aa630 -> 0x1ffc40).
#include "source2/dac_player_slot.h"
#include "source2/tier1/utlmap.h"

// +0x240: server.dll:0x1f40c0 (227 B)
typedef CUtlMap<PlayerSlot_t, PlayerSlot_t, int, CDefLess<PlayerSlot_t> > SlotToSlotMap_t;
template CUtlRBTree<SlotToSlotMap_t::Node_t, int, SlotToSlotMap_t::CKeyLess>::~CUtlRBTree();

// +0x270: server.dll:0x1f41b0 (227 B)
typedef CUtlMap<uint32_t, PlayerSlot_t, int, CDefLess<uint32_t> > UintToSlotMap_t;
template CUtlRBTree<UintToSlotMap_t::Node_t, int, UintToSlotMap_t::CKeyLess>::~CUtlRBTree();
