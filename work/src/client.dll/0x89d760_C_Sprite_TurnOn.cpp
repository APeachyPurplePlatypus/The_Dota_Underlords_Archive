// src: public Source SDK game/server/Sprite.cpp (CSprite::Spawn, TurnOn); RTTI .?AVC_Sprite@@, vtable slot 35 client.dll:0x89cb30;
//      schema C_Sprite
#include "../../include/source2/client_sprite.h"
#include "../../include/source2/client_precipitation.h"

enum { EF_NODRAW = 0x020 };                  // public SDK const.h
static const float MAX_SPRITE_SCALE = 64.0f; // public SDK Sprite.h

void ClientEntity_SetThink(C_BaseEntity* pEntity, void* pfnThink, float flNextThinkTime, const char* pszContext, void* pExtra); // src: client.dll:0x25ba60
void ClientEntity_SetNextThink(C_BaseEntity* pEntity, float flNextThinkTime, const char* pszContext); // src: client.dll:0x25bd40

// The networked members: a store is skipped when the value is already there.
template <typename T>
static inline void SetNetworked(T& nVar, const T& nValue) {
    if (nVar != nValue)
        nVar = nValue;
}

// client.dll:0x89d760 (270 B)
void C_Sprite::TurnOn() {
    RemoveEffects(EF_NODRAW);
    if (m_flSpriteFramerate != 0.0f && m_flMaxFrame > 1.0f) {
        // The engine takes a plain code address, not the member pointer of a class with several bases.
        union {
            void (C_Sprite::*pmf)();
            void* pfn;
        } thinkFn = { &C_Sprite::AnimateThink };
        ClientEntity_SetThink(this, thinkFn.pfn, 0.0f, nullptr, nullptr);
        ClientEntity_SetNextThink(this, ReadClientCurTime(), nullptr);
        m_flLastTime = ReadClientCurTime();
    }
    SetNetworked(m_flFrame, 0.0f);
}
