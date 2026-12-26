#pragma once
#include "entity_common.h"

class CGameParticleManager;

// src: RTTI client.dll:0xe523c0 and server.dll:0xef4210, direct base CAutoGameSystem.
// The manager itself has a different layout in each DLL.
class CGameParticleManagerSystem : public CAutoGameSystem {
public:
    void GameInit(const EventGameInit_t& msg) override;     // slot 3, client.dll:0x6eba40, server.dll:0x726b00
    void GameShutdown(const EventGameShutdown_t& msg) override; // slot 4, client.dll:0x6ebaa0, server.dll:0x726bf0

    uint64_t unk10; // +0x10, zero in the server instance, role unknown
    CGameParticleManager* m_pParticleManager; // +0x18, server.dll:0x11f6960
};
static_assert(sizeof(CGameParticleManagerSystem) == 0x20, "CGameParticleManagerSystem size");
static_assert(offsetof(CGameParticleManagerSystem, m_pParticleManager) == 0x18, "CGameParticleManagerSystem::m_pParticleManager");
