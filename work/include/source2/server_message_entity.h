#pragma once
// src: RTTI (.?AVCMessageEntity@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CMessageEntity 0x458 [5 fields], base CBaseEntity 0x440);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n");
//      imp (tier0.dll!Warning);
//      reads server_entities.h read-only.
// Standalone Source 2 server CMessageEntity header.

#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>

#include "server_entities.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

struct CMessageEntityKeyValues {
    bool HasKey(uint32_t nHash) const;  // src: server.dll:0xb38060
    void RemoveKey(uint32_t nHash);     // src: server.dll:0xb38390
};

struct CMessageEntitySystemView {
    virtual ~CMessageEntitySystemView(); // +0x00 vtable
    void* m_pReserved08;                 // +0x08
    void* m_pReserved10;                 // +0x10
    CEntityIdentity* m_pChunks[64];      // +0x18
};
static_assert(offsetof(CMessageEntitySystemView, m_pChunks) == 0x18, "CMessageEntitySystemView::m_pChunks");

extern CMessageEntitySystemView* g_pMessageEntitySystem; // src: server.dll:0x12b3880

void Server_MessageBaseSpawn(CBaseEntity* pSelf, CMessageEntityKeyValues* pKV); // src: server.dll:0x7d94a0
void Server_MessageSetNextThink(CBaseEntity* pSelf, float flTime, const char* pszContext); // src: server.dll:0x3a5ac0
void Server_MessageUpdateWorldSpace(CGameSceneNode* pNode);                     // src: server.dll:0x0b49a0

// ---- CMessageEntity (schema server.dll.json: sizeof 0x458, 5 fields, base CBaseEntity 0x440) ----
class CMessageEntity : public CBaseEntity {
public:
    void Spawn(CMessageEntityKeyValues* pKV); // server.dll:0x890820 (272 B)
    void Activate(int nActivateType) override; // slot 9; server.dll:0x890930 (322 B); guess: Activate (vtable slot 9 +0x48, calls base 0x7d06f0)
    void UpdateOnRemove();                    // server.dll:0x890a80 (361 B, slot 10)
    void MessageThink();                      // server.dll:0x890bf0 (331 B)
    void InputSetMessage(inputdata_t& inputdata); // server.dll:0x890d60 (121 B); data description 0x890420 input "SetMessage"

    int32_t m_radius;           // +0x440
    uint32_t m_nRadiusRest;     // +0x444
    CUtlSymbolLarge m_messageText; // +0x448
    bool m_drawText;            // +0x450
    bool m_bDeveloperOnly;      // +0x451
    bool m_bEnabled;            // +0x452
    uint8_t m_nEnabledRest[5];  // +0x453
};
static_assert(offsetof(CMessageEntity, m_radius) == 0x440, "CMessageEntity::m_radius");
static_assert(offsetof(CMessageEntity, m_drawText) == 0x450, "CMessageEntity::m_drawText");
static_assert(offsetof(CMessageEntity, m_bEnabled) == 0x452, "CMessageEntity::m_bEnabled");
static_assert(sizeof(CMessageEntity) == 0x458, "CMessageEntity size");
