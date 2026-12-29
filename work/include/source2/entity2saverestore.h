#pragma once
// src: RTTI (??_7CEntity2SaveRestore@@6B@);
//      str `"SAVE/%s/%s.sav"`, `"SAVE/%s.sav"`, `"CSaveMemory"`, `"CTSQueue<class CFunctor *,0>::CTSQueue"`, `"unknown"`;
//      ctors server.dll:0x7486be..0x7487f6 (CEntity2SaveRestore, 0x150B), 0x728570 (CTSQueue, 0x50B),
//            0xbf86e0 (CMemoryStack, 0x58B), 0x726c50 (CSaveRestoreData, 0x558B), 0x727e90 (~CSaveContext, 0x358B)
//
// Shared Source 2 CEntity2SaveRestore, CMemoryStack, CSaveRestoreData, and CSaveContext header.
// Layout verified against server.dll:0x728680..0x72f299 and client.dll:0x6efbd0..0x6efd0e.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "interfaces/ithreadpool.h"
#include "tier1/memstack.h"
#include "tier1/utlstring.h"

// ---- CSaveMemoryPool (embedded at CEntity2SaveRestore + 0x88, sizeof == 0x10) ----
// src: server.dll:0x728680 (AllocSaveData str `"CSaveMemory"`)
struct CSaveMemoryPool {
    void* Alloc(size_t nCount, size_t nSize); // src: server.dll:0x7272d0

    CMemoryStack* GetMemory() {
        if (!m_pMem) {
            m_pMem = new CMemoryStack();
            m_pMem->Init("CSaveMemory", 0x2000000, 0x40, 0x230000, 0x10);
        }
        return m_pMem;
    }

    void Release() {
        GetMemory();
        if (--m_nRefCount == 0) {
            if (m_pMem) {
                delete m_pMem;
            }
            m_pMem = nullptr;
            m_nRefCount = 0;
        }
    }

    CMemoryStack* m_pMem; // +0x00 src: server.dll:0x728729
    uint32_t m_nRefCount; // +0x08 src: server.dll:0x72877e (`add dword ptr [rbx+8], -1`)
    uint32_t m_nFlags;    // +0x0c src: alignment
};
static_assert(sizeof(CSaveMemoryPool) == 0x10, "CSaveMemoryPool size");

// ---- CTSQueue<CFunctor*, 0> (embedded at CEntity2SaveRestore + 0xa0, sizeof == 0x50) ----
// src: server.dll:0x728570 (str `"CTSQueue<class CFunctor *,0>::CTSQueue"`, `src/public/tier0/tslist.h`)
struct CSaveFunctorQueue {
    void* m_pHeadNode;          // +0x00 src: server.dll:0x728662
    void* m_pHeadTag;           // +0x08 src: server.dll:0x728651
    void* m_pTailNode;          // +0x10 src: server.dll:0x72865e
    void* m_pTailTag;           // +0x18 src: server.dll:0x72864d
    int m_nCount;               // +0x20 src: server.dll:0x72857f
    int m_nCountReserved;       // +0x24 src: alignment
    void* m_pAlignLink;         // +0x28 src: tslist.h 16B alignment
    void* m_pFreeListHead;      // +0x30 src: server.dll:0x728582 (ctor 0x781c10)
    void* m_pFreeListTag;       // +0x38 src: server.dll:0x728582
    void* m_pFreeListMutex;     // +0x40 src: server.dll:0x728582
    int m_nPendingCount;        // +0x48 src: server.dll:0x72866b
    bool m_bActive;             // +0x4c src: server.dll:0x72866e
};
static_assert(sizeof(CSaveFunctorQueue) == 0x50, "CSaveFunctorQueue size");

// ---- CSaveContext (sizeof == 0x358) ----
// src: server.dll:0x727e90 (~CSaveContext), deleted in CEntity2SaveRestore::Shutdown (0x72f250)
struct CSaveContextEntry { // src: server.dll:0x727fc0..0x727ff4 (0x30-byte entry array at +0x50)
    CUtlStringSave m_sKey;    // +0x00 src: server.dll:0x727fe4
    CUtlStringSave m_sValue;  // +0x08 src: server.dll:0x727fd4
    void* m_pHandler;         // +0x10 src: guess: save block entry
    void* m_pUserData;        // +0x18 src: guess: save block entry
    uint64_t m_nFlags;        // +0x20 src: guess: save block entry
    uint64_t m_nPriority;     // +0x28 src: guess: save block entry
};
static_assert(sizeof(CSaveContextEntry) == 0x30, "CSaveContextEntry size");

