#pragma once
// src: RTTI .?AVC_SoundOpvarSetPointEntity@@, .?AVC_SoundOpvarSetAABBEntity@@, .?AVC_SoundOpvarSetOBBEntity@@;
//      schema (work/schemas/client.dll.json: C_SoundOpvarSetPointEntity sizeof 0x4f8, 4 fields; the two subclasses add none);
//      inline constructors in the schema class ops client.dll:0x897120 / 0x897200 / 0x8972e0.
#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class C_SoundOpvarSetPointEntity : public C_BaseEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    CUtlSymbolLarge m_iszStackName = { nullptr };    // +0x04d8
    CUtlSymbolLarge m_iszOperatorName = { nullptr }; // +0x04e0
    CUtlSymbolLarge m_iszOpvarName = { nullptr };    // +0x04e8
    int32_t m_iOpvarIndex = 0;              // +0x04f0
};
static_assert(offsetof(C_SoundOpvarSetPointEntity, m_iszStackName) == 0x4d8, "C_SoundOpvarSetPointEntity::m_iszStackName");
static_assert(offsetof(C_SoundOpvarSetPointEntity, m_iOpvarIndex) == 0x4f0, "C_SoundOpvarSetPointEntity::m_iOpvarIndex");
static_assert(sizeof(C_SoundOpvarSetPointEntity) == 0x4f8, "C_SoundOpvarSetPointEntity size");

class C_SoundOpvarSetAABBEntity : public C_SoundOpvarSetPointEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
};
static_assert(sizeof(C_SoundOpvarSetAABBEntity) == 0x4f8, "C_SoundOpvarSetAABBEntity size");

class C_SoundOpvarSetOBBEntity : public C_SoundOpvarSetAABBEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
};
static_assert(sizeof(C_SoundOpvarSetOBBEntity) == 0x4f8, "C_SoundOpvarSetOBBEntity size");
