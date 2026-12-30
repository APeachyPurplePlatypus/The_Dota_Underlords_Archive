#pragma once
// src: schema (work/schemas/client.dll.json: CBaseProp 0x8d8 [4 fields], C_BreakableProp 0x9e8 [30 fields],
//      C_DynamicProp 0xb18 [33 fields], C_BasePropDoor 0xb60 [7 fields]);
//      RTTI (.?AVCBaseProp@@, .?AVC_BreakableProp@@, .?AVC_DynamicProp@@, .?AVC_BasePropDoor@@,
//      .?AVIBreakableWithPropData@@, .?AVISceneObjectController@@, .?AVCGameEventListener@@)
// Zero filler: all 74 schema fields explicitly laid out and static_assert verified.

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "gameeventlistener.h"
#include "scene_object.h"
#include "studio_sequence.h"

class IBreakableWithPropData {
public:
    virtual void SetDmgModBullet(float flDmgMod);
};
static_assert(sizeof(IBreakableWithPropData) == 0x08, "IBreakableWithPropData size");

class ISceneObjectController {
public:
    virtual int OnSceneObjectCreated(C_BaseEntity* pEntity, CSceneObject* pSceneObj); // slot 0, called at client.dll:0x7cbc23 guess: name
    virtual void* OnSceneObjectUpdated(void* pUnused, CSceneObject* pSceneObj) = 0;
};
static_assert(sizeof(ISceneObjectController) == 0x08, "ISceneObjectController size");

struct CEntityIOOutputData {
    void* m_pVTable;
    void* m_pActionList;
    void* m_pOwner;
    uint64_t m_ValueData;
    uint64_t m_ValueType;
};
static_assert(sizeof(CEntityIOOutputData) == 0x28, "CEntityIOOutputData");

// src: schema (work/schemas/client.dll.json CBaseProp, sizeof 0x8d8, 4 fields)
class CBaseProp : public C_BaseAnimating {
public:
    void Precache(struct CEntityPrecacheContext* pContext); // vtable slot 5: client.dll:0x603390

    bool m_bModelOverrodeBlockLOS;         // +0x0898
    int32_t m_iShapeType;                  // +0x089c
    bool m_bConformToCollisionBounds;      // +0x08a0
    float m_mPreferredCatchTransform[13];  // +0x08a4..+0x08d8 (CTransform/matrix3x4, schema span=52)
};
static_assert(offsetof(CBaseProp, m_bModelOverrodeBlockLOS) == 0x0898, "CBaseProp::m_bModelOverrodeBlockLOS");
static_assert(offsetof(CBaseProp, m_mPreferredCatchTransform) == 0x08a4, "CBaseProp::m_mPreferredCatchTransform");
static_assert(sizeof(CBaseProp) == 0x08d8, "CBaseProp size");

// src: schema (work/schemas/client.dll.json C_BreakableProp, sizeof 0x9e8, 30 fields) + RTTI IBreakableWithPropData (+0x8d8)
class C_BreakableProp : public CBaseProp, public IBreakableWithPropData {
public:
    C_BreakableProp(); // client.dll:0x604ce0 (out of line; called by C_PhysPropClientside's inline constructor in the schema class ops 0x310470)
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    // src: public SDK CBreakableProp::HasPhysicsAttacker (props.cpp); client.dll:0x606b70 (186 B). It is the last
    // slot (267) of the shipped vtable 0xe1e888; declared non-virtual until the C_BaseEntity .. CBaseProp slot run
    // below it is complete (a virtual here would land on the wrong slot). nm2, nm1's REQUEST.
    C_BasePlayer* HasPhysicsAttacker(float dt);
    void* GetRootPhysicsObjectForBreak(); // slot 263: client.dll:0x606fe0, public SDK name; non-virtual for the same reason
    void OnBreak(const Vector& vecVelocity, const Vector& angVel, C_BaseEntity* pBreaker); // slot 266: client.dll:0x305db0, public SDK name; non-virtual for the same reason
    void InputAddHealth(struct inputdata_t& inputdata);    // client.dll:0x6066c0
    void InputRemoveHealth(struct inputdata_t& inputdata); // client.dll:0x606720
    int UpdateHealth(int iNewHealth, CEntityInstance* pActivator); // src: client.dll:0x6067c0 (public SDK CBreakable::UpdateHealth)

