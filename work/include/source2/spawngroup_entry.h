#pragma once
// src: what the spawn group managers of server.dll and client.dll keep for one spawn group (moved from server_spawngroup_mgr.h)
#include <stdint.h>
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

typedef uint32_t SpawnGroupHandle_t; // src: public Source 2 name (IGameSpawnGroupMgr)

struct CSpawnGroupDesc; // client_fake_spawn_group.h

// guess: name; returned by IGameSpawnGroup slot 9 (+0x48), queried for count (slot 0) and array pointer (slot 1) at server.dll:0x408675
class ISpawnGroupEntityList {
public:
    virtual int GetCount() const = 0;            // slot 0 (+0x00)
    virtual const void* GetElements() const = 0; // slot 1 (+0x08)
};

// The object behind a spawn group, as far as the manager calls it. guess: class and method names, from the calls
class IGameSpawnGroup {
public:
    virtual const char* GetName() = 0;                 // slot 0: compared with V_AreFileNamesEqual (server.dll:0x40a657, client.dll:0x2cad7f)
    virtual const char* GetEntityLumpName() = 0;       // slot 1 (+0x08): server.dll:0x4085e8
    virtual void v02() = 0; virtual void v03() = 0; virtual void v04() = 0; virtual void v05() = 0;
    virtual void v06() = 0; virtual void v07() = 0;
    virtual int VFunc_8() = 0;                          // slot 8 (+0x40): server.dll:0x4018e9
    virtual ISpawnGroupEntityList* GetEntityList() = 0; // slot 9 (+0x48): server.dll:0x4085b8
    virtual void VFunc_10(void* pArgument) = 0;         // slot 10 (+0x50): server.dll:0x408b89
    virtual void v11() = 0;
    virtual CUtlString GetDescription() const = 0;     // slot 12 (+0x60): server.dll:0x408d61 (sret CUtlString; matches ISpawnGroup::GetDescription)
    virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0;
    virtual void CopySpawnGroupDesc(CSpawnGroupDesc* pOut) const = 0; // slot 19 (+0x98): server.dll:0x40196e
    virtual void v20() = 0;
    virtual void v21() = 0; virtual void v22() = 0;
    virtual void VFunc_23(int nArgument) = 0;           // slot 23 (+0xb8): server.dll:0x40cf3d
};

// What the manager keeps for one spawn group. guess: type and member names
struct SpawnGroupEntry_t {
    SpawnGroupEntry_t() : m_bUnk8(false), m_bNamed(false) { m_pWorld = nullptr; }

    CUtlString GetDescription() const { return m_pSpawnGroup->GetDescription(); } // expanded in server.dll:0x408d56; matches ClientSpawnGroupEntry_t::GetDescription

    IGameSpawnGroup* m_pSpawnGroup; // +0x00
    bool m_bUnk8;                   // +0x08 not read yet
    bool m_bNamed;                  // +0x09 only these take part in the search by name (server.dll:0x40a64b, client.dll:0x2cad68)
    void* m_pWorld;                 // +0x10 set from slot 85 of the object at server.dll:0x12b5fb8 (0x40bd1b)
    CUtlVector<void*> m_vecUnk18;   // +0x18 not read yet
};
static_assert(sizeof(SpawnGroupEntry_t) == 0x30, "SpawnGroupEntry_t size");
