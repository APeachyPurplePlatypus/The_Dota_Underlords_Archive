#pragma once
// src: RTTI (.?AVCSimplePhysicsProp@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CBaseProp 0x7e0 [4 fields], CSimplePhysicsProp 0x7e0 [0 fields], base CBaseAnimating 0x7a0);
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      reads server_entities.h read-only.
// Standalone Source 2 server CSimplePhysicsProp header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

extern "C" {
__declspec(dllimport) const char* V_GetFileExtension(const char* pPath);
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

class ISimplePropPrecacher {
public:
    virtual void Sp0(); virtual void Sp1();
    virtual void AddParticleSystem(const char* pszName); // slot 2 (+0x10)
    virtual void Sp3(); virtual void Sp4();
    virtual bool IsComplete();                           // slot 5 (+0x28)
};

struct CSimplePropPrecacheCtx {
    uint8_t m_Opaque00[0x10];            // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque CEntityPrecacheContext prefix before m_pPrecacher (+0x10)
    ISimplePropPrecacher* m_pPrecacher;  // +0x10
};
static_assert(offsetof(CSimplePropPrecacheCtx, m_pPrecacher) == 0x10, "CSimplePropPrecacheCtx::m_pPrecacher");

struct CSimplePropEntitySystem {
    void* m_pReserved00;                 // +0x00
    ISimplePropPrecacher* m_pPrecacher;  // +0x08
};
static_assert(offsetof(CSimplePropEntitySystem, m_pPrecacher) == 0x08, "CSimplePropEntitySystem::m_pPrecacher");

class CSimplePropPlayer : public CBaseEntity {
public:
    virtual void Pp210(); virtual void Pp211(); // own slots start at 210 (CBaseEntity has 210)
    virtual void Pp212(); virtual void Pp213(); virtual void Pp214(); virtual void Pp215(); virtual void Pp216();
    virtual void Pp217(); virtual void Pp218(); virtual void Pp219(); virtual void Pp220(); virtual void Pp221();
    virtual void Pp222(); virtual void Pp223(); virtual void Pp224(); virtual void Pp225(); virtual void Pp226();
    virtual void Pp227(); virtual void Pp228(); virtual void Pp229(); virtual void Pp230(); virtual void Pp231();
    virtual void Pp232(); virtual void Pp233(); virtual void Pp234(); virtual void Pp235(); virtual void Pp236();
    virtual void Pp237(); virtual void Pp238(); virtual void Pp239(); virtual void Pp240(); virtual void Pp241();
    virtual void Pp242(); virtual void Pp243(); virtual void Pp244(); virtual void Pp245(); virtual void Pp246();
    virtual void Pp247(); virtual void Pp248(); virtual void Pp249(); virtual void Pp250(); virtual void Pp251();
    virtual void Pp252(); virtual void Pp253(); virtual void Pp254(); virtual void Pp255(); virtual void Pp256();
    virtual void Pp257(); virtual void Pp258(); virtual void Pp259(); virtual void Pp260(); virtual void Pp261();
    virtual void Pp262(); virtual void Pp263(); virtual void Pp264(); virtual void Pp265(); virtual void Pp266();
    virtual void Pp267(); virtual void Pp268(); virtual void Pp269(); virtual void Pp270(); virtual void Pp271();
    virtual void Pp272(); virtual void Pp273(); virtual void Pp274(); virtual void Pp275(); virtual void Pp276();
    virtual void Pp277(); virtual void Pp278(); virtual void Pp279(); virtual void Pp280(); virtual void Pp281();
    virtual void Pp282(); virtual void Pp283(); virtual void Pp284(); virtual void Pp285(); virtual void Pp286();
    virtual void Pp287(); virtual void Pp288(); virtual void Pp289(); virtual void Pp290(); virtual void Pp291();
    virtual void Pp292(); virtual void Pp293(); virtual void Pp294(); virtual void Pp295(); virtual void Pp296();
    virtual void Pp297(); virtual void Pp298(); virtual void Pp299(); virtual void Pp300(); virtual void Pp301();
    virtual void Pp302(); virtual void Pp303(); virtual void Pp304(); virtual void Pp305(); virtual void Pp306();
    virtual void Pp307(); virtual void Pp308(); virtual void Pp309(); virtual void Pp310(); virtual void Pp311();
    virtual void Pp312(); virtual void Pp313(); virtual void Pp314(); virtual void Pp315(); virtual void Pp316();
    virtual void Pp317(); virtual void Pp318(); virtual void Pp319(); virtual void Pp320(); virtual void Pp321();
    virtual void Pp322(); virtual void Pp323(); virtual void Pp324(); virtual void Pp325(); virtual void Pp326();
    virtual void Pp327(); virtual void Pp328(); virtual void Pp329(); virtual void Pp330(); virtual void Pp331();
    virtual void Pp332(); virtual void Pp333(); virtual void Pp334(); virtual void Pp335(); virtual void Pp336();
    virtual void Pp337(); virtual void Pp338(); virtual void Pp339(); virtual void Pp340(); virtual void Pp341();
    virtual void Pp342(); virtual void Pp343(); virtual void Pp344(); virtual void Pp345(); virtual void Pp346();
    virtual void Pp347(); virtual void Pp348(); virtual void Pp349(); virtual void Pp350(); virtual void Pp351();
    virtual void Pp352(); virtual void Pp353(); virtual void Pp354(); virtual void Pp355(); virtual void Pp356();
    virtual void Pp357(); virtual void Pp358(); virtual void Pp359(); virtual void Pp360(); virtual void Pp361();
    virtual void Pp362(); virtual void Pp363(); virtual void Pp364(); virtual void Pp365(); virtual void Pp366();
    virtual void Pp367(); virtual void Pp368(); virtual void Pp369(); virtual void Pp370(); virtual void Pp371();
    virtual void Pp372(); virtual void Pp373(); virtual void Pp374(); virtual void Pp375(); virtual void Pp376();
    virtual void Pp377(); virtual void Pp378(); virtual void Pp379(); virtual void Pp380(); virtual void Pp381();
    virtual void Pp382(); virtual void Pp383(); virtual void Pp384(); virtual void Pp385(); virtual void Pp386();
    virtual void Pp387(); virtual void Pp388(); virtual void Pp389(); virtual void Pp390(); virtual void Pp391();
    virtual void Pp392(); virtual void Pp393(); virtual void Pp394(); virtual void Pp395(); virtual void Pp396();
    virtual void Pp397(); virtual void Pp398(); virtual void Pp399(); virtual void Pp400(); virtual void Pp401();
    virtual void Pp402(); virtual void Pp403(); virtual void Pp404(); virtual void Pp405(); virtual void Pp406();
    virtual void Pp407(); virtual void Pp408(); virtual void Pp409(); virtual void Pp410(); virtual void Pp411();
    virtual void Pp412(); virtual void Pp413(); virtual void Pp414(); virtual void Pp415(); virtual void Pp416();
    virtual void Pp417(); virtual void Pp418(); virtual void Pp419(); virtual void Pp420(); virtual void Pp421();
    virtual void Pp422(); virtual void Pp423(); virtual void Pp424(); virtual void Pp425(); virtual void Pp426();
    virtual void Pp427(); virtual void Pp428(); virtual void Pp429(); virtual void Pp430(); virtual void Pp431();
    virtual void Pp432(); virtual void Pp433(); virtual void Pp434(); virtual void Pp435(); virtual void Pp436();
    virtual void Pp437(); virtual void Pp438(); virtual void Pp439(); virtual void Pp440(); virtual void Pp441();
    virtual void Pp442(); virtual void Pp443(); virtual void Pp444(); virtual void Pp445(); virtual void Pp446();
    virtual void Pp447(); virtual void Pp448(); virtual void Pp449(); virtual void Pp450(); virtual void Pp451();
    virtual void Pp452(); virtual void Pp453(); virtual void Pp454(); virtual void Pp455(); virtual void Pp456();
    virtual void Pp457(); virtual void Pp458(); virtual void Pp459(); virtual void Pp460(); virtual void Pp461();
    virtual void Pp462(); virtual void Pp463(); virtual void Pp464(); virtual void Pp465(); virtual void Pp466();
    virtual void Pp467(); virtual void Pp468(); virtual void Pp469(); virtual void Pp470(); virtual void Pp471();
    virtual void Pp472(); virtual void Pp473(); virtual void Pp474(); virtual void Pp475(); virtual void Pp476();
    virtual void Pp477(); virtual void Pp478(); virtual void Pp479(); virtual void Pp480(); virtual void Pp481();
    virtual void Pp482(); virtual void Pp483(); virtual void Pp484(); virtual void Pp485(); virtual void Pp486();
    virtual void Pp487(); virtual void Pp488(); virtual void Pp489(); virtual void Pp490(); virtual void Pp491();
    virtual void Pp492(); virtual void Pp493(); virtual void Pp494(); virtual void Pp495(); virtual void Pp496();
    virtual void Pp497(); virtual void Pp498(); virtual void Pp499(); virtual void Pp500(); virtual void Pp501();
    virtual void Pp502(); virtual void Pp503();
    virtual void PickupObject(CBaseEntity* pObject, bool bLimitMassAndSize, void* pExtra); // slot 504 (+0xfc0)
};

extern CSimplePropEntitySystem* g_pSimplePropEntitySystem; // src: server.dll:0x12538a0

void Server_SimplePropBaseModelPrecache(CBaseModelEntity* pSelf, CSimplePropPrecacheCtx* pCtx, const char* pszFallback, int32_t nFlags); // src: server.dll:0x3abac0
void Server_SimplePropEntityPrecache(CEntityInstance* pSelf, CSimplePropPrecacheCtx* pCtx);                                              // src: server.dll:0xb19690

// ---- CSimplePhysicsProp (schema server.dll.json: sizeof 0x7e0, base CBaseProp [4 fields] : CBaseAnimating 0x7a0) ----
class CSimplePhysicsProp : public CBaseAnimating {
public:
    // slot 253 (+0x7e8) GetParticleEffectName is a CBaseAnimating slot (server_entities.h)

    void Precache(CSimplePropPrecacheCtx* pCtx);                                                // server.dll:0x708a80 (191 B)
    void Use(CBaseEntity* pActivator, CBaseEntity* pCaller, int32_t useType, float flValue);    // server.dll:0x8733a0 (69 B)
    uint32_t GetHierarchyTransmitFlagsImpl();                                                   // server.dll:0x8c0400 (114 B)

    uint32_t m_bModelOverrodeBlockLOS;        // +0x7a0 (CBaseProp)
    int32_t m_iShapeType;                     // +0x7a4 (CBaseProp)
    uint32_t m_bConformToCollisionBounds;     // +0x7a8 (CBaseProp)
    uint8_t m_mPreferredCatchTransform[52];   // +0x7ac..+0x7e0 (CBaseProp)
};
static_assert(offsetof(CSimplePhysicsProp, m_bModelOverrodeBlockLOS) == 0x7a0, "CSimplePhysicsProp::m_bModelOverrodeBlockLOS");
static_assert(offsetof(CSimplePhysicsProp, m_iShapeType) == 0x7a4, "CSimplePhysicsProp::m_iShapeType");
static_assert(offsetof(CSimplePhysicsProp, m_bConformToCollisionBounds) == 0x7a8, "CSimplePhysicsProp::m_bConformToCollisionBounds");
static_assert(offsetof(CSimplePhysicsProp, m_mPreferredCatchTransform) == 0x7ac, "CSimplePhysicsProp::m_mPreferredCatchTransform");
static_assert(sizeof(CSimplePhysicsProp) == 0x7e0, "CSimplePhysicsProp size");
