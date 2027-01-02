// CUtlHashtable::DoRealloc, BumpEntry, DoInsertUnconstructed, DoInsert and DoRemove for the hash tables of the modules, one block per entry size.
// src: public SDK tier1/utlhashtable.h; the owner that proves each element type is named at its block.
// Each block also has the insert function of its table, which the module holds too: it is the second user of
// DoInsertUnconstructed, as in the module, so DoRealloc calls that function instead of expanding it.
// Recipe: 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/tier1/utlsymbollarge.h"
#include "source2/tier1/utlstablehashtable.h"
#include "source2/ambient_cube.h"
#include "source2/debug_overlay_spawn_group.h"
#include "source2/net_buffer_key.h"
#include "source2/snd_op_event_guid.h"
#include "source2/tier1/utldelegate.h"
#include "source2/tier1_containers.h"

class CBaseEntity;
struct vphysicsupdateai_t; // src: RTTI

// Entries of 8 bytes: the ids of a symbol table. src: public SDK tier1/utlsymbollarge.h; str "CUtlSymbolTableLargeBase"; the case-insensitive
// table of the item schema (server.dll:0x12bdab8) inserts through 0x9da2c0.
typedef CUtlHashtable<UtlSymLargeId_t, empty_t, UtlSymTableLargeOwnerOffset, UtlSymTableLargeEqualFunctor> SymbolIdTable_t;

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
bool UtlSymTableLargeEqualFunctor::operator()(const UtlSymLargeId_t& a, const UtlSymLargeId_t& b) const {
    const CUtlSymbolTableLarge* pTable = GetTable();
    const char* stored = pTable->String(a);
    const char* candidate = pTable->String(b);
    return V_stricmp_fast(stored, candidate) == 0;
}

template void SymbolIdTable_t::DoRealloc(int);                                  // server.dll:0xaed40, client.dll and host.dll:0x27ff20 (636 B)
template void SymbolIdTable_t::BumpEntry(unsigned int);                         // server.dll:0xaefc0, client.dll:0x2ecda0, host.dll:0x27f2c0 (284 B)
template int SymbolIdTable_t::DoInsertUnconstructed(unsigned int, bool);        // server.dll:0xaec80 (191 B)
template UtlHashHandle_t SymbolIdTable_t::DoInsert<UtlSymLargeId_t, empty_t>(UtlSymLargeId_t, empty_t, unsigned int); // server.dll:0x9da2c0, client.dll:0x930850 (495 B)

// Entries of 12 bytes: the set of living ragdolls. src: server.dll:0x92f4e0 (str "prop_ragdoll") fills it from the handles of the
// ragdoll list, then looks for the ones that are not in it (RTTI cast to CBaseAnimating).
class CBaseAnimating;
typedef CUtlHashtable<CBaseAnimating*, empty_t> RagdollSet_t;
template void RagdollSet_t::BumpEntry(unsigned int);                            // server.dll:0x9360b0, client.dll:0x6d81b0, host.dll:0x1bdab0 (314 B)
template int RagdollSet_t::DoInsertUnconstructed(unsigned int, bool);           // server.dll:0x935720 (195 B)
template UtlHashHandle_t RagdollSet_t::DoInsert<CBaseAnimating*>(CBaseAnimating*, unsigned int); // server.dll:0x934850, client.dll:0x895280 (345 B)
template void RagdollSet_t::DoRealloc(int);                                     // server.dll:0x935e10; does not match yet (operand order of one address), no row

