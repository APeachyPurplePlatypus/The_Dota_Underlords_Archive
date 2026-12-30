#pragma once
// src: RTTI .?AVCLagCompensationManager@@ = CAutoGameSystem (+0x00), ILagCompensationManager (+0x10) (server.dll vtables
//      0xf5e030 and 0xf5dff0); public Source SDK player_lagcompensation.cpp / ilagcompensationmanager.h.
// The object is 0x98 bytes (deleting destructor server.dll:0x8f6fe0). The ILagCompensationManager overrides receive the
// +0x10 base, so their displacements are 0x10 less than the offsets below.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "tier1/utlmap.h"
#include "tier1/utlrbtree.h"

uint16_t Server_LagCompTreeInsert(CUtlRBTree<CBaseHandle, uint16_t>* pTree, const CBaseHandle& hEntity); // src: server.dll:0x907170

// src: public Source SDK ilagcompensationmanager.h LagCompensationType
enum LagCompensationType {
    LAG_COMPENSATE_BOUNDS = 0,
    LAG_COMPENSATE_HITBOXES,
    LAG_COMPENSATE_HITBOXES_ALONG_RAY,
};

// src: RTTI (.?AVILagCompensation@@ in server.dll, base of CDefaultLagCompensation)
class ILagCompensation {
public:
    virtual bool ShouldLagCompensateEntity(CBaseEntity* pEntity) = 0; // slot 0: server.dll:0x8f8660
    virtual float GetTargetTime() = 0;                                // slot 2 in shipped vtable (server.dll:0x8f87c0)
};

// public Source SDK ilagcompensationmanager.h; MSVC places same-name virtual overloads in reverse order in vtable,
// so the 5-arg StartLagCompensation is slot 1 (0x8f87d0) and the 3-arg ILagCompensation* overload is slot 0 (0x8f8980).
class ILagCompensationManager {
public:
    virtual void StartLagCompensation(
        CBasePlayer* player,
        LagCompensationType lagCompensationType,
        const Vector& weaponPos,
        const QAngle& weaponAngles,
        float weaponRange) = 0;                                    // slot 1: server.dll:0x8f87d0
    virtual void StartLagCompensation(
        CBasePlayer* player,
        LagCompensationType lagCompensationType,
        ILagCompensation* pLagComp) = 0;                           // slot 0: server.dll:0x8f8980
    virtual void FinishLagCompensation(CBasePlayer* player) = 0;   // slot 2: server.dll:0x8fabe0 (returns at once unless m_bNeedToRestore)
    virtual float GetTargetTime(CBasePlayer* player) = 0;          // slot 3: server.dll:0x8f8520
    virtual void AddAdditionalEntity(CBaseEntity* pEntity) = 0;    // slot 4: server.dll:0x8f74f0
    virtual void RemoveAdditionalEntity(CBaseEntity* pEntity) = 0; // slot 5: server.dll:0x8f75e0
    virtual bool IsCurrentlyDoingLagCompensation() const = 0;      // slot 6: server.dll:0x721a00 (reads +0x68)
};

extern ILagCompensationManager* lagcompensation; // src: server.dll:0x11cc0e0, public SDK ilagcompensationmanager.h

// guess: name. Lag history of one entity: 0xf00 bytes in the shipped module (delete size in server.dll:0x8f6e70); the
//        members are not declared yet, so sizeof is wrong here.
class EntityLagData {
public:
    ~EntityLagData(); // src: server.dll:0x8f7070
};

class CLagCompensationManager : public CAutoGameSystem, public ILagCompensationManager {
public:
    void Shutdown() override;                                 // slot 2: server.dll:0x8f6e60
    void GameShutdown(const EventGameShutdown_t& msg) override;                             // slot 4: server.dll:0x8f6e60
    void v25() override;                                      // slot 25: server.dll:0x8f76f0
    void SetGameSystemGlobal(IGameSystem* pSystem) override;  // slot 35: server.dll:0x8f6e40
    void v37() override;                                      // slot 37: server.dll:0x8f6e20

    void StartLagCompensation(
        CBasePlayer* player,
        LagCompensationType lagCompensationType,
        const Vector& weaponPos,
        const QAngle& weaponAngles,
        float weaponRange) override;
    void StartLagCompensation(
        CBasePlayer* player,
        LagCompensationType lagCompensationType,
        ILagCompensation* pLagComp) override;
    void FinishLagCompensation(CBasePlayer* player) override;
    float GetTargetTime(CBasePlayer* player) override;
    void AddAdditionalEntity(CBaseEntity* pEntity) override;
    void RemoveAdditionalEntity(CBaseEntity* pEntity) override;
    bool IsCurrentlyDoingLagCompensation() const override;

    void RemoveAllLagData(); // guess: name; server.dll:0x8f6e70 (355 B)

    void* m_pReserved18;                                   // +0x18 guess: no reader found
    CUtlMap<CBaseHandle, EntityLagData*, uint16_t> m_CompensatedEntities; // +0x20 guess: name
    bool m_bNeedToRestore;                                 // +0x48 public SDK name
    CBasePlayer* m_pCurrentPlayer;                         // +0x50 public SDK name; first argument of slot 0
    int32_t m_nLagCompensationType;                        // +0x58 guess: name; argument of slot 0
    void* m_pTargetTimeCallback;                           // +0x60 guess: name; object whose slot 2 returns a float
    bool m_isCurrentlyDoingCompensation;                   // +0x68 public SDK name
    CUtlRBTree<CBaseHandle, uint16_t> m_AdditionalEnts;    // +0x70
};
static_assert(offsetof(CLagCompensationManager, m_bNeedToRestore) == 0x48, "m_bNeedToRestore");
static_assert(offsetof(CLagCompensationManager, m_AdditionalEnts) == 0x70, "m_AdditionalEnts");
static_assert(sizeof(CLagCompensationManager) == 0x98, "CLagCompensationManager size");
