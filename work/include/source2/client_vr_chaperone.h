#pragma once
// src: RTTI .?AVCVRChaperone@@, vtable client.dll:0xe990b8 (slot 3 0x887270, slot 22 0x887390). guess: names of the members and methods.
#include <stddef.h>
#include <stdint.h>

#include "entity_common.h"

class CVRChaperone : public CAutoGameSystem {
public:
    void OnFrame(); // vtable slot 22: client.dll:0x887390

    uint8_t m_Opaque10[0x30];   // +0x10..+0x40 // RULE-EXCEPTION: filler-member, members that no recorded function reads
    float m_flScaleStartTime;   // +0x40
    float m_flScaleEndTime;     // +0x44
    float m_flStartScale;       // +0x48
    float m_flEndScale;         // +0x4c
};
static_assert(offsetof(CVRChaperone, m_flEndScale) == 0x4c, "CVRChaperone::m_flEndScale");