// Entries of 16 bytes: the sounds started by audio animation tags.
// src: server.dll:0x6f10e0 (str "const unsigned int __cdecl IAudioAnimTag::MyTypeID(void)"): it keeps the guid that EmitSound
// (0x952180) returns under the id of the tag (slot 5 of the tag interface); 0x6f0f30 looks it up and stops the sound.
struct AnimTagID { // guess: name; a 32-bit id
    uint32_t m_nId;
    operator uint32_t() const { return m_nId; }
};
typedef CUtlHashtable<AnimTagID, SndOpEventGuid_t> AudioTagSoundTable_t;
template void AudioTagSoundTable_t::DoRealloc(int);                             // server.dll:0x71ffd0, client.dll:0x6145f0 (652 B)
template void AudioTagSoundTable_t::BumpEntry(unsigned int);                     // server.dll:0x720260, client.dll:0x614880 (320 B)
template int AudioTagSoundTable_t::DoInsertUnconstructed(unsigned int, bool);   // server.dll:0x71f9d0, client.dll:0x60ff60 (194 B)
template UtlHashHandle_t AudioTagSoundTable_t::DoInsert<const AnimTagID&, const SndOpEventGuid_t&>(const AnimTagID&, const SndOpEventGuid_t&, unsigned int); // server.dll:0x71d1c0, client.dll:0x60d9c0 (358 B)
template int AudioTagSoundTable_t::DoRemove<const AnimTagID&>(const AnimTagID&, unsigned int); // server.dll:0x71d000, client.dll:0x60d800 (433 B)

// Entries of 20 bytes: a pointer key and a pointer value.
// src: RTTI CEntityDataInstantiator<vphysicsupdateai_t>, whose table maps the entity to its data (server.dll:0x76a670).
typedef CUtlHashtable<CBaseEntity*, vphysicsupdateai_t*> EntityDataTable_t;
template void EntityDataTable_t::DoRealloc(int);                                // server.dll:0x2daa70, client.dll:0x2eadf0 (676 B)
template void EntityDataTable_t::BumpEntry(unsigned int);                       // server.dll:0x2dad20, client.dll:0x2eb0a0 (328 B)
template int EntityDataTable_t::DoInsertUnconstructed(unsigned int, bool);      // server.dll:0x2d9990, client.dll:0x2d75d0 (195 B)
template UtlHashHandle_t EntityDataTable_t::DoInsert<CBaseEntity*, vphysicsupdateai_t*>(CBaseEntity*, vphysicsupdateai_t*, unsigned int); // server.dll:0x76e810, client.dll:0x721a60 (355 B), called by 0x76a670
template int EntityDataTable_t::DoRemove<CBaseEntity*>(CBaseEntity*, unsigned int); // server.dll:0x4158c0, client.dll:0x2e6640 (473 B)

// Entries of 28 bytes: CEntitySystem's callback for each field type. src: server.dll:0xb291b0, client.dll:0xa52540
typedef CUtlHashtable<uint8_t, CUtlAbstractDelegate> FieldTypeCallbackTable_t;
template void FieldTypeCallbackTable_t::DoRealloc(int);                         // server.dll:0xb24aa0, client.dll:0xa52610 (660 B)
template void FieldTypeCallbackTable_t::BumpEntry(unsigned int);                 // server.dll:0xb20ec0, client.dll:0xa4efa0 (344 B)
template int FieldTypeCallbackTable_t::DoInsertUnconstructed(unsigned int, bool); // server.dll:0xb249d0, client.dll:0xa52540 (193 B)
template UtlHashHandle_t FieldTypeCallbackTable_t::DoInsert<const uint8_t&, const CUtlAbstractDelegate&>(const uint8_t&, const CUtlAbstractDelegate&, unsigned int, bool*); // server.dll:0xb1ade0; does not match yet (register order in the lookup), no row
template int FieldTypeCallbackTable_t::DoRemove<const uint8_t&>(const uint8_t&, unsigned int); // server.dll:0xb1b0f0, client.dll:0xa496f0 (475 B)

// Entries of 80 bytes: the ambient cube at a corner of the light probe octree. src: server.dll:0x3b6b30
typedef CUtlHashtable<int, AmbientCube_t> CornerAmbientCubeTable_t;
template void CornerAmbientCubeTable_t::DoRealloc(int);                         // server.dll:0x3c44b0, client.dll:0x282ed0 (803 B)
template void CornerAmbientCubeTable_t::BumpEntry(unsigned int);                 // server.dll:0x3c47e0, client.dll:0x283200 (451 B)
template int CornerAmbientCubeTable_t::DoInsertUnconstructed(unsigned int, bool); // server.dll:0x3c3a80, client.dll:0x282180 (195 B)
template UtlHashHandle_t CornerAmbientCubeTable_t::DoInsert<int>(int, unsigned int); // server.dll:0x3c3340, client.dll:0x281a50 (347 B)

