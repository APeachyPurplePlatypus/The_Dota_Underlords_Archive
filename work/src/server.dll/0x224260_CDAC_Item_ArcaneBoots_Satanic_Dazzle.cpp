// src: RTTI (CDAC_Modifier_Dazzle_3star, CDAC_Item_Satanic, CDAC_Item_ArcaneBoots)
// r51 closer pass using verified GetSpecialValueForLevel (0x230c30) & EntityListInstance (gm1_dac_entity_lookup.h)

#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlvector.h"

struct CEntityIdentity {
    void* m_pInstance;             // +0x00
    void* m_pClass;                // +0x08
    uint32_t m_EHandle;            // +0x10
    uint32_t m_nFlags;             // +0x14
    const char* m_pszName;         // +0x18
    uint32_t m_nIdentityWords[22]; // +0x20..+0x78
};
static_assert(sizeof(CEntityIdentity) == 0x78, "CEntityIdentity size");

struct CConcreteEntityListView {
    void* m_pVTable;                // +0x00
    CEntityIdentity* m_pChunks[64]; // +0x08
};

struct CGameEntitySystem {
    void* m_pVTable;                      // +0x00
    void* m_pObjectPool;                  // +0x08
    CConcreteEntityListView m_EntityList; // +0x10
};

extern CGameEntitySystem* g_pGameEntitySystem; // src: server.dll:0x12538a0
extern CConcreteEntityListView* g_pEntityList; // src: server.dll:0x1298900

struct CBaseHandle {
    static const uint32_t ENT_ENTRY_MASK = 0x7fffu;
    static const int NUM_SERIAL_NUM_SHIFT_BITS = 15;
    uint32_t m_Index;

    CBaseHandle() : m_Index(0xffffffffu) {}
    explicit CBaseHandle(uint32_t n) : m_Index(n) {}

    bool IsValid() const { return m_Index != 0xffffffffu; }
    uint32_t GetSerialNumber() const { return m_Index >> NUM_SERIAL_NUM_SHIFT_BITS; }
};

inline int EntitySystemEntryIndex(const CBaseHandle& h) {
    if (!h.IsValid()) {
        return CBaseHandle::ENT_ENTRY_MASK;
    }
    return h.m_Index & CBaseHandle::ENT_ENTRY_MASK;
}

inline void* EntityListInstance(const CConcreteEntityListView* pList, const CBaseHandle& hEnt) {
    if (hEnt.m_Index > 0xFFFFFFFDu) {
        return nullptr;
    }
    int i = EntitySystemEntryIndex(hEnt);
    CEntityIdentity* pChunk = pList->m_pChunks[i / 512];
    if (!pChunk) {
        return nullptr;
    }
    CEntityIdentity* pIdentity = &pChunk[i % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEnt.m_Index) {
        return nullptr;
    }
    return pIdentity->m_pInstance;
}

inline void* GameEntityInstance(CBaseHandle hEnt) {
    return EntityListInstance(&g_pGameEntitySystem->m_EntityList, hEnt);
}

inline void* GameEntityFromHandle(const CBaseHandle& h) {
    return GameEntityInstance(CBaseHandle(EntitySystemEntryIndex(h) | (h.GetSerialNumber() << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS)));
}

inline void* EntityFromHandle(const CBaseHandle& h) {
    return EntityListInstance(g_pEntityList, h);
}

struct CDACPlayerBase {
    uint32_t m_nPlayerFields[0x200 / 4];
    bool m_bPlayerState0;
    bool m_bPlayerState1;
    bool m_bPlayerState2;
    bool m_bPlayerState3;
    bool m_bPlayerState4;
    bool m_bPlayerState5;
    bool m_bPlayerState6;
    bool m_bIsBot; // +0x207
};
static_assert(offsetof(CDACPlayerBase, m_bIsBot) == 0x207, "m_bIsBot");

struct CDACGameManagerBase {
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual CDACPlayerBase* GetPlayerByID(int32_t nPlayerID); // slot 12 (+0x60)
};

extern CDACGameManagerBase* g_pDACGameManager; // src: server.dll:0x1253d90