struct CSaveContextMap { // src: server.dll:0x727ead/0x727ff6 (0x30-byte RB-tree at +0x18)
    void* m_pLessFunc;     // +0x00
    void* m_pMemory;       // +0x08
    int m_nAllocCount;     // +0x10
    int m_nGrowSize;       // +0x14
    int m_nRoot;           // +0x18
    int m_nNumElements;    // +0x1c
    int m_nFirstFree;      // +0x20
    int m_nLastAlloc;      // +0x24
    void* m_pElements;     // +0x28

    void RemoveAll();      // src: server.dll:0x76c590 (out of line)
};
static_assert(sizeof(CSaveContextMap) == 0x30, "CSaveContextMap size");

class CSaveContext { // src: server.dll:0x727e90 (~CSaveContext, sizeof == 0x358)
public:
    ~CSaveContext(); // src: server.dll:0x727e90

    void* m_pOwner;                      // +0x000 src: guess: CSaveContext
    CUtlStringSave m_sContextName;       // +0x008 src: server.dll:0x728003
    void* m_pOwnerData;                  // +0x010 src: guess: CSaveContext
    CSaveContextMap m_BlockMap;          // +0x018..+0x048 src: server.dll:0x727ead
    int m_nEntryCount;                   // +0x048 src: server.dll:0x727fb5
    int m_nEntryReserved;                // +0x04c src: alignment
    CSaveContextEntry m_aEntries[16];    // +0x050..+0x350 src: server.dll:0x727fc8 (16 * 0x30 = 0x300)
    void* m_pDetail;                     // +0x350 src: server.dll:0x727eb6 (0xf8B heap object)
};
static_assert(sizeof(CSaveContext) == 0x358, "CSaveContext size");

// ---- CSaveRestoreData (sizeof == 0x558) ----
// src: server.dll:0x726c50 (CSaveRestoreData::CSaveRestoreData), 0x728680 (AllocSaveData)
struct CSaveSymbolTableStorage { // src: server.dll:0x726d53/0x726d70/0x726d85 (CUtlSymbolTable 0x80B each)
    CSaveContextMap m_LookupTree;  // +0x00 (0x30B)
    int m_nPoolCount;              // +0x30
    int m_nPoolAlign;              // +0x34
    void* m_pPoolMemory;           // +0x38
    int m_nPoolAlloc;              // +0x40
    int m_nPoolGrow;               // +0x44
    bool m_bInsensitive;           // +0x48
    uint16_t m_nNextPool;          // +0x4a
    CSaveContextMap m_AuxTree;     // +0x50 (0x30B)
};
static_assert(sizeof(CSaveSymbolTableStorage) == 0x80, "CSaveSymbolTableStorage size");

class CBaseEntity;
struct SaveEntityBucket;

struct SaveEntityHash {
    // src: guess - entity hash bucket vector and mask, ctor 0xa57d00, lookup 0xa57600
    int m_nEntityBuckets;               // +0x370
    SaveEntityBucket* m_pEntityBuckets; // +0x378
    int m_nEntityBucketAlloc;           // +0x380
    int m_nEntityBucketGrow;            // +0x384
    uint8_t m_nCompareFunctor;          // +0x388
    uint8_t m_nKeyFunctor;              // +0x389
    bool m_bPowerOfTwo;                 // +0x38a
    uint32_t m_nBucketMask;             // +0x38c
};

