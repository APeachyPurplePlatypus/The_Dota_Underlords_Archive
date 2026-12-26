// src: vtables ??_7CDAC_GM_Tutorial / CDAC_GM_Sandbox / CDAC_GM_Puzzle / CDAC_GM_TechPrototypeA; schema fields of the
//      same classes; str "PlayerSlot_t", "CDACPlayerState", "IDACPlayerBot", "ConstDACPuzzleDefPtrAlias"
//   server.dll:0x215fb0 SchemaVirtualClassOpsWithFieldTypes<CDAC_GM_Puzzle>         (508 B)
//   server.dll:0x217ed0 SchemaVirtualClassOpsWithFieldTypes<CDAC_GM_Sandbox>        (400 B)
//   server.dll:0x21b560 SchemaVirtualClassOpsWithFieldTypes<CDAC_GM_TechPrototypeA> (512 B)
//   server.dll:0x220340 SchemaVirtualClassOpsWithFieldTypes<CDAC_GM_Tutorial>       (424 B)
// The same local view of the game mode base as in server_dac_schema_wave11.cpp (CDAC_GM_Normal, CDAC_GM_Streetfight).
#include <stddef.h>
#include <stdint.h>

#include "source2/schemasystem/schema_class_binding.h"
#include "source2/tier1/convar.h"
#include "source2/tier1/utlvector.h"

class IDACPlayerBot;
struct CDACPlayerState;
struct DACPuzzleDef;
struct DACTutorialDef_State;
class KeyValues3;

extern ConVar g_dac_tpa_rounds; // src: server.dll:0x1273470

// The slot type with its zeroing default constructor
struct PlayerSlot_t {
    uint8_t m_Data = 0;
};

class CDACGameMode {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual void SaveToKV3(void*) {}                          // slot 1
    virtual void LoadFromKV3(void*) {}                        // slot 2
    virtual ~CDACGameMode() {}                                // slot 3 (+0x18)

    int32_t m_nGameModeStateUpdateNumber = 0; // +0x08
    bool m_bGameModeForceRewards = false;     // +0x0c
};
static_assert(sizeof(CDACGameMode) == 0x10, "CDACGameMode size");

template <typename Mode_t>
inline CSchemaType*& FieldType(int nField)
{
    return SchemaClassFieldStorage<Mode_t>::s_Fields[nField].m_pSchemaType;
}

inline CSchemaType* FindPlayerStatePointer(ISchemaSystemTypeScope* pScope)
{
    CSchemaType* pPlayerState = pScope->FindType_DeclaredClass("CDACPlayerState");
    return pScope->FindType_Ptr(pPlayerState);
}

class CDAC_GM_Sandbox : public CDACGameMode {
public:
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        FieldType<CDAC_GM_Sandbox>(0) = pScope->FindType_DeclaredClass("PlayerSlot_t");
        FieldType<CDAC_GM_Sandbox>(1) = FindPlayerStatePointer(pScope);
        FieldType<CDAC_GM_Sandbox>(2) = pScope->FindType_DeclaredClass("PlayerSlot_t");
        FieldType<CDAC_GM_Sandbox>(3) = FindPlayerStatePointer(pScope);
    }

    PlayerSlot_t m_unHumanPlayerSlot;          // +0x10
    CDACPlayerState* m_pHumanPlayer = nullptr; // +0x18
    PlayerSlot_t m_unEnemyPlayerSlot;          // +0x20
    CDACPlayerState* m_pEnemyPlayer = nullptr; // +0x28
};
static_assert(sizeof(CDAC_GM_Sandbox) == 0x30, "CDAC_GM_Sandbox size");

