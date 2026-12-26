#pragma once
// src: RTTI (.?AVCBodyComponentBaseAnimating@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CBodyComponentBaseAnimating 0x870 [2 fields],
//              base CBodyComponentSkeletonInstance 0x520);
//      reads client_body_component_base_animating.h & server_animating_controller.h read-only.
// Standalone Source 2 server CBodyComponentBaseAnimating header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "client_body_component_base_animating.h"
#include "server_animating_controller.h"

// ---- CBodyComponentBaseAnimating (schema server.dll.json: sizeof 0x870, 2 fields, base CBodyComponentSkeletonInstance 0x520) ----
class CBodyComponentBaseAnimating : public CBodyComponentSkeletonInstance {
public:
    void SetSequenceByName(const char* pszName); // server.dll:0x6fa0b0 (83 B)

    CBaseAnimatingController m_animationController; // +0x520..+0x858
    CNetworkVarChainer __m_pChainEntity;            // +0x858..+0x870
};
static_assert(offsetof(CBodyComponentBaseAnimating, m_animationController) == 0x520, "m_animationController");
static_assert(offsetof(CBodyComponentBaseAnimating, __m_pChainEntity) == 0x858, "__m_pChainEntity");
static_assert(sizeof(CBodyComponentBaseAnimating) == 0x870, "CBodyComponentBaseAnimating size");
