#pragma once

#include "base_temp_entity_list_node.h"
#include "../../protos/gen/te.pb.h"

// src: RTTI CTEPhysicsProp, server.dll:0xa65d70
class CTEPhysicsProp : public CBaseTempEntityListNode {
public:
    CTEPhysicsProp();
    ~CTEPhysicsProp() override;
    void Dispatch(IRecipientFilter* pFilter) override;
    CMsgTEPhysicsProp m_Msg;
};

static_assert(offsetof(CTEPhysicsProp, m_Msg) == 0x48, "physics prop payload");
static_assert(sizeof(CMsgTEPhysicsProp) == 0x50, "TE_PhysicsPropId message size");
static_assert(sizeof(CTEPhysicsProp) == 0x98, "physics prop temp entity size");