struct CGameSaveRestoreInfo { // src: server.dll:0x726c66..0x726da7 (CSaveRestoreData + 0x28..+0x550)
    ~CGameSaveRestoreInfo(); // src: server.dll:0x726dc0
    int m_nEntityInfoCount;            // +0x000 (+0x028) src: server.dll:0x726c82
    char m_szCurrentMapName[256];      // +0x004 (+0x02c) src: saverestoretypes.h
    char m_szLandmarkName[256];        // +0x104 (+0x12c) src: saverestoretypes.h
    char m_szPrevMapName[256];         // +0x204 (+0x22c) src: saverestoretypes.h
    int m_nMapNameAlign;               // +0x304 (+0x32c) src: alignment
    void* m_pSaveTable;                // +0x308 (+0x330) src: server.dll:0x726c97
    float m_flTime;                    // +0x310 (+0x338) src: server.dll:0x7287ee
    int m_nTick;                       // +0x314 (+0x33c) src: server.dll:0x7287e5
    int m_nConnectionCount;            // +0x318 (+0x340) src: server.dll:0x726cae
    bool m_bUseLandmark;               // +0x31c (+0x344) src: server.dll:0x7287f6
    float m_vecLandmarkOffset[3];      // +0x320 (+0x348) src: server.dll:0x726cc3 (12B Vector)
    int m_nLandmarkIndex;              // +0x32c (+0x354) src: alignment
    int m_nCurrentEntityIndex;         // +0x330 (+0x358) src: server.dll:0x726cd7
    void* m_pCurrentEntity;            // +0x338 (+0x360) src: server.dll:0x726cdd
    void* m_pTableEntries;             // +0x340 (+0x368) src: server.dll:0x726ce4
    void* m_pTableAux;                 // +0x348 (+0x370) src: server.dll:0x726ceb
    void* m_pBlockData;                // +0x350 (+0x378) src: server.dll:0x726cf2
    void* m_pFieldCache;               // +0x358 (+0x380) src: server.dll:0x726cf9
    CSaveContext* m_pSaveContext;      // +0x360 (+0x388) src: server.dll:0x726d00
    uint16_t m_nContextFlags;          // +0x368 (+0x390) src: server.dll:0x726d07
    SaveEntityHash m_EntityHash;        // +0x370

    int GetEntityIndex(const CBaseEntity* pEntity) const; // src: Source SDK, server.dll:0xa57600
    int m_nModelTableCount;            // +0x390 (+0x3b8) src: server.dll:0x726d13
    void* m_pModelTableMemory;         // +0x398 (+0x3c0) src: server.dll:0x726d5d
    int m_nModelTableAlloc;            // +0x3a0 (+0x3c8) src: server.dll:0x726d20 (= 0x20)
    int m_nModelTableGrow;             // +0x3a4 (+0x3cc) src: server.dll:0x726d20
    CSaveSymbolTableStorage m_SymTable0; // +0x3a8 (+0x3d0) src: server.dll:0x726d53
    CSaveSymbolTableStorage m_SymTable1; // +0x428 (+0x450) src: server.dll:0x726d70
    CSaveSymbolTableStorage m_SymTable2; // +0x4a8 (+0x4d0) src: server.dll:0x726d85
};
static_assert(sizeof(CGameSaveRestoreInfo) == 0x528, "CGameSaveRestoreInfo size");
static_assert(offsetof(CGameSaveRestoreInfo, m_flTime) == 0x310, "m_flTime offset");
static_assert(offsetof(CGameSaveRestoreInfo, m_nTick) == 0x314, "m_nTick offset");
static_assert(offsetof(CGameSaveRestoreInfo, m_bUseLandmark) == 0x31c, "m_bUseLandmark offset");

struct CSaveRestoreData { // src: server.dll:0x726c50 (sizeof == 0x558)
    explicit CSaveRestoreData(CSaveContext* pCtx); // src: server.dll:0x726c50

    char* m_pBaseData;                 // +0x000 src: server.dll:0x72870e
    char* m_pCurrentData;              // +0x008 src: server.dll:0x728711
    int m_nSize;                       // +0x010 src: server.dll:0x728707
    int m_nBufferSize;                 // +0x014 src: server.dll:0x728718
    int m_nTokenCount;                 // +0x018 src: server.dll:0x7287c8
    int m_nTokenAlign;                 // +0x01c src: alignment
    char** m_pTokens;                  // +0x020 src: server.dll:0x7287d5
    CGameSaveRestoreInfo m_LevelInfo;  // +0x028..+0x550 src: server.dll:0x726c66
    bool m_bRestored;                  // +0x550 src: server.dll:0x726da7
};
static_assert(sizeof(CSaveRestoreData) == 0x558, "CSaveRestoreData size");
static_assert(offsetof(CSaveRestoreData, m_LevelInfo) == 0x28, "m_LevelInfo offset");

