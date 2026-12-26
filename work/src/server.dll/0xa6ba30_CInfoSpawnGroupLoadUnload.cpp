// src: RTTI (.?AVCInfoSpawnGroupLoadUnload@@ in server.dll:0xa6ba30, 349 B)
//      server.dll:0x7d01c0 (CBaseEntity::~CBaseEntity)
//      server.dll:0xbdd1b0 (CUtlString::~CUtlString)
// Canonical Source 2 CInfoSpawnGroupLoadUnload scalar deleting dtor (size 0x540).

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

struct SpawnGroupString {
    char* m_pString; // +0x00
    void FreeString(); // src: server.dll:0xbdd1b0
    ~SpawnGroupString() {
        if (m_pString) {
            FreeString();
        }
    }
};

struct EntityOutputBuffer {
    void* m_pData;         // +0x00
    uint16_t m_nSize;      // +0x08
    uint16_t m_nFlags;     // +0x0a
    uint8_t m_aTail[0x1c]; // +0x0c..+0x28 // RULE-EXCEPTION: filler-member, opaque output event tail

    ~EntityOutputBuffer() {
        if (m_nFlags & 1) {
            g_pMemAlloc->Free(m_pData);
            m_nFlags &= static_cast<uint16_t>(~1);
        }
        m_pData = nullptr;
        m_nSize = 0;
    }
};
static_assert(sizeof(EntityOutputBuffer) == 0x28, "EntityOutputBuffer size");

class CBaseEntity {
public:
    virtual ~CBaseEntity(); // src: server.dll:0x7d01c0
    uint8_t m_aBase[0x450]; // +0x08..+0x458 // RULE-EXCEPTION: filler-member, opaque CBaseEntity prefix
};

class CInfoSpawnGroupLoadUnload : public CBaseEntity {
public:
    EntityOutputBuffer m_OnSpawnGroupLoadStarted;   // +0x458
    EntityOutputBuffer m_OnSpawnGroupLoadFinished;  // +0x480
    EntityOutputBuffer m_OnSpawnGroupUnloadStarted; // +0x4a8
    EntityOutputBuffer m_OnSpawnGroupUnloadFinished;// +0x4d0
    SpawnGroupString m_sName;                       // +0x4f8
    uint8_t m_aMid[0x18];                           // +0x500..+0x518 // RULE-EXCEPTION: filler-member, opaque scalar fields
    SpawnGroupString m_sEntityFilter;               // +0x518
    SpawnGroupString m_sLandmarkName;               // +0x520
    uint8_t m_aTail[0x18];                          // +0x528..+0x540 // RULE-EXCEPTION: filler-member, opaque scalar tail

    CInfoSpawnGroupLoadUnload();
};
static_assert(offsetof(CInfoSpawnGroupLoadUnload, m_OnSpawnGroupLoadStarted) == 0x458, "out0");
static_assert(offsetof(CInfoSpawnGroupLoadUnload, m_sName) == 0x4f8, "m_sName");
static_assert(offsetof(CInfoSpawnGroupLoadUnload, m_sEntityFilter) == 0x518, "m_sEntityFilter");
static_assert(offsetof(CInfoSpawnGroupLoadUnload, m_sLandmarkName) == 0x520, "m_sLandmarkName");
static_assert(sizeof(CInfoSpawnGroupLoadUnload) == 0x540, "CInfoSpawnGroupLoadUnload size");

// Emit implicit scalar deleting dtor (server.dll:0xa6ba30, 349 B)
CInfoSpawnGroupLoadUnload::CInfoSpawnGroupLoadUnload() {}
