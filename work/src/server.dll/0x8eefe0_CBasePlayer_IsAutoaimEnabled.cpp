// src: RTTI (.?AVCBasePlayer@@ in server.dll), str ("cl_mouselook" @ 0xf58f30),
//      public Source SDK game/server/player.cpp (IsHLTV, GetActiveWeapon, GetClientConVarValue, maxClients, IsSkillLevel).
#include "source2/server_entities.h"
#include "source2/server_entity_handle_lookup.h"

static constexpr int SKILL_HARD = 3;

int V_atoi(const char* pStr); // src: server.dll:0xc121a0

class IVEngineServerClientConVar {
public:
    virtual void EngSlot0(); virtual void EngSlot1(); virtual void EngSlot2(); virtual void EngSlot3();
    virtual void EngSlot4(); virtual void EngSlot5(); virtual void EngSlot6(); virtual void EngSlot7();
    virtual void EngSlot8(); virtual void EngSlot9(); virtual void EngSlot10(); virtual void EngSlot11();
    virtual void EngSlot12(); virtual void EngSlot13(); virtual void EngSlot14(); virtual void EngSlot15();
    virtual void EngSlot16(); virtual void EngSlot17(); virtual void EngSlot18(); virtual void EngSlot19();
    virtual void EngSlot20(); virtual void EngSlot21(); virtual void EngSlot22(); virtual void EngSlot23();
    virtual void EngSlot24(); virtual void EngSlot25(); virtual void EngSlot26(); virtual void EngSlot27();
    virtual void EngSlot28(); virtual void EngSlot29(); virtual void EngSlot30(); virtual void EngSlot31();
    virtual void EngSlot32(); virtual void EngSlot33(); virtual void EngSlot34(); virtual void EngSlot35();
    virtual void EngSlot36(); virtual void EngSlot37(); virtual void EngSlot38(); virtual void EngSlot39();
    virtual void EngSlot40(); virtual void EngSlot41(); virtual void EngSlot42(); virtual void EngSlot43();
    virtual void EngSlot44(); virtual void EngSlot45(); virtual void EngSlot46(); virtual void EngSlot47();
    virtual const char* GetClientConVarValue(int nClientIndex, const char* pName); // slot 48 (+0x180)
};

extern IVEngineServerClientConVar* g_pEngineServer; // src: server.dll:0x12b5fb8

// src: guess - CBasePlayer autoaim eligibility check (IsHLTV, active weapon, cl_mouselook, singleplayer skill level)
// server.dll:0x8eefe0 (251 B)
bool BasePlayer_IsAutoaimEnabled(CBasePlayer* pPlayer) {
    if (pPlayer->IsHLTV()) {
        return false;
    }

    if (!pPlayer->GetActiveWeapon()) {
        return false;
    }

    CEntityIndex entIndex = pPlayer->GetEntityIndex();
    if (V_atoi(g_pEngineServer->GetClientConVarValue(entIndex.Get(), "cl_mouselook")) == 0) {
        return true;
    }

    if (gpGlobals->m_nMaxClients > 1) {
        return false;
    }

    return !g_pGameRules->IsSkillLevel(SKILL_HARD);
}
