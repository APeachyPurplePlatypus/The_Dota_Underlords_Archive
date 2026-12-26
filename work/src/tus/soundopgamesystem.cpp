// src: RTTI (`.?AVCSoundOpGameSystem@@` @ server.dll:0x4043b0/0x404520, client.dll:0x2c6ed0/0x2c7040);
//      verified against server.dll and client.dll on canonical MSVC 14.29.30037 --profile valve (0 extra flags).
// Reconstructed Source 2 Translation Unit: engine/soundopgamesystem.cpp
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, zero `/d2`).

#include "source2/soundopgamesystem.h"

void CSoundOpGameSystem::RegisterEventListeners() { // src: RTTI CSoundOpGameSystem (server.dll:0x4043b0, client.dll:0x2c6ed0, 357 B)
    g_pSoundOpGameEventSystem->RegisterEventListener(
        static_cast<CSoundOpEventListenerBase*>(this),
        SoundOpEventDelegate_t(this, reinterpret_cast<void*>(&CSoundOpGameSystem::OnSoundEvent0)),
        g_pSoundEventDesc0, 0);
    g_pSoundOpGameEventSystem->RegisterEventListener(
        static_cast<CSoundOpEventListenerBase*>(this),
        SoundOpEventDelegate_t(this, reinterpret_cast<void*>(&CSoundOpGameSystem::OnSoundEvent1)),
        g_pSoundEventDesc1, 0);
    g_pSoundOpGameEventSystem->RegisterEventListener(
        static_cast<CSoundOpEventListenerBase*>(this),
        SoundOpEventDelegate_t(this, reinterpret_cast<void*>(&CSoundOpGameSystem::OnSoundEvent2)),
        g_pSoundEventDesc2, 0);
    g_pSoundOpGameEventSystem->RegisterEventListener(
        static_cast<CSoundOpEventListenerBase*>(this),
        SoundOpEventDelegate_t(this, reinterpret_cast<void*>(&CSoundOpGameSystem::OnSoundEvent3)),
        g_pSoundEventDesc3, 0);
    g_pSoundOpGameEventSystem->RegisterEventListener(
        static_cast<CSoundOpEventListenerBase*>(this),
        SoundOpEventDelegate_t(this, reinterpret_cast<void*>(&CSoundOpGameSystem::OnSoundEvent4)),
        g_pSoundEventDesc4, 0);
}

void CSoundOpGameSystem::UnregisterEventListeners() { // src: RTTI CSoundOpGameSystem (server.dll:0x404520, client.dll:0x2c7040, 337 B)
    g_pSoundOpGameEventSystem->UnregisterEventListener(
        static_cast<CSoundOpEventListenerBase*>(this),
        SoundOpEventDelegate_t(this, reinterpret_cast<void*>(&CSoundOpGameSystem::OnSoundEvent0)),
        g_pSoundEventDesc0);
    g_pSoundOpGameEventSystem->UnregisterEventListener(
        static_cast<CSoundOpEventListenerBase*>(this),
        SoundOpEventDelegate_t(this, reinterpret_cast<void*>(&CSoundOpGameSystem::OnSoundEvent1)),
        g_pSoundEventDesc1);
    g_pSoundOpGameEventSystem->UnregisterEventListener(
        static_cast<CSoundOpEventListenerBase*>(this),
        SoundOpEventDelegate_t(this, reinterpret_cast<void*>(&CSoundOpGameSystem::OnSoundEvent2)),
        g_pSoundEventDesc2);
    g_pSoundOpGameEventSystem->UnregisterEventListener(
        static_cast<CSoundOpEventListenerBase*>(this),
        SoundOpEventDelegate_t(this, reinterpret_cast<void*>(&CSoundOpGameSystem::OnSoundEvent3)),
        g_pSoundEventDesc3);
    g_pSoundOpGameEventSystem->UnregisterEventListener(
        static_cast<CSoundOpEventListenerBase*>(this),
        SoundOpEventDelegate_t(this, reinterpret_cast<void*>(&CSoundOpGameSystem::OnSoundEvent4)),
        g_pSoundEventDesc4);
}
