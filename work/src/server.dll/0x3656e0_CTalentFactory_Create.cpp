// src: RTTI|schema (`work/schemas/server.dll.json`, 7 `CTalentFactory<T>::Create` factories in server.dll,
//                   5 x 115 B: `CLightningRoundTalent` @ 0x3656e0, `CWellTrainedTalent` @ 0x365a50,
//                              `CSoothingBalmTalent` @ 0x367080, `CTaxLoopholeTalent` @ 0x367100,
//                              `CCheapFriendsAndFamilyDiscountTalent` @ 0x367420;
//                   2 x 116 B: `CHornsOfPlentyTalent` @ 0x366190, `CFireSaleTalent` @ 0x366210)
// Compiled with: `./work/toolchain/compile.sh --profile valve --toolset 14.16 --out <obj> <src>`

#include <stddef.h>
#include <stdint.h>
#include <new>

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/tier0_memalloc.h"

template <typename T>
class CUtlMemory {
public:
    T* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
    CUtlMemory() : m_pMemory(nullptr), m_nAllocationCount(0), m_nGrowSize(0) {}
};
static_assert(sizeof(CUtlMemory<uint64_t>) == 0x10, "CUtlMemory");

template <typename T>
class CUtlVector {
public:
    int32_t m_Size;
    CUtlMemory<T> m_Memory;
    CUtlVector() : m_Size(0), m_Memory() {}
};
static_assert(sizeof(CUtlVector<uint64_t>) == 0x18, "CUtlVector");

class CDAC_Talent {
public:
    virtual ~CDAC_Talent();
    int32_t m_nTier;
    uint32_t m_nTalentFlags;
    void* m_pOwnerPlayer;
    CUtlVector<uint64_t> m_vecModifiers;
    CUtlVector<uint64_t> m_vecEffects;
    int8_t m_nPlayerSlot;
    int32_t m_nTeam;
    bool m_bForceActive;
    uint32_t m_uItemDef;
    uint64_t m_nSourceHandle;
    uint64_t m_nTargetHandle;

    CDAC_Talent()
        : m_nTier(3),
          m_nTalentFlags(0x10000u),
          m_pOwnerPlayer(nullptr),
          m_vecModifiers(),
          m_vecEffects(),
          m_nPlayerSlot(0),
          m_uItemDef(0),
          m_nSourceHandle(0),
          m_nTargetHandle(0) {}
};
static_assert(offsetof(CDAC_Talent, m_vecModifiers) == 0x18, "m_vecModifiers");
static_assert(offsetof(CDAC_Talent, m_vecEffects) == 0x30, "m_vecEffects");
static_assert(offsetof(CDAC_Talent, m_nPlayerSlot) == 0x48, "m_nPlayerSlot");
static_assert(offsetof(CDAC_Talent, m_nTeam) == 0x4c, "m_nTeam");
static_assert(offsetof(CDAC_Talent, m_bForceActive) == 0x50, "m_bForceActive");
static_assert(offsetof(CDAC_Talent, m_uItemDef) == 0x54, "m_uItemDef");
static_assert(sizeof(CDAC_Talent) == 0x68, "CDAC_Talent");

// 115 B subclasses (0x70, int32_t initialized to 0)
class CLightningRoundTalent : public CDAC_Talent {
public:
    int32_t m_nTriggerCount;
    CLightningRoundTalent() : m_nTriggerCount(0) {}
    ~CLightningRoundTalent() override;
};
static_assert(sizeof(CLightningRoundTalent) == 0x70, "CLightningRoundTalent");

class CWellTrainedTalent : public CDAC_Talent {
public:
    int32_t m_nBonusAttackDamage;
    CWellTrainedTalent() : m_nBonusAttackDamage(0) {}
    ~CWellTrainedTalent() override;
};

class CSoothingBalmTalent : public CDAC_Talent {
public:
    int32_t m_nHealAmount;
    CSoothingBalmTalent() : m_nHealAmount(0) {}
    ~CSoothingBalmTalent() override;
};

class CTaxLoopholeTalent : public CDAC_Talent {
public:
    int32_t m_nBonusGold;
    CTaxLoopholeTalent() : m_nBonusGold(0) {}
    ~CTaxLoopholeTalent() override;
};

class CCheapFriendsAndFamilyDiscountTalent : public CDAC_Talent {
public:
    int32_t m_nDiscountAmount;
    CCheapFriendsAndFamilyDiscountTalent() : m_nDiscountAmount(0) {}
    ~CCheapFriendsAndFamilyDiscountTalent() override;
};

// 116 B subclasses (0x78, uint64_t initialized to 0)
class CHornsOfPlentyTalent : public CDAC_Talent {
public:
    uint64_t m_nChargeState;
    uint64_t m_nChargeData;
    CHornsOfPlentyTalent() : m_nChargeState(0) {}
    ~CHornsOfPlentyTalent() override;
};
static_assert(sizeof(CHornsOfPlentyTalent) == 0x78, "CHornsOfPlentyTalent");

class CFireSaleTalent : public CDAC_Talent {
public:
    uint64_t m_nSaleState;
    uint64_t m_nSaleData;
    CFireSaleTalent() : m_nSaleState(0) {}
    ~CFireSaleTalent() override;
};

template <typename T>
class CTalentFactory {
public:
    virtual CDAC_Talent* Create() {
        void* pMem = g_pMemAlloc->Alloc(sizeof(T));
        T* pTalent = pMem ? ::new (pMem) T : nullptr;
        if (pTalent) {
            pTalent->m_bForceActive = false;
        }
        return pTalent;
    }
};

template class CTalentFactory<CLightningRoundTalent>;
template class CTalentFactory<CWellTrainedTalent>;
template class CTalentFactory<CSoothingBalmTalent>;
template class CTalentFactory<CTaxLoopholeTalent>;
template class CTalentFactory<CCheapFriendsAndFamilyDiscountTalent>;
template class CTalentFactory<CHornsOfPlentyTalent>;
template class CTalentFactory<CFireSaleTalent>;
