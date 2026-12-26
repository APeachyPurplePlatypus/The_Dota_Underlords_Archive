// src: public tier1 utlhashmap.h IncrementalRehash (bit-vector form), body in the shared header; nothing is re-typed here.
// server.dll:0x2da040 (398 B): the map of the incidents of a unit. Evidence: its only caller, the find-or-insert at
// server.dll:0x2d8f20, writes the vtable of CDAC_NPC_Incident (0xdb8768) at node +0x08; nodes are 0x40 bytes with the
// link at +0x38. The key is a 4-byte integer hashed with the 32-bit mix. guess: key type int, member names.
#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlhashmaplarge_inorder.h"
#include "source2/server_dac_npc_incident.h"

template void CUtlHashMapLarge<int, CDAC_NPC_Incident>::IncrementalRehash(); // server.dll:0x2da040