class CDACGameRulesBase {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4();
    virtual bool IsInCombat(); // slot 5 (+0x28)
};

struct CDACGameRulesSystem {
    uint64_t m_aHeader[0xb58 / 8];
    CDACGameRulesBase* m_pRules; // +0xb58
};

extern CDACGameRulesSystem* g_pGameRulesSystem; // src: server.dll:0x12b5fc0

struct CDAC_NPC {
    virtual void Slot0(); virtual void Slot1();
#define VS10(n) \
    virtual void S_##n##_0(); virtual void S_##n##_1(); \
    virtual void S_##n##_2(); virtual void S_##n##_3(); \
    virtual void S_##n##_4(); virtual void S_##n##_5(); \
    virtual void S_##n##_6(); virtual void S_##n##_7(); \
    virtual void S_##n##_8(); virtual void S_##n##_9();
    virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5();
    virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9();
    VS10(1) VS10(2) VS10(3) VS10(4) VS10(5)
    VS10(6) VS10(7) VS10(8) VS10(9) VS10(10)
    VS10(11) VS10(12) VS10(13) VS10(14) VS10(15)
    virtual void S160(); virtual void S161(); virtual void S162(); virtual void S163();
    virtual int GetMaxHealth(); // slot 164 (+0x520)
#undef VS10

    uint32_t m_nEntityWords[126]; // +0x008..+0x200
    int32_t m_iHealth;            // +0x200
    int32_t m_iMaxHealth;         // +0x204
    uint8_t m_lifeState;          // +0x208
    uint8_t m_takedamage;         // +0x209
    bool m_bIsNPC;                // +0x20a
    bool m_bIsDACNPC;             // +0x20b
    uint32_t m_nMidWords[145];    // +0x20c..+0x450
    uint64_t m_nUnitState;        // +0x450
    uint32_t m_nPrePlayer[4];     // +0x458..+0x468
    int32_t m_nPlayerID;          // +0x468
    uint32_t m_nPreStar;          // +0x46c
    int32_t m_nStarLevel;         // +0x470
    uint32_t m_nPreMana[5];       // +0x474..+0x488
    float m_flMana;               // +0x488
    float m_flMaxMana;            // +0x48c
};
static_assert(offsetof(CDAC_NPC, m_iHealth) == 0x200, "m_iHealth");
static_assert(offsetof(CDAC_NPC, m_bIsDACNPC) == 0x20b, "m_bIsDACNPC");
static_assert(offsetof(CDAC_NPC, m_nUnitState) == 0x450, "m_nUnitState");
static_assert(offsetof(CDAC_NPC, m_nPlayerID) == 0x468, "m_nPlayerID");
static_assert(offsetof(CDAC_NPC, m_nStarLevel) == 0x470, "m_nStarLevel");
static_assert(offsetof(CDAC_NPC, m_flMana) == 0x488, "m_flMana");
static_assert(offsetof(CDAC_NPC, m_flMaxMana) == 0x48c, "m_flMaxMana");

inline CDAC_NPC* ToDACNPC(void* pEntity) {
    if (pEntity == nullptr) {
        return nullptr;
    }
    CDAC_NPC* pUnit = static_cast<CDAC_NPC*>(pEntity);
    if (pUnit->m_bIsDACNPC) {
        return pUnit;
    }
    return nullptr;
}

template <typename T>
inline T GetSpecialValueForLevel(const CUtlVector<T>& vecValues, int32_t nLevel) {
    int32_t nIdx = nLevel - 1;
    if (vecValues.Count() == 0) {
        return static_cast<T>(0);
    }
    int32_t nMax = vecValues.Count() - 1;
    const int32_t& rIdx = (nIdx >= nMax) ? nMax : nIdx;
    if (rIdx < 0) {
        return vecValues[0];
    }
    return vecValues[rIdx];
}

class CDAC_Modifier_Dazzle_3star {
public:
    int32_t GetSpecialInt() const;

    uint64_t m_aHeader[0x58 / 8]; // +0x000..+0x058
    uint32_t m_hCaster;           // +0x058
    uint32_t m_hAbility;          // +0x05c
    uint32_t m_hParent;           // +0x060
    uint32_t m_aBody[0x7dc / 4];  // +0x064..+0x840
    int32_t m_nValue;             // +0x840
};

