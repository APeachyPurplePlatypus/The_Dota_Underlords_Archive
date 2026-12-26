// src: server.dll DAC SchemaVirtualClassOps Wave 8 (7 canonical 14.29.30148 funcs = 2,069 B):
//      0x0bb9a0 SchemaVirtualClassOps<CDACPlayerLevel> (343 B)
//      0x0bacc0 SchemaVirtualClassOps<CDACPlayerHealth> (308 B)
//      0x0bb0f0 SchemaVirtualClassOps<CDACPlayerWinsLosses> (228 B)
//      0x18d320 SchemaVirtualClassOps<CDAC_Ability_WildAlliance_WrathOfNature> (295 B)
//      0x18d1e0 SchemaVirtualClassOps<CDAC_Ability_Lich_ChainFrost_3star> (295 B)
//      0x256ff0 SchemaVirtualClassOps<CDAC_Item_PipeOLD> (331 B)
//      0x2572b0 SchemaVirtualClassOps<CDAC_Item_ForceStaffOld> (269 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>
#include <new>

#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlvector.h"

// ============================================================================
// Common SchemaVirtualClassOps template (verified on 0x21ed10 / 0x1d7620)
// ============================================================================
template <typename T>
inline void* SchemaClassNewW8() { return new T; }

template <typename T>
inline void* SchemaClassConstructW8(void* pDst) { return ::new (pDst) T; }

template <typename T>
void* SchemaVirtualClassOpsW8(int nOp, void* pDst, const void* pSrc)
{
    (void)pSrc;
    switch (nOp) {
    case 2:
        return SchemaClassNewW8<T>();
    case 3:
        delete static_cast<T*>(pDst);
        return reinterpret_cast<void*>(1);
    case 4:
        return SchemaClassConstructW8<T>(pDst);
    case 5:
        static_cast<T*>(pDst)->~T();
        return reinterpret_cast<void*>(1);
    case 6:
        return static_cast<T*>(pDst)->Schema_DynamicBinding();
    }
    return nullptr;
}

// ============================================================================
// 1-3. CDACPlayerLinkableComponent derived classes:
//      0x0bb9a0 CDACPlayerLevel (343 B)
//      0x0bacc0 CDACPlayerHealth (308 B)
//      0x0bb0f0 CDACPlayerWinsLosses (228 B)
// ============================================================================
class CDACPlayerLinkableComponent {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual void SaveToKV3(void*) {}                          // slot 1
    virtual void LoadFromKV3(void*) {}                        // slot 2
    virtual ~CDACPlayerLinkableComponent() {}                 // slot 3 (+0x18)

    CUtlVector<uint8_t> m_vecParentPlayerSlots; // +0x08
};
static_assert(sizeof(CDACPlayerLinkableComponent) == 0x20, "CDACPlayerLinkableComponent size");

struct CDACLevelXPTable {
    uint64_t m_aPrefix[5];      // +0x00..+0x28
    int32_t m_nLevelCount;      // +0x28
    int32_t* m_pXPPerLevel;     // +0x30
};
static_assert(offsetof(CDACLevelXPTable, m_nLevelCount) == 0x28, "m_nLevelCount");
static_assert(offsetof(CDACLevelXPTable, m_pXPPerLevel) == 0x30, "m_pXPPerLevel");

extern CDACLevelXPTable* GetDACLevelXPTable(); // src: server.dll:0x1a34e0

class CDACPlayerLevel : public CDACPlayerLinkableComponent {
public:
    int32_t m_nLevel; // +0x20
    int32_t m_nXP;    // +0x24

    CDACPlayerLevel()
        : m_nXP(0)
    {
        CDACLevelXPTable* pTable = GetDACLevelXPTable();
        int32_t* pBegin = pTable->m_pXPPerLevel;
        int32_t* pEnd = pBegin + pTable->m_nLevelCount;
        int32_t nLevel = 0;
        for (int32_t* pIt = pBegin; pIt != pEnd; ++pIt) {
            if (*pIt > 0) {
                break;
            }
            ++nLevel;
        }
        m_nLevel = nLevel;
    }
};
static_assert(sizeof(CDACPlayerLevel) == 0x28, "CDACPlayerLevel size");

class IDACGameModeHealth {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02();
    virtual void Slot03(); virtual void Slot04(); virtual void Slot05();
    virtual void Slot06();
    virtual int32_t GetStartingHealth(); // slot 7 (+0x38)
};

class CDACGameRulesHealth {
public:
    uint64_t m_aRulesFields[0xb58 / 8];
    IDACGameModeHealth* m_pGameMode; // +0xb58
};
static_assert(offsetof(CDACGameRulesHealth, m_pGameMode) == 0xb58, "m_pGameMode");

extern CDACGameRulesHealth* g_pDACGameRules; // src: server.dll:0x12b5f60

class CDACPlayerHealth : public CDACPlayerLinkableComponent {
public:
    int32_t m_nHealth;    // +0x20
    int32_t m_nShield;    // +0x24
    int32_t m_nMaxHealth; // +0x28

    CDACPlayerHealth()
    {
        m_nHealth = 0;
        m_nShield = 0;
        m_nMaxHealth = 0;
        int32_t nStart = g_pDACGameRules->m_pGameMode->GetStartingHealth();
        m_nHealth = nStart;
        m_nMaxHealth = nStart;
        m_nShield = 0;
    }
};
static_assert(sizeof(CDACPlayerHealth) == 0x30, "CDACPlayerHealth size");

