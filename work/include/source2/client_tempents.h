#pragma once
// src: RTTI .?AVCTempEnts@@ (vtable client.dll:0xea55a8), .?AVC_LocalTempEntity@@; public Source SDK game/client/c_te_legacytempents.h
// The unnamed slots are named by their number only.

#include "client_entity_model.h"
#include "tier1/utllinkedlist.h"

// schema C_LocalTempEntity (work/schemas/client.dll.json, 0x958 bytes)
class C_LocalTempEntity : public C_BaseAnimating {
public:
    void Prepare(const HModel& hModel, float flTime); // src: client.dll:0x8c24d0, public SDK name

    uint8_t m_OpaqueBaseTail[0x18];   // +0x898 // RULE-EXCEPTION: filler-member, not in the schema
    int32_t flags;                    // +0x8b0
    float die;                        // +0x8b4
    float m_flFrameMax;               // +0x8b8
    float x;                          // +0x8bc
    float y;                          // +0x8c0
    float fadeSpeed;                  // +0x8c4
    float bounceFactor;               // +0x8c8
    int32_t hitSound;                 // +0x8cc
    int32_t priority;                 // +0x8d0
    Vector tentOffset;                // +0x8d4
    QAngle m_vecTempEntAngVelocity;   // +0x8e0
    int32_t tempent_renderamt;        // +0x8ec
    Vector m_vecNormal;               // +0x8f0
    float m_flSpriteScale;            // +0x8fc
    int32_t m_nFlickerFrame;          // +0x900
    float m_flFrameRate;              // +0x904
    float m_flFrame;                  // +0x908
    const char* m_pszImpactEffect;    // +0x910
    const char* m_pszParticleEffect;  // +0x918
    bool m_bParticleCollision;        // +0x920
    int32_t m_iLastCollisionFrame;    // +0x924
    Vector m_vLastCollisionOrigin;    // +0x928
    Vector m_vecTempEntVelocity;      // +0x934
    Vector m_vecPrevAbsOrigin;        // +0x940
    Vector m_vecTempEntAcceleration;  // +0x94c
};
static_assert(offsetof(C_LocalTempEntity, flags) == 0x8b0, "C_LocalTempEntity::flags");
static_assert(offsetof(C_LocalTempEntity, m_nFlickerFrame) == 0x900, "C_LocalTempEntity::m_nFlickerFrame");
static_assert(sizeof(C_LocalTempEntity) == 0x958, "C_LocalTempEntity size");

class CTempEnts {
public:
    virtual ~CTempEnts();           // slot 0
    virtual void TempEntsSlot1();
    virtual void TempEntsSlot2();
    virtual void TempEntsSlot3();
    virtual void TempEntsSlot4();
    virtual void Update();          // slot 5 (+0x28) client.dll:0x8c54b0

    int AddVisibleTempEntity(C_LocalTempEntity* pEntity); // client.dll:0x8c5380 (called by Update for each entity of the list)

    CUtlLinkedList<C_LocalTempEntity*, unsigned short> m_TempEnts; // +0x08
};
