#pragma once
// src: RTTI (.?AVCSaveRestoreBlockSet@@, .?AVISaveRestoreBlockSet@@, .?AVISaveRestoreBlockHandler@@ in client.dll & server.dll)
// Canonical Source 2 CSaveRestoreBlockSet header.

#include <stddef.h>
#include <stdint.h>

template <typename T>
struct CBlockSetUtlMemory {
    T* m_pMemory;               // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c
};

template <typename T>
struct CBlockSetUtlVector {
    int32_t m_Size;                  // +0x00
    CBlockSetUtlMemory<T> m_Memory;  // +0x08

    int32_t Count() const { return m_Size; }
    const T& operator[](int32_t i) const { return m_Memory.m_pMemory[i]; }
};
static_assert(sizeof(CBlockSetUtlVector<void*>) == 0x18, "CBlockSetUtlVector size");

struct SaveBlockHeader_t {
    char m_szName[32];    // +0x00..+0x20
    int32_t m_nLocHeader; // +0x20
    int32_t m_nLocBody;   // +0x24
};
static_assert(offsetof(SaveBlockHeader_t, m_nLocHeader) == 0x20, "SaveBlockHeader_t::m_nLocHeader");
static_assert(offsetof(SaveBlockHeader_t, m_nLocBody) == 0x24, "SaveBlockHeader_t::m_nLocBody");
static_assert(sizeof(SaveBlockHeader_t) == 0x28, "SaveBlockHeader_t size");

class ISaveRestoreBlockHandler; // phys_saverestore_handler.h

class IBsRestore {
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual void SetReadPos(int32_t nPos); // slot 3 (+0x18)
};

class IBsBlockHandler {
public:
    virtual const char* GetBlockName();                                            // slot 0 (+0x00)
    virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual void Restore(IBsRestore* pRestore, int32_t nArg5, bool bCreatePlayers); // slot 7 (+0x38)
};

class CSaveRestoreBlockSet : public IBsBlockHandler {
public:
    virtual void v08();
    virtual void AddBlockHandler(ISaveRestoreBlockHandler* pHandler);    // slot 9 (+0x48): client.dll:0x6f6b40, public SDK name
    virtual void RemoveBlockHandler(ISaveRestoreBlockHandler* pHandler); // slot 10 (+0x50): client.dll:0x6f6c30, public SDK name

    uint8_t m_Opaque08[0x28];                             // +0x08..+0x30 // RULE-EXCEPTION: filler-member, opaque block set name/handlers prefix before m_BlockHeaders (+0x30)
    CBlockSetUtlVector<SaveBlockHeader_t> m_BlockHeaders; // +0x30..+0x48

    void RestoreBlock(IBsBlockHandler* pHandler, int32_t nBasePos, IBsRestore* pRestore, int32_t nArg5, bool bCreatePlayers);
};
static_assert(offsetof(CSaveRestoreBlockSet, m_BlockHeaders) == 0x30, "CSaveRestoreBlockSet::m_BlockHeaders");