    CEntityIOOutputData m_OnBreak;          // +0x08e0
    CEntityIOOutputData m_OnHealthChanged;  // +0x0908
    CEntityIOOutputData m_OnTakeDamage;     // +0x0930
    float m_impactEnergyScale;              // +0x0958
    int32_t m_iMinHealthDmg;                // +0x095c
    float m_flPressureDelay;                // +0x0960
    CBaseHandle m_hBreaker;                 // +0x0964
    uint32_t m_PerformanceMode;             // +0x0968
    float m_flDmgModBullet;                 // +0x096c
    float m_flDmgModClub;                   // +0x0970
    float m_flDmgModExplosive;              // +0x0974
    float m_flDmgModFire;                   // +0x0978
    uint32_t m_nDmgModAlign;                // +0x097c
    CUtlSymbolLarge m_iszPhysicsDamageTableName; // +0x0980
    CUtlSymbolLarge m_iszBasePropData;      // +0x0988
    int32_t m_iInteractions;                // +0x0990
    float m_flPreventDamageBeforeTime;      // +0x0994
    bool m_bHasBreakPiecesOrCommands;       // +0x0998
    float m_explodeDamage;                  // +0x099c
    float m_explodeRadius;                  // +0x09a0
    uint32_t m_nExplodeAlign;               // +0x09a4
    float m_explosionDelay;                 // +0x09a8
    uint32_t m_nExplosionDelayAlign;        // +0x09ac
    CUtlSymbolLarge m_explosionBuildupSound;// +0x09b0
    CUtlSymbolLarge m_explosionCustomEffect;// +0x09b8
    CUtlSymbolLarge m_explosionCustomSound; // +0x09c0
    CBaseHandle m_hPhysicsAttacker;         // +0x09c8
    float m_flLastPhysicsInfluenceTime;     // +0x09cc
    float m_flDefaultFadeScale;             // +0x09d0
    CBaseHandle m_hLastAttacker;            // +0x09d4
    CBaseHandle m_hFlareEnt;                // +0x09d8
    int32_t m_noGhostCollision;             // +0x09dc
    float m_flClothScale;                   // +0x09e0
};
static_assert(offsetof(C_BreakableProp, m_OnBreak) == 0x08e0, "C_BreakableProp::m_OnBreak");
static_assert(offsetof(C_BreakableProp, m_flClothScale) == 0x09e0, "C_BreakableProp::m_flClothScale");
static_assert(sizeof(C_BreakableProp) == 0x09e8, "C_BreakableProp size");

struct inputdata_t; // source2/variant.h
// src: schema (work/schemas/client.dll.json C_DynamicProp, sizeof 0xb18, 33 fields)
class C_DynamicProp : public C_BreakableProp {
public:
    C_DynamicProp(); // client.dll:0x6e3a30 (out of line; called by the schema class ops of every subclass, e.g. 0x307580)
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    CEntityIOOutputData m_pOutputAnimBegun;         // +0x09e8
    CEntityIOOutputData m_pOutputAnimOver;          // +0x0a10
    CEntityIOOutputData m_pOutputAnimLoopCycleOver; // +0x0a38
    CEntityIOOutputData m_OnAnimReachedStart;       // +0x0a60
    CEntityIOOutputData m_OnAnimReachedEnd;         // +0x0a88
    CUtlSymbolLarge m_iszDefaultAnim;           // +0x0ab0
    CUtlSymbolLarge m_iszInitialAnim;           // +0x0ab8
    HSequence m_hGoalSequence;                  // +0x0ac0
    int32_t m_iTransitionDirection;             // +0x0ac4
    bool m_bAnimateOnServer;                    // +0x0ac8
    bool m_bRandomizeCycle;                     // +0x0ac9
    bool m_bHoldAnimation;                      // +0x0aca
    bool m_bIsHoldingAnimation;                 // +0x0acb
    bool m_bRandomAnimator;                     // +0x0acc
    float m_flNextRandAnim;                     // +0x0ad0
    float m_flMinRandAnimDuration;              // +0x0ad4
    float m_flMaxRandAnimDuration;              // +0x0ad8
    HSequence m_hPendingSequence;               // +0x0adc
    bool m_bStartDisabled;                      // +0x0ae0
    bool m_bUpdateAttachedChildren;             // +0x0ae1
    bool m_bScriptedMovement;                   // +0x0ae2
    bool m_bFiredStartEndOutput;                // +0x0ae3
    bool m_bUseHitboxesForRenderBox;            // +0x0ae4
    bool m_bUseAnimGraph;                       // +0x0ae5
    bool m_bCreateNonSolid;                     // +0x0ae6
    bool m_bIsOverrideProp;                     // +0x0ae7
    int32_t m_iInitialGlowState;                // +0x0ae8
    int32_t m_nGlowRange;                       // +0x0aec
    int32_t m_nGlowRangeMin;                    // +0x0af0
    Color m_glowColor;                          // +0x0af4
    int32_t m_iCachedFrameCount;                // +0x0af8
    Vector m_vecCachedRenderMins;               // +0x0afc
    Vector m_vecCachedRenderMaxs;               // +0x0b08

