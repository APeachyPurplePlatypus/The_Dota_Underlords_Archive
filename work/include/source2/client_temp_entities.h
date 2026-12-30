#pragma once
// The temporary entities of client.dll with their messages of te.proto.
// src: RTTI (26 CTE* classes derived from CBaseTempEntity; slot 0 destroys the message at +0x48, slot 1 plays it, slot 2 registers OnMessage).
// guess: the name OnMessage, the same as in work/src/tus/client_temp_entity_init.cpp.
#include "source2/client_base_temp_entity.h"
#include "te.pb.h"

#define DECLARE_CLIENT_TEMP_ENTITY(Name)                                                      \
    class CTE##Name : public CBaseTempEntity {                                        \
    public:                                                                                   \
        void Dispatch(IRecipientFilter* pFilter) override;                                    \
        void Init() override;                                                                 \
        bool OnMessage(const CMsgTE##Name& msg);                                              \
                                                                                              \
        CMsgTE##Name m_Msg;                                                                   \
    };                                                                                        \
    static_assert(offsetof(CTE##Name, m_Msg) == 0x48, "CTE" #Name "::m_Msg")

DECLARE_CLIENT_TEMP_ENTITY(ArmorRicochet);
DECLARE_CLIENT_TEMP_ENTITY(Bubbles);
DECLARE_CLIENT_TEMP_ENTITY(BubbleTrail);
DECLARE_CLIENT_TEMP_ENTITY(Dust);
DECLARE_CLIENT_TEMP_ENTITY(EnergySplash);
DECLARE_CLIENT_TEMP_ENTITY(Explosion);
DECLARE_CLIENT_TEMP_ENTITY(Fizz);
DECLARE_CLIENT_TEMP_ENTITY(GlowSprite);
DECLARE_CLIENT_TEMP_ENTITY(LargeFunnel);
DECLARE_CLIENT_TEMP_ENTITY(MuzzleFlash);
DECLARE_CLIENT_TEMP_ENTITY(ShatterSurface);
DECLARE_CLIENT_TEMP_ENTITY(Smoke);
DECLARE_CLIENT_TEMP_ENTITY(Sparks);
DECLARE_CLIENT_TEMP_ENTITY(WorldDecal);
