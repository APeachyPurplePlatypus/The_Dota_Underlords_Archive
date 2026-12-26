// src: RTTI .?AVCChoreoChannel@@; public Source SDK game/shared/choreochannel.cpp CChoreoChannel::CChoreoChannel.
#include "source2/choreo_scene.h"

extern int64_t g_nNextChoreoObjectId; // src: client.dll:0x102c0c0, server.dll:0x1116450; guess: name

// client.dll:0xa41fb0, server.dll:0xb08cc0 (93 B)
CChoreoChannel::CChoreoChannel(const char* pszName)
    : m_pActor(nullptr), m_bActive(true), m_bMarkedForSave(false) {
    m_nUniqueId = g_nNextChoreoObjectId++;
    if (pszName)
        m_Name = pszName;
}