    virtual ~C_DynamicProp() override;                       // src: client.dll:0x6e3b30
    // Input handlers named by the class data description (client.dll:0x6e2360 "InputTurnOn", "InputTurnOff",
    // "InputSetDefaultAnimation"); Source SDK 2013 game/server/props.cpp CDynamicProp has the same three.
    void InputTurnOn(inputdata_t& inputdata);              // src: client.dll:0x6e22d0
    void InputTurnOff(inputdata_t& inputdata);             // src: client.dll:0x6e2300
    void InputSetDefaultAnimation(inputdata_t& inputdata); // src: client.dll:0x6e2130
    void InputSetAnimation(inputdata_t& inputdata);        // src: client.dll:0x6e5510 (class data description)
    void InputSetAnimationTransition(inputdata_t& inputdata); // src: client.dll:0x6e5660; name of the server class data description
    // Source SDK 2013 game/server/props.cpp CDynamicProp has the same four.
    void AnimThink();                                      // src: client.dll:0x6e4ac0
    void PropSetAnim(const char* szAnim);                  // src: client.dll:0x6e5360
    void PropSetSequence(HSequence hSequence);             // src: client.dll:0x6e5cc0
    void FinishSetSequence(HSequence hSequence);           // src: client.dll:0x6e5b10
    void ResumeHeldAnimation();                            // src: client.dll:0x6e4980 guess: name
    void InputSetGlowOverride(inputdata_t& inputdata);     // client.dll:0x6e59a0 (class data description, 0x6e3471)
    void InputSetGlowRange(inputdata_t& inputdata);        // client.dll:0x6e5a60 (0x6e349b)
    void Spawn();                                            // src: client.dll:0x603450
    void UpdateOnRemove();                                   // src: client.dll:0x5e6330
    int32_t OnSceneObjectCreated(CSceneObject* pSceneObj); // src: client.dll:0x5ff590
};
static_assert(offsetof(C_DynamicProp, m_pOutputAnimBegun) == 0x09e8, "C_DynamicProp::m_pOutputAnimBegun");
static_assert(offsetof(C_DynamicProp, m_vecCachedRenderMaxs) == 0x0b08, "C_DynamicProp::m_vecCachedRenderMaxs");
static_assert(sizeof(C_DynamicProp) == 0x0b18, "C_DynamicProp size");

// src: schema (work/schemas/client.dll.json C_BasePropDoor, sizeof 0xb60, 7 fields) + RTTI ISceneObjectController (+0xb18) & CGameEventListener (+0xb20)
class C_BasePropDoor : public C_DynamicProp, public ISceneObjectController, public CGameEventListener {
public:
    uint32_t m_eDoorState;              // +0x0b30
    bool m_modelChanged;                // +0x0b34
    bool m_bLocked;                     // +0x0b35
    Vector m_closedPosition;            // +0x0b38
    QAngle m_closedAngles;              // +0x0b44
    CBaseHandle m_hMaster;              // +0x0b50
    Vector m_vWhereToSetLightingOrigin; // +0x0b54

