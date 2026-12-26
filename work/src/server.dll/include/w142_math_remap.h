#pragma once
// src: RTTI CMathRemap; schema (work/schemas/server.dll.json: CMathRemap 0x520, base CLogicalEntity 0x440)
// Fields listed up to the last one used.
#include "../../../include/source2/server_multi_light_proxy.h"

class CMathRemap : public CLogicalEntity {
public:
    float m_flInMin;      // +0x440
    float m_flInMax;      // +0x444
    float m_flOut1;       // +0x448
    float m_flOut2;       // +0x44c
    float m_flOldInValue; // +0x450
    bool m_bEnabled;      // +0x454 (schema span 4)

    void Spawn(CEntityKeyValues* pKV); // server.dll:0x880a30
};
static_assert(offsetof(CMathRemap, m_flInMin) == 0x440, "m_flInMin");
static_assert(offsetof(CMathRemap, m_flInMax) == 0x444, "m_flInMax");
static_assert(offsetof(CMathRemap, m_bEnabled) == 0x454, "m_bEnabled");
