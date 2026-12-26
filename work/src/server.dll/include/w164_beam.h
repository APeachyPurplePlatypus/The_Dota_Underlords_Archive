#pragma once
// src: RTTI CBeam; schema (work/schemas/server.dll.json: CBeam 0x6d8 [24 fields], base CBaseModelEntity 0x638)
// Own declaration up to m_fEndWidth with the networked widths as CNetworkVarBase wrappers (w145_netvar.h).
#include <stddef.h>
#include <stdint.h>
#include "../../../include/source2/server_entities.h"
#include "w145_netvar.h"
#include "pose_controller_inputs.h"

#ifndef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b)) // as tier0 basetypes.h
#endif
#define MAX_BEAM_WIDTH 102.3f // src: server.dll .rdata 0xfb6438 (clamp constant of the width setters)

struct ResourceBinding_t;
class InfoForResourceTypeIMaterial2;
template <class T>
class CStrongHandle {
public:
    const ResourceBinding_t* m_pBinding; // 8 B resource binding pointer
};

class CBeam : public CBaseModelEntity {
public:
    float m_flFrameRate;                                    // +0x638
    float m_flHDRColorScale;                                // +0x63c
    float m_flFireTime;                                     // +0x640
    float m_flDamage;                                       // +0x644
    uint8_t m_nNumBeamEnts;                                 // +0x648
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hBaseMaterial; // +0x650
    CStrongHandle<InfoForResourceTypeIMaterial2> m_nHaloIndex;    // +0x658
    int32_t m_nBeamType;                                    // +0x660 (BeamType_t)
    uint32_t m_nBeamFlags;                                  // +0x664
    CBaseHandle m_hAttachEntity[10];                        // +0x668
    uint8_t m_nAttachIndex[10];                             // +0x690 (AttachmentHandle_t)
    CNetworkVarBase<float, CBeam, 0x69c> m_fWidth;          // +0x69c
    CNetworkVarBase<float, CBeam, 0x6a0> m_fEndWidth;       // +0x6a0

    void SetWidth(float width) { m_fWidth.Set(MIN(MAX_BEAM_WIDTH, width)); }
    void SetEndWidth(float endWidth) { m_fEndWidth.Set(MIN(MAX_BEAM_WIDTH, endWidth)); }
    void InputWidth(const CEntityInputData& inputdata);     // src: str "InputWidth" (datadesc, server.dll:0x7f5600)
};
static_assert(offsetof(CBeam, m_hBaseMaterial) == 0x650, "CBeam::m_hBaseMaterial");
static_assert(offsetof(CBeam, m_hAttachEntity) == 0x668, "CBeam::m_hAttachEntity");
static_assert(offsetof(CBeam, m_nAttachIndex) == 0x690, "CBeam::m_nAttachIndex");
static_assert(offsetof(CBeam, m_fWidth) == 0x69c, "CBeam::m_fWidth");
static_assert(offsetof(CBeam, m_fEndWidth) == 0x6a0, "CBeam::m_fEndWidth");
