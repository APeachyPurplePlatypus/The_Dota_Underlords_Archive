#pragma once
#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

struct datamap_t;
// src: RTTI .?AVC_PointEntity@@; schema C_PointEntity (sizeof 0x4d8, no fields); base of C_EnvDOFController, C_SceneEntity ...
class C_PointEntity : public C_BaseEntity {
public:
    static datamap_t m_DataMap; // src: client.dll:0x105a000 (the map the recorded data description of C_PointEntity fills; named by its entity class info)
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
};
static_assert(sizeof(C_PointEntity) == 0x4d8, "C_PointEntity size");
