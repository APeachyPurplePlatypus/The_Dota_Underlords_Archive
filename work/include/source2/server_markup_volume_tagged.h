#pragma once
// src: RTTI (.?AVCMarkupVolumeTagged@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CMarkupVolumeTagged 0x678 [5 fields],
//              CMarkupVolume 0x640 [1 field], base CBaseModelEntity 0x638);
//      reads server_entities.h read-only.
// Standalone Source 2 server CMarkupVolumeTagged header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "server_entities.h"

class CMarkupVolumeTagged;

namespace MarkupVolumeTaggedDetail {

void UnregisterMarkupVolume(CMarkupVolumeTagged* pVolume, CMarkupVolumeTagged* pEntry); // src: server.dll:0x88c540
void BaseEntityUpdateOnRemove(CBaseEntity* pSelf);                                       // src: server.dll:0x7d5ab0

} // namespace MarkupVolumeTaggedDetail

// ---- CMarkupVolumeTagged (schema server.dll.json: sizeof 0x678, 5 fields, base CMarkupVolume -> CBaseModelEntity 0x638) ----
class CMarkupVolumeTagged : public CBaseModelEntity {
public:
    void UpdateOnRemove(); // server.dll:0x88de00 (30 B)
    // src: script binding name "HasTag" in the class description builder server.dll:0x440200
    bool HasTag(const char* pszTagName); // server.dll:0x88dfe0

    bool m_bEnabled;             // +0x638 (inherited from CMarkupVolume)
    uint64_t m_aGroupEntries[6]; // +0x640..+0x670
    bool m_bIsGroup;             // +0x670
    bool m_bGroupByPrefab;       // +0x671
    bool m_bGroupByVolume;       // +0x672
    bool m_bGroupOtherGroups;    // +0x673
    bool m_bIsInGroup;           // +0x674
};
static_assert(offsetof(CMarkupVolumeTagged, m_bEnabled) == 0x638, "m_bEnabled");
static_assert(offsetof(CMarkupVolumeTagged, m_bIsGroup) == 0x670, "m_bIsGroup");
static_assert(offsetof(CMarkupVolumeTagged, m_bGroupByPrefab) == 0x671, "m_bGroupByPrefab");
static_assert(offsetof(CMarkupVolumeTagged, m_bGroupByVolume) == 0x672, "m_bGroupByVolume");
static_assert(offsetof(CMarkupVolumeTagged, m_bGroupOtherGroups) == 0x673, "m_bGroupOtherGroups");
static_assert(offsetof(CMarkupVolumeTagged, m_bIsInGroup) == 0x674, "m_bIsInGroup");
static_assert(sizeof(CMarkupVolumeTagged) == 0x678, "CMarkupVolumeTagged size");
