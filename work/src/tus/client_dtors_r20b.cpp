// src: RTTI (.?AVC_PropVRTrackedObject@@, .?AVC_BaseAnimating@@, .?AVIHandleEntity@@,
//            .?AVIPredictionCopyable@@, .?AVIParticlePropertyOuter@@,
//            .?AVIVRFlyListener@@, .?AVIFakeVRMoveListener@@, .?AVIBoneTransformOverride@@,
//            .?AVCTempEnts@@, .?AVITempEnts@@, .?AVIGameSystem@@) in client.dll (build 552)
// r20 wave 2: client.dll destructors & atexit dtors (+ server.dll twin 0x89d840).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"
#include "source2/tier1/utllinkedlist.h"

// --- client.dll:0x88c000 (221 B) ---
// src: RTTI (.?AVC_PropVRTrackedObject@@, .?AVC_BaseAnimating@@, .?AVIHandleEntity@@,
//            .?AVIPredictionCopyable@@, .?AVIParticlePropertyOuter@@,
//            .?AVIVRFlyListener@@, .?AVIFakeVRMoveListener@@, .?AVIBoneTransformOverride@@)
class IHandleEntity {
public:
    virtual ~IHandleEntity() = default;
};

class IPredictionCopyable {
public:
    virtual ~IPredictionCopyable() = default;
};

class IParticlePropertyOuter {
public:
    virtual ~IParticlePropertyOuter() = default;
};

class C_BaseAnimating : public IHandleEntity {
public:
    virtual ~C_BaseAnimating(); // src: client.dll:0x081f60
    uint8_t m_State08[0x30]; // +0x08..+0x37 // RULE-EXCEPTION: filler-member, opaque base prefix before +0x38
};

class C_BaseAnimatingBody : public C_BaseAnimating, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    uint8_t m_State48[0x850]; // +0x48..+0x897 // RULE-EXCEPTION: filler-member, opaque C_BaseAnimating body
};
static_assert(sizeof(C_BaseAnimatingBody) == 0x898, "C_BaseAnimating size");

class IVRFlyListener {
public:
    virtual ~IVRFlyListener() = default;
};

class IFakeVRMoveListener {
public:
    virtual ~IFakeVRMoveListener() = default;
};

class IBoneTransformOverride {
public:
    virtual ~IBoneTransformOverride() = default;
};

class C_PropVRTrackedObject : public C_BaseAnimatingBody, public IVRFlyListener, public IFakeVRMoveListener, public IBoneTransformOverride {
public:
    uint8_t m_State8B0[0x40];        // +0x8b0..+0x8ef // RULE-EXCEPTION: filler-member, opaque C_PropVRTrackedObject state
    CUtlVector<void*> m_vecEntries;  // +0x8f0..+0x907

    virtual ~C_PropVRTrackedObject(); // src: client.dll:0x88c000
};
static_assert(offsetof(C_PropVRTrackedObject, m_vecEntries) == 0x8f0, "m_vecEntries offset");

C_PropVRTrackedObject::~C_PropVRTrackedObject() {}

// --- client.dll:0xc83210 (235 B atexit dtor for g_TempEnts) ---
// src: RTTI (.?AVITempEnts@@, .?AVCTempEnts@@)
class ITempEnts {
public:
    virtual ~ITempEnts() {}
};

struct TempEntElem8R20b_t {
    uint64_t m_nValue;
};
static_assert(sizeof(UtlLinkedListElem_t<TempEntElem8R20b_t, uint16_t>) == 0x10, "TempEnt list elem size");

class CTempEnts : public ITempEnts {
public:
    CUtlLinkedList<TempEntElem8R20b_t, uint16_t, false, uint16_t,
                   CUtlMemory<UtlLinkedListElem_t<TempEntElem8R20b_t, uint16_t>, uint16_t> >
        m_TempEntList; // +0x08

    virtual ~CTempEnts() {}
};

CTempEnts g_TempEnts; // atexit dtor @ client.dll:0xc83210

// --- client.dll:0x86c770 (337 B) + twin server.dll:0x89d840 (337 B) ---
// src: RTTI (.?AVIGameSystem@@)
class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

struct HashLinkNodeR20b {
    HashLinkNodeR20b* m_pNext;
};

struct HashBucketListR20b {
    HashLinkNodeR20b* m_pHead; // +0x00
    int32_t m_nCount;          // +0x08

    void Shutdown(); // src: client.dll:0x8846d0

    ~HashBucketListR20b() {
        Shutdown();
        HashLinkNodeR20b* pNode = m_pHead;
        while (pNode) {
            HashLinkNodeR20b* pNext = pNode->m_pNext;
            g_pMemAlloc->Free(pNode);
            pNode = pNext;
        }
        m_pHead = nullptr;
        m_nCount = 0;
    }
};

struct HashTableElem20R20b {
    int32_t m_nHash;           // +0x00
    uint8_t m_Payload[0x10];   // +0x04..+0x13 // RULE-EXCEPTION: filler-member, opaque 20-byte hash entry payload
};
static_assert(sizeof(HashTableElem20R20b) == 0x14, "HashTableElem20R20b size");

struct HashTable20R20b {
    CUtlMemory<HashTableElem20R20b, int32_t> m_Memory; // +0x00..+0x0f
    int32_t m_nCount;                                  // +0x10

    ~HashTable20R20b() {
        int32_t nRemaining = m_nCount;
        if (nRemaining != 0) {
            int32_t nAlloc = m_Memory.m_nAllocationCount;
            HashTableElem20R20b* pBase = m_Memory.m_pMemory;
            for (int32_t i = nAlloc - 1; i >= 0; --i) {
                if (pBase[i].m_nHash >= 0) {
                    pBase[i].m_nHash = static_cast<int32_t>(0x80000000);
                    if (--nRemaining == 0) {
                        break;
                    }
                }
            }
            m_nCount = 0;
        }
    }
};

class __declspec(novtable) CGameSystemHashOwnerR20b : public IGameSystem { // src: guess - game system owning bucket list, 20-byte hash table, and vector
public:
    uint64_t m_nReserved08;           // +0x08
    uint64_t m_nReserved10;           // +0x10
    HashBucketListR20b m_Buckets;     // +0x18..+0x27
    uint8_t m_State28[0x40];          // +0x28..+0x67 // RULE-EXCEPTION: filler-member, opaque subsystem state
    HashTable20R20b m_Table;           // +0x68..+0x7f
    uint64_t m_nReserved80;           // +0x80
    CUtlVector<void*> m_vecEntries;   // +0x88..+0x9f

    ~CGameSystemHashOwnerR20b(); // src: client.dll:0x86c770 / server.dll:0x89d840
};
static_assert(offsetof(CGameSystemHashOwnerR20b, m_Buckets) == 0x18, "m_Buckets offset");
static_assert(offsetof(CGameSystemHashOwnerR20b, m_Table) == 0x68, "m_Table offset");
static_assert(offsetof(CGameSystemHashOwnerR20b, m_vecEntries) == 0x88, "m_vecEntries offset");

CGameSystemHashOwnerR20b::~CGameSystemHashOwnerR20b() {}

void ForceEmitWave2R20b(
    C_PropVRTrackedObject* pVR,
    CGameSystemHashOwnerR20b* pSys) {
    pVR->~C_PropVRTrackedObject();
    pSys->~CGameSystemHashOwnerR20b();
}
