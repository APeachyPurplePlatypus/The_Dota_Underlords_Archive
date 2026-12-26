// src: Source 2 DAC & Engine strong-typedef schema atomic ops dispatchers
//      host.dll:0x1ee450..0x1eeb44 (MatchID_t, DACLobbyID_t, PlayerSlot_t, DACEquipSubSlot_t,
//                                   DACAbilityID_t, DACPuzzleID_t, DACStreetfightID_t, UnderlordID_t),
//      server.dll:0x431630..0x431c50, client.dll:0x3092f0..0x30d9c0 (8 types x 3 DLLs = 24 functions, 5,208B).
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, flags=[]).

#include "../../include/source2/schema_atomic_ops.h"

struct MatchID_t          : SchemaStrongHandleBase<uint64_t> {};
struct DACLobbyID_t       : SchemaStrongHandleBase<uint64_t> {};
struct PlayerSlot_t       : SchemaStrongHandleBase<uint8_t>  {};
struct DACEquipSubSlot_t  : SchemaStrongHandleBase<uint16_t> {};
struct DACAbilityID_t     : SchemaStrongHandleBase<uint32_t> {};
struct DACPuzzleID_t      : SchemaStrongHandleBase<uint32_t> {};
struct DACStreetfightID_t : SchemaStrongHandleBase<uint32_t> {};
struct UnderlordID_t      : SchemaStrongHandleBase<uint8_t>  {};

static_assert(sizeof(MatchID_t) == 8, "MatchID_t size");
static_assert(sizeof(DACLobbyID_t) == 8, "DACLobbyID_t size");
static_assert(sizeof(PlayerSlot_t) == 1, "PlayerSlot_t size");
static_assert(sizeof(DACEquipSubSlot_t) == 2, "DACEquipSubSlot_t size");
static_assert(sizeof(DACAbilityID_t) == 4, "DACAbilityID_t size");
static_assert(sizeof(DACPuzzleID_t) == 4, "DACPuzzleID_t size");
static_assert(sizeof(DACStreetfightID_t) == 4, "DACStreetfightID_t size");
static_assert(sizeof(UnderlordID_t) == 1, "UnderlordID_t size");

template void* SchemaAtomicBindingOps<MatchID_t, 10>(int, void*, const void*);
template void* SchemaAtomicBindingOps<DACLobbyID_t, 10>(int, void*, const void*);
template void* SchemaAtomicBindingOps<PlayerSlot_t, 4>(int, void*, const void*);
template void* SchemaAtomicBindingOps<DACEquipSubSlot_t, 6>(int, void*, const void*);
template void* SchemaAtomicBindingOps<DACAbilityID_t, 8>(int, void*, const void*);
template void* SchemaAtomicBindingOps<DACPuzzleID_t, 8>(int, void*, const void*);
template void* SchemaAtomicBindingOps<DACStreetfightID_t, 8>(int, void*, const void*);
template void* SchemaAtomicBindingOps<UnderlordID_t, 4>(int, void*, const void*);