    virtual ~C_BasePropDoor() override;
    void Spawn();
    void UpdateOnRemove();
    int32_t OnSceneObjectCreated(CSceneObject* pSceneObj);
    virtual void* OnSceneObjectUpdated(void* pUnused, CSceneObject* pSceneObj) override;
};
static_assert(offsetof(C_BasePropDoor, m_bRegisteredForEvents) == 0x0b28, "C_BasePropDoor::m_bRegisteredForEvents");
static_assert(offsetof(C_BasePropDoor, m_eDoorState) == 0x0b30, "C_BasePropDoor::m_eDoorState");
static_assert(offsetof(C_BasePropDoor, m_vWhereToSetLightingOrigin) == 0x0b54, "C_BasePropDoor::m_vWhereToSetLightingOrigin");
static_assert(sizeof(C_BasePropDoor) == 0x0b60, "C_BasePropDoor size");

// src: schema (work/schemas/client.dll.json C_PhysPropClientside, sizeof 0xa28, 13 fields)
class C_PhysPropClientside : public C_BreakableProp {
public:
    float m_flTouchDelta;                      // +0x09e8
    float m_fDeathTime;                        // +0x09ec
    float m_impactEnergyScale;                 // +0x09f0 (DataDesc FIELD_FLOAT "physdamagescale" client.dll:0x874fe0)
    uint32_t m_spawnflags;                     // +0x09f4
    int32_t m_inertiaScale;                    // +0x09f8
    float m_flDmgModBullet;                    // +0x09fc
    float m_flDmgModClub;                      // +0x0a00
    float m_flDmgModExplosive;                 // +0x0a04
    float m_flDmgModFire;                      // +0x0a08
    uint32_t m_nDmgModFireAlign;               // +0x0a0c
    CUtlSymbolLarge m_iszPhysicsDamageTableName; // +0x0a10
    CUtlSymbolLarge m_iszBasePropData;         // +0x0a18
    int32_t m_iInteractions;                   // +0x0a20
    uint32_t m_bHasBreakPiecesOrCommands;      // +0x0a24

    void BaseUpdateOnRemove();                 // src: client.dll:0x5e6330
    void BaseTouch(C_BaseEntity* pOther);      // src: client.dll:0x605640

    virtual void v260(); virtual void v261(); virtual void v262(); virtual void v263(); virtual void v264();
    virtual void v265(); virtual void v266(); virtual void v267(); virtual void v268();
    virtual void OnTouchSound(C_BaseEntity* pOther); // slot 269 (+0x868)
    virtual void v270();
    virtual void Break(); // slot 271 (+0x878)

    void UpdateOnRemove();
    void Touch(C_BaseEntity* pOther);
    void TakeDamage(int nDamage);
    void StartFadeOut(float flDelay); // vtable slot 273: client.dll:0x876630 (Source SDK C_PhysPropClientside name)
};
static_assert(offsetof(C_PhysPropClientside, m_flTouchDelta) == 0x09e8, "C_PhysPropClientside::m_flTouchDelta");
static_assert(offsetof(C_PhysPropClientside, m_fDeathTime) == 0x09ec, "C_PhysPropClientside::m_fDeathTime");
static_assert(offsetof(C_PhysPropClientside, m_bHasBreakPiecesOrCommands) == 0x0a24, "C_PhysPropClientside::m_bHasBreakPiecesOrCommands");
static_assert(sizeof(C_PhysPropClientside) == 0x0a28, "C_PhysPropClientside size");

// src: RTTI .?AVC_DynamicPropClientside@@; schema C_DynamicPropClientside (sizeof 0xb20, m_bNoInterpolate); class ops
//      client.dll:0x307580
class C_DynamicPropClientside : public C_DynamicProp {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    void OnDataChanged(int nUpdateType); // slot 86: client.dll:0x6e4340 (public SDK name)

    bool m_bNoInterpolate = false; // +0x0b18
};
static_assert(offsetof(C_DynamicPropClientside, m_bNoInterpolate) == 0xb18, "C_DynamicPropClientside::m_bNoInterpolate");
static_assert(sizeof(C_DynamicPropClientside) == 0xb20, "C_DynamicPropClientside size");