enum modifierstate {
    MODIFIER_STATE_PASSIVES_DISABLED = 26,
};

inline bool HasModifierState(const CDAC_NPC* pUnit, modifierstate eState) {
    return (pUnit->m_nUnitState & (1LL << eState)) != 0;
}

// src: guess - return value if parent lacks state bit 26, combat active, and caster is 3-star (server.dll:0x175a30, 270 B)
int32_t CDAC_Modifier_Dazzle_3star::GetSpecialInt() const {
    CDAC_NPC* pParent = ToDACNPC(EntityFromHandle(reinterpret_cast<const CBaseHandle&>(m_hParent)));
    if (HasModifierState(pParent, MODIFIER_STATE_PASSIVES_DISABLED)) {
        return -1;
    }
    if (!g_pGameRulesSystem->m_pRules->IsInCombat()) {
        return -1;
    }
    CDAC_NPC* pCaster = ToDACNPC(EntityFromHandle(reinterpret_cast<const CBaseHandle&>(m_hCaster)));
    if (pCaster->m_nStarLevel != 3) {
        return -1;
    }
    return m_nValue;
}

class CDAC_Item_Satanic {
public:
    bool ShouldActivate() const;

    uint64_t m_aHeader[0x31c / 8];       // +0x000..+0x318
    uint32_t m_nPreOwner;                // +0x318
    CBaseHandle m_hOwnerEntity;          // +0x31c
    uint64_t m_aMid[0x168 / 8];          // +0x320..+0x488
    int32_t m_iLevel;                    // +0x488
    uint32_t m_aPreVec[0xec / 4];        // +0x48c..+0x578
    CUtlVector<int32_t> m_vecThresholds; // +0x578
};

// src: guess - return true if owner health percentage is below level-indexed threshold (server.dll:0x2864d0, 265 B)
bool CDAC_Item_Satanic::ShouldActivate() const {
    CDAC_NPC* pOwner = ToDACNPC(GameEntityFromHandle(m_hOwnerEntity));
    int32_t nMaxHealth = pOwner->GetMaxHealth();
    if (nMaxHealth < 1) {
        nMaxHealth = 1;
    }
    int32_t nThreshold = GetSpecialValueForLevel(m_vecThresholds, m_iLevel);
    int64_t nPercent = (static_cast<int64_t>(pOwner->m_iHealth) * 100) / nMaxHealth;
    return static_cast<int32_t>(nPercent) < nThreshold;
}

class CDAC_Item_ArcaneBoots {
public:
    bool ShouldActivate() const;

    uint64_t m_aHeader[0x31c / 8];       // +0x000..+0x318
    uint32_t m_nPreOwner;                // +0x318
    CBaseHandle m_hOwnerEntity;          // +0x31c
    uint64_t m_aMid[0x168 / 8];          // +0x320..+0x488
    int32_t m_iLevel;                    // +0x488
    uint32_t m_aPreVec[0x11c / 4];       // +0x48c..+0x5a8
    CUtlVector<int32_t> m_vecThresholds; // +0x5a8
};

// src: guess - return true if owner mana percentage reaches threshold or owning player is bot (server.dll:0x224260, 346 B)
bool CDAC_Item_ArcaneBoots::ShouldActivate() const {
    int32_t nThreshold = GetSpecialValueForLevel(m_vecThresholds, m_iLevel);
    CDAC_NPC* pOwner = ToDACNPC(GameEntityFromHandle(m_hOwnerEntity));
    int32_t nManaPct = static_cast<int32_t>((pOwner->m_flMana * 100.0f) / pOwner->m_flMaxMana);
    if (nManaPct >= nThreshold) {
        return true;
    }
    CDAC_NPC* pOwner2 = ToDACNPC(GameEntityFromHandle(m_hOwnerEntity));
    if (g_pGameRulesSystem) {
        CDACPlayerBase* pPlayer = g_pDACGameManager->GetPlayerByID(pOwner2->m_nPlayerID);
        if (pPlayer && pPlayer->m_bIsBot) {
            return true;
        }
    }
    return false;
}
