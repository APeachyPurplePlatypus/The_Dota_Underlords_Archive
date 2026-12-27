#pragma once
// src: RTTI (.?AVCCommentaryAuto@@ in server.dll); schema (work/schemas/server.dll.json: CCommentaryAuto sizeof 0x4b8,
//      base CBaseEntity 0x440: m_OnCommentaryNewGame +0x440, m_OnCommentaryMidGame +0x468,
//      m_OnCommentaryMultiplayerSpawn +0x490); reads server_entities.h / server_commentary_system.h read-only.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../../include/source2/server_commentary_system.h"

// The commentary system instance; every CCommentarySystem user in server.dll reads it through this pointer
// (0x80ae70, 0x80b680, CCommentary_SaveRestoreBlockHandler 0x810540). guess: name.
extern CCommentarySystem* g_pCommentarySystem; // src: server.dll:0x126e618

class CCommentaryAuto : public CBaseEntity {
public:
    void Think() override; // vtable slot 123 (+0x3d8), server.dll:0x810720

    CEntityOutput m_OnCommentaryNewGame;           // +0x440
    CEntityOutput m_OnCommentaryMidGame;           // +0x468
    CEntityOutput m_OnCommentaryMultiplayerSpawn;  // +0x490
};
static_assert(offsetof(CCommentaryAuto, m_OnCommentaryNewGame) == 0x440, "CCommentaryAuto::m_OnCommentaryNewGame");
static_assert(offsetof(CCommentaryAuto, m_OnCommentaryMidGame) == 0x468, "CCommentaryAuto::m_OnCommentaryMidGame");
static_assert(offsetof(CCommentaryAuto, m_OnCommentaryMultiplayerSpawn) == 0x490, "CCommentaryAuto::m_OnCommentaryMultiplayerSpawn");
static_assert(sizeof(CCommentaryAuto) == 0x4b8, "CCommentaryAuto size");
