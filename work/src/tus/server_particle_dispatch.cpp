// Link group: DispatchParticleEffect for an entity and the console command particle_test_start (server.dll). The callee does not receive its
// parameters after the attachment name (they are the same at every call), so the command matches only in one link with it. The callee is a real
// neighbour that does not match yet and has no row.
// src: public Source SDK game/shared/particle_parse.cpp; str "ParticleEffect", "particle_test_start" (registration server.dll:0x77800)
#include "source2/server_entity_index_lookup.h"
#include "source2/client_command_args.h"
#include "source2/server_particle_parse.h"

inline const Vector& GetAbsOrigin(CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    pNode->UpdateWorldSpace();
    return pNode->m_vecAbsOrigin;
}

// server.dll:0x89c6a0 (746 B), no row: the result of the lookup and the zero are in rbx and rdi, ours exchanged. Declared with the parameters of the client (client_particle_dispatch.cpp) after the attachment.
void DispatchParticleEffect(const char* pszParticleName, int iAttachType, CBaseEntity* pEntity, uint8_t iAttachmentPoint, CUtlStringToken nAttachmentName,
                            bool bResetAllParticlesOnEntity, int nSplitScreenPlayerSlot = -1, IRecipientFilter* pFilter = nullptr);

void DispatchParticleEffect(const char* pszParticleName, int iAttachType, CBaseEntity* pEntity, uint8_t iAttachmentPoint, CUtlStringToken nAttachmentName,
                            bool bResetAllParticlesOnEntity, int nSplitScreenPlayerSlot, IRecipientFilter* pFilter) {
    CEffectData data;

    SetNetworkedMember(data, data.m_nEffectIndex, reinterpret_cast<uint64_t>(GetParticleSystemIndex(pszParticleName)));
    SetNetworkedMember(data, data.m_nHitBox, uint16_t(0));

    if (pEntity) {
        SetNetworkedMember(data, data.m_hEntity.m_Value.m_Index, GetRefEHandleParts(pEntity).m_Index);
        SetNetworkedMember(data, data.m_fFlags, uint8_t(data.m_fFlags | PARTICLE_DISPATCH_FROM_ENTITY));
        SetNetworkedMember(data, data.m_vOrigin, GetAbsOrigin(pEntity));
    }

    SetNetworkedMember(data, data.m_nDamageType, uint32_t(iAttachType));
    SetNetworkedMember(data, data.m_nAttachmentIndex, int8_t(iAttachmentPoint));
    SetNetworkedMember(data, data.m_nAttachmentName, static_cast<int32_t>(nAttachmentName.m_nHashCode));

    if (bResetAllParticlesOnEntity)
        SetNetworkedMember(data, data.m_fFlags, uint8_t(data.m_fFlags | PARTICLE_DISPATCH_RESET_PARTICLES));

    DispatchEffect("ParticleEffect", data);
}

extern ConVar particle_test_file;              // src: server.dll:0x1287c60
extern ConVar particle_test_attach_mode;       // src: server.dll:0x1287cf0
extern ConVar particle_test_attach_attachment; // src: server.dll:0x1287d80

int GetAttachTypeFromString(const char* pszString);                                                            // src: server.dll:0xbcb840 (public SDK name)
CBaseEntity* GetNextCommandEntity(CBasePlayer* pPlayer, const char* name, CBaseEntity* ent);                    // src: server.dll:0x790ad0 (public SDK name)

// src: public Source 2 SDK tier1/convar.h ConVar::GetString (as in tier1/convar.h; the server class has no string accessor)
inline const char* GetString(const ConVar& var) {
    const uint64_t FCVAR_NEVER_AS_STRING = 1 << 12;
    if (var.m_nFlags & FCVAR_NEVER_AS_STRING)
        return "FCVAR_NEVER_AS_STRING";
    const char* str = var.m_pParent->m_pszString;
    return str ? str : "";
}

// server.dll:0x89cd50 (448 B)
void CC_Particle_Test_Start(const CCommandContext& context, const CCommand& args) {
    const char* name = args[1];
    CBasePlayer* pPlayer = UTIL_GetCommandClient();
    if (!pPlayer)
        return;

    int iAttachType = GetAttachTypeFromString(GetString(particle_test_attach_mode));
    if (iAttachType == -1) {
        Warning("Invalid attach type specified for particle_test in cvar 'particle_test_attach_mode.\n");
        return;
    }

    int iAttachmentIndex = particle_test_attach_attachment.GetInt();
    const char* pszParticleFile = GetString(particle_test_file);

    CBaseEntity* pEntity = nullptr;
    while ((pEntity = GetNextCommandEntity(pPlayer, name, pEntity)) != nullptr)
        DispatchParticleEffect(pszParticleFile, iAttachType, pEntity, iAttachmentIndex, CUtlStringToken(), true);
}
