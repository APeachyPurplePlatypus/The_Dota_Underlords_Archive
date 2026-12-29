#pragma once
// src: RTTI (.?AVCBaseViewModel@@ in server.dll, COL off=0x0, vtable 0xf0d040);
//      schema (work/schemas/server.dll.json: CBaseViewModel 0x810 [14 fields], base CBaseAnimatingOverlay 0x7a0);
//      reads server_entities.h read-only.
// Standalone Source 2 server CBaseViewModel header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

void Server_BaseViewModelBaseSpawn(CBaseAnimatingOverlay* pSelf);                           // src: server.dll:0x6f2410
void Server_SetCollisionBounds(CCollisionProperty* pProp, const Vector& mins, const Vector& maxs); // src: server.dll:0x8057e0
void Server_SetCollisionSolidNone(CCollisionProperty* pProp);                               // src: server.dll:0x804900
void Server_SetEntityThinkTime(CBaseEntity* pSelf, float flThinkTime, const char* pszCtx);  // src: server.dll:0x3ad300

// ---- CBaseViewModel (schema server.dll.json: sizeof 0x810, 14 fields, base CBaseAnimatingOverlay) ----
class CBaseViewModel : public CBaseAnimatingOverlay {
public:
    CBaseViewModel(); // server.dll:0x7f0c50
    virtual void SendViewModelMatchingSequence(int nSequence); // slot 261 (+0x828) server.dll:0x7f11e0: public Source SDK baseviewmodel_shared.h, called by SendViewModelAnim
    virtual void SetWeaponModel(const char* pszModelname, CBaseCombatWeapon* pWeapon); /* slot 262 (+0x830), server.dll:0x7f0f50 (543 B); public Source SDK baseviewmodel_shared.cpp */
    virtual void CalcViewModelLag(Vector& origin, QAngle& angles, QAngle& original_angles); // slot 263 (+0x838), server.dll:0x7f1c10 (617 B); public Source SDK baseviewmodel_shared.cpp
    virtual void CalcViewModelView(CBasePlayer* pOwner, const Vector& eyePosition, const QAngle& eyeAngles); // slot 264 (+0x840), server.dll:0x7f1ac0 (327 B)
    virtual void VmSlot265(); virtual void VmSlot266();
    virtual void AddEffects(int32_t nEffects);                                                               // slot 267 (+0x858), server.dll:0x436640 (86 B)
    virtual void RemoveEffects(int32_t nEffects);                                                            // slot 268 (+0x860), server.dll:0x4365d0 (100 B)

    void MarkForTransmit(void* pInfo, bool bForce) override; // slot 69, server.dll:0x7f0460
    void Spawn(); // server.dll:0x7f0e60 (224 B, slot 7)

    void* m_pViewModelIface;         // +0x7a0
    Vector m_vecLastFacing;          // +0x7a8
    int32_t m_nViewModelIndex;       // +0x7b4
    int32_t m_nAnimationParity;      // +0x7b8
    CBaseHandle m_hLayerSequence;    // +0x7bc
    int32_t m_nLayer;                // +0x7c0
    float m_flAnimationStartTime;    // +0x7c4
    CBaseHandle m_hWeapon;           // +0x7c8
    CBaseHandle m_hOwner;            // +0x7cc
    uint64_t m_Activity;             // +0x7d0
    CUtlSymbolLarge m_sVMName;       // +0x7d8
    CUtlSymbolLarge m_sAnimationPrefix; // +0x7e0
    CBaseHandle m_hOldLayerSequence; // +0x7e8
    int32_t m_oldLayer;              // +0x7ec
    float m_oldLayerStartTime;       // +0x7f0
    uint32_t m_nReserved7f4;         // +0x7f4
    CUtlVector<CHandle<CBaseEntity> > m_vecViewModelAux; // +0x7f8..+0x810
};
static_assert(offsetof(CBaseViewModel, m_vecLastFacing) == 0x7a8, "CBaseViewModel::m_vecLastFacing");
static_assert(offsetof(CBaseViewModel, m_hWeapon) == 0x7c8, "CBaseViewModel::m_hWeapon");
static_assert(offsetof(CBaseViewModel, m_sVMName) == 0x7d8, "CBaseViewModel::m_sVMName");
static_assert(offsetof(CBaseViewModel, m_oldLayerStartTime) == 0x7f0, "CBaseViewModel::m_oldLayerStartTime");
static_assert(sizeof(CBaseViewModel) == 0x810, "CBaseViewModel size");
