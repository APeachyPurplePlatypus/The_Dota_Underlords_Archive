#pragma once
// src: RTTI .?AVC_EnvClock@@; schema (C_EnvClock sizeof 0x4f0, 5 fields); inline constructor in the schema class ops
//      client.dll:0x264ad0.
#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

struct CEnvClockThinkList {
    void SetNextClientThink(CBaseHandle hEnt, int32_t nContext, void (*pfnThink)(), float flNextThink); // src: client.dll:0x823c30
};

extern CEnvClockThinkList g_EnvClockThinkList; // src: client.dll:0x10bda30

extern void EnvClock_BaseOnDataChanged(C_BaseEntity* pEnt, int32_t nUpdateType); // src: client.dll:0x7ca2b0
extern void EnvClock_ClientThinkThunk();                                         // src: client.dll:0x08fbfc

class C_EnvClock : public C_BaseEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    CHandle<C_BaseEntity> m_hHourHand;   // +0x04d8
    CHandle<C_BaseEntity> m_hMinuteHand; // +0x04dc
    CHandle<C_BaseEntity> m_hSecondHand; // +0x04e0
    float m_flStartGameTime = 0.0f;      // +0x04e4
    float m_flStartClockSeconds = 0.0f;  // +0x04e8

    void OnDataChanged(int32_t nUpdateType); // src: client.dll:0x264700
};
static_assert(offsetof(C_EnvClock, m_hHourHand) == 0x4d8, "C_EnvClock::m_hHourHand");
static_assert(offsetof(C_EnvClock, m_flStartClockSeconds) == 0x4e8, "C_EnvClock::m_flStartClockSeconds");
static_assert(sizeof(C_EnvClock) == 0x4f0, "C_EnvClock size");
