#pragma once
// src: str "CGameParticleManager::SetParticleControlEnt: Unable to lookup attachment %s on model %s"; protobuf CUserMsg_ParticleManager.UpdateParticleEnt
// The body of 0x725f60 for the groups of its callers: the shipped calls do not pass its last two parameters. It does not match (2057 B,
// here 1231 B): the constructors of CMsgVector, of the particle message and of the recipient filter and the destructor of the message are calls in
// this link and expanded in the shipped code (inline limit).
#include "server_add_particle_bodies_ltcg.cpp"
#include "source2/server_entity_component.h"
#include "source2/server_dac_talent.h"
#include "../server.dll/include/dac_unit_origin.h"
#define SOURCE2_FPMIN_FPMAX_DEFINED
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/server_broadcast_recipient_filter.h"
#include "../../protos/gen/usermessages.pb.h"

extern const Vector vec3_invalid; // src: server.dll:0x1134bf0
extern "C" __declspec(dllimport) void Warning(const char* pszFormat, ...);

// The message class every sender of the particle messages uses. src: vtable server.dll:0xef40f0
class CUserMsg_ParticleManager_t : public CUserMsg_ParticleManager {
public:
    ~CUserMsg_ParticleManager_t() override {}
};

// guess: name. The model of an entity's skeleton, "" without one (server.dll:0x8f40f0 is the same text for a player)
static inline const char* SkeletonModelName(const CBaseEntity* pEntity)
{
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(GetBodyComponent(pEntity->m_pEntity)->m_pSceneNode->GetSkeletonForAnim());
    if (pSkeleton && pSkeleton->m_modelState.m_ModelName.m_pString)
        return pSkeleton->m_modelState.m_ModelName.m_pString;
    return "";
}

// server.dll:0x725f60 (2057 B)
bool CGameParticleManager::SetParticleControlEnt(ParticleIndex_t nIndex, int32_t nControlPoint, CBaseEntity* pEntity, int32_t nAttachType,
                                                 const char* pszAttachment, Vector vecOffset, bool bIncludeWearables, IRecipientFilter* pFilter)
{
    uint8_t nAttachment = 0;
    if (pEntity && pszAttachment) {
        nAttachment = LookupAttachment(pEntity, pszAttachment);
        if (!nAttachment)
            Warning("CGameParticleManager::SetParticleControlEnt: Unable to lookup attachment %s on model %s\n", pszAttachment, SkeletonModelName(pEntity));
    }

    CReliableBroadcastRecipientFilter filter;
    CUserMsg_ParticleManager_t msg;
    msg.set_type(GAME_PARTICLE_MANAGER_EVENT_UPDATE_ENT);
    msg.set_index(nIndex.m_Data);
    msg.mutable_update_particle_ent()->set_control_point(nControlPoint);
    msg.mutable_update_particle_ent()->set_entity_handle(GetEntityHandleForParticle(pEntity));
    msg.mutable_update_particle_ent()->set_attach_type(nAttachType);
    msg.mutable_update_particle_ent()->set_attachment(nAttachment);
    if (vecOffset != vec3_invalid) {
        msg.mutable_update_particle_ent()->mutable_fallback_position()->set_x(vecOffset.x);
        msg.mutable_update_particle_ent()->mutable_fallback_position()->set_y(vecOffset.y);
        msg.mutable_update_particle_ent()->mutable_fallback_position()->set_z(vecOffset.z);
    }
    msg.mutable_update_particle_ent()->set_include_wearables(bIncludeWearables);
    SendParticleManagerMessage(pFilter ? pFilter : &filter, &msg);
    return true;
}
