// src: RTTI .?AVC_Beam@@; public Source SDK game/shared/beam_shared.cpp (CBeam::SetStartEntity, SetEndEntity); caller C_Beam::OnDataChanged
//      client.dll:0x7bd511, 0x7bd569
#include "../../include/source2/client_beam.h"
#include "../../include/source2/entity_handle_parts.h"
#include "include/w193_entity_lookup.h"

enum { EFL_FORCE_CHECK_TRANSMIT = 1 << 7 }; // public SDK const.h

// A networked handle: a store is skipped when the value is already there.
static inline void SetNetworkedHandle(CBaseHandle& hVar, C_BaseEntity* pEntity) {
    CBaseHandle hNew;
    SetHandlePartsFromEntity(hNew, pEntity);
    if (hVar.m_Index != hNew.m_Index)
        hVar = hNew;
}

static inline void SetOwnerEntity(C_BaseEntity* pThis, C_BaseEntity* pOwner) {
    if (EntityFromHandle(pThis->m_hOwnerEntity) != pOwner)
        SetHandlePartsFromEntity(pThis->m_hOwnerEntity, pOwner);
}

// client.dll:0x7bd660 (292 B)
void C_Beam::SetStartEntity(C_BaseEntity* pEntity) {
    SetNetworkedHandle(m_hAttachEntity[0], pEntity);
    SetOwnerEntity(this, pEntity);
    RelinkBeam();
    if (pEntity)
        pEntity->m_iEFlags |= EFL_FORCE_CHECK_TRANSMIT;
}

// client.dll:0x7bd790 (226 B)
void C_Beam::SetEndEntity(C_BaseEntity* pEntity) {
    CBaseHandle hEnd;
    SetHandlePartsFromEntity(hEnd, pEntity);
    if (m_hAttachEntity[m_nNumBeamEnts - 1].m_Index != hEnd.m_Index)
        m_hAttachEntity[m_nNumBeamEnts - 1] = hEnd;
    SetHandlePartsFromEntity(m_hEndEntity, pEntity);
    RelinkBeam();
    if (pEntity)
        pEntity->m_iEFlags |= EFL_FORCE_CHECK_TRANSMIT;
}
