#pragma once
// src: RTTI (.?AVCPhysConvert@@ in server.dll); schema (work/schemas/server.dll.json: 0x478, 3 fields, base CLogicalEntity);
//      initial value: the constructor expanded in the schema class operation server.dll:0x8d8520.
#include "server_entities.h"

class CPhysConvert : public CLogicalEntity {
public:
    CEntityOutput m_OnConvert;     // +0x440
    CUtlSymbolLarge m_swapModel;   // +0x468
    float m_flMassOverride = 0.0f; // +0x470
};
static_assert(offsetof(CPhysConvert, m_swapModel) == 0x468, "CPhysConvert::m_swapModel");
static_assert(sizeof(CPhysConvert) == 0x478, "CPhysConvert size");
