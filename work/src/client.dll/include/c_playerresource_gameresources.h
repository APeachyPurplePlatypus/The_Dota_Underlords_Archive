#pragma once
// src: RTTI .?AVC_PlayerResource@@ (client.dll, IGameResources vtable 0xe7b970 @ +0x4d8);
//      work/schemas/client.dll.json C_PlayerResource; public Source 2 game/shared/igameresources.h.
// Module-local header modeling C_PlayerResource's IGameResources interface with CEntityIndex
// (work/include/source2/entityindex.h) while shared work/include/source2/client_entities.h is
// claimed by another worker (where IGameResources currently declares `int` instead of `CEntityIndex`).

#include <stddef.h>
#include <stdint.h>

#include "source2/color.h"
#include "source2/entityindex.h"
#include "source2/tier1_containers.h"

class IGameResources {
public:
    virtual ~IGameResources();                                // slot 0 (+0x00)
    virtual const char* GetTeamName(int index);               // slot 1 (+0x08)
    virtual int GetTeamScore(int index);                      // slot 2 (+0x10)
    virtual const Color& GetPlayerColor(CEntityIndex iIndex); // slot 3 (+0x18)
    virtual bool IsConnected(CEntityIndex iIndex);            // slot 4 (+0x20)
    virtual bool IsAlive(CEntityIndex iIndex);                // slot 5 (+0x28)
    virtual bool IsFakePlayer(CEntityIndex iIndex);           // slot 6 (+0x30)
    virtual bool IsLocalPlayer(CEntityIndex iIndex);          // slot 7 (+0x38)
    virtual const char* GetPlayerName(CEntityIndex iIndex);   // slot 8 (+0x40)
    virtual int GetPlayerScore(CEntityIndex iIndex);          // slot 9 (+0x48)
    virtual int GetPing(CEntityIndex iIndex);                 // slot 10 (+0x50)
    virtual int GetDeaths(CEntityIndex iIndex);               // slot 11 (+0x58)
    virtual int GetFrags(CEntityIndex iIndex);                // slot 12 (+0x60)
    virtual int GetTeam(CEntityIndex iIndex);                 // slot 13 (+0x68)
    virtual int GetHealth(CEntityIndex iIndex);               // slot 14 (+0x70)
};
static_assert(sizeof(IGameResources) == 0x08, "IGameResources size");

// IGameResources subobject view of C_PlayerResource (+0x4d8..+0x998 in the full entity,
// which inherits C_BaseEntity + IGameResources; every member below is a real C_PlayerResource
// schema field from work/schemas/client.dll.json with zero padding).
class C_PlayerResource : public IGameResources {
public:
    bool IsFakePlayer(CEntityIndex iIndex) override;  // src: client.dll:0x7ff090 (58 B)
    int GetPlayerScore(CEntityIndex iIndex) override; // src: client.dll:0x7ff110 (59 B)
    int GetPing(CEntityIndex iIndex) override;        // src: client.dll:0x7ff0d0 (59 B)
    int GetDeaths(CEntityIndex iIndex) override;      // src: client.dll:0x7ff150 (59 B)
    int GetHealth(CEntityIndex iIndex) override;      // src: client.dll:0x7ff190 (59 B)

    void* m_pResourceListNext;    // +0x008 (entity +0x4e0)
    void* m_pResourceListPrev;    // +0x010 (entity +0x4e8)
    CUtlSymbolLarge m_szName[34]; // +0x018 (entity +0x4f0)
    Color m_Colors[32];           // +0x128 (entity +0x600)
    int32_t m_iPing[34];          // +0x1a8 (entity +0x680)
    int32_t m_iScore[34];         // +0x230 (entity +0x708)
    int32_t m_iDeaths[34];        // +0x2b8 (entity +0x790)
    bool m_bConnected[36];        // +0x340 (entity +0x818)
    int32_t m_iTeam[34];          // +0x364 (entity +0x83c)
    bool m_bAlive[36];            // +0x3ec (entity +0x8c4)
    int32_t m_iHealth[34];        // +0x410 (entity +0x8e8)
    bool m_bIsFakePlayer[36];     // +0x498 (entity +0x970)
    int32_t m_nEventPlayerInfo;   // +0x4bc (entity +0x994)
};
static_assert(offsetof(C_PlayerResource, m_szName) == 0x018, "C_PlayerResource::m_szName offset");
static_assert(offsetof(C_PlayerResource, m_Colors) == 0x128, "C_PlayerResource::m_Colors offset");
static_assert(offsetof(C_PlayerResource, m_iPing) == 0x1a8, "C_PlayerResource::m_iPing offset");
static_assert(offsetof(C_PlayerResource, m_iScore) == 0x230, "C_PlayerResource::m_iScore offset");
static_assert(offsetof(C_PlayerResource, m_iDeaths) == 0x2b8, "C_PlayerResource::m_iDeaths offset");
static_assert(offsetof(C_PlayerResource, m_bConnected) == 0x340, "C_PlayerResource::m_bConnected offset");
static_assert(offsetof(C_PlayerResource, m_iTeam) == 0x364, "C_PlayerResource::m_iTeam offset");
static_assert(offsetof(C_PlayerResource, m_bAlive) == 0x3ec, "C_PlayerResource::m_bAlive offset");
static_assert(offsetof(C_PlayerResource, m_iHealth) == 0x410, "C_PlayerResource::m_iHealth offset");
static_assert(offsetof(C_PlayerResource, m_bIsFakePlayer) == 0x498, "C_PlayerResource::m_bIsFakePlayer offset");
static_assert(sizeof(C_PlayerResource) == 0x4c0, "C_PlayerResource IGameResources tail size (0x998 - 0x4d8)");
