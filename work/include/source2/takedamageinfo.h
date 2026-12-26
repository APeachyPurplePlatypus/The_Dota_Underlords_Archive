#pragma once
// src: schema server.dll.json CTakeDamageInfo (sizeof 0x98) and its DataDesc (server.dll:0x96a2f0); public Source SDK
//      game/shared/takedamageinfo.h names.
#include <stddef.h>
#include <stdint.h>

#include "mathlib/vector.h"
#include "tier1_containers.h"
#include "vscript/hscript.h"

class CSchemaClassBinding;
struct ScriptClassDesc_t;

// src: public Source SDK shareddefs.h (bits passed at server.dll:0x7f9878, 0x8977ff, 0x8eabee)
#define DMG_GENERIC 0
#define DMG_CRUSH (1 << 0)
#define DMG_BULLET (1 << 1)
#define DMG_SLASH (1 << 2)
#define DMG_BURN (1 << 3)
#define DMG_VEHICLE (1 << 4)
#define DMG_FALL (1 << 5)
#define DMG_BLAST (1 << 6)
#define DMG_CLUB (1 << 7)
#define DMG_PREVENT_PHYSICS_FORCE (1 << 11)
#define DMG_NEVERGIB (1 << 12)
#define DMG_ALWAYSGIB (1 << 13)
#define DMG_DROWN (1 << 14)
#define DMG_PHYSGUN (1 << 23)
#define DMG_PLASMA (1 << 24)
#define DMG_BUCKSHOT (1 << 29)
#define DMG_REMOVENORAGDOLL (1 << 22) // CRagdollProp::OnTakeDamage, server.dll:0x8c202e

#define BASEDAMAGE_NOT_SPECIFIED 3.402823466e+38F // public SDK name, FLT_MAX

// The constructors, copies and the destructor are inline; their bodies are in takedamageinfo_ctor_inlines.h, that of Init for the
// functions that expand it in takedamageinfo_inlines.h. src: RTTI .?AVCTakeDamageInfo@@ (a class; vtable server.dll:0xf92d68, two slots)
class CTakeDamageInfo {
public:
    CTakeDamageInfo();
    CTakeDamageInfo(CBaseEntity* pInflictor, CBaseEntity* pAttacker, float flDamage, int bitsDamageType, int iKillType = 0);
    CTakeDamageInfo(CBaseEntity* pInflictor, CBaseEntity* pAttacker, const Vector& damageForce, const Vector& damagePosition, float flDamage,
                    int bitsDamageType, int iKillType = 0, Vector* reportedPosition = nullptr);
    CTakeDamageInfo(CBaseEntity* pInflictor, CBaseEntity* pAttacker, CBaseEntity* pWeapon, const Vector& damageForce, const Vector& damagePosition,
                    float flDamage, int bitsDamageType, int iKillType = 0, Vector* reportedPosition = nullptr);
    CTakeDamageInfo(const CTakeDamageInfo& other);
    CTakeDamageInfo& operator=(const CTakeDamageInfo& other); // server.dll:0x2b7a04..0x2b7a66
    ~CTakeDamageInfo(); // not virtual: the class ops delete the object without a call through the vtable (server.dll:0x3e15a9)
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0: server.dll:0x98e460, called by op 6 of the class ops (0x3e171c)
    virtual ScriptClassDesc_t* GetScriptDesc();           // slot 1: server.dll:0x3e1750 -> 0x3e1760

    // server.dll:0x96ae30
    void Set(CBaseEntity* pInflictor, CBaseEntity* pAttacker, float flDamage, int bitsDamageType, int iKillType);