class CDACPlayerWinsLosses : public CDACPlayerLinkableComponent {
public:
    int32_t m_nWins;          // +0x20
    int32_t m_nLosses;        // +0x24
    int32_t m_nWinStreak;     // +0x28
    int32_t m_nLoseStreak;    // +0x2c
    int32_t m_nPrevWinStreak; // +0x30

    CDACPlayerWinsLosses()
        : m_nWins(0)
        , m_nLosses(0)
        , m_nWinStreak(0)
        , m_nLoseStreak(0)
        , m_nPrevWinStreak(0)
    {}
};
static_assert(sizeof(CDACPlayerWinsLosses) == 0x38, "CDACPlayerWinsLosses size");

// ============================================================================
// 4-7. CDAC_Ability & CDAC_Item derived classes:
//      0x18d320 CDAC_Ability_WildAlliance_WrathOfNature (295 B)
//      0x18d1e0 CDAC_Ability_Lich_ChainFrost_3star (295 B)
//      0x256ff0 CDAC_Item_PipeOLD (331 B)
//      0x2572b0 CDAC_Item_ForceStaffOld (269 B)
// ============================================================================
struct Vec3W8 {
    float x, y, z;
};
static_assert(sizeof(Vec3W8) == 12, "Vec3W8 size");

extern Vec3W8 vec3_origin;

class CDAC_Ability {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0 (+0x00)
    virtual ~CDAC_Ability() {}                                // slot 1 (+0x08)

    CDAC_Ability(); // src: server.dll:0x0c9360

    uint64_t m_aAbilityBody[(0x538 - 8) / 8];
};
static_assert(sizeof(CDAC_Ability) == 0x538, "CDAC_Ability size");

class CDAC_Ability_BounceBase : public CDAC_Ability {
public:
    int32_t m_nBounceCount;         // +0x538
    int32_t m_nLastTarget;          // +0x53c
    CUtlVector<int32_t> m_vecParam0;// +0x540
    CUtlVector<int32_t> m_vecParam1;// +0x558
    CUtlVector<int32_t> m_vecParam2;// +0x570
    CUtlVector<int32_t> m_vecParam3;// +0x588
    CUtlVector<int32_t> m_vecParam4;// +0x5a0
    uint64_t m_nBounceState;        // +0x5b8

    CDAC_Ability_BounceBase()
        : m_nBounceCount(0)
        , m_nLastTarget(-1)
    {}
};
static_assert(sizeof(CDAC_Ability_BounceBase) == 0x5c0, "CDAC_Ability_BounceBase size");

class CDAC_Ability_WildAlliance_WrathOfNature : public CDAC_Ability_BounceBase {
public:
    ~CDAC_Ability_WildAlliance_WrathOfNature() override {}
};
static_assert(sizeof(CDAC_Ability_WildAlliance_WrathOfNature) == 0x5c0, "WrathOfNature size");

class CDAC_Ability_Lich_ChainFrost_3star : public CDAC_Ability_BounceBase {
public:
    ~CDAC_Ability_Lich_ChainFrost_3star() override {}
};
static_assert(sizeof(CDAC_Ability_Lich_ChainFrost_3star) == 0x5c0, "Lich_ChainFrost_3star size");

class CDAC_Item : public CDAC_Ability {
public:
    int32_t m_nItemChargeCount = 0;   // +0x538
    int32_t m_nItemAlign;             // +0x53c
    CUtlVector<int32_t> m_vecItemA;   // +0x540
    CUtlVector<int32_t> m_vecItemB;   // +0x558
    uint64_t m_nItemOwnerData;        // +0x570
};
static_assert(sizeof(CDAC_Item) == 0x578, "CDAC_Item size");

class CDAC_Item_PipeOLD : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecPipe0; // +0x578
    CUtlVector<int32_t> m_vecPipe1; // +0x590
    CUtlVector<int32_t> m_vecPipe2; // +0x5a8
    CUtlVector<int32_t> m_vecPipe3; // +0x5c0
    CUtlVector<int32_t> m_vecPipe4; // +0x5d8
    bool m_bShieldApplied = false;  // +0x5f0
};
static_assert(sizeof(CDAC_Item_PipeOLD) == 0x5f8, "CDAC_Item_PipeOLD size");

class CDAC_Item_ForceStaffOld : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecPushDist; // +0x578
    Vec3W8 m_vecPushOrigin;            // +0x590

    CDAC_Item_ForceStaffOld()
        : m_vecPushOrigin(vec3_origin)
    {}
};
static_assert(sizeof(CDAC_Item_ForceStaffOld) == 0x5a0, "CDAC_Item_ForceStaffOld size");

template void* SchemaVirtualClassOpsW8<CDACPlayerLevel>(int, void*, const void*);
template void* SchemaVirtualClassOpsW8<CDACPlayerHealth>(int, void*, const void*);
template void* SchemaVirtualClassOpsW8<CDACPlayerWinsLosses>(int, void*, const void*);
template void* SchemaVirtualClassOpsW8<CDAC_Ability_WildAlliance_WrathOfNature>(int, void*, const void*);
template void* SchemaVirtualClassOpsW8<CDAC_Ability_Lich_ChainFrost_3star>(int, void*, const void*);
template void* SchemaVirtualClassOpsW8<CDAC_Item_PipeOLD>(int, void*, const void*);
template void* SchemaVirtualClassOpsW8<CDAC_Item_ForceStaffOld>(int, void*, const void*);
