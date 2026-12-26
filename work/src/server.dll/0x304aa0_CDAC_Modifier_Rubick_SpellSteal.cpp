// src: RTTI (CDAC_Modifier_Rubick_SpellSteal, CDAC_Modifier_Shadow_Demon_Soul_Catcher)
// Targets:
//   server.dll:0x304aa0 (352 B) - CDAC_Modifier_Rubick_SpellSteal::IsStolenFromUnit (src: guess)
//   server.dll:0x158e50 (403 B) - CDAC_Modifier_Shadow_Demon_Soul_Catcher::OnDestroy (src: guess)

#include <stddef.h>
#include <stdint.h>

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

extern CConcreteEntityListView* g_pEntityList; // src: server.dll:0x1298900

struct CBaseHandle {
    static const uint32_t ENT_ENTRY_MASK = 0x7fffu;
    uint32_t m_Index;

    CBaseHandle() : m_Index(0xffffffffu) {}
    explicit CBaseHandle(uint32_t n) : m_Index(n) {}

    bool IsValid() const { return m_Index != 0xffffffffu; }
    bool operator==(const CBaseHandle& other) const { return m_Index == other.m_Index; }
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

inline void* EntityFromHandle(const CBaseHandle& h) {
    return EntityListInstance(g_pEntityList, h);
}

#define VS10(n) \
    virtual void S_##n##_0(); virtual void S_##n##_1(); \
    virtual void S_##n##_2(); virtual void S_##n##_3(); \
    virtual void S_##n##_4(); virtual void S_##n##_5(); \
    virtual void S_##n##_6(); virtual void S_##n##_7(); \
    virtual void S_##n##_8(); virtual void S_##n##_9();

struct CBaseEntity {
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4();
    virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9();
    VS10(1) VS10(2) VS10(3) VS10(4) VS10(5)
    VS10(6) VS10(7) VS10(8) VS10(9) VS10(10)
    VS10(11) VS10(12) VS10(13)
    virtual void S140(); virtual void S141(); virtual void S142(); virtual void S143();
    virtual void S144(); virtual void S145();
    virtual bool IsAlive(); // slot 146 (+0x490)
    virtual void S147(); virtual void S148(); virtual void S149();
    VS10(15)
    virtual void S160(); virtual void S161(); virtual void S162(); virtual void S163();
    virtual int GetMaxHealth();            // slot 164 (+0x520)
    virtual void SetHealth(int32_t nHP);   // slot 165 (+0x528)
    virtual void S166(); virtual void S167(); virtual void S168(); virtual void S169();
    VS10(17) VS10(18) VS10(19) VS10(20)
    virtual void S210();
    virtual CBaseHandle GetTargetHandle(); // slot 211 (+0x698)

    uint32_t m_nEntityWords[126]; // +0x008..+0x200
    int32_t m_iHealth;            // +0x200
    int32_t m_iMaxHealth;         // +0x204
    uint8_t m_lifeState;          // +0x208
    uint8_t m_takedamage;         // +0x209
    bool m_bIsNPC;                // +0x20a
    bool m_bIsDACNPC;             // +0x20b
};
static_assert(offsetof(CBaseEntity, m_iHealth) == 0x200, "m_iHealth");
static_assert(offsetof(CBaseEntity, m_lifeState) == 0x208, "m_lifeState");
static_assert(offsetof(CBaseEntity, m_bIsDACNPC) == 0x20b, "m_bIsDACNPC");

struct CDAC_NPC : public CBaseEntity {
    uint32_t m_nNPCWords[0x3f0 / 4]; // +0x210..+0x600
    CBaseHandle m_hSpellTarget;      // +0x600
};
static_assert(offsetof(CDAC_NPC, m_hSpellTarget) == 0x600, "m_hSpellTarget");

inline CDAC_NPC* ToDACNPC(void* pEntity) {
    if (pEntity == nullptr) {
        return nullptr;
    }
    CBaseEntity* pBase = static_cast<CBaseEntity*>(pEntity);
    if (pBase->m_bIsDACNPC) {
        return static_cast<CDAC_NPC*>(pBase);
    }
    return nullptr;
}

class CDAC_Modifier_Rubick_SpellSteal {
public:
    bool IsStolenFromUnit(CBaseHandle hUnit) const;

    uint64_t m_aHeader[0x58 / 8]; // +0x000..+0x058
    uint32_t m_hCaster;           // +0x058
    uint32_t m_hAbility;          // +0x05c
    CBaseHandle m_hParent;        // +0x060
};

// src: guess - compare parent's target handle owner against hUnit (server.dll:0x304aa0, 352 B)
bool CDAC_Modifier_Rubick_SpellSteal::IsStolenFromUnit(CBaseHandle hUnit) const {
    CDAC_NPC* pParent = ToDACNPC(EntityFromHandle(m_hParent));
    if (!EntityFromHandle(pParent->m_hSpellTarget)) {
        return false;
    }
    CBaseEntity* pTarget = static_cast<CBaseEntity*>(EntityFromHandle(ToDACNPC(EntityFromHandle(m_hParent))->m_hSpellTarget));
    return hUnit == pTarget->GetTargetHandle();
}

class CDAC_Modifier_Shadow_Demon_Soul_Catcher {
public:
    void OnDestroy();

    uint64_t m_aHeader[0x58 / 8]; // +0x000..+0x058
    uint32_t m_hCaster;           // +0x058
    uint32_t m_hAbility;          // +0x05c
    CBaseHandle m_hParent;        // +0x060
    uint32_t m_aBody[0x7dc / 4];  // +0x064..+0x840
    int32_t m_nUnused;            // +0x840
    int32_t m_nHealthLost;        // +0x844
};

// src: guess - restore half of lost health to living parent on modifier destroy (server.dll:0x158e50, 403 B)
void CDAC_Modifier_Shadow_Demon_Soul_Catcher::OnDestroy() {
    CDAC_NPC* pParent = ToDACNPC(EntityFromHandle(m_hParent));
    if (pParent->IsAlive()) {
        CDAC_NPC* pHealthParent = ToDACNPC(EntityFromHandle(m_hParent));
        int32_t nRestore = static_cast<int32_t>(m_nHealthLost * 0.5f + pHealthParent->m_iHealth);
        if (nRestore < 1) {
            nRestore = 1;
        }
        CDAC_NPC* pAliveParent = ToDACNPC(EntityFromHandle(m_hParent));
        if (pAliveParent->m_lifeState == 0) {
            pAliveParent->SetHealth(nRestore);
        }
    }
}
