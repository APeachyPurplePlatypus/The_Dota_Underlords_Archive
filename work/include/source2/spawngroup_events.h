#pragma once
// src: server.dll:0x961e10 (CSoundscapeSystem slot 18, IGameSystem::ActiveSpawnGroupChanged); type name: IGameSystem in
//      entity_common.h. The structs of slots 14 and 17 are in physics_game_system.h.
#include <stdint.h>

struct EventActiveSpawnGroupChanged_t {
    uint32_t m_hSpawnGroup; // +0x00 SpawnGroupHandle_t; guess: name
};
