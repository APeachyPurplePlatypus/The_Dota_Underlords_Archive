#pragma once
// src: RTTI + schema (work/schemas/server.dll.json: sizes and named members). m_vecSpecial: ability key vectors, element type and key names not read yet.
// Eight CDAC_Ability classes, each with its own destructor out of line in server.dll.

#include "dac_item_dtors.h"

// One flying glaive. guess: type and member names. src: CDAC_Ability_Luna_MoonGlaive slot 255 (server.dll:0xfbb40), which keeps
// these in a CUtlVector at +0x540 (the first of m_vecSpecial below): a new one gets m_iAttackIndex, "attack_index" finds it
// again, each hit counts m_nBounces up and appends the 4-byte handle of the target (0xfcb27), and the last bounce removes it.
struct LunaMoonGlaiveAttack_t {
    int32_t m_nAttackIndex;                // +0x00
    int32_t m_nBounces;                    // +0x04
    CUtlVector<CEntityHandle> m_vecHitUnits; // +0x08
};
static_assert(sizeof(LunaMoonGlaiveAttack_t) == 0x20, "LunaMoonGlaiveAttack_t size");

class CDAC_Ability_Luna_MoonGlaive : public CDAC_Ability {
public:
    CDAC_Ability_Luna_MoonGlaive();
    virtual ~CDAC_Ability_Luna_MoonGlaive() override; // src: server.dll:0xfb930
    int32_t m_iAttackIndex; // +0x538 (schema)
    CUtlVectorRaw m_vecSpecial[4]; // +0x540
};
static_assert(offsetof(CDAC_Ability_Luna_MoonGlaive, m_iAttackIndex) == 0x538, "CDAC_Ability_Luna_MoonGlaive::m_iAttackIndex");
static_assert(sizeof(CDAC_Ability_Luna_MoonGlaive) == 0x5a0, "CDAC_Ability_Luna_MoonGlaive size");

class CDAC_Ability_DragonKnight_BreatheFire : public CDAC_Ability {
public:
    CDAC_Ability_DragonKnight_BreatheFire();
    virtual ~CDAC_Ability_DragonKnight_BreatheFire() override; // src: server.dll:0x180000
    CUtlVectorRaw m_vecSpecial[7]; // +0x538
    Vector m_vStartPos; // +0x5e0 (schema)
};
static_assert(offsetof(CDAC_Ability_DragonKnight_BreatheFire, m_vStartPos) == 0x5e0, "CDAC_Ability_DragonKnight_BreatheFire::m_vStartPos");
static_assert(sizeof(CDAC_Ability_DragonKnight_BreatheFire) == 0x5f0, "CDAC_Ability_DragonKnight_BreatheFire size");

class CDAC_Ability_Morphling_Waveform : public CDAC_Ability {
public:
    CDAC_Ability_Morphling_Waveform();
    virtual ~CDAC_Ability_Morphling_Waveform() override; // src: server.dll:0x1811e0
    int32_t m_nProjectileID; // +0x538 (schema)
    Vector m_vProjectileLocation; // +0x53c (schema)
    CEntityHandle m_hHitHero; // +0x548 (schema)
    CUtlVectorRaw m_vecSpecial[4]; // +0x550
};
static_assert(offsetof(CDAC_Ability_Morphling_Waveform, m_nProjectileID) == 0x538, "CDAC_Ability_Morphling_Waveform::m_nProjectileID");
static_assert(offsetof(CDAC_Ability_Morphling_Waveform, m_vProjectileLocation) == 0x53c, "CDAC_Ability_Morphling_Waveform::m_vProjectileLocation");
static_assert(offsetof(CDAC_Ability_Morphling_Waveform, m_hHitHero) == 0x548, "CDAC_Ability_Morphling_Waveform::m_hHitHero");
static_assert(sizeof(CDAC_Ability_Morphling_Waveform) == 0x5b0, "CDAC_Ability_Morphling_Waveform size");

class CDAC_MangoTree_MangoThrow : public CDAC_Ability {
public:
    CDAC_MangoTree_MangoThrow();
    virtual ~CDAC_MangoTree_MangoThrow() override; // src: server.dll:0x180500
    bool OnProjectileHit(const DACProjectileHitInfo_t& info) override; // src: server.dll:0x2769a0
    CUtlVector<int32_t> m_vecManaReplenish;   // +0x538
    CUtlVector<int32_t> m_vecHealthReplenish; // +0x550
    CUtlVectorRaw m_vecSpecial2;              // +0x568
    float min_travel_time; // +0x580 (schema)
    float max_travel_time; // +0x584 (schema)
};
static_assert(offsetof(CDAC_MangoTree_MangoThrow, min_travel_time) == 0x580, "CDAC_MangoTree_MangoThrow::min_travel_time");
static_assert(offsetof(CDAC_MangoTree_MangoThrow, max_travel_time) == 0x584, "CDAC_MangoTree_MangoThrow::max_travel_time");
static_assert(sizeof(CDAC_MangoTree_MangoThrow) == 0x588, "CDAC_MangoTree_MangoThrow size");