// src: public SDK tier1/utlstringtoken.h: it compares the other token first (client.dll:0x721958, server.dll:0xb5b111).
inline bool operator==(const CUtlStringToken& a, const CUtlStringToken& b) { return b.m_nHashCode == a.m_nHashCode; }

// Entries of 36 bytes: the debug overlays of each spawn group. src: client.dll:0x6d9a10 and 0x6d9a60, slots 14 and 17 of
// CDebugOverlayGameSystem (RTTI); the key comes from CSpawnGroupMgrGameSystem::GetWorldGroupId (0x2caba0), a CUtlStringToken.
// server.dll holds byte-identical copies of DoRealloc and BumpEntry; they serve a table of the nav mesh (0xa49550) whose element type is unknown.
typedef CUtlHashtable<CUtlStringToken, SpawnGroupDebugOverlays_t> SpawnGroupOverlayTable_t;
template void SpawnGroupOverlayTable_t::DoRealloc(int);                         // client.dll:0x7299f0, server.dll:0xa4f300 (744 B)
template void SpawnGroupOverlayTable_t::BumpEntry(unsigned int);                 // client.dll:0x729ce0, server.dll:0xa4f5f0 (355 B)
template int SpawnGroupOverlayTable_t::DoInsertUnconstructed(unsigned int, bool); // client.dll:0x724c30
template UtlHashHandle_t SpawnGroupOverlayTable_t::DoInsert<const CUtlStringToken&>(const CUtlStringToken&, unsigned int); // client.dll:0x721900 (351 B)
template int SpawnGroupOverlayTable_t::DoRemove<const CUtlStringToken&>(const CUtlStringToken&, unsigned int); // client.dll:0x7286a0 (522 B)

// The net buffers by type and id. src: str "Net Buffer %s:%u - Received final partial update" (client.dll:0x6bfba0), str
// "Encountered a remove message for a net buffer that we had not received" (0x6bf9a0)
class CClientNetBuffer;
typedef CUtlHashtable<NetBufferKey_t, CClientNetBuffer*> NetBufferTable_t;
template UtlHashHandle_t NetBufferTable_t::DoInsert<const NetBufferKey_t&, CClientNetBuffer*>(const NetBufferKey_t&, CClientNetBuffer*, unsigned int); // client.dll:0x6d6220 (373 B); server.dll:0x2d9440 (CDACNetwork_Server) has the same code
template int NetBufferTable_t::DoRemove<const NetBufferKey_t&>(const NetBufferKey_t&, unsigned int); // client.dll:0x6d7360 (487 B)

// The VR tile parameters of each world. src: server.dll:0x40ea70 (str "Spawn group %s doesn't have the same tile VR parameters as other
// spawn") inserts blocks of 0x24 bytes; 0x40f360, slot 17 of CWorldGameSystem (RTTI), deletes them and removes the entry.
struct WorldVRParams_t; // guess: name; a counted block, +0x18 is the count
typedef CUtlHashtable<CUtlStringToken, WorldVRParams_t*> WorldVRParamsTable_t;
template int WorldVRParamsTable_t::DoRemove<const CUtlStringToken&>(const CUtlStringToken&, unsigned int); // server.dll:0x415c30, client.dll:0x2e69b0 (455 B)

// The debug overlay bits of each entity handle. src: server.dll:0x3ebf40 CEntityDebugGameSystem::ToggleBits
typedef CUtlHashtable<uint32_t, uint64_t> EntityDebugBitsTable_t;
template int EntityDebugBitsTable_t::DoRemove<uint32_t>(uint32_t, unsigned int); // server.dll:0x4152d0, client.dll:0x2e6460 (473 B)
template UtlHashHandle_t EntityDebugBitsTable_t::DoInsert<uint32_t, const uint64_t&>(uint32_t, const uint64_t&, unsigned int); // server.dll:0x413100, client.dll:0x2d42b0 (362 B); called by AddBits (0x3ebe60)

