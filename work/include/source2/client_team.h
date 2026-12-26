#pragma once
// src: RTTI (.?AVC_Team@@, .?AVC_BaseEntity@@ in client.dll)
//      schema (work/schemas/client.dll.json C_Team, sizeof 1416, 7 fields)
// Canonical Source 2 C_Team header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class ISchemaSystemTypeScope;

class C_Team;

struct CTeamGlobalList {
    int32_t m_Size;       // +0x00 (client.dll:0x115abd8)
    uint32_t m_nAlign04;  // +0x04
    C_Team** m_pElems;    // +0x08 (client.dll:0x115abe0)
};

struct CTeamPlayerVec {
    int32_t m_Size;        // +0x00
    uint32_t m_nAlign04;   // +0x04
    CBaseHandle* m_pElems; // +0x08
    int32_t m_nAllocCount; // +0x10
    int32_t m_nGrowSize;   // +0x14
};
static_assert(sizeof(CTeamPlayerVec) == 0x18, "CTeamPlayerVec size");

struct CTeamEntityList {
    void* m_pReserved00;            // +0x00
    CEntityIdentity* m_pChunks[64]; // +0x08

    CEntityIdentity* GetIdentity(uint32_t nIdx) const {
        CEntityIdentity* pChunk = m_pChunks[nIdx >> 9];
        if (!pChunk) {
            return nullptr;
        }
        return &pChunk[nIdx & 0x1FFu];
    }
};

extern CTeamGlobalList g_Teams;          // src: client.dll:0x115abd8
extern CTeamEntityList* g_pTeamEntities; // src: client.dll:0x1131258

extern void Team_BaseEntityUpdateOnRemove(C_BaseEntity* pEnt); // src: client.dll:0x7c56c0

class C_Team : public C_BaseEntity {
public:
    C_Team(); // src: client.dll:0x810540 (out of line; called by ops 2 and 4 of the schema class ops)
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    CTeamPlayerVec m_aPlayers;  // +0x04d8 (1240)
    int32_t m_iScore;           // +0x04f0 (1264)
    int32_t m_iRoundsWon;       // +0x04f4 (1268)
    char m_szTeamname[129];     // +0x04f8 (1272)
    uint8_t m_nAlign579[3];     // +0x0579..+0x057c
    int32_t m_iDeaths;          // +0x057c (1404)
    int32_t m_iPing;            // +0x0580 (1408)
    int32_t m_iPacketloss;      // +0x0584 (1412)

    void UpdateOnRemove();                 // src: client.dll:0x8107e0
    bool ContainsPlayer(int32_t nPlayerId);// src: client.dll:0x8108c0
};
static_assert(offsetof(C_Team, m_aPlayers) == 0x4d8, "C_Team::m_aPlayers");
static_assert(offsetof(C_Team, m_szTeamname) == 0x4f8, "C_Team::m_szTeamname");
static_assert(offsetof(C_Team, m_iDeaths) == 0x57c, "C_Team::m_iDeaths");
static_assert(sizeof(C_Team) == 1416, "C_Team size");
