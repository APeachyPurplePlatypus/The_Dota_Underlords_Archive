#pragma once
// src: RTTI (.?AVCGlobalState@@ : .?AVCAutoGameSystem@@, .?AVIGlobalEntityMgr@@ (IGlobalEntityMgr +0x10) in server.dll; vtables 0xf2a170 and 0xf2a0e8);
//      imp (tier0.dll!g_pMemAlloc);
//      reads tier0_memalloc.h read-only.
// Standalone Source 2 server CGlobalState header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "tier0_memalloc.h"
#include "entity_common.h"
#include "tier1/utlvector.h"

struct CGlobalStateSymbol {
    uint16_t m_nId;
};
static_assert(sizeof(CGlobalStateSymbol) == 2, "CGlobalStateSymbol size");

struct CGlobalStateEntity {
    uint16_t m_Name;           // +0x00
    uint16_t m_LevelName;      // +0x02
    uint8_t m_nState;          // +0x04
    uint8_t m_nStateAlign05;   // +0x05
    uint16_t m_nStateAlign06;  // +0x06
    int32_t m_nCounter;        // +0x08
};
static_assert(sizeof(CGlobalStateEntity) == 0x0c, "CGlobalStateEntity size");

struct CGlobalStateSymbolTable {
    ~CGlobalStateSymbolTable();                              // src: server.dll:0xbe8da0 (recorded as ~CUtlSymbolTable)
    CGlobalStateSymbol Find(const char* pszStr) const;       // src: server.dll:0xbe9410
    void RemoveAll();                                        // src: server.dll:0xbe94c0
    const char* String(const CGlobalStateSymbol& sym) const; // src: server.dll:0xbe9550

    uint64_t m_nTreeMeta00;                 // +0x00
    uint64_t m_nTreeMeta08;                 // +0x08
    uint64_t m_nTreeMeta10;                 // +0x10
    uint64_t m_nTreeMeta18;                 // +0x18
    int32_t m_nSymbolCount;                 // +0x20 (IGlobalEntityMgr +0x30)
    uint32_t m_nSymbolCountTail;            // +0x24
    uint32_t* m_pSymbolOffsets;             // +0x28 (IGlobalEntityMgr +0x38)
    uint64_t m_nSymbolAllocMeta30;          // +0x30
    uint64_t m_nSymbolAllocMeta38;          // +0x38
    int32_t m_nPoolShift;                   // +0x40 (IGlobalEntityMgr +0x50)
    uint32_t m_nPoolMask;                   // +0x44 (IGlobalEntityMgr +0x54)
    int32_t m_nPoolChunkCount;              // +0x48 (IGlobalEntityMgr +0x58)
    uint32_t m_nPoolChunkTail;              // +0x4c
    void* m_pChunks;                        // +0x50 (IGlobalEntityMgr +0x60)
    uint64_t m_nPoolMeta58;                 // +0x58
    uint64_t m_nPoolMeta60;                 // +0x60
    uint64_t m_nPoolMeta68;                 // +0x68
    uint64_t m_nPoolMeta70;                 // +0x70
    uint64_t m_nPoolMeta78;                 // +0x78
};
static_assert(offsetof(CGlobalStateSymbolTable, m_nSymbolCount) == 0x20, "m_nSymbolCount");
static_assert(offsetof(CGlobalStateSymbolTable, m_pSymbolOffsets) == 0x28, "m_pSymbolOffsets");
static_assert(offsetof(CGlobalStateSymbolTable, m_nPoolShift) == 0x40, "m_nPoolShift");
static_assert(offsetof(CGlobalStateSymbolTable, m_pChunks) == 0x50, "m_pChunks");
static_assert(sizeof(CGlobalStateSymbolTable) == 0x80, "CGlobalStateSymbolTable size");

extern int32_t g_nGlobalStateChangeCount; // src: server.dll:0x12b6018

// src: RTTI .?AVIGlobalEntityMgr@@ (vtable server.dll:0xf2a0e8, 16 slots). The placeholder slots have no name evidence.
class IGlobalEntityMgr {
public:
    virtual void GsSlot0(); virtual void GsSlot1(); virtual void GsSlot2(); virtual void GsSlot3();
    virtual int32_t GetIndex(const char* pszGlobalName) = 0;  // slot 4
    virtual void GsSlot5();
    virtual const char* GetMapName(int32_t nIndex) = 0;       // slot 6
    virtual const char* GetGlobalName(int32_t nIndex) = 0;    // slot 7
    virtual void GsSlot8(); virtual void GsSlot9(); virtual void GsSlot10(); virtual void GsSlot11(); virtual void GsSlot12();
    virtual void Reset() = 0;                                 // slot 13
    virtual void GsSlot14(); virtual void GsSlot15();
};

class CGlobalState : public CAutoGameSystem, public IGlobalEntityMgr {
public:
    // no user-written destructor (server.dll:0x864a90, slot 38, stores none of the class's own vtables)

    void GameInit(const EventGameInit_t& msg) override;                           // slot 3: server.dll:0x864a50
    void PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t& msg) override;                                // slot 14: server.dll:0x864a60 (clears +0xb8)
    void PostSpawnGroupLoad(const EventPostSpawnGroupLoad_t& msg) override;                                // slot 15: server.dll:0x864a70 (sets +0xb9)
    void PreSpawnGroupUnload(const EventPreSpawnGroupUnload_t& msg) override;                                // slot 16: server.dll:0x864a80 (sets +0xb8)
    void PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) override;                                // slot 17: server.dll:0x864a60
    void SetGameSystemGlobal(IGameSystem* pSystem) override; // slot 35: server.dll:0x864a30
    void v37() override;                                // slot 37: server.dll:0x864a10

    int32_t GetIndex(const char* pszGlobalName) override; // server.dll:0x864d80 (111 B)
    const char* GetMapName(int32_t nIndex) override;      // server.dll:0x864e20 (66 B)
    const char* GetGlobalName(int32_t nIndex) override;   // server.dll:0x864e70 (65 B)
    void Reset() override;                                // server.dll:0x864f70 (101 B)

    uint64_t m_nReserved18;                 // +0x18
    CGlobalStateSymbolTable m_NameList;     // +0x20..+0xa0
    CUtlVector<CGlobalStateEntity> m_List;  // +0xa0..+0xb8
    bool m_bDisableStateUpdates;            // +0xb8 guess: name (public SDK m_disableStateUpdates)
    bool m_bReservedB9;                     // +0xb9
};
static_assert(offsetof(CGlobalState, m_NameList) == 0x20, "CGlobalState::m_NameList");
static_assert(offsetof(CGlobalState, m_List) == 0xa0, "CGlobalState::m_List");
static_assert(sizeof(CGlobalState) == 0xc0, "CGlobalState size");
