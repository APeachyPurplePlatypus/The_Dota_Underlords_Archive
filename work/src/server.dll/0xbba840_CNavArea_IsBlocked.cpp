// src: RTTI (`??_7CNavArea@@6B@`); str (`"nav_blockers_can_affect_flow"`);
//      matches Source 2 CNavArea::IsBlocked(int teamID, bool ignoreNavBlockers).
// Area: tier1 | Canonical recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.

#include "source2/server_convar_ref.h"
#include <stddef.h>
#include <stdint.h>

extern uint64_t g_aNavTeamBlockAttr[];

struct CNavPolyBase {
    virtual ~CNavPolyBase() = default;

    uint32_t m_id;            // +0x08
    uint32_t m_nHullIndex;    // +0x0c
    float m_nwCorner[3];      // +0x10
    float m_seCorner[3];      // +0x1c
    float m_flNeZ;            // +0x28
    float m_flSwZ;            // +0x2c
    float m_center[3];        // +0x30
    float m_flInvDxCorners;   // +0x3c
    float m_flInvDyCorners;   // +0x40
    uint32_t m_nPlace;        // +0x44
    uint64_t m_pParent;       // +0x48
    uint64_t m_pNextOpen;     // +0x50
    uint64_t m_pPrevOpen;     // +0x58
    uint32_t m_openMarker;    // +0x60
    uint32_t m_marker;        // +0x64
    float m_flTotalCost;      // +0x68
    float m_flCostSoFar;      // +0x6c
    uint64_t m_pNavMesh;      // +0x70
    uint64_t m_pOwnerArea;    // +0x78
    uint32_t m_nPolyFlags;    // +0x80
    uint32_t m_nBlockFlags;   // +0x84
};
static_assert(sizeof(CNavPolyBase) == 0x88, "CNavPolyBase size");

class CNavArea : public CNavPolyBase {
public:
    bool IsBlocked(int teamID, bool ignoreNavBlockers) const;

    uint64_t m_attributeFlags; // +0x88
    void* m_pAuxData;          // +0x90
    uint64_t m_aAreaMetrics[2];// +0x98
    uint32_t m_nSearchMarker;  // +0xa8
    uint8_t m_nBlockedTeams;   // +0xac
};
static_assert(offsetof(CNavArea, m_nBlockFlags) == 0x84, "CNavArea::m_nBlockFlags");
static_assert(offsetof(CNavArea, m_attributeFlags) == 0x88, "CNavArea::m_attributeFlags");
static_assert(offsetof(CNavArea, m_nBlockedTeams) == 0xac, "CNavArea::m_nBlockedTeams");

// server.dll:0xbba840 (299 B)
bool CNavArea::IsBlocked(int teamID, bool ignoreNavBlockers) const {
    static ConVarRef nav_blockers_can_affect_flow("nav_blockers_can_affect_flow");

    if (ignoreNavBlockers && (m_nBlockFlags & 4)) {
        if (!nav_blockers_can_affect_flow.GetBool() || !(m_nBlockFlags & 2)) {
            return false;
        }
    }

    if (teamID == -1) {
        return m_nBlockedTeams != 0;
    }

    if (m_attributeFlags & g_aNavTeamBlockAttr[teamID]) {
        return true;
    }

    return (((teamID & 1) == 0) ? m_nBlockedTeams : (m_nBlockedTeams >> 1)) & 1;
}
