#pragma once
// src: RTTI .?AVCDecalEmitterSystem@@ (vtables client.dll:0xe86278 for IDecalEmitterSystem, 0xe86290 for CAutoGameSystem);
//      server.dll:0x816c40 / 0x817280 / 0x816ad0, client.dll:0x8454f0 / 0x845bd0 / 0x845380; public Source SDK decals.cpp.
#include <stddef.h>
#include <stdint.h>

#include "entity_common.h"
#include "tier1/utldict.h"
#include "tier1/utlsymbol.h"
#include "tier1/utlvector.h"

class IDecalEmitterSystem {
public:
    virtual int GetDecalIndexForName(const char* decalname) = 0; // slot 0 (Source SDK name)
    // slot 1 (+0x08) guess: name; sets DecalListEntry::precache_index of all decals (server.dll:0x816c60). The client also hands the names
    // and indices to CDecalGameSystem (client.dll:0x845510).
    virtual void PrecacheAll() = 0;
};

extern IDecalEmitterSystem* decalsystem; // src: client.dll:0x1096e28, points to the CDecalEmitterSystem at 0x10bde00; public Source SDK name

class CDecalEmitterSystem : public IDecalEmitterSystem, public CAutoGameSystem {
public:
    int GetDecalIndexForName(const char* decalname) override; // server.dll:0x816ad0 / client.dll:0x845380
    void PrecacheAll() override;                              // server.dll:0x816c60 / client.dll:0x845510
    bool Init() override;                                     // server.dll:0x816c40 / client.dll:0x8454f0
    void SpawnGroupPrecache(const EventSpawnGroupPrecache_t& msg) override; // server.dll:0x816d00
    void Shutdown() override;                                 // server.dll:0x817280 / client.dll:0x845bd0

    struct DecalEntry { // public SDK
        DecalEntry() {}
        DecalEntry(const DecalEntry& src) { // client.dll:0x845150
            int c = src.indices.Count();
            for (int i = 0; i < c; i++) {
                indices.AddToTail(src.indices[i]);
            }
        }

        CUtlVector<int> indices; // +0x00 indices into m_AllDecals
    };

private:
    // public Source SDK decals.cpp: "CDecalEmitterSystem::LoadDecalsFromScript"
    // The SDK passes the file name; the shipped link dropped that argument (the one caller always gives "scripts/decals_subrect.txt").
    void LoadDecalsFromScript(); // client.dll:0x845760

    struct DecalListEntry { // public SDK
        DecalListEntry() {
            name = UTL_INVAL_SYMBOL;
            precache_index = -1;
            weight = 1.0f;
        }

        CUtlSymbol name;    // +0x00
        int precache_index; // +0x04
        float weight;       // +0x08
    };

    uint64_t m_nUnknown18;                // +0x18
    CUtlVector<DecalListEntry> m_AllDecals; // +0x20
    CUtlDict<DecalEntry, int> m_Decals;   // +0x38
    CUtlSymbolTable m_DecalFileNames;     // +0x68 public SDK name
};