class CDAC_GM_Tutorial : public CDACGameMode {
public:
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        FieldType<CDAC_GM_Tutorial>(0) = pScope->FindType_DeclaredClass("PlayerSlot_t");
        FieldType<CDAC_GM_Tutorial>(1) = FindPlayerStatePointer(pScope);
        FieldType<CDAC_GM_Tutorial>(2) = pScope->FindType_DeclaredClass("PlayerSlot_t");
        FieldType<CDAC_GM_Tutorial>(3) = FindPlayerStatePointer(pScope);
    }

    PlayerSlot_t m_unHumanPlayerSlot;                              // +0x10
    CDACPlayerState* m_pHumanPlayer = nullptr;                     // +0x18
    PlayerSlot_t m_unEnemyPlayerSlot;                              // +0x20
    CDACPlayerState* m_pEnemyPlayer = nullptr;                     // +0x28
    const DACTutorialDef_State* m_pCurrentTutorialState = nullptr; // +0x30
    KeyValues3* m_pShopOverride = nullptr;                         // +0x38 guess: name
    KeyValues3* m_pItemChoiceOverride = nullptr;                   // +0x40 guess: name
};
static_assert(sizeof(CDAC_GM_Tutorial) == 0x48, "CDAC_GM_Tutorial size");

class CDAC_GM_Puzzle : public CDACGameMode {
public:
    CDAC_GM_Puzzle() { m_bGameModeForceRewards = true; }

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        FieldType<CDAC_GM_Puzzle>(1) = pScope->FindType_Atomic("ConstDACPuzzleDefPtrAlias", sizeof(DACPuzzleDef*), alignof(DACPuzzleDef*));
        FieldType<CDAC_GM_Puzzle>(2) = pScope->FindType_DeclaredClass("PlayerSlot_t");
        FieldType<CDAC_GM_Puzzle>(3) = FindPlayerStatePointer(pScope);
        FieldType<CDAC_GM_Puzzle>(4) = pScope->FindType_DeclaredClass("PlayerSlot_t");
        FieldType<CDAC_GM_Puzzle>(5) = FindPlayerStatePointer(pScope);
    }

    bool m_bUnclaimedChallenge = false;         // +0x10
    void* m_pField18 = nullptr;                 // +0x18 guess: type (only the constructor's zero store is known)
    const DACPuzzleDef* m_pPuzzleDef = nullptr; // +0x20
    PlayerSlot_t m_unHumanPlayerSlot;           // +0x28
    CDACPlayerState* m_pHumanPlayer = nullptr;  // +0x30
    PlayerSlot_t m_unEnemyPlayerSlot;           // +0x38
    CDACPlayerState* m_pEnemyPlayer = nullptr;  // +0x40
    CUtlVector<void*> m_vecRules;               // +0x48 guess: name and element type
    bool m_bField60 = false;                    // +0x60 guess: type
    CUtlVector<void*> m_vecField68;             // +0x68 guess: element type
};
static_assert(sizeof(CDAC_GM_Puzzle) == 0x80, "CDAC_GM_Puzzle size");

class CDAC_GM_TechPrototypeA : public CDACGameMode {
public:
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        FieldType<CDAC_GM_TechPrototypeA>(1) = pScope->FindType_DeclaredClass("PlayerSlot_t");
        FieldType<CDAC_GM_TechPrototypeA>(2) = FindPlayerStatePointer(pScope);
        FieldType<CDAC_GM_TechPrototypeA>(3) = pScope->FindType_DeclaredClass("PlayerSlot_t");
        CSchemaType* pPlayerBot = pScope->FindType_DeclaredClass("IDACPlayerBot");
        FieldType<CDAC_GM_TechPrototypeA>(4) = pScope->FindType_Ptr(pPlayerBot);
        FieldType<CDAC_GM_TechPrototypeA>(5) = FindPlayerStatePointer(pScope);
    }

    int32_t m_nRoundsRemaining = g_dac_tpa_rounds.GetInt(); // +0x10
    PlayerSlot_t m_unHumanPlayerSlot;                       // +0x14
    CDACPlayerState* m_pHumanPlayer = nullptr;              // +0x18
    PlayerSlot_t m_unEnemyPlayerSlot;                       // +0x20
    IDACPlayerBot* m_pEnemyBot = nullptr;                   // +0x28
    CDACPlayerState* m_pEnemyPlayer = nullptr;              // +0x30
    CUtlVector<uint64_t> m_vecRoundHistory;                 // +0x38 guess: name and element type
    void* m_pField50 = nullptr;                             // +0x50 guess: type
};
static_assert(sizeof(CDAC_GM_TechPrototypeA) == 0x58, "CDAC_GM_TechPrototypeA size");

template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_GM_Puzzle>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_GM_Sandbox>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_GM_TechPrototypeA>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_GM_Tutorial>(int, void*, const void*);
