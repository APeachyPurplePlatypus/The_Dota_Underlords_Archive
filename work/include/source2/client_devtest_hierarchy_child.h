#pragma once
// src: schema (work/schemas/client.dll.json: C_DevtestHierarchyChild sizeof 0xb18 [0 fields])
//      RTTI (.?AVC_DevtestHierarchyChild@@ in client.dll:0x603450)
//      str "%s has a health specified in model '%s'. Use prop_physics or prop_dynamic instead.\n" @ 0xe25410
// Canonical Source 2 C_DevtestHierarchyChild header (reads client_props.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_props.h"

extern "C" __declspec(dllimport) void Warning(const char* fmt, ...);

struct CHierarchyChildClassInfo {
    uint8_t m_Opaque00[0x58];          // +0x00..+0x58 // RULE-EXCEPTION: filler-member, opaque CEntityClassInfo prefix before component offset table (+0x58)
    uint16_t* m_pComponentOffsetTable; // +0x58
};
static_assert(offsetof(CHierarchyChildClassInfo, m_pComponentOffsetTable) == 0x58, "CHierarchyChildClassInfo::m_pComponentOffsetTable");

struct CHierarchyChildSkeletonModel {
    uint8_t m_Opaque00[0x218]; // +0x000..+0x218 // RULE-EXCEPTION: filler-member, opaque CSkeletonInstance prefix before model name (+0x218)
    const char* m_pszModelName;// +0x218
};
static_assert(offsetof(CHierarchyChildSkeletonModel, m_pszModelName) == 0x218, "CHierarchyChildSkeletonModel::m_pszModelName");

extern int32_t g_nHierarchyChildBodyCompId; // src: client.dll:0x10a9940
extern void HierarchyChild_BaseOnPostDataChanged(C_BaseModelEntity* pEnt, uint32_t nUpdateType); // src: client.dll:0x5ff350
extern void HierarchyChild_AddToEntityList(C_BaseEntity* pEnt, int32_t nArg1, int32_t nArg2);   // src: client.dll:0x7cdb40
extern void* HierarchyChild_GetModel(C_BaseAnimating* pEnt);                                     // src: client.dll:0x5e6a50
extern uint32_t HierarchyChild_GetModelFlags(void* pModel);                                      // src: client.dll:0xaef220
extern void HierarchyChild_OnNewModel(C_BaseAnimating* pEnt);                                    // src: client.dll:0x5ef4f0

class C_DevtestHierarchyChild : public C_DynamicProp {
public:
    void OnPostDataChanged(uint32_t nUpdateType); // src: client.dll:0x603450
};
static_assert(sizeof(C_DevtestHierarchyChild) == 0xb18, "C_DevtestHierarchyChild size");