// ---- CSaveScratchBuffer (embedded at CEntity2SaveRestore + 0x138, sizeof == 0x10) ----
// src: server.dll:0x748784 (ctor 0xbed030, EnsureCapacity 0x400 via 0xbee350)
struct CSaveScratchBuffer {
    void* m_pMemory;        // +0x00
    int m_nAllocCount;      // +0x08
    int m_nGrowSize;        // +0x0c
};
static_assert(sizeof(CSaveScratchBuffer) == 0x10, "CSaveScratchBuffer size");

// ---- FileSystem, ThreadPool, and SaveRestoreHost interfaces ----
class IBaseFileSystemSave { // src: server.dll:0x72c1eb (`[g_pFullFileSystem+8]->vfn[10]` FileExists)
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual bool FileExists(const char* pFileName, const char* pPathID = nullptr) = 0; // slot 10 (+0x50)
};

class IPrimaryFileSystem { // src: server.dll:0x72c1dd (MI primary vtable before IBaseFileSystemSave at +0x08)
public:
    virtual void PrimarySlot0() = 0;
    virtual void PrimarySlot1() = 0; virtual void PrimarySlot2() = 0; virtual void PrimarySlot3() = 0; virtual void PrimarySlot4() = 0; virtual void PrimarySlot5() = 0; virtual void PrimarySlot6() = 0;
    virtual void PrimarySlot7() = 0; virtual void PrimarySlot8() = 0; virtual void PrimarySlot9() = 0; virtual void PrimarySlot10() = 0; virtual void PrimarySlot11() = 0; virtual void PrimarySlot12() = 0;
    virtual void PrimarySlot13() = 0; virtual void PrimarySlot14() = 0; virtual void PrimarySlot15() = 0; virtual void PrimarySlot16() = 0; virtual void PrimarySlot17() = 0; virtual void PrimarySlot18() = 0;
    virtual void PrimarySlot19() = 0; virtual void PrimarySlot20() = 0; virtual void PrimarySlot21() = 0; virtual void PrimarySlot22() = 0; virtual void PrimarySlot23() = 0; virtual void PrimarySlot24() = 0;
    virtual void PrimarySlot25() = 0; virtual void PrimarySlot26() = 0; virtual void PrimarySlot27() = 0; virtual void PrimarySlot28() = 0; virtual void PrimarySlot29() = 0; virtual void PrimarySlot30() = 0;
    virtual void PrimarySlot31() = 0; virtual void PrimarySlot32() = 0; virtual void PrimarySlot33() = 0; virtual void PrimarySlot34() = 0; virtual void PrimarySlot35() = 0; virtual void PrimarySlot36() = 0;
    virtual void PrimarySlot37() = 0; virtual void PrimarySlot38() = 0; virtual void PrimarySlot39() = 0; virtual void PrimarySlot40() = 0; virtual void PrimarySlot41() = 0; virtual void PrimarySlot42() = 0;
    virtual void PrimarySlot43() = 0; virtual void PrimarySlot44() = 0; virtual void PrimarySlot45() = 0; virtual void PrimarySlot46() = 0; virtual void PrimarySlot47() = 0; virtual void PrimarySlot48() = 0;
    virtual void PrimarySlot49() = 0; virtual void PrimarySlot50() = 0; virtual void PrimarySlot51() = 0; virtual void PrimarySlot52() = 0; virtual void PrimarySlot53() = 0; virtual void PrimarySlot54() = 0;
    virtual void PrimarySlot55() = 0; virtual void PrimarySlot56() = 0; virtual void PrimarySlot57() = 0; virtual void PrimarySlot58() = 0;
    virtual void AsyncFinishAllWrites() = 0; // slot 59 (+0x1d8) guess: public SDK name; server.dll:0x728c31, client.dll:0x6ed391
};

class CFullFileSystemProxy : public IPrimaryFileSystem, public IBaseFileSystemSave {};

class ISaveThreadPool { // src: server.dll:0x72ed56 (vstdlib.dll!CreateNewThreadPool), 0x72f207..0x72f21a
public:
    virtual void Slot0() = 0;
    virtual void Destroy() = 0;            // slot 1 (+0x08) src: server.dll:0x72f21a
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Stop(int nTimeoutMs) = 0; // slot 5 (+0x28) src: server.dll:0x72f20d
};

