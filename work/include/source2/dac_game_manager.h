#pragma once
// src: str "DACGameManager001", the AppSystem connect table entry of both modules: server.dll:0x1118d90 -> 0x1253d90,
//      client.dll:0x102e9f0 -> 0x111b610; RTTI .?AVIDACGameManager@@ and the 58-slot CDACGameManager vtable of host.dll.
// IDACGameManager for the server and the client (moved here unchanged from server_gamemodes.h).

#include <stdint.h>

struct CDACStreetfightDef;      // RTTI (host.dll); leading members in server_gamemodes.h

// ---- IDACGameManager (interface "DACGameManager001"; RTTI .?AVIDACGameManager@@ in host.dll, implemented by
//      CDACGameManager : CGameAppSystem<IDACGameManager>, vtable host.dll:0x33d078, 58 slots) ----
// The server reaches it through the AppSystem connect table entry {"DACGameManager001", &g_pDACGameManager}
// (server.dll:0x1118d90, client.dll:0x102e9f0). Slots 0..10 are the public Source 2 IAppSystem methods, declared here directly because the
// shared IAppSystem (game_configuration.h) only declares a destructor. Slots 11..41 are getter / find-by-int /
// find-by-name sets per definition table (scripts/*.vdacdefs). Map: work/notes/dac-vtable-and-type-map.md 1.6.
// Definition types: the RTTI names of host.dll (DAC_AbilityData_t, DAC_ModifierData_t, DAC_SynergyData_t, DAC_WaveData_t,
// DAC_BotData_t, DAC_BotDifficulty_t, DAC_BotPersonality_t, UnderlordBuild_t, DACUnitDef, DACItemDef,
// DACTutorialDef_State); layouts in dac_definitions.h. Puzzles/streetfights keep the frozen types.
typedef void* (*CreateInterfaceFn)(const char* pName, int* pReturnCode);
struct AppSystemInfo_t;
enum InitReturnVal_t : int { INIT_FAILED = 0, INIT_OK = 1 };            // public Source 2 tier0 names
enum AppSystemTier_t : int {};                                          // public Source 2 name; GetTier returns 5
enum BuildType_t : int {};                                              // public Source 2 name; GetBuildType returns 2

struct DACUnitDef;              // RTTI .?AUDACUnitDef@@ (host.dll); dac_definitions.h
struct DAC_AbilityData_t;       // RTTI .?AUDAC_AbilityData_t@@ (layout in server_abilities.h)
struct DACItemDef;              // RTTI .?AUDACItemDef@@ (host.dll); dac_definitions.h
struct DAC_ModifierData_t;      // RTTI .?AUDAC_ModifierData_t@@ (host.dll)
struct DAC_SynergyData_t;       // RTTI .?AUDAC_SynergyData_t@@ (host.dll); leading members in dac_definitions.h
struct DAC_WaveData_t;          // RTTI .?AUDAC_WaveData_t@@ (host.dll)
struct DACTutorialDef_State;    // RTTI .?AUDACTutorialDef_State@@ (host.dll)
struct UnderlordBuild_t;        // RTTI .?AUUnderlordBuild_t@@ (host.dll)
struct DAC_BotData_t;           // RTTI .?AUDAC_BotData_t@@ (host.dll)
struct DAC_BotDifficulty_t;     // RTTI .?AUDAC_BotDifficulty_t@@ (host.dll)
struct DAC_BotPersonality_t;    // RTTI .?AUDAC_BotPersonality_t@@ (host.dll)

// DAC_SynergyData_t, DACUnitDef, DACItemDef and their base IDACGameDefinition: dac_definitions.h.

class IDACGameManager {
public:
    // src: RTTI .?AVIChangeHandler@IDACGameManager@@ (one slot; CDAC_UI_Main's second vtable client.dll:0xd27c90,
    //      slot 0 = client.dll:0x17bdb0, which takes no argument besides this).
    // guess: slot name OnGameManagerChanged
    class IChangeHandler {
    public:
        virtual void OnGameManagerChanged() = 0;
    };

