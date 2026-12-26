#pragma once
// src: public Source SDK game/shared/particle_parse.h, particle_parse.cpp, effect_dispatch_data.h; a resource handle replaces the effect index.
#include "effect_dispatch_data.h"
#include "entity_handle_parts.h"
#ifndef SOURCE2_ENTITY_MATH_TYPES_DEFINED
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED // kv3.h: Vector, QAngle and Color come from server_entities.h
#endif
#include "interfaces/iresourcesystem.h"
#include "tier1/resourcename.h"

class IRecipientFilter;

extern "C" __declspec(dllimport) const char* V_GetFileExtension(const char* pszPath);
extern "C" __declspec(dllimport) void Warning(const char* pszFmt, ...);

typedef CWeakHandle<InfoForResourceTypeIParticleSystemDefinition> HParticleSystemDefinition; // guess: name, as in client_particle_dispatch.cpp

// public Source SDK particle_parse.h
#define PARTICLE_DISPATCH_FROM_ENTITY (1 << 0)
#define PARTICLE_DISPATCH_RESET_PARTICLES (1 << 1)

bool operator!=(const QAngle& a, const QAngle& b);                 // src: server.dll:0xb4970, the same code as Vector::operator!=
int DispatchEffect(const char* pszName, const CEffectData& data); // src: server.dll:0xa5e000

// guess: name. Null when the name has another type or the resource is unknown.
inline ResourceHandle_t FindParticleSystemResource(IResourceSystem* pResourceSystem, const CResourceName& name) {
    if (!name.IsEmpty() && name.IsType(RESOURCE_TYPE_PARTICLE_SYSTEM) && pResourceSystem->GetResourceState(name))
        return pResourceSystem->FindOrRegisterResourceByName(name, false);
    return nullptr;
}

// Public SDK GetParticleSystemIndex, with a resource instead of the index. The same body is in the client (client_particle_dispatch.cpp).
inline ResourceHandle_t GetParticleSystemIndex(const char* pszParticleName) {
    if (!pszParticleName)
        return nullptr;
    if (!V_GetFileExtension(pszParticleName)) {
        Warning("Attempted to find unknown particle system \"%s\"\n", pszParticleName);
        return nullptr;
    }
    return FindParticleSystemResource(g_pResourceSystem, CResourceName(pszParticleName));
}

inline void CopyEffectValue(const Vector& src, Vector& dst) {
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}
inline void CopyEffectValue(const QAngle& src, QAngle& dst) {
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}
template <class T>
inline void CopyEffectValue(const T& src, T& dst) {
    dst = src;
}

// guess: name, as in client_particle_dispatch.cpp. Every member of CEffectData is a network variable: a changed value is reported to the holder
// and then written.
template <class T>
inline void SetNetworkedMember(CEffectData& data, T& member, const T& value) {
    if (member != value) {
        uint32_t nOffset = static_cast<uint32_t>(reinterpret_cast<char*>(&member) - reinterpret_cast<char*>(&data));
        data.NetworkStateChanged(nOffset, -1, ChangeAccessorFieldPathIndex_t());
        CopyEffectValue(value, member);
    }
}
template <class T, class Changer>
inline void SetNetworkedMember(CEffectData& data, CNetworkVariableBase<T, Changer>& member, const T& value) {
    SetNetworkedMember(data, member.m_Value, value);
}
template <class Changer>
inline void SetNetworkedMember(CEffectData& data, CNetworkVectorBase<Changer>& member, const Vector& value) {
    SetNetworkedMember(data, member.m_Value, value);
}
template <class Changer>
inline void SetNetworkedMember(CEffectData& data, CNetworkQAngleBase<Changer>& member, const QAngle& value) {
    SetNetworkedMember(data, member.m_Value, value);
}
template <class Changer>
inline void SetNetworkedMember(CEffectData& data, CNetworkTokenBase<CEffectStringToken, Changer>& member, int32_t value) {
    SetNetworkedMember(data, member.m_Value.m_nHashCode, static_cast<uint32_t>(value));
}

// The particle at a place, attached to an entity if there is one. The body does not read the filter: its frame has the place of one more parameter
// (server.dll:0x89c990). Public SDK (Alien Swarm) and the client (client.dll:0x868850) have a filter after the entity.
void DispatchParticleEffect(HParticleSystemDefinition hEffect, const Vector& vecOrigin, const QAngle& vecAngles, int nAttachType = 1,
                            CBaseEntity* pEntity = nullptr, IRecipientFilter* pFilter = nullptr); // server.dll:0x89c990
