// src: RTTI (.?AVCBeam@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CBeam 0x6d8 [24 fields], base CBaseModelEntity 0x638);
//      public Source SDK game/shared/beam_shared.cpp (CBeam::SetStartEntity);
//      client twin client.dll:0x7bd660 (work/src/client.dll/0x7bd660_C_Beam_SetStartEndEntity.cpp);
//      calls CBeam::RelinkBeam (server.dll:0x7f5120) and DispatchUpdateTransmitState (s_nUpdateTransmitStateDepth 0x1298bdc).
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/server_entities.h"
#include "../../include/source2/entity_handle_parts.h"
#include "../../include/source2/server_entity_effects.h"

enum { EFL_FORCE_CHECK_TRANSMIT = 1 << 7 }; // public SDK const.h

struct ResourceBinding_t;
class InfoForResourceTypeIMaterial2;

template <class T>
class CStrongHandle {
public:
    const ResourceBinding_t* m_pBinding;
};

class CBeam : public CBaseModelEntity {
public:
    void SetStartEntity(CBaseEntity* pEntity);
    void RelinkBeam(); // server.dll:0x7f5120

    float m_flFrameRate;                                       // +0x638
    float m_flHDRColorScale;                                   // +0x63c
    float m_flFireTime;                                        // +0x640
    float m_flDamage;                                          // +0x644
    uint8_t m_nNumBeamEnts;                                    // +0x648
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hBaseMaterial; // +0x650
    CStrongHandle<InfoForResourceTypeIMaterial2> m_nHaloIndex;    // +0x658
    int32_t m_nBeamType;                                       // +0x660
    uint32_t m_nBeamFlags;                                     // +0x664
    CBaseHandle m_hAttachEntity[10];                           // +0x668
    uint8_t m_nAttachIndex[10];                                // +0x690
    float m_fWidth;                                            // +0x69c
    float m_fEndWidth;                                         // +0x6a0
    float m_fFadeLength;                                       // +0x6a4
    float m_fHaloScale;                                        // +0x6a8
    float m_fAmplitude;                                        // +0x6ac
    float m_fStartFrame;                                       // +0x6b0
    float m_fSpeed;                                            // +0x6b4
    float m_flFrame;                                           // +0x6b8
    int32_t m_nClipStyle;                                      // +0x6bc
    bool m_bTurnedOff;                                         // +0x6c0
    Vector m_vecEndPos;                                        // +0x6c4
    CBaseHandle m_hEndEntity;                                  // +0x6d0
    int32_t m_nDissolveType;                                   // +0x6d4
};
static_assert(offsetof(CBeam, m_hAttachEntity) == 0x668, "CBeam::m_hAttachEntity");
static_assert(sizeof(CBeam) == 0x6d8, "CBeam size");

// server.dll:0x7f4670 (216 B)
void CBeam::SetStartEntity(CBaseEntity* pEntity) {
    CBaseHandle hNew;
    SetHandlePartsFromEntity(hNew, pEntity);
    if (m_hAttachEntity[0].m_Index != hNew.m_Index) {
        int16_t nInvalidFieldPath = -1;
        NetworkStateChanged(offsetof(CBeam, m_hAttachEntity), 0, ChangeAccessorFieldPathIndex_t(nInvalidFieldPath));
        m_hAttachEntity[0] = hNew;
    }
    SetOwnerEntity(pEntity);
    RelinkBeam();
    if (pEntity) {
        pEntity->m_iEFlags |= EFL_FORCE_CHECK_TRANSMIT;
        ::DispatchUpdateTransmitState(pEntity);
    }
}
