#pragma once
// src: RTTI (.?AVCRestore@@ in server.dll & client.dll);
//      disasm server.dll:0x73d0b0 / client.dll:0x6fc700 (StartBlock, 244 B / 3ch x 2 = 6 open rows).
// Standalone Source 2 CRestore header (reads frozen tier1/utlvector.h read-only; zero ODR).

#include <stddef.h>
#include <stdint.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "source2/tier1/utlvector.h"

struct CRestoreBlockHeader {
    uint16_t m_nSize;   // +0x00
    uint16_t m_nSymbol; // +0x02
};

// public SDK saverestoretypes.h CSaveRestoreSegment
class CSaveRestoreSegment {
public:
    void MoveCurPos(int nBytes)
    {
        m_pCurrentData += nBytes;
        m_nSize += nBytes;
    }

    char* m_pBaseData;    // +0x00
    char* m_pCurrentData; // +0x08
    int32_t m_nSize;      // +0x10
};

class CRestoreHeaderReader {
public:
    virtual ~CRestoreHeaderReader();
    void* m_pOwner;                   // +0x08
    void* m_pSaveData;                // +0x10
    void* m_pGameInfo;                // +0x18
    void* m_pBlockHeader;             // +0x20
    void* m_pEntityTable;             // +0x28
    void* m_pCurrentField;            // +0x30
    void* m_pGameSaveRestoreBlockSet; // +0x38
};
static_assert(sizeof(CRestoreHeaderReader) == 0x40, "CRestoreHeaderReader size");

class IRestoreDataReader {
public:
    virtual void r00();
    virtual void r01();
    virtual int32_t GetPosition();                        // slot 2 (+0x10)
    virtual void r03(); virtual void r04(); virtual void r05(); virtual void r06();
    virtual void r07(); virtual void r08(); virtual void r09(); virtual void r10();
    virtual void ReadHeader(CRestoreBlockHeader* pHeader); // slot 11 (+0x58)
    virtual void StartBlock(CRestoreBlockHeader* pHeader); // slot 12
    virtual void r13(); virtual void r14(); virtual void r15(); virtual void r16();
    virtual int32_t ReadInt(); // slot 17 (+0x88), public SDK: the first entry of a field list is its count
    virtual void r18(); virtual void r19(); virtual void r20(); virtual void r21(); virtual void r22();
    virtual void r23(); virtual void r24(); virtual void r25(); virtual void r26(); virtual void r27();
    virtual void r28(); virtual void r29(); virtual void r30(); virtual void r31(); virtual void r32();
    virtual void r33(); virtual void r34(); virtual void r35(); virtual void r36(); virtual void r37();
    virtual void r38(); virtual void r39(); virtual void r40(); virtual void r41(); virtual void r42();
    virtual void r43(); virtual void r44(); virtual void r45(); virtual void r46(); virtual void r47();
    virtual void r48(); virtual void r49(); virtual void r50(); virtual void r51(); virtual void r52();
    virtual void r53(); virtual void r54(); virtual void r55(); virtual void r56(); virtual void r57();
    virtual void r58();
    virtual void SkipFields(); // slot 59 (+0x1d8), guess: name
};

class CRestore : public CRestoreHeaderReader, public IRestoreDataReader {
public:
    CUtlVector<int32_t> m_BlockStack; // +0x48 (+0x08 from IRestoreDataReader)

    void SkipFields() override; // server:0x73d240 / client:0x6fc890 (79 B)
    void StartBlock(CRestoreBlockHeader* pHeader) override; // server:0x73d0b0 / client:0x6fc700 (244 B, 3ch)
};
static_assert(offsetof(CRestore, m_BlockStack) == 0x48, "CRestore::m_BlockStack");