class ISaveRestoreHost { // src: server.dll:0x72f22d (`[g_pSaveRestoreHost]->vfn[12]` at +0x60)
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void SetSaveContext(CSaveContext* pCtx) = 0; // slot 12 (+0x60) src: server.dll:0x72f23e
};

extern CFullFileSystemProxy* g_pFullFileSystem; // src: server.dll:0x1254320, client.dll:0x111bc20
extern ISaveRestoreHost* g_pSaveRestoreHost;    // src: server.dll:0x12b3868

// ---- CEntity2SaveRestore (sizeof == 0x150 on server.dll, 0xf8 on client.dll) ----
// src: RTTI (??_7CEntity2SaveRestore@@6B@), server.dll ctor 0x7486be..0x7487f6
class CCallQueue; // tier1/callqueue.h
struct EntitySpawnInfo_t; // entity_spawner.h
struct SaveRestoreDataHandle_t;
struct SaveSpawnGroupParams_t;

// src: str "ET:  AccumulateElapsedTime %u seconds to %u, now at %s\n", "%u:%02u:%02u",
//      "ET:  SetMostRecentElapsedTime( %s ) at %d\n"; embedded at CEntity2SaveRestore + 0x68 (server.dll:0x728210, 0x731300)
struct CSaveElapsedTime { // src: guess - elapsed time tracker embedded in CEntity2SaveRestore
    uint32_t m_nElapsedSeconds; // +0x00 src: server.dll:0x74870b
    CUtlString m_sElapsedTime;  // +0x08 src: server.dll:0x74870e

    void AccumulateElapsedTime(uint32_t nSeconds); // src: server.dll:0x728210
};
static_assert(sizeof(CSaveElapsedTime) == 0x10, "CSaveElapsedTime size");

class CEntity2SaveRestore {
public:
    virtual ~CEntity2SaveRestore() {}
    virtual void Unk_1(); virtual void Unk_2(); virtual void Unk_3(); virtual void Unk_4(); virtual void Unk_5(); virtual void Unk_6();
    virtual void Unk_7(); virtual void Unk_8(); virtual void Unk_9(); virtual void Unk_10();
    virtual void ClearSaveDirectory(); // src: guess - slot 11, client.dll:0x6f2800
    virtual void Unk_12();
    virtual void Unk_13(); virtual void Unk_14(); virtual void Unk_15(); virtual void Unk_16(); virtual void Unk_17(); virtual void Unk_18();
    virtual void Unk_19(); virtual void Unk_20(); virtual void Unk_21();
    virtual bool SaveGame_StreamSpawnGroup(SaveRestoreDataHandle_t* pSaveHandle, const SaveSpawnGroupParams_t* pParams); // slot 22 (+0xb0) src: guess - streams spawn group entities and records entry (client.dll:0x6f04a0, server.dll:0x72cab0)
    virtual void Unk_23(); virtual void Unk_24();
    virtual void SaveEntitySpawnKeyValues(int nCount, const EntitySpawnInfo_t* pEntities); // src: guess - slot 25 (+0xc8), server.dll:0x7309a0, client.dll:0x6f3320
    virtual void Unk_26(); virtual void Unk_27(); virtual void Unk_28(); virtual void Unk_29();
    virtual void SetMostRecentElapsedTime(const CSaveElapsedTime& elapsedTime); // slot 30 (+0xf0) src: str "ET:  SetMostRecentElapsedTime( %s ) at %d\n" (client.dll:0x6f3480, server.dll:0x731300)
    virtual void AccumulateElapsedTime(); // slot 31 (+0xf8) src: str "ET:  AccumulateElapsedTime( %s ) at %d\n" (client.dll:0x6f35a0, server.dll:0x731420)
    virtual int GetSaveElapsedTime();     // slot 32 (+0x100) src: guess - returns elapsed seconds since m_nElapsedTimeRecordedAt (client.dll:0x6f3780, server.dll:0x731550)
    virtual CUtlString LocalizeTokens(const CUtlString& strInput); // slot 33 (+0x108) src: guess - splits on space and localizes '#' tokens via g_pLocalize->Find (server.dll:0x731680, client.dll:0x6f38b0)
    virtual void Unk_34(); virtual void Unk_35();
    virtual CUtlStringSave GetSaveName(); // slot 36 (+0x120) guess: name (client.dll:0x6ed3e0, server.dll:0x728c80 print the result)

