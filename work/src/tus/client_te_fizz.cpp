// Link-time (/GL) group for client.dll:0x8c1980 (C_TempEntsSystem::Fizz, slot 16),
// client.dll:0x8cf620 (CTEFizz::Dispatch), and client.dll:0x8cf710 (CTEFizz::OnMessage),
// paired with their real callee DispatchParticleEffect (client.dll:0x868420).
// src: RTTI .?AVC_TempEntsSystem@@ (vtable client.dll:0xea5660 slot 16 -> 0x8c1980),
//      .?AVCTEFizz@@ (slot 1 -> 0x8cf620, handler -> 0x8cf710);
//      str "particles/generic_fx/fizz.vpcf" @ client.dll:0xea6e60;
//      public Source SDK game/shared/particle_parse.cpp (DispatchParticleEffect with attach type).
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/client_entity_index_lookup.h"
#include "source2/client_particle_parse.h"
#include "source2/client_temp_entities.h"
#include "source2/entity_handle_parts.h"
#include "source2/interfaces/iresourcesystem.h"
#include "source2/tempents_system.h"
#include "source2/tier1/resourcename.h"

extern "C" __declspec(dllimport) const char* V_GetFileExtension(const char* pszPath);
extern "C" __declspec(dllimport) void Warning(const char* pszFmt, ...);

extern CTEFizz g_TEFizz; // src: client.dll:0x10c8b00 (m_Msg at 0x10c8b48)

enum {
    PATTACH_ABSORIGIN = 0,    // src: public Source SDK ParticleAttachment_t
    PATTACH_POINT_FOLLOW = 5, // src: public Source SDK ParticleAttachment_t
};

typedef CWeakHandle<InfoForResourceTypeIParticleSystemDefinition> HParticleSystemDefinition; // guess: name

static inline ResourceHandle_t FindParticleSystemResource(IResourceSystem* pResourceSystem, const CResourceName& name) {
    if (!name.IsEmpty() && name.IsType(RESOURCE_TYPE_PARTICLE_SYSTEM) && pResourceSystem->GetResourceState(name)) {
        return pResourceSystem->FindOrRegisterResourceByName(name, false);
    }
    return nullptr;
}

static inline HParticleSystemDefinition GetParticleSystemIndex(const char* pszParticleName) {
    if (!pszParticleName) {
        return nullptr;
    }
    if (!V_GetFileExtension(pszParticleName)) {
        Warning("Attempted to find unknown particle system \"%s\"\n", pszParticleName);
        return nullptr;
    }
    return FindParticleSystemResource(g_pResourceSystem, CResourceName(pszParticleName));
}

template <class T>
static inline void SetNetworkedMember(T& member, const T& value) {
    if (member != value) {
        member = value;
    }
}

// client.dll:0x868420. Public Source SDK DispatchParticleEffect(const char*, ParticleAttachment_t, CBaseEntity*, ...).
// Every caller in client.dll passes bResetAllParticlesOnEntity = false, so /GL dead-arg eliminates the 6th argument.
void DispatchParticleEffect(const char* pszParticleName, int iAttachType, C_BaseEntity* pEntity, uint8_t nAttachmentIndex,
                            CUtlStringToken nAttachmentName, bool bResetAllParticlesOnEntity = false,
                            CSplitScreenSlot nSplitScreenPlayerSlot = CSplitScreenSlot(-1)) {
    CEffectData data;
    HParticleSystemDefinition hEffect = GetParticleSystemIndex(pszParticleName);
    SetNetworkedMember(data.m_nEffectIndex, reinterpret_cast<uint64_t>(hEffect.m_pBinding));
    if (pEntity) {
        SetNetworkedMember(data.m_hEntity.m_Index, GetRefEHandleParts(pEntity).m_Index);
        SetNetworkedMember(data.m_fFlags, uint8_t(data.m_fFlags | PARTICLE_DISPATCH_FROM_ENTITY));
        CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
        pNode->UpdateWorldSpace();
        SetNetworkedMember(data.m_vOrigin, pNode->m_vecAbsOrigin);
    }
    if (bResetAllParticlesOnEntity) {
        SetNetworkedMember(data.m_fFlags, uint8_t(data.m_fFlags | PARTICLE_DISPATCH_RESET_PARTICLES));
    }
    SetNetworkedMember(data.m_nDamageType, static_cast<uint32_t>(iAttachType));
    SetNetworkedMember(data.m_nAttachmentIndex, static_cast<int8_t>(nAttachmentIndex));
    SetNetworkedMember(data.m_nAttachmentName, static_cast<int32_t>(nAttachmentName.m_nHashCode));
    ParticleEffectCallback(data, nSplitScreenPlayerSlot);
}

// client.dll:0x8cf710 (132 B)
bool CTEFizz::OnMessage(const CMsgTEFizz& msg) {
    C_BaseEntity* pEntity = ClientEntityByIndex(CEntityIndex(msg.entity()));
    if (pEntity) {
        DispatchParticleEffect("particles/generic_fx/fizz.vpcf", PATTACH_ABSORIGIN, pEntity, 0, CUtlStringToken());
    }
    return true;
}

// client.dll:0x8cf620 (130 B)
void CTEFizz::Dispatch(IRecipientFilter* pFilter) {
    OnMessage(m_Msg);
}

// client.dll:0x8c1980 (204 B), slot 16
void C_TempEntsSystem::Fizz(IRecipientFilter& filter, float delay, C_BaseEntity* entity, uint32_t density, int32_t current) {
    if (SuppressTE(filter))
        return;

    int32_t nIndex;
    entity->QueryEntityIndex(&nIndex);
    CMsgTEFizz& msg = g_TEFizz.m_Msg;
    msg.set_density(nIndex);
    msg.set_current(current);
    msg.set_entity(density);
    g_TEFizz.OnMessage(msg);
}

// src: public Source SDK game/client/c_tempents.cpp (C_TempEntsSystem singleton); emits the vtable
//      referencing C_TempEntsSystem::Fizz so /LTCG keeps its virtual ABI frame.
C_TempEntsSystem g_TESystem;

// client.dll:0x8c57c0 (252 B), real neighbour (CTempEnts::MuzzleFlash_Shotgun_NPC, public SDK c_tempent.cpp).
// Passes distinct particle names, PATTACH_POINT_FOLLOW (5), and a runtime attachment index so /GL keeps
// those parameters on DispatchParticleEffect while still dead-arg-eliminating bResetAllParticlesOnEntity.
void CTempEnts_MuzzleFlash_Shotgun_NPC(void* pTempEnts, CBaseHandle hEntity, int nAttachment) {
    (void)pTempEnts;
    C_BaseEntity* pEntity = ClientEntityByIndex(CEntityIndex(hEntity.m_Index & 0x7FFF));
    if (pEntity) {
        DispatchParticleEffect("particles/generic_fx/fx_muzzleflash.vpcf", PATTACH_POINT_FOLLOW, pEntity,
                               static_cast<uint8_t>(nAttachment), CUtlStringToken());
    }
    if (pEntity) {
        DispatchParticleEffect("muzzleflash_shotgun_npc", PATTACH_POINT_FOLLOW, pEntity,
                               static_cast<uint8_t>(nAttachment), CUtlStringToken());
    }
}
