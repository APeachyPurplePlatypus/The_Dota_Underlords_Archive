#pragma once
#include "server_entities.h"
#include "status_tag_proxy.h"
#include "footstep_landed_tag_listener.h"

// src: RTTI CAudioEventTagListener, server.dll:0x6f0e60. The destructor walks
// 16-byte table entries. The key and value types are inferred from their widths.
struct AudioEventTagListenerLayout : IAnimTagListener {
    void OnAnimTag(IAnimTag* pTag, void* pArg) override;

    CBaseAnimating* m_pOwner;
    CUtlHashtable<uint32_t, uint64_t> m_TagTable;
    AnimTagRefPtr m_Registration;
};
static_assert(offsetof(AudioEventTagListenerLayout, m_Registration) == 0x30, "Audio tag registration offset");

// src: str - server.dll:0x6f5400 registers these five MyTypeID names in order.
// The server schema groups the listeners with the 40-byte OnIgnite output.
struct BaseAnimatingOutputAndTags {
    CEntityOutput m_OnIgnite;
    CStatusTagProxy m_Status;
    CAnimTagListenerHelper<IClothSettingsAnimTag> m_ClothSettings;
    CAnimTagListenerHelper<IParticleAnimTag> m_Particle;
    AudioEventTagListenerLayout m_Audio;
    CFootstepLandedTagListener m_FootstepLanded;
};
static_assert(sizeof(BaseAnimatingOutputAndTags) == sizeof(CBaseAnimating::m_OnIgnite), "Server output and tag listener storage");
