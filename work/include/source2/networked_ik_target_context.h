#pragma once
// The networked state of a procedural IK target.
// src: schema CNetworkedIKProceduralTargetContext (0x40); constructor server.dll:0x783c70; assignment called by server.dll:0x44b220
#include <stddef.h>
#include <stdint.h>

#include "mathlib_types.h"

class CSchemaClassBinding;

class CNetworkedIKProceduralTargetContext {
public:
    CNetworkedIKProceduralTargetContext(); // server.dll:0x783c70
    CNetworkedIKProceduralTargetContext& operator=(const CNetworkedIKProceduralTargetContext& other);

    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0. guess: name; the constructor sets the vtable 0xefa410

    void* m_pNetworkOwner;            // +0x08 guess: name; the constructor takes it from a global (server.dll:0x1253818)
    int16_t m_nNetworkPathIndex;      // +0x10 guess: name; -1
    int32_t m_nChainIndex;            // +0x14 schema
    int32_t m_nRuleIndex;             // +0x18 schema
    Vector m_vTargetPosition;         // +0x1c schema
    Quaternion m_qTargetOrientation;  // +0x28 schema
    float m_flWeight;                 // +0x38 schema
    bool m_bIsValid;                  // +0x3c schema
};
static_assert(offsetof(CNetworkedIKProceduralTargetContext, m_nChainIndex) == 0x14, "CNetworkedIKProceduralTargetContext::m_nChainIndex");
static_assert(offsetof(CNetworkedIKProceduralTargetContext, m_qTargetOrientation) == 0x28, "CNetworkedIKProceduralTargetContext::m_qTargetOrientation");
static_assert(sizeof(CNetworkedIKProceduralTargetContext) == 0x40, "CNetworkedIKProceduralTargetContext size");
