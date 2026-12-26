#pragma once
// src: RTTI (.?AVCReloadMatchFilter@@, .?AVIEntityFindFilter@@ in server.dll & client.dll);
//      disasm server.dll:0x3e7250 (73 B, exact-refs), client.dll:0x2a9f30 (73 B, exact-refs);
//      reads frozen source2/server_entities.h (CBaseEntity, C_BaseEntity, CGameSceneNode, CSkeletonInstance) read-only.
// Canonical Source 2 CReloadMatchFilter header.

#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"

class IEntityFindFilter {
public:
    virtual bool ShouldFindEntity(CBaseEntity* pEntity) = 0;
};

class CReloadMatchFilter : public IEntityFindFilter {
public:
    void* m_hTargetResource; // +0x08
    uint64_t m_nResourceType; // +0x10 ('vmdl' = 0x6c646d76)

    bool ShouldFindEntity(CBaseEntity* pEntity) override;
    bool ShouldFindEntity(C_BaseEntity* pEntity);
};
static_assert(offsetof(CReloadMatchFilter, m_hTargetResource) == 0x08, "CReloadMatchFilter::m_hTargetResource");
static_assert(offsetof(CReloadMatchFilter, m_nResourceType) == 0x10, "CReloadMatchFilter::m_nResourceType");
static_assert(sizeof(CReloadMatchFilter) == 0x18, "CReloadMatchFilter size");
