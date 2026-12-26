// Link group: tracers (server.dll). UTIL_Tracer does not receive its velocity (0 at both calls), so its callers match only in one link with it. UTIL_Tracer is a real
// neighbour that does not match yet and has no row.
// src: public Source SDK game/shared/util_shared.cpp (UTIL_Tracer), baseentity_shared.cpp (CBaseEntity::MakeTracer); str "Tracer"
#include "source2/server_entity_index_lookup.h"
#include "source2/server_particle_parse.h"
#include "source2/gamemovement.h"

void VectorAngles(const Vector& forward, QAngle& angles); // src: server.dll:0xb8f050

// public Source SDK shareddefs.h
enum { TRACER_DONT_USE_ATTACHMENT = -1 };
enum { TRACER_FLAG_WHIZ = 0x0001, TRACER_FLAG_USEATTACHMENT = 0x0002 };
// public Source SDK basetempentity.h / shareddefs.h
enum { TRACER_LINE = 1, TRACER_LINE_AND_WHIZ = 4 };

// src: public Source SDK networkvar.h GetForModify: the change is reported first, the caller writes the member
template <class T>
inline T& GetNetworkedMemberForModify(CEffectData& data, T& member) {
    uint32_t nOffset = static_cast<uint32_t>(reinterpret_cast<char*>(&member) - reinterpret_cast<char*>(&data));
    data.NetworkStateChanged(nOffset, -1, ChangeAccessorFieldPathIndex_t());
    return member;
}

// The entity system's reference handle of an entity, invalid without one
inline uint32_t RefEHandleIndex(const CBaseEntity* pEntity) {
    return pEntity ? GetRefEHandleParts(pEntity).m_Index : CEntityHandle::INVALID_EHANDLE_INDEX;
}

// src: public Source SDK baseentity.h entindex
inline int entindex(const CBaseEntity* pEntity) {
    CEntityIndex nIndex = pEntity->GetEntityIndex();
    return nIndex.Get();
}

// guess: name. As in client_entity_index_lookup.h, with the test for indices below -1.
inline CBaseEntity* CheckedEntityByIndex(CEntityIndex nIndex) {
    if (nIndex.Get() < -1)
        return nullptr;
    return EntityByIndex(&g_pWorldEntitySystem->m_EntityList, nIndex);
}

void UTIL_Tracer(const Vector& vecStart, const Vector& vecEnd, int iEntIndex, int iAttachment = TRACER_DONT_USE_ATTACHMENT,
                 float flVelocity = 0.0f, bool bWhiz = false, const char* pCustomTracerName = nullptr,
                 HParticleSystemDefinition hParticle = nullptr);

// server.dll:0x791660 (752 B), no row: vecStart and iAttachment are in r14 and esi, ours exchanged
void UTIL_Tracer(const Vector& vecStart, const Vector& vecEnd, int iEntIndex, int iAttachment, float flVelocity, bool bWhiz,
                 const char* pCustomTracerName, HParticleSystemDefinition hParticle) {
    CEffectData data;
    SetNetworkedMember(data, data.m_vStart, vecStart);
    SetNetworkedMember(data, data.m_vOrigin, vecEnd);
    SetNetworkedMember(data, data.m_hEntity.m_Value.m_Index, RefEHandleIndex(CheckedEntityByIndex(iEntIndex)));
    SetNetworkedMember(data, data.m_flScale, flVelocity);
    SetNetworkedMember(data, data.m_nHitBox, uint16_t(0));

    QAngle& vecAngles = GetNetworkedMemberForModify(data, data.m_vAngles.m_Value);
    Vector vecDirection = vecEnd - vecStart;
    VectorNormalize(vecDirection);
    VectorAngles(vecDirection, vecAngles);

    // Flags
    if (bWhiz)
        SetNetworkedMember(data, data.m_fFlags, uint8_t(data.m_fFlags | TRACER_FLAG_WHIZ));

    if (iAttachment != TRACER_DONT_USE_ATTACHMENT) {
        SetNetworkedMember(data, data.m_fFlags, uint8_t(data.m_fFlags | TRACER_FLAG_USEATTACHMENT));
        SetNetworkedMember(data, data.m_nAttachmentIndex, int8_t(iAttachment));
    }

    SetNetworkedMember(data, data.m_nEffectIndex, reinterpret_cast<uint64_t>(hParticle.m_pBinding));

    // Fire it off
    if (pCustomTracerName)
        DispatchEffect(pCustomTracerName, data);
    else
        DispatchEffect("Tracer", data);
}

// server.dll:0x3ab9b0 (222 B)
void CBaseEntity::MakeTracer(const Vector& vecTracerSrc, const CGameTrace& tr, int iTracerType) {
    const char* pszTracerName = GetTracerType();
    Vector vNewSrc = vecTracerSrc;
    int iAttachment = GetTracerAttachment();

    switch (iTracerType) {
    case TRACER_LINE:
        UTIL_Tracer(vNewSrc, tr.m_vEndPos, entindex(this), iAttachment, 0.0f, false, pszTracerName);
        break;
    case TRACER_LINE_AND_WHIZ:
        UTIL_Tracer(vNewSrc, tr.m_vEndPos, entindex(this), iAttachment, 0.0f, true, pszTracerName);
        break;
    }
}
