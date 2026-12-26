#pragma once
// src: RTTI (.?AVC_MultiplayRules@@, .?AVC_GameRules@@ in client.dll)
//      schema (work/schemas/client.dll.json C_MultiplayRules, sizeof 32, 0 fields)
//      Damage_* names: Source SDK gamerules.h / multiplay_gamerules.h
// Canonical Source 2 C_MultiplayRules header.

#include <string.h>

#include "client_game_rules.h"
#include "tier1/utlvector.h"

// Source SDK multiplay_gamerules.h (client form)
constexpr int MAX_VOICE_COMMAND_SUBTITLE = 256;
struct VoiceCommandMenuItem_t {
    char m_szSubtitle[MAX_VOICE_COMMAND_SUBTITLE];
    char m_szMenuItem[MAX_VOICE_COMMAND_SUBTITLE];
};

// RTTI vtable client.dll:0xe8b908
class C_MultiplayRules : public C_GameRules {
public:
    C_MultiplayRules()
    {
        LoadVoiceCommandScript();
    }
    ~C_MultiplayRules() override; // slot 22: 0x867340

    // src: the factory 0x867400 allocates through g_pMemAlloc and clears the object (Source SDK CMemZeroOnNew form)
    static void* operator new(size_t nSize)
    {
        void* pMem = g_pMemAlloc->Alloc(nSize);
        memset(pMem, 0, nSize);
        return pMem;
    }
    // src: the deleting destructor frees through g_pMemAlloc itself and keeps the global sized delete for flag 4
    static void operator delete(void* pMem) { g_pMemAlloc->Free(pMem); }

    bool Damage_IsTimeBased(int iDmgType) override;     // slot 25 (+0xc8): 0x867500
    bool Damage_ShouldGibCorpse(int iDmgType) override; // slot 26 (+0xd0): 0x867520
    bool Damage_ShowOnHUD(int iDmgType) override;       // slot 27 (+0xd8): 0x867540
    bool Damage_NoPhysicsForce(int iDmgType) override;  // slot 28 (+0xe0): 0x867560
    bool Damage_ShouldNotBleed(int iDmgType) override;  // slot 29 (+0xe8): 0x867580
    int Damage_GetTimeBased() override;                 // slot 30 (+0xf0): 0x8674a0
    int Damage_GetShouldGibCorpse() override;           // slot 31 (+0xf8): 0x8674b0
    int Damage_GetShowOnHud() override;                 // slot 32 (+0x100): 0x8674c0
    int Damage_GetNoPhysicsForce() override;            // slot 33 (+0x108): 0x8674d0
    int Damage_GetShouldNotBleed() override;            // slot 34 (+0x110): 0x8674f0
    bool Unk_42() override;                             // slot 42: 0x74430 (`return true`)

    CUtlVector<CUtlVector<VoiceCommandMenuItem_t>> m_VoiceCommandMenus; // +0x08 (filled by LoadVoiceCommandScript)

private:
    void LoadVoiceCommandScript(); // src: client.dll:0x8675a0 (str "VoiceCommands", "scripts/voicecommands.txt")
};
static_assert(sizeof(C_MultiplayRules) == 32, "C_MultiplayRules size");