    virtual bool Connect(CreateInterfaceFn factory); // slot 0 (+0x0) IAppSystem (public Source 2 order) 0x1c5080
    virtual void Disconnect(); // slot 1 (+0x8) IAppSystem 0x1c5040
    virtual void* QueryInterface(const char* pszInterfaceName); // slot 2 (+0x10) IAppSystem; returns nullptr
    virtual InitReturnVal_t Init(); // slot 3 (+0x18) IAppSystem 0x1c2100: loads the 13 scripts/*.vdacdefs (RESOURCE_TYPE_DAC_GAME_JSON_DATA)
    virtual void Shutdown(); // slot 4 (+0x20) IAppSystem 0x1c3160
    virtual void PreShutdown(); // slot 5 (+0x28) IAppSystem
    virtual const AppSystemInfo_t* GetDependencies(); // slot 6 (+0x30) IAppSystem 0x1c2080: "resourcesystem" / "ResourceSystem013"
    virtual AppSystemTier_t GetTier(); // slot 7 (+0x38) IAppSystem; returns 5
    virtual void Reconnect(CreateInterfaceFn factory, const char* pszInterfaceName); // slot 8 (+0x40) IAppSystem 0x1c4fe0
    virtual bool IsSingleton(); // slot 9 (+0x48) IAppSystem; returns true
    virtual BuildType_t GetBuildType(); // slot 10 (+0x50) IAppSystem; returns 2
    virtual const void* GetUnitDefinitions(); // slot 11 (+0x58) override set [+0x68] else units.vdacdefs handle +0xa8
    virtual const DACUnitDef* FindUnitDefinition(int32_t nUnitID); // slot 12 (+0x60) units table +0xa8, int key; server passes CDAC_NPC::m_nUnitID
    virtual const DACUnitDef* FindUnitDefinitionByName(const char* pszName); // slot 13 (+0x68) units table +0xa8, string key ("tombstone_zombie")
    virtual const void* GetAbilityDefinitions(); // slot 14 (+0x70) abilities.vdacdefs +0x70
    virtual const DAC_AbilityData_t* FindAbilityDefinition(int32_t nAbilityID); // slot 15 (+0x78) abilities table +0x70, int key
    virtual const DAC_AbilityData_t* FindAbilityDefinitionByName(const char* pszName); // slot 16 (+0x80) abilities table +0x70, string key
    virtual const void* GetItemDefinitions(); // slot 17 (+0x88) items.vdacdefs +0x78
    virtual const DACItemDef* FindItemDefinition(int32_t nItemID); // slot 18 (+0x90) items table +0x78, int key (CDAC_Item +0x538)
    virtual const DACItemDef* FindItemDefinitionByName(const char* pszName); // slot 19 (+0x98) items table +0x78, string key
    virtual const void* GetPuzzleDefinitions(); // slot 20 (+0xa0) puzzles.vdacdefs +0x88
    virtual void* FindPuzzleDef(uint32_t unPuzzleID); // slot 21 (+0xa8) frozen name; puzzles table +0x88
    virtual const void* FindPuzzleDefinitionByName(const char* pszName); // slot 22 (+0xb0) puzzles table +0x88, string key
    virtual const void* GetStreetfightDefinitions(); // slot 23 (+0xb8) streetfights.vdacdefs +0xb0
    virtual CDACStreetfightDef* FindStreetfightDef(uint32_t unID); // slot 24 (+0xc0) frozen name; streetfights table +0xb0
    virtual const CDACStreetfightDef* FindStreetfightDefinitionByName(const char* pszName); // slot 25 (+0xc8) streetfights table +0xb0, string key
    virtual const void* GetModifierDefinitions(); // slot 26 (+0xd0) modifiers.vdacdefs +0x80
    virtual const DAC_ModifierData_t* FindModifierDefinitionByName(const char* pszName); // slot 27 (+0xd8) modifiers table +0x80, string key
    virtual const void* GetSynergyDefinitions(); // slot 28 (+0xe0) synergies.vdacdefs +0x90
    virtual const DAC_SynergyData_t* FindSynergyDefinition(int32_t nKeyword); // slot 29 (+0xe8) synergies table +0x90, int key; Synergy OnCreated family passes "synergy_keyword"
    virtual const void* GetWaveDefinitions(); // slot 30 (+0xf0) waves.vdacdefs +0xa0
    virtual const DAC_WaveData_t* FindWaveDefinition(int32_t nWave); // slot 31 (+0xf8) waves table +0xa0, int key
    virtual const void* GetTutorialStateDefinitions(); // slot 32 (+0x100) tutorialstates.vdacdefs +0x98
    virtual const DACTutorialDef_State* FindTutorialStateByName(const char* pszName); // slot 33 (+0x108) tutorial table +0x98, string key
    virtual const void* GetUnderlordBuildDefinitions(); // slot 34 (+0x110) underlord_builds.vdacdefs +0xb8
    virtual const UnderlordBuild_t* FindUnderlordBuild(uint8_t unUnderlordID, int32_t nBuild); // slot 35 (+0x118) builds table +0xb8, key (uint8 | int << 32)
    virtual const void* GetBotDefinitions(); // slot 36 (+0x120) bots.vdacdefs +0xc0
    virtual const DAC_BotData_t* FindBotDefinition(int32_t nBotID); // slot 37 (+0x128) bots table +0xc0
    virtual const void* GetBotDifficultyDefinitions(); // slot 38 (+0x130) bots_difficulties.vdacdefs +0xc8
    virtual const DAC_BotDifficulty_t* FindBotDifficulty(int32_t nDifficulty); // slot 39 (+0x138) table +0xc8
    virtual const void* GetBotPersonalityDefinitions(); // slot 40 (+0x140) bots_personalities.vdacdefs +0xd0
    virtual const DAC_BotPersonality_t* FindBotPersonality(int32_t nPersonality); // slot 41 (+0x148) table +0xd0
    virtual void AddTrackedObject(void* pObject); // slot 42 (+0x150) guess: name; 0x1c3800 inserts the pointer argument into the CUtlRBTree at +0x28
    virtual void RemoveTrackedObject(void* pObject); // slot 43 (+0x158) guess: name; 0x1c3900 removes it from the same tree
    virtual void ServerActivateDefinitionSet(const int32_t* pDefinitionSet); // slot 44 (+0x160) str "ServerActivateDefinitionSet" / "CDACGameManager::ActivateDefinitionSet"
    virtual void ServerDeactivateDefinitionSet(); // slot 45 (+0x168) str "ServerDeactivateDefinitionSet"
    virtual void ClientActivateDefinitionSet(const int32_t* pDefinitionSet); // slot 46 (+0x170) str "ClientActivateDefinitionSet"
    virtual bool HasActiveDefinitionSet(); // slot 47 (+0x178) guess: name from assert "pGameDefsData->HasActiveDefinitionSet()"; returns byte +0x58
    virtual const void* Unk_48(); // slot 48 (+0x180) returns this+0x50 or this+0x54 by the +0x58 flag
    virtual const DAC_ModifierData_t* Unk_49(); // slot 49 (+0x188) modifiers table +0x80, integer-key lookup shape
    virtual const DAC_SynergyData_t* FindSynergyDefinitionByName(const char* pszName); // slot 50 (+0x190) guess: name; synergies table +0x90, string-key lookup shape (as 13/16/19)
    virtual const DACTutorialDef_State* Unk_51(); // slot 51 (+0x198) tutorial table +0x98, integer-key lookup shape
    virtual const DAC_WaveData_t* FindWaveDefinitionByName(const char* pszName); // slot 52 (+0x1a0) guess: name; waves table +0xa0, string-key lookup shape
    virtual const UnderlordBuild_t* Unk_53(); // slot 53 (+0x1a8) builds table +0xb8, 64-bit key lookup
    virtual const UnderlordBuild_t* FindUnderlordBuildByName(const char* pszName); // slot 54 (+0x1b0) guess: name; builds table +0xb8, string-key lookup shape
    virtual const DAC_BotData_t* FindBotDefinitionByName(const char* pszName); // slot 55 (+0x1b8) guess: name; table +0xc0, string-key lookup shape
    virtual const DAC_BotDifficulty_t* FindBotDifficultyByName(const char* pszName); // slot 56 (+0x1c0) guess: name; table +0xc8, string-key lookup shape
    virtual const DAC_BotPersonality_t* FindBotPersonalityByName(const char* pszName); // slot 57 (+0x1c8) guess: name; table +0xd0, string-key lookup shape
};

extern IDACGameManager* g_pDACGameManager; // src: server.dll:0x1253d90, client.dll:0x111b610; guess: variable name (Source 2 g_p<Interface> convention)
