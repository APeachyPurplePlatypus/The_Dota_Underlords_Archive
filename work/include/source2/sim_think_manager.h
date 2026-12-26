#pragma once
// src: RTTI .?AVCSimThinkManager@@ : .?AVISimulationThinkManager@@ (vtable server.dll:0xe362a8, client.dll:0xd78f90, four slots);
//      public Source SDK 2013 game/server/entitylist.cpp CSimThinkManager (member names, RemoveEntinfoIndex, EntityChanged).
//      The binary passes the entity's state to EntityChanged as arguments (server.dll:0x403980).

#include <stddef.h>
#include <stdint.h>

#include "entity_common.h"
#include "tier1/utlvector.h"

struct CSimThinkGlobalVars {
    float m_flRealTime;      // +0x00
    int32_t m_nFrameCount;   // +0x04
    float m_flAbsFrameTime;  // +0x08
    float m_flAbsFrameStart; // +0x0c
    float m_flCurTime;       // +0x10
    float m_flFrameTime;     // +0x14
    int32_t m_nTickCount;    // +0x18
};
static_assert(offsetof(CSimThinkGlobalVars, m_nTickCount) == 0x18, "m_nTickCount");

extern CSimThinkGlobalVars* g_pSimThinkGlobals; // src: server.dll:0x125e630, client.dll:0x1128480

// guess: name. The part of an entity's vtable the manager calls.
class ISimThinkEntity {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual CEntityHandle GetRefEHandle() const = 0; // slot 2 (+0x10)
};

const int NUM_ENT_ENTRIES = 0x8000; // entity index range (entity handles are masked with 0x7fff, client.dll:0x2c6691)

struct simthinkentry_t {
    simthinkentry_t() : entEntry(-1) {} // server.dll:0x403b2e stores -1 into a new entry

    CEntityIndex entEntry; // +0x00
    int32_t nextThinkTick; // +0x04
};
static_assert(sizeof(simthinkentry_t) == 0x08, "simthinkentry_t size");

class ISimulationThinkManager {
public:
    // slot 0 guess: name; in the place of the public SDK's ListCopy
    virtual bool BuildThinkList(uint32_t* pBitVec, int32_t* pMinEnt, int32_t* pMaxEnt) = 0;
    // slot 1 public SDK name; guess: parameter names
    virtual void EntityChanged(ISimThinkEntity* pEntity, int nFirstThinkTick, bool bNoThinkFunction, bool bMarkedForDeletion,
                               bool bNoPhysicsSimulation) = 0;
    virtual void RemoveEntity(ISimThinkEntity* pEntity) = 0; // slot 2 guess: name
    virtual void Clear() = 0;                                // slot 3 public SDK name
};

class CSimThinkManager : public ISimulationThinkManager {
public:
    CSimThinkManager() {
        m_entinfoIndex.SetCount(NUM_ENT_ENTRIES);
        Clear();
    }

    bool BuildThinkList(uint32_t* pBitVec, int32_t* pMinEnt, int32_t* pMaxEnt) override; // server.dll:0x4038d0, client.dll:0x2c65a0
    void EntityChanged(ISimThinkEntity* pEntity, int nFirstThinkTick, bool bNoThinkFunction, bool bMarkedForDeletion,
                       bool bNoPhysicsSimulation) override; // server.dll:0x403980, client.dll:0x2c6650
    void RemoveEntity(ISimThinkEntity* pEntity) override;   // server.dll:0x403830, client.dll:0x2c6500
    void Clear() override;                                  // server.dll:0x4037c0, client.dll:0x2c6490

private:
    void RemoveEntinfoIndex(int index) {
        int listHandle = m_entinfoIndex[index];
        if (listHandle != 0xFFFF) {
            m_simThinkList.FastRemove(listHandle);
            m_entinfoIndex[index] = 0xFFFF;
            // FastRemove moved the last entry into the free place.
            if (listHandle < m_simThinkList.Count()) {
                m_entinfoIndex[m_simThinkList[listHandle].entEntry.Get()] = static_cast<unsigned short>(listHandle);
            }
        }
    }

    CUtlVector<unsigned short> m_entinfoIndex;  // +0x08
    CUtlVector<simthinkentry_t> m_simThinkList; // +0x20
};
static_assert(sizeof(CSimThinkManager) == 0x38, "CSimThinkManager size");
