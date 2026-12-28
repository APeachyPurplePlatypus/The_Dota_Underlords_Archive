#pragma once
// The two clip brushes of the server.
// src: schema (work/schemas/server.dll.json: CFuncVPhysicsClip 0x648, CFuncInteractionLayerClip 0x650, base CBaseModelEntity);
//      data descriptions server.dll:0x7f9d50 and 0x7fa8b0 (input names)
#include <stddef.h>

#include "server_entities.h"

struct inputdata_t;

class CFuncVPhysicsClip : public CBaseModelEntity {
public:
    void InputEnable(inputdata_t& inputdata);  // server.dll:0x7fa420
    void InputDisable(inputdata_t& inputdata); // server.dll:0x7fa500

    CUtlSymbolLarge m_iFilterName; // +0x638
    CBaseHandle m_hFilter;         // +0x640
    bool m_bDisabled;              // +0x644
};
static_assert(offsetof(CFuncVPhysicsClip, m_bDisabled) == 0x644, "CFuncVPhysicsClip::m_bDisabled");
static_assert(sizeof(CFuncVPhysicsClip) == 0x648, "CFuncVPhysicsClip size");

class CFuncInteractionLayerClip : public CBaseModelEntity {
public:
    void InputEnable(inputdata_t& inputdata);  // server.dll:0x7faf90
    void InputDisable(inputdata_t& inputdata); // server.dll:0x7fb070

    bool m_bDisabled;                   // +0x638
    CUtlSymbolLarge m_iszInteractsAs;   // +0x640
    CUtlSymbolLarge m_iszInteractsWith; // +0x648
};
static_assert(offsetof(CFuncInteractionLayerClip, m_iszInteractsAs) == 0x640, "CFuncInteractionLayerClip::m_iszInteractsAs");
static_assert(sizeof(CFuncInteractionLayerClip) == 0x650, "CFuncInteractionLayerClip size");