class CDAC_Ability_Spectre_3star : public CDAC_Ability {
public:
    CDAC_Ability_Spectre_3star();
    virtual ~CDAC_Ability_Spectre_3star() override; // src: server.dll:0x1819d0
    CUtlVectorRaw m_vecSpecial[6]; // +0x538
    Vector m_vStartPos; // +0x5c8 (schema)
};
static_assert(offsetof(CDAC_Ability_Spectre_3star, m_vStartPos) == 0x5c8, "CDAC_Ability_Spectre_3star::m_vStartPos");
static_assert(sizeof(CDAC_Ability_Spectre_3star) == 0x5d8, "CDAC_Ability_Spectre_3star size");

class CDAC_Ability_Wisp_Tether : public CDAC_Ability {
public:
    CDAC_Ability_Wisp_Tether();
    virtual ~CDAC_Ability_Wisp_Tether() override; // src: server.dll:0x183860
    CEntityHandle m_hTarget; // +0x538 (schema)
    CUtlVectorRaw m_vecSpecial[5]; // +0x540
};
static_assert(offsetof(CDAC_Ability_Wisp_Tether, m_hTarget) == 0x538, "CDAC_Ability_Wisp_Tether::m_hTarget");
static_assert(sizeof(CDAC_Ability_Wisp_Tether) == 0x5b8, "CDAC_Ability_Wisp_Tether size");

class CDAC_Ability_Storm_Spirit_Ball_Lightning : public CDAC_Ability {
public:
    CDAC_Ability_Storm_Spirit_Ball_Lightning();
    virtual ~CDAC_Ability_Storm_Spirit_Ball_Lightning() override; // src: server.dll:0x18a3c0
    int32_t m_nProjectileID; // +0x538 (schema)
    Vector m_vProjectileLocation; // +0x53c (schema)
    CEntityHandle m_hHitHero; // +0x548 (schema)
    uint64_t m_unk550; // +0x550
    CUtlVectorRaw m_vecSpecial[5]; // +0x558
};
static_assert(offsetof(CDAC_Ability_Storm_Spirit_Ball_Lightning, m_nProjectileID) == 0x538, "CDAC_Ability_Storm_Spirit_Ball_Lightning::m_nProjectileID");
static_assert(offsetof(CDAC_Ability_Storm_Spirit_Ball_Lightning, m_vProjectileLocation) == 0x53c, "CDAC_Ability_Storm_Spirit_Ball_Lightning::m_vProjectileLocation");
static_assert(offsetof(CDAC_Ability_Storm_Spirit_Ball_Lightning, m_hHitHero) == 0x548, "CDAC_Ability_Storm_Spirit_Ball_Lightning::m_hHitHero");
static_assert(offsetof(CDAC_Ability_Storm_Spirit_Ball_Lightning, m_unk550) == 0x550, "CDAC_Ability_Storm_Spirit_Ball_Lightning::m_unk550");
static_assert(sizeof(CDAC_Ability_Storm_Spirit_Ball_Lightning) == 0x5d0, "CDAC_Ability_Storm_Spirit_Ball_Lightning size");

class CDAC_Ability_Windrunner_Shackleshot : public CDAC_Ability {
public:
    CDAC_Ability_Windrunner_Shackleshot();
    virtual ~CDAC_Ability_Windrunner_Shackleshot() override; // src: server.dll:0x17f520
    CUtlVectorRaw m_vecSpecial[5]; // +0x538
    Vector m_vArrowStartPos; // +0x5b0 (schema)
    CEntityHandle m_hTarget; // +0x5bc (schema)
};
static_assert(offsetof(CDAC_Ability_Windrunner_Shackleshot, m_vArrowStartPos) == 0x5b0, "CDAC_Ability_Windrunner_Shackleshot::m_vArrowStartPos");
static_assert(offsetof(CDAC_Ability_Windrunner_Shackleshot, m_hTarget) == 0x5bc, "CDAC_Ability_Windrunner_Shackleshot::m_hTarget");
static_assert(sizeof(CDAC_Ability_Windrunner_Shackleshot) == 0x5c0, "CDAC_Ability_Windrunner_Shackleshot size");
