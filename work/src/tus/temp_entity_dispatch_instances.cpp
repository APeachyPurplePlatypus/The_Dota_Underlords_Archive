// src: RTTI (all 25 unbound client.dll CTE* DispatchEffect methods, 81 B each;
//            skips already-linked client.dll:0x8c68d0 CTEArmorRicochet::DispatchEffect);
//      disasm client.dll:0x8c6ed0..0x8d21e0.
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include;
//      standalone temp_entity_dispatch.h keeps tempents_system.h & client_entities.h read-only).

#include "source2/temp_entity_dispatch.h"

#define DEFINE_TE_DISPATCH(TEClass) \
    void TEClass##_Callback(void* pFilter, void* pData); \
    class TEClass : public IClientTempEntityUnknown, public IClientTempEntityNetworkable { \
    public: \
        void DispatchEffect(); \
    }; \
    void TEClass::DispatchEffect() { \
        CBaseTempEntityDispatchDesc desc; \
        desc.m_pfnCallback = &TEClass##_Callback; \
        desc.m_pEntity = GetTempEntityPayload(this); \
        g_pTempEnts->DispatchTempEntity(static_cast<IClientTempEntityNetworkable*>(this), &desc, g_pTempEntFilter, 0); \
    }

DEFINE_TE_DISPATCH(CTEBeamEntPoint)     // src: RTTI (client.dll:0x8c6ed0)
DEFINE_TE_DISPATCH(CTEBeamEnts)         // src: RTTI (client.dll:0x8c7320)
DEFINE_TE_DISPATCH(CTEBeamPoints)       // src: RTTI (client.dll:0x8c7450)
DEFINE_TE_DISPATCH(CTEBeamRing)         // src: RTTI (client.dll:0x8c75c0)
DEFINE_TE_DISPATCH(CTEBloodStream)      // src: RTTI (client.dll:0x8c76f0)
DEFINE_TE_DISPATCH(CTEBSPDecal)         // src: RTTI (client.dll:0x8c7970)
DEFINE_TE_DISPATCH(CTEBubbles)          // src: RTTI (client.dll:0x8c8000)
DEFINE_TE_DISPATCH(CTEBubbleTrail)      // src: RTTI (client.dll:0x8c8690)
DEFINE_TE_DISPATCH(CTEDecal)            // src: RTTI (client.dll:0x8c8d10)
DEFINE_TE_DISPATCH(CTEEffectDispatch)   // src: RTTI (client.dll:0x8ce1b0)
DEFINE_TE_DISPATCH(CTEEnergySplash)     // src: RTTI (client.dll:0x8ce870)
DEFINE_TE_DISPATCH(CTEExplosion)        // src: RTTI (client.dll:0x8cecb0)
DEFINE_TE_DISPATCH(CTEFizz)             // src: RTTI (client.dll:0x8cf6b0)
DEFINE_TE_DISPATCH(CTEDust)             // src: RTTI (client.dll:0x8cf860)
DEFINE_TE_DISPATCH(CTEShatterSurface)   // src: RTTI (client.dll:0x8cfca0)
DEFINE_TE_DISPATCH(CTEGlowSprite)       // src: RTTI (client.dll:0x8d0210)
DEFINE_TE_DISPATCH(CTEImpact)           // src: RTTI (client.dll:0x8d03c0)
DEFINE_TE_DISPATCH(CTELargeFunnel)      // src: RTTI (client.dll:0x8d0580)
DEFINE_TE_DISPATCH(CTEMuzzleFlash)      // src: RTTI (client.dll:0x8d0740)
DEFINE_TE_DISPATCH(CTEPhysicsProp)      // src: RTTI (client.dll:0x8d0bd0)
DEFINE_TE_DISPATCH(CTEPlayerDecal)      // src: RTTI (client.dll:0x8d0fb0)
DEFINE_TE_DISPATCH(CTEProjectedDecal)   // src: RTTI (client.dll:0x8d1420)
DEFINE_TE_DISPATCH(CTESmoke)            // src: RTTI (client.dll:0x8d1b80)
DEFINE_TE_DISPATCH(CTESparks)           // src: RTTI (client.dll:0x8d1d70)
DEFINE_TE_DISPATCH(CTEWorldDecal)       // src: RTTI (client.dll:0x8d21e0)
