#pragma once
// src: RTTI .?AVCGameParticleManagerSystem@@ : .?AVCAutoGameSystem@@ : .?AVIGameSystem@@ (vtable server.dll:0xef4210);
//      static instance server.dll:0x11f6948 (0x20 bytes: vtable, two zero pointers, manager pointer), registered by
//      the dynamic initializer server.dll:0x62460 under the name "CGameParticleManagerSystem".
// The pointer other headers declare as `g_pDACParticleManager` (server.dll:0x11f6960) is the member at +0x18 of that
// instance, not a free global: a link-time group that needs the shipped store order around loads of it must contain
// this definition (lt4's NOTE of 2026-11-29 in work/notes/shared-header-changes.md).
#include "server_dac_particlemgr.h"
#include "game_particle_manager_system.h"

extern CGameParticleManagerSystem g_GameParticleManagerSystem; // src: server.dll:0x11f6948 guess: name

// guess: name (the accessor the game code inlines wherever it loads server.dll:0x11f6960)
inline CGameParticleManager* GameParticleManager() { return g_GameParticleManagerSystem.m_pParticleManager; }
