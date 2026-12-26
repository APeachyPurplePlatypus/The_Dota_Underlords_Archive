#pragma once
// src: RTTI (.?AVCMessage@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CMessage 0x488 [6 fields], base CPointEntity 0x440);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n");
//      imp (tier0.dll!Warning);
//      reads server_entities.h read-only.
// Standalone Source 2 server CMessage header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

extern "C" {
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

struct CMessageInputData {
    CBaseEntity* m_pActivator; // +0x00
    CBaseEntity* m_pCaller;    // +0x08
    uint64_t m_nValueData;     // +0x10
    uint32_t m_nValueMeta;     // +0x18
    uint32_t m_nOutputID;      // +0x1c
    uint64_t m_nExtra20;       // +0x20
    uint64_t m_nExtra28;       // +0x28
};
static_assert(sizeof(CMessageInputData) == 0x30, "CMessageInputData size");

void Server_MessageRemoveKVKey(CEntityKeyValues* pKV, uint32_t nKeyHash); // src: server.dll:0xb38390
void Server_MessageSetMoveType(CBaseEntity* pSelf, int32_t nMoveType, int32_t nMoveCollide); // src: server.dll:0x7d8f10

// ---- CMessage (schema server.dll.json: sizeof 0x488, 6 fields, base CPointEntity 0x440) ----
class CMessage : public CPointEntity {
public:
    void InputShowMessage(const CMessageInputData& inputData); // src: server.dll:0x82ebe0
    void Use();                                                // server.dll:0x82ef70 (39 B)
    void Spawn(CEntityKeyValues* pKV);                         // server.dll:0x82eaa0 (314 B)

    CUtlSymbolLarge m_iszMessage;      // +0x440
    float m_MessageVolume;             // +0x448
    int32_t m_MessageAttenuation;      // +0x44c
    float m_Radius;                    // +0x450
    CUtlSymbolLarge m_sNoise;          // +0x458
    CEntityOutput m_OnShowMessage;     // +0x460..+0x488
};
static_assert(offsetof(CMessage, m_iszMessage) == 0x440, "CMessage::m_iszMessage");
static_assert(offsetof(CMessage, m_MessageVolume) == 0x448, "CMessage::m_MessageVolume");
static_assert(offsetof(CMessage, m_MessageAttenuation) == 0x44c, "CMessage::m_MessageAttenuation");
static_assert(offsetof(CMessage, m_Radius) == 0x450, "CMessage::m_Radius");
static_assert(offsetof(CMessage, m_sNoise) == 0x458, "CMessage::m_sNoise");
static_assert(offsetof(CMessage, m_OnShowMessage) == 0x460, "CMessage::m_OnShowMessage");
static_assert(sizeof(CMessage) == 0x488, "CMessage size");