    bool StreamEntitiesToFile(SaveRestoreDataHandle_t* pSaveHandle, const SaveSpawnGroupParams_t* pParams); // src: str "CEntity2SaveRestore::StreamEntitiesToFile on %s failed\n" (client.dll:0x6ed810, server.dll:0x7290b0)

    void DispatchAsyncSave();                                                          // src: server.dll:0x728c80 (name in its log text)
    void FinishAsyncSave();                                                            // src: server.dll:0x728a70 (name in 0x728c80)
    void Shutdown();                                                                   // src: server.dll:0x72f1e0 (185B, 3 chunks)
    void StartNewRestore();                                                            // src: str "%s:  StartNewRestore\n" server.dll:0x7318f0 (175B, 3 chunks)
    CUtlStringSave BuildSaveFileName(const char* pszSaveName);                         // src: server.dll:0x72c130, client.dll:0x6efbd0 (318B)
    void DirectoryCopy(const char* pPath, const char* pDestFileName);                  // src: str CEntity2SaveRestore::DirectoryCopy; server.dll:0x72c270, client.dll:0x6efd10 (701B)
    CSaveRestoreData* AllocSaveData(int nDataSize, int nSymbolCount, float flCurTime, int nTick); // src: server.dll:0x728680 (383B)

    void FreeSaveData(CSaveRestoreData* pData); // guess: name (counterpart of AllocSaveData). src: server.dll:0x728810, client.dll:0x6ecf70
    char* ReadTokens(CSaveRestoreData* data, char* cursor, size_t tokenBytes, int count); // src: guess - restore token table at server.dll:0x729c20

    // guess: name; expanded in the function object of SaveGame_Finalize (server.dll:0x771bf0), which reads the object once
    void ResetCurrentSave() {
        m_nCurrentSaveType = 0;
        m_sCurrentSaveName.Purge();
        m_sCurrentSaveComment.Purge();
        m_sUnk40.Purge();
        m_sTransitionName.Purge();
        m_sUnk50.Purge();
        m_sUnk38.Purge();
        m_bFinishSaveNow = false;
        m_bSetLastSaveFile = true;
    }

