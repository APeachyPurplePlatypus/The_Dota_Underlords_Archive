#pragma once
// src: RTTI CMathColorBlend; schema (work/schemas/server.dll.json: CMathColorBlend 0x478, 5 fields, base CLogicalEntity 0x440);
//      Source SDK logicentities.cpp (math_colorblend). Own declaration up to m_flInMax.
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../../include/source2/server_entities.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning

void FUN_00b38390(CEntityKeyValues* pKV, uint32_t nKeyHash); // src: server.dll:0xb38390 (removes a key from the spawn key values)

class CMathColorBlend : public CLogicalEntity {
public:
    void Spawn(CEntityKeyValues* pKV); // server.dll:0x881070

    float m_flInMin; // +0x440
    float m_flInMax; // +0x444
};
static_assert(offsetof(CMathColorBlend, m_flInMax) == 0x444, "CMathColorBlend::m_flInMax");
