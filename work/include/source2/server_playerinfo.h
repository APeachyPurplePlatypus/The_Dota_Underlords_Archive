#pragma once
// src: RTTI (.?AVCPlayerInfo@@, .?AVIBotController@@, .?AVIPlayerInfo@@ in server.dll, COL 0x100dd80);
//      str `"UNKNOWN"` (server.dll:0xef28a0);
//      imp:tier0.dll!_V_strncpy;
//      schema (work/schemas/server.dll.json: CPlayerInfo 0x18, m_pParent +0x10; via work/include/source2/server_entities.h)
// Standalone Source 2 server CPlayerInfo header (reads server_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

extern "C" {
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);
}

class IEngineServerPlayerInfo {
public:
    virtual void PiSlot0(); virtual void PiSlot1(); virtual void PiSlot2(); virtual void PiSlot3();
    virtual void PiSlot4(); virtual void PiSlot5(); virtual void PiSlot6(); virtual void PiSlot7();
    virtual void PiSlot8(); virtual void PiSlot9(); virtual void PiSlot10(); virtual void PiSlot11();
    virtual void PiSlot12(); virtual void PiSlot13(); virtual void PiSlot14(); virtual void PiSlot15();
    virtual void PiSlot16(); virtual void PiSlot17(); virtual void PiSlot18(); virtual void PiSlot19();
    virtual void PiSlot20(); virtual void PiSlot21(); virtual void PiSlot22(); virtual void PiSlot23();
    virtual void PiSlot24(); virtual void PiSlot25(); virtual void PiSlot26(); virtual void PiSlot27();
    virtual void PiSlot28();
    virtual const char* GetPlayerNetworkIDString(int32_t nPlayerSlot);   // slot 29 (+0xe8)
};

void Server_PlayerInfoQueryEntIndex(const CBaseEntity* pEntity, int32_t* pOutIndex); // src: server.dll:0xb18d20

// src: public Source SDK game/server/iplayerinfo.h, same order after the destructor; vtable server.dll:0xe5e308. Slots 7 to 9
//      are proven by their bodies (a flag passed to RemoveAllItems, a weapon created by name, a test of m_iEFlags).
class IBotController {
public:
    virtual ~IBotController();                              // slot 0
    virtual void SetAbsOrigin(Vector& vec);                 // slot 1
    virtual void SetAbsAngles(QAngle& ang);                 // slot 2
    virtual void SetLocalOrigin(const Vector& origin);      // slot 3
    virtual const Vector GetLocalOrigin();                  // slot 4
    virtual void SetLocalAngles(const QAngle& angles);      // slot 5
    virtual const QAngle GetLocalAngles();                  // slot 6
    virtual void RemoveAllItems(bool removeSuit);           // slot 7
    virtual void SetActiveWeapon(const char* WeaponName);   // slot 8
    virtual bool IsEFlagSet(int nEFlagMask);                // slot 9
};

class IPlayerInfo {
public:
    virtual void PlayerInfoSlot0();
    virtual const char* GetName();
    virtual uint64_t GetSteamID();
    virtual const char* GetNetworkIDString();
    virtual void PlayerInfoSlot4(); virtual void PlayerInfoSlot5(); virtual void PlayerInfoSlot6(); virtual void PlayerInfoSlot7();
    virtual void PlayerInfoSlot8(); virtual void PlayerInfoSlot9(); virtual void PlayerInfoSlot10(); virtual void PlayerInfoSlot11();
    virtual void PlayerInfoSlot12(); virtual void PlayerInfoSlot13(); virtual void PlayerInfoSlot14(); virtual void PlayerInfoSlot15();
    virtual void PlayerInfoSlot16();
    virtual Vector GetPlayerMins(); // slot 17, server.dll:0x8f4030
    virtual Vector GetPlayerMaxs(); // slot 18, server.dll:0x8f4050
    virtual void PlayerInfoSlot19();
    virtual const char* GetModelName(); // slot 20, server.dll:0x8f40f0
};

// ---- CPlayerInfo (schema server.dll.json: sizeof 0x18, 1 field: m_pParent +0x10; RTTI: IBotController +0x00, IPlayerInfo +0x08) ----
class CPlayerInfo
    : public IBotController
    , public IPlayerInfo {
public:
    void SetAbsOrigin(Vector& vec) override;               // server.dll:0x8f4170
    void SetAbsAngles(QAngle& ang) override;               // server.dll:0x8f41b0
    void SetLocalOrigin(const Vector& origin) override;    // server.dll:0x8f42b0
    const Vector GetLocalOrigin() override;                // server.dll:0x8f42f0
    void SetLocalAngles(const QAngle& angles) override;    // server.dll:0x8f4350
    const QAngle GetLocalAngles() override;                // server.dll:0x8f4390
    void RemoveAllItems(bool removeSuit) override;         // server.dll:0x8f41f0
    void SetActiveWeapon(const char* WeaponName) override; // server.dll:0x8f4230
    bool IsEFlagSet(int nEFlagMask) override;              // server.dll:0x8f43f0

    const char* GetNetworkIDString() override; // server.dll:0x8f3e80 (91 B)

    Vector GetPlayerMins() override;
    Vector GetPlayerMaxs() override;
    const char* GetModelName() override;

    CBasePlayer* m_pParent; // +0x10
};
static_assert(offsetof(CPlayerInfo, m_pParent) == 0x10, "CPlayerInfo::m_pParent");
static_assert(sizeof(CPlayerInfo) == 0x18, "CPlayerInfo size");

extern IEngineServerPlayerInfo* g_pEngineServerPlayerInfo; // src: server.dll:0x12b5fb8