    int m_nSaveState;                     // +0x008 src: server.dll:0x7486be
    int m_nSaveStateAlign;                // +0x00c src: alignment
    CUtlStringSave m_sActiveSaveName;     // +0x010 src: server.dll:0x7486d2
    void* m_pSaveFileHandle;              // +0x018 src: server.dll:0x7486db
    // One save that is being written; the strings are freed by the destructor (server.dll:0x72f107..0x72f161) and cleared
    // when CEntity2SaveRestore::SaveGame_Finalize returns (server.dll:0x771bf0). guess: names
    uint8_t m_nCurrentSaveType;           // +0x020 src: server.dll:0x7486e5, compared with 3 at 0x72d39d
    CUtlString m_sCurrentSaveName;        // +0x028 "SaveGame_SetLastSaveFile (changing from '%s' to '%s')" (0x72d343)
    CUtlString m_sCurrentSaveComment;     // +0x030 handed to the header of the save (0x72cfe6)
    CUtlString m_sUnk38;                  // +0x038 read at 0x72d332
    CUtlString m_sUnk40;                  // +0x040 no use read yet
    CUtlString m_sTransitionName;         // +0x048 when set: "transition %s, not making .sav file" (0x72cf75)
    CUtlString m_sUnk50;                  // +0x050 no use read yet
    bool m_bFinishSaveNow;                // +0x058 when set, FinishAsyncSave follows (0x72dbf6)
    bool m_bSetLastSaveFile;              // +0x059 src: server.dll:0x748701 (= true), 0x72d33d
    CUtlString m_sLastSaveFile;           // +0x060 "SaveGame_SetLastSaveFile" (0x72d366)
    CSaveElapsedTime m_ElapsedTime;       // +0x068..+0x078 src: server.dll:0x74870b, 0x74870e, 0x731300, 0x731454
    int m_nElapsedTimeRecordedAt;         // +0x078 src: server.dll:0x74874c
    int m_nMaxSaveSize;                   // +0x07c src: server.dll:0x74874f (= 0x1000000)
    bool m_bSaveFlag80;                   // +0x080 src: server.dll:0x748756
    bool m_bAsyncSavePending;             // +0x081 src: server.dll:0x748756
    bool m_bSaveFlag82;                   // +0x082 src: server.dll:0x74875d
    CSaveMemoryPool m_SaveMem;            // +0x088..+0x098 src: server.dll:0x748764
#ifndef CLIENT_DLL
    ISaveThreadPool* m_pSaveThreadPool;   // +0x098 src: server.dll:0x748771, 0x72ed56, 0x72f1f2
    CSaveFunctorQueue m_FunctorQueue;     // +0x0a0..+0x0f0 src: server.dll:0x748778 (0x728570)
#endif
    IThreadPool* m_pActiveThreadPool;  // +0x0f0 (srv) / +0x098 (cli) src: server.dll:0x72f1fb
    CCallQueue* m_pFunctorQueue;          // +0x0f8 (srv) / +0x0a0 (cli) src: server.dll:0x7487ea, 0x728ba7
    bool m_bUseThreadPool;                // +0x100 (srv) / +0x0a8 (cli) src: server.dll:0x74879f
    CUtlStringSave m_sSavePathID;         // +0x108 (srv) / +0x0b0 (cli) src: server.dll:0x74878b
    int m_nSavePathFlags;                 // +0x110 (srv) / +0x0b8 (cli) src: server.dll:0x748792
    int m_nSavePathAlign;                 // +0x114 (srv) / +0x0bc (cli) src: alignment
    void* m_pSaveSession;                 // +0x118 (srv) / +0x0c0 (cli) src: server.dll:0x7487a6
    void* m_pRestoreSession;              // +0x120 (srv) / +0x0c8 (cli) src: server.dll:0x7487ad
    CSaveContext* m_pSaveContext;         // +0x128 (srv) / +0x0d0 (cli) src: server.dll:0x7487b4, client.dll:0x6ece2b
    bool m_bOwnsSaveContext;              // +0x130 (srv) / +0x0d8 (cli) src: server.dll:0x7487bb, 0x72f224
    CSaveScratchBuffer m_ScratchBuffer;   // +0x138 (srv) / +0x0e0 (cli) src: server.dll:0x7487c2
    CUtlStringSave m_sSaveSubDir;         // +0x148 (srv) / +0x0f0 (cli) src: server.dll:0x72c17a, client.dll:0x6efc1a
};
static_assert(offsetof(CEntity2SaveRestore, m_sCurrentSaveName) == 0x28, "m_sCurrentSaveName offset");
static_assert(offsetof(CEntity2SaveRestore, m_bFinishSaveNow) == 0x58, "m_bFinishSaveNow offset");
static_assert(offsetof(CEntity2SaveRestore, m_SaveMem) == 0x88, "m_SaveMem offset");
#ifdef CLIENT_DLL
static_assert(offsetof(CEntity2SaveRestore, m_pSaveContext) == 0x0d0, "client m_pSaveContext offset");
static_assert(offsetof(CEntity2SaveRestore, m_sSaveSubDir) == 0x0f0, "client m_sSaveSubDir offset");
static_assert(sizeof(CEntity2SaveRestore) == 0x0f8, "client CEntity2SaveRestore size");
#else
static_assert(offsetof(CEntity2SaveRestore, m_pSaveThreadPool) == 0x098, "server m_pSaveThreadPool offset");
static_assert(offsetof(CEntity2SaveRestore, m_pActiveThreadPool) == 0x0f0, "server m_pActiveThreadPool offset");
static_assert(offsetof(CEntity2SaveRestore, m_sSavePathID) == 0x108, "server m_sSavePathID offset");
static_assert(offsetof(CEntity2SaveRestore, m_pSaveContext) == 0x128, "server m_pSaveContext offset");
static_assert(offsetof(CEntity2SaveRestore, m_bOwnsSaveContext) == 0x130, "server m_bOwnsSaveContext offset");
static_assert(offsetof(CEntity2SaveRestore, m_sSaveSubDir) == 0x148, "server m_sSaveSubDir offset");
static_assert(sizeof(CEntity2SaveRestore) == 0x150, "server CEntity2SaveRestore size");
#endif
