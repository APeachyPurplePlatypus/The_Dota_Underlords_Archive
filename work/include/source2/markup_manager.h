#pragma once
#include "entity_common.h"
#include "tier1/utllinkedlist.h"

class CMarkupVolumeTagged; // server_markup_volume_tagged.h

// src: RTTI - server.dll 0xf34e90. Overrides at slots 12, 17, 35, 37 and 38.
class CMarkupManager : public CAutoGameSystem {
public:
    void SpawnGroupPrecache(const EventSpawnGroupPrecache_t& msg) override;
    void PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) override;
    void SetGameSystemGlobal(IGameSystem* pSystem) override;
    void v37() override;
    ~CMarkupManager() override;

    struct MarkupGroup_t;

    void SpewGroups(); // server.dll:0x88c7d0 guess: name

    // src: guess - the short hash at +0 marks an unused bucket with bit 15.
    struct Bucket_t {
        int16_t m_nHash;
        uint16_t m_nGroupIndex;
    };

    // src: guess - key and group from the CUtlLinkedList instantiation in tier1_rbtree_instantiations.cpp.
    struct GroupEntry_t {
        const char* m_pName;
        MarkupGroup_t* m_pGroup;
    };

    // src: guess - 0x890ef5..0x890f33 clears the hash table before constructing the group list.
    struct GroupIndex_t {
        CUtlMemory<Bucket_t> m_Buckets;
        int m_nUsed = 0;
        int m_nInitialCapacity = 32;
        bool m_bGrowing = false;
        uint8_t m_ProbeLimits[2] = {};

        GroupIndex_t() {
            for (int i = 0; i < m_Buckets.NumAllocated(); ++i)
                m_Buckets[i].m_nHash = INT16_MIN;
        }
    };

    // src: guess - field names and pending element type inferred from ownership and cleanup.
    MarkupGroup_t* m_pCurrentGroup;
    GroupIndex_t m_GroupIndex;
    CUtlLinkedList<GroupEntry_t> m_Groups;

    // m_GroupIndex and m_Groups are one CUtlStableHashtable (tier1/utlstablehashtable.h); that header cannot be used here because
    // the entity headers bring the other CUtlHashtable. The three functions are its SDK bodies.
    typedef unsigned int GroupHandle_t;
    GroupHandle_t FirstGroup() const { return ExtendInvalidHandle(m_Groups.Head()); }
    GroupHandle_t NextGroup(GroupHandle_t h) const { return ExtendInvalidHandle(m_Groups.Next(h)); }
    static GroupHandle_t ExtendInvalidHandle(uint16_t x) { uint32_t a = x; return a | ((a < 0xFFFFu) ? 0 : -1); }

    CUtlVector<CMarkupVolumeTagged*> m_Volumes; // src: server.dll:0x88c94f..0x88c968 (reads m_bIsInGroup of each)
    int m_nFramesRemaining = 0; // slot 17, 0x88c156
};
static_assert(sizeof(CMarkupManager) == 0x80, "CMarkupManager size");
