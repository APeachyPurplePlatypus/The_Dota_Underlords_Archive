// CLagCompensationManager: the deleting destructor (server.dll:0x8f6fe0) and the atexit destructor (0xc44ab0, .text$yd) of the
// static instance server.dll:0x11f9a10. DeleteTracks (0x8f6e70, 355 B) is the second caller of the map tree's Purge in the unit;
// it does not match yet: Purge of tier1/utlrbtree.h (200 B, shipped form 187 B, 0x1f9ec0 in PARKED.md) is expanded in it.
// src: RTTI .?AVCLagCompensationManager@@ (vtable server.dll:0xf5e030, held by the instance in .data; registered as
//      "LagCompensationManager"); public SDK player_lagcompensation.cpp.
// Recipe: game area, 14.29.30148 valve /Ob3 /fp:fast (/d2OptimizeMagicStatics- omitted: .text$yd is outside link_domains and
// no function here holds a local static).
#define SOURCE2_NO_GLOBAL_DELETE // the shipped code calls the sized operator delete 0xb7f090
#include <stddef.h>
#include "../../include/source2/entity_common.h"
#include "../../include/source2/tier1/utlmap.h"

// Track of one entity. Only the size (0xf00, the sized delete at 0x8f6ef5) and the two fixed-growable vectors its destructor
// 0x8f7070 releases are known. guess: all names.
struct LagBoneRecord_t {
    float m_flValues[14]; // 0x38 bytes: 32 of them are stored inline at +0x1b0
};
struct LagLayerRecord_t {
    float m_flValues[12]; // 0x30 bytes: 32 of them are stored inline at +0x900
};
template <class T>
struct LagInlineVector_t { // CUtlVector over fixed-growable memory
    int m_Size;                // +0x00
    uint64_t m_nMallocGrowSize; // +0x08
    T* m_pMemory;              // +0x10
    int m_nAllocationCount;    // +0x18
    int m_nGrowSize;           // +0x1c
    T m_FixedMemory[32];       // +0x20
};
struct LagRecordQueue_t {
    void* m_pBlocks;           // +0x00 freed as a singly linked list of blocks
    int m_nBlocks;             // +0x08
    uint64_t m_nRecords[47];   // +0x10
};
struct LagCompensationTrack_t {
    ~LagCompensationTrack_t(); // server.dll:0x8f7070

    uint64_t m_nOwner;                            // +0x000
    LagRecordQueue_t m_Queue;                     // +0x008
    LagInlineVector_t<LagBoneRecord_t> m_Bones;   // +0x190
    float m_flBounds[12];                         // +0x8b0
    LagInlineVector_t<LagLayerRecord_t> m_Layers; // +0x8e0
};
static_assert(offsetof(LagCompensationTrack_t, m_Bones) == 0x190, "LagCompensationTrack_t::m_Bones");
static_assert(offsetof(LagCompensationTrack_t, m_Layers) == 0x8e0, "LagCompensationTrack_t::m_Layers");
static_assert(sizeof(LagCompensationTrack_t) == 0xf00, "LagCompensationTrack_t size");

// src: RTTI, second vtable 0xf5dff0 at +0x10; no virtual destructor (its vtable is not restored on destruction)
class ILagCompensationManager {
public:
    virtual void v00() = 0; // guess: placeholder
};

class CLagCompensationManager : public CAutoGameSystem, public ILagCompensationManager {
public:
    void v00() override;
    void DeleteTracks(); // server.dll:0x8f6e70 (355 B) name guess

    uint64_t m_nState18;                                                      // +0x18 guess: name
    CUtlMap<uint32_t, LagCompensationTrack_t*, unsigned short> m_mapTracks;   // +0x20 guess: name; 0x18-byte nodes
    uint64_t m_nState48;                                                      // +0x48 guess: the five words are not touched here
    uint64_t m_nState50;                                                      // +0x50
    uint64_t m_nState58;                                                      // +0x58
    uint64_t m_nState60;                                                      // +0x60
    uint64_t m_nState68;                                                      // +0x68
    CUtlRBTree<uint32_t, unsigned short> m_AdditionalEntities;                // +0x70 src: public SDK name; 0x0c-byte nodes
};
static_assert(offsetof(CLagCompensationManager, m_mapTracks) == 0x20, "CLagCompensationManager::m_mapTracks");
static_assert(offsetof(CLagCompensationManager, m_AdditionalEntities) == 0x70, "CLagCompensationManager::m_AdditionalEntities");
static_assert(sizeof(CLagCompensationManager) == 0x98, "CLagCompensationManager size");

static CLagCompensationManager g_LagCompensationManager;

void CLagCompensationManager::DeleteTracks() {
    for (unsigned short i = m_mapTracks.FirstInorder(); i != m_mapTracks.InvalidIndex(); i = m_mapTracks.NextInorder(i)) {
        delete m_mapTracks[i];
    }
    m_mapTracks.Purge();
}
