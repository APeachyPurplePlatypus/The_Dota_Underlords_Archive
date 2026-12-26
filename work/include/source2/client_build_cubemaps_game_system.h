#pragma once
// src: RTTI .?AVCBuildCubemapsGameSystem@@ (vtable client.dll:0xd5d5c8, 40 slots; 0x418 bytes in the deleting destructor 0x271180).
//      The game system that builds the cubemaps of a map when the game is started with "-buildcubemaps" (0x26f4c0).
#include <stddef.h>
#include <stdint.h>

#include "entity_common.h"

class CBuildCubemapsGameSystem : public CAutoGameSystem {
public:
    CBuildCubemapsGameSystem(); // expanded in the initialiser client.dll:0x22350
    bool Init() override;                                      // slot 0: client.dll:0x26f4c0
    void GameShutdown(const EventGameShutdown_t& msg) override;                              // slot 4: client.dll:0x270290
    void v23() override;                                       // slot 23: client.dll:0x26f5d0
    void SetGameSystemGlobal(IGameSystem* pSystem) override;   // slot 35: client.dll:0x26f4a0
    void v37() override;                                       // slot 37: client.dll:0x26f480

    bool m_bUnk10;                // +0x10 no access seen
    bool m_bBuildRequested;       // +0x11 set by Init, cleared by slot 23; guess: name
    char m_szCubemapPath[512];    // +0x12 guess: name (0x270f5c passes it on as a string)
    char m_szCubemapMapName[512]; // +0x212 guess: name
};
static_assert(offsetof(CBuildCubemapsGameSystem, m_szCubemapMapName) == 0x212, "CBuildCubemapsGameSystem::m_szCubemapMapName");
static_assert(sizeof(CBuildCubemapsGameSystem) == 0x418, "CBuildCubemapsGameSystem size");