// Entries of 16 bytes with a pointer value: the world data of each spawn group. src: server.dll:0x40ed10, slot 14 of CWorldGameSystem (RTTI),
// fills the table at +0x18 through 0x412e20 (call at 0x40f1b6); the key is the spawn group handle.
struct CWorldSpawnGroupEntry; // server_world_gamesystem.h; guess: name
typedef CUtlHashtable<uint32_t, CWorldSpawnGroupEntry*> WorldSpawnGroupTable_t;
template UtlHashHandle_t WorldSpawnGroupTable_t::DoInsert<uint32_t, CWorldSpawnGroupEntry*>(uint32_t, CWorldSpawnGroupEntry*, unsigned int); // server.dll:0x412e20, client.dll:0x2d3fd0 (355 B)

// The nav areas by id. src: server.dll:0xba6b30 CNavMesh::AddNavArea
class CNavArea;
typedef CUtlHashtable<uint32_t, CNavArea*> NavAreaTable_t;
template UtlHashHandle_t NavAreaTable_t::DoInsert<uint32_t, CNavArea*>(uint32_t, CNavArea*, unsigned int, bool*); // server.dll:0xa49c50 (381 B)

// Ids of the nav areas that a search has seen. src: server.dll:0xa4c050 (a lambda in std::function<> over a CNavArea) inserts
// the id of the area (+0x78)
typedef CUtlHashtable<uint32_t, empty_t> NavAreaIdSet_t;
template UtlHashHandle_t NavAreaIdSet_t::DoInsert<uint32_t>(uint32_t, unsigned int); // server.dll:0xa499a0 (316 B)

// The members of a KeyValues3 table: the index of each member name. src: host.dll:0x27f000..0x280d00 (CKV3Table), server.dll:0xb5c600
typedef CUtlHashtable<CUtlStringToken, int> KV3MemberIndexTable_t;
template UtlHashHandle_t KV3MemberIndexTable_t::DoInsert<const CUtlStringToken&, int>(const CUtlStringToken&, int, unsigned int, bool*); // server.dll:0xb5aef0, client.dll:0xaa7910, host.dll:0x27cbc0 (389 B)
template int KV3MemberIndexTable_t::DoRemove<const CUtlStringToken&>(const CUtlStringToken&, unsigned int); // server.dll:0xb5b080, client.dll:0x7e26f0, host.dll:0x27cee0 (469 B)

// The sounds that the soundscape system plays, by the index of the sound. src: client.dll:0x80a0d0 copies the table and stops the sounds
// that are left (ISoundOpSystem slot 15 takes the guid); 0x80b420 moves an entry from the copy back into the table.
typedef CUtlHashtable<uint32_t, SndOpEventGuid_t> SoundscapeSoundTable_t;
template SoundscapeSoundTable_t& SoundscapeSoundTable_t::operator=(const SoundscapeSoundTable_t&); // client.dll:0x812f90 (457 B)
template int SoundscapeSoundTable_t::DoRemove<uint32_t>(uint32_t, unsigned int);                   // client.dll:0x813a90 (448 B)
template UtlHashHandle_t SoundscapeSoundTable_t::DoInsert<uint32_t, const SndOpEventGuid_t&>(uint32_t, const SndOpEventGuid_t&, unsigned int); // client.dll:0x8132e0

// The friends whose rich presence was asked for, by Steam id. src: client.dll:0x6c6630, slot 22 of CDACRichPresence (RTTI), copies the
// table; 0x6c6dd0 inserts the id that it gives to ISteamFriends (str "can_spectate").
typedef CUtlHashtable<uint64_t, empty_t> SteamIDSet_t;
template SteamIDSet_t& SteamIDSet_t::operator=(const SteamIDSet_t&);                          // client.dll:0x6d5790, host.dll:0x1db740 (460 B)
template UtlHashHandle_t SteamIDSet_t::DoInsert<uint64_t>(uint64_t, unsigned int, bool*);      // client.dll:0x6d5e90, server.dll:0xa4bd10 (368 B)
