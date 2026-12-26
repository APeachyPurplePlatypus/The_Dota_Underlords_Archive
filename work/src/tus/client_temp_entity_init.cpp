// CBaseTempEntity::Init of the 26 temporary entities of client.dll: each one adds its handler for its message of te.proto to the game event system.
// src: RTTI (CTE* vtables, slot 2). guess: the name OnMessage and the names of the message handles; the handles are the ones the registration of each message stores.
#include "source2/client_base_temp_entity.h"

#define DEFINE_TEMP_ENTITY_INIT(Name, Base)                                                                                                    \
    class CMsgTE##Name;                                                                                                                        \
    extern INetworkMessageInternal* g_p##Name##Event;                                                                                          \
    class CTE##Name : public Base {                                                                                                            \
    public:                                                                                                                                    \
        virtual void Init() override;                                                                                                          \
        bool OnMessage(const CMsgTE##Name& msg);                                                                                               \
    };                                                                                                                                         \
    void CTE##Name::Init() {                                                                                                                   \
        g_pGameEventSystem->RegisterGameEventHandlerAbstract(                                                                                  \
            this, CUtlDelegate<bool(const CMsgTE##Name&)>(this, &CTE##Name::OnMessage).GetAbstractDelegate(), g_p##Name##Event, 0);             \
    }

DEFINE_TEMP_ENTITY_INIT(ArmorRicochet, CBaseTempEntity) // src: client.dll:0x8c68d0; handler 0x8c6930, message handle 0x118f618
DEFINE_TEMP_ENTITY_INIT(BeamEntPoint, CTEBaseBeam) // src: client.dll:0x8c6ed0; handler 0x74430, message handle 0x118f650
DEFINE_TEMP_ENTITY_INIT(BeamEnts, CTEBaseBeam) // src: client.dll:0x8c7320; handler 0x74430, message handle 0x118f648
DEFINE_TEMP_ENTITY_INIT(BeamPoints, CTEBaseBeam) // src: client.dll:0x8c7450; handler 0x74430, message handle 0x118f640
DEFINE_TEMP_ENTITY_INIT(BeamRing, CTEBaseBeam) // src: client.dll:0x8c75c0; handler 0x74430, message handle 0x118f638
DEFINE_TEMP_ENTITY_INIT(BloodStream, CBaseTempEntity) // src: client.dll:0x8c76f0; handler 0x8c7750, message handle 0x118f630
DEFINE_TEMP_ENTITY_INIT(BSPDecal, CBaseTempEntity) // src: client.dll:0x8c7970; handler 0x8c79d0, message handle 0x118f628
DEFINE_TEMP_ENTITY_INIT(Bubbles, CBaseTempEntity) // src: client.dll:0x8c8000; handler 0x8c8060, message handle 0x118f620
DEFINE_TEMP_ENTITY_INIT(BubbleTrail, CBaseTempEntity) // src: client.dll:0x8c8690; handler 0x8c86f0, message handle 0x118f680
DEFINE_TEMP_ENTITY_INIT(Decal, CBaseTempEntity) // src: client.dll:0x8c8d10; handler 0x8c8d70, message handle 0x118f678
DEFINE_TEMP_ENTITY_INIT(EffectDispatch, CBaseTempEntity) // src: client.dll:0x8ce1b0; handler 0x8ce4c0, message handle 0x118f7e0
DEFINE_TEMP_ENTITY_INIT(EnergySplash, CBaseTempEntity) // src: client.dll:0x8ce870; handler 0x8ce8d0, message handle 0x118f7d8
DEFINE_TEMP_ENTITY_INIT(Explosion, CBaseTempEntity) // src: client.dll:0x8cecb0; handler 0x8ced10, message handle 0x118f7d0
DEFINE_TEMP_ENTITY_INIT(Fizz, CBaseTempEntity) // src: client.dll:0x8cf6b0; handler 0x8cf710, message handle 0x118f7c8
DEFINE_TEMP_ENTITY_INIT(Dust, CBaseTempEntity) // src: client.dll:0x8cf860; handler 0x8cf8c0, message handle 0x118f7c0
DEFINE_TEMP_ENTITY_INIT(ShatterSurface, CBaseTempEntity) // src: client.dll:0x8cfca0; handler 0x74430, message handle 0x118f7b8
DEFINE_TEMP_ENTITY_INIT(GlowSprite, CBaseTempEntity) // src: client.dll:0x8d0210; handler 0x8d0270, message handle 0x118f7b0
DEFINE_TEMP_ENTITY_INIT(Impact, CBaseTempEntity) // src: client.dll:0x8d03c0; handler 0x74430, message handle 0x118f720
DEFINE_TEMP_ENTITY_INIT(LargeFunnel, CBaseTempEntity) // src: client.dll:0x8d0580; handler 0x8d05e0, message handle 0x118f718
DEFINE_TEMP_ENTITY_INIT(MuzzleFlash, CBaseTempEntity) // src: client.dll:0x8d0740; handler 0x8d07a0, message handle 0x118f710
DEFINE_TEMP_ENTITY_INIT(PhysicsProp, CBaseTempEntity) // src: client.dll:0x8d0bd0; handler 0x8d0c30, message handle 0x118f708
DEFINE_TEMP_ENTITY_INIT(PlayerDecal, CBaseTempEntity) // src: client.dll:0x8d0fb0; handler 0x8d1010, message handle 0x118f700
DEFINE_TEMP_ENTITY_INIT(ProjectedDecal, CBaseTempEntity) // src: client.dll:0x8d1420; handler 0x8d1480, message handle 0x118f6f8
DEFINE_TEMP_ENTITY_INIT(Smoke, CBaseTempEntity) // src: client.dll:0x8d1b80; handler 0x8d1be0, message handle 0x118f6f0
DEFINE_TEMP_ENTITY_INIT(Sparks, CBaseTempEntity) // src: client.dll:0x8d1d70; handler 0x8d1dd0, message handle 0x118f6e8
DEFINE_TEMP_ENTITY_INIT(WorldDecal, CBaseTempEntity) // src: client.dll:0x8d21e0; handler 0x8d2240, message handle 0x118f758