    // VScript accessors (script instance of the handle's entity, null when the handle is stale); the class
    // description builders server.dll:0x3e1760 / client.dll:0x29efc0 store FIELD_HSCRIPT for the return type
    HSCRIPT Script_GetAttacker() const;  // server.dll:0x3e5100 (119 B)
    HSCRIPT Script_GetInflictor() const; // server.dll:0x3e5180 (119 B)
    // src: the other script binding names of those builders (#func strings; parameter names from the bound name
    //      lists; guess: constness of the getters, as in the public SDK takedamageinfo.h)
    void Script_SetAttacker(HSCRIPT hAttacker); // server.dll:0x3e5060 / client.dll:0x29ea00
    float GetDamage() const; // server.dll:0x20f4a0 / client.dll:0x259aa0
    void SetDamage(float flDamage); // server.dll:0x2ddf70 / client.dll:0x29eae0
    float GetMaxDamage() const; // server.dll:0x3e5050 / client.dll:0x29eaf0
    void SetMaxDamage(float flMaxDamage); // server.dll:0x3e5040 / client.dll:0x29eb00
    void ScaleDamage(float flScaleAmount); // server.dll:0x3e5030 / client.dll:0x29eb10
    void AddDamage(float flAddAmount); // server.dll:0x3e5020 / client.dll:0x29eb20
    float GetBaseDamage() const; // server.dll:0x3e5000 / client.dll:0x29eb30
    bool BaseDamageIsValid() const; // server.dll:0x3e4fe0 / client.dll:0x29eb50
    const Vector& GetDamageForce() const; // server.dll:0xc7dd0 / client.dll:0xbda20
    void SetDamageForce(const Vector& damageForce); // server.dll:0x3e4fc0 / client.dll:0x29eb70
    const Vector& GetDamagePosition() const; // server.dll:0x3e4fb0 / client.dll:0x29eb90
    void SetDamagePosition(const Vector& damagePosition); // server.dll:0x3e4f90 / client.dll:0x29eba0
    const Vector& GetReportedPosition() const; // server.dll:0x3e4f80 / client.dll:0x204d20
    void SetReportedPosition(const Vector& reportedPosition); // server.dll:0x3e4f60 / client.dll:0x29ebc0
    int GetDamageType() const; // server.dll:0x20db70 / client.dll:0x29ebe0
    bool HasDamageType(int bitsToTest) const; // server.dll:0x3e4f50 / client.dll:0x29ebf0
    void SetDamageType(int bitsDamageType); // server.dll:0x3c6f60 / client.dll:0x259ab0
    void AddDamageType(int bitsDamageType); // server.dll:0x3e4f40 / client.dll:0x29ec00
    int GetDamageCustom() const; // server.dll:0x2ddf90 / client.dll:0x29ec10
    void SetDamageCustom(int iDamageCustom); // server.dll:0x2ddf60 / client.dll:0x29ec20
    int GetAmmoType() const; // server.dll:0x3e4f30 / client.dll:0x29ec30
    void SetAmmoType(int iAmmoType); // server.dll:0x3c6e10 / client.dll:0x259ac0
    float GetRadius() const; // server.dll:0x3e4f20 / client.dll:0x29ec40
    void SetRadius(float fRadius); // server.dll:0x3e4f10 / client.dll:0x29ec50
    void SetOriginalDamage(float flOriginalDamage); // server.dll:0x2ddf80 / client.dll:0x29eab0
    float GetOriginalDamage() const; // server.dll:0x2ddfb0 / client.dll:0x29eaa0
    void SetDamageTaken(int nDamageTaken); // server.dll:0x2ddfa0 / client.dll:0x29ead0
    float GetDamageTaken() const; // server.dll:0x20db60 / client.dll:0x29eac0
    void SetStabilityDamage(float flStabilityDamage); // server.dll:0x3e4f00 / client.dll:0x29e8a0
    float GetStabilityDamage() const; // server.dll:0x3e4ef0 / client.dll:0x29e8b0
    void SetAllowFriendlyFire(bool bAllow); // server.dll:0x3e4ee0 / client.dll:0x29e8c0
    bool AllowFriendlyFire() const; // server.dll:0x3e4ed0 / client.dll:0x29e8d0
    void SetCanBeBlocked(bool bBlock); // server.dll:0x3e4ec0 / client.dll:0x29e8e0
    bool CanBeBlocked() const; // server.dll:0x3e4eb0 / client.dll:0x29e8f0

    void Init(CBaseEntity* pInflictor, CBaseEntity* pAttacker, CBaseEntity* pWeapon, const Vector& damageForce, const Vector& damagePosition,
              const Vector& reportedPosition, float flDamage, int bitsDamageType, int iCustomDamage); // server.dll:0x96ac70

    Vector m_vecDamageForce;        // +0x08
    Vector m_vecDamagePosition;     // +0x14
    Vector m_vecReportedPosition;   // +0x20
    Vector m_vecDamageDirection;    // +0x2c
    CHandle<CBaseEntity> m_hInflictor; // +0x38
    CHandle<CBaseEntity> m_hAttacker;  // +0x3c
    CHandle<CBaseEntity> m_hWeapon;    // +0x40
    float m_flDamage;               // +0x44
    float m_flMaxDamage;            // +0x48
    float m_flBaseDamage;           // +0x4c
    int m_bitsDamageType;           // +0x50
    int m_iDamageCustom;            // +0x54
    int m_iAmmoType;                // +0x58
    float m_flRadius;               // +0x5c
    void* m_pUnknown60;             // +0x60 guess: eight bytes that Set clears at once; not in the schema
    float m_flOriginalDamage;       // +0x68
    int m_nDamageTaken;             // +0x6c
    int16_t m_iRecord;              // +0x70
    float m_flStabilityDamage;      // +0x74
    int m_bitsDotaDamageType;       // +0x78
    int m_nDotaDamageCategory;      // +0x7c
    float m_flCombatLogCreditFactor; // +0x80
    int m_nDACGlobalMeterEntity;    // +0x84
    bool m_bAllowFriendlyFire;      // +0x88
    bool m_bCanBeBlocked;           // +0x89
    bool m_bCanHeadshot;            // +0x8a
    void* m_hScriptInstance;        // +0x90
};
static_assert(offsetof(CTakeDamageInfo, m_flOriginalDamage) == 0x68, "CTakeDamageInfo::m_flOriginalDamage");
static_assert(offsetof(CTakeDamageInfo, m_flCombatLogCreditFactor) == 0x80, "CTakeDamageInfo::m_flCombatLogCreditFactor");
static_assert(sizeof(CTakeDamageInfo) == 0x98, "CTakeDamageInfo size");
