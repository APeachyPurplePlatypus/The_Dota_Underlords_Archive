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

struct EmptyDatamap_t;
struct EmptyFieldDesc_t;

class IRestoreDataReader {
public:
    virtual void StartLogging(const char* pszFileName);                                                    // slot 0 (+0x000), server.dll:0x737d20
    virtual void FinishLogging();                                                                          // slot 1 (+0x008), server.dll:0x737d50
    virtual int32_t GetPosition();                                                                         // slot 2 (+0x010)
    virtual void SetReadPos(int32_t nPos);                                                                 // slot 3 (+0x018)
    virtual void ReadAll(void* pLeafObject, EmptyDatamap_t* pLeafMap);                                     // slot 4 (+0x020)
    virtual void ReadFields(const char* pszName, void* pBaseData, EmptyDatamap_t* pMap, EmptyFieldDesc_t* pFields, int32_t nFields); // slot 5 (+0x028)
    virtual void EmptyFields(void* pBaseData, EmptyFieldDesc_t* pFields, int32_t nFields);                 // slot 6 (+0x030)
    virtual void SkipHeader();                                                                             // slot 7 (+0x038)
    // MSVC places overloaded virtuals in reverse declaration order: StartBlock(char*) -> slot 8 (+0x040, 0x73d1b0),
    // StartBlock(CRestoreBlockHeader*) -> slot 9 (+0x048, 0x73d0b0).
    virtual void StartBlock(CRestoreBlockHeader* pHeader);                                                 // slot 9 (+0x048), server.dll:0x73d0b0
    virtual void StartBlock(char* szBlockName);                                                            // slot 8 (+0x040), server.dll:0x73d1b0
    virtual void EndBlock();                                                                               // slot 10 (+0x050)
    virtual void ReadHeader(CRestoreBlockHeader* pHeader);                                                 // slot 11 (+0x058)
    virtual int32_t GetCurrentBlockSize();                                                                 // slot 12 (+0x060), server.dll:0x781ad0
    virtual const char* StringFromSymbol(int symbol);                                                      // slot 13 (+0x068), server.dll:0x73ce10
    virtual int32_t ReadShortArray(int16_t* pValue, int32_t nCount, int32_t nBytes);                       // slot 14 (+0x070)
    virtual int16_t ReadShortSingle();                                                                     // slot 15 (+0x078)
    virtual int32_t ReadIntArray(int32_t* pValue, int32_t nCount, int32_t nBytes);                         // slot 16 (+0x080)
    virtual int32_t ReadInt();                                                                             // slot 17 (+0x088), public SDK: the first entry of a field list is its count
    virtual int32_t ReadUInt32Array(void* pValue, int32_t nCount, int32_t nBytes);                         // slot 18 (+0x090)
    virtual uint32_t ReadUInt32Single();                                                                   // slot 19 (+0x098)
    virtual int32_t ReadInt64Named(const char* pname, void* pValue, int32_t nCount, int32_t nBytes);       // slot 20 (+0x0a0)
    virtual int64_t ReadInt64Single();                                                                     // slot 21 (+0x0a8)
    virtual int32_t ReadUInt64Named(const char* pname, void* pValue, int32_t nCount, int32_t nBytes);      // slot 22 (+0x0b0)
    virtual uint64_t ReadUInt64Single();                                                                   // slot 23 (+0x0b8)
    virtual int32_t ReadVectorNamed(const char* pname, void* pValue, int32_t nCount, int32_t nBytes);      // slot 24 (+0x0c0)
    virtual int32_t ReadVectorSingle(void* pValue);                                                        // slot 25 (+0x0c8)
    virtual int32_t ReadVector2DNamed(const char* pname, void* pValue, int32_t nCount, int32_t nBytes);    // slot 26 (+0x0d0)
    virtual int32_t ReadVector2DSingle(void* pValue);                                                      // slot 27 (+0x0d8)
    virtual int32_t ReadVector4Named(const char* pname, void* pValue, int32_t nCount, int32_t nBytes);     // slot 28 (+0x0e0)
    virtual int32_t ReadVector4Single(void* pValue);                                                       // slot 29 (+0x0e8)
    virtual int32_t ReadQuaternionNamed(const char* pname, void* pValue, int32_t nCount, int32_t nBytes);  // slot 30 (+0x0f0)
    virtual int32_t ReadQuaternionSingle(void* pValue);                                                    // slot 31 (+0x0f8)
    virtual int32_t ReadPositionVectorNamed(const char* pname, void* pValue, int32_t nCount, int32_t nBytes); // slot 32 (+0x100)
    virtual int32_t ReadPositionVectorSingle(void* pValue);                                                // slot 33 (+0x108)
    virtual int32_t ReadFunction(EmptyDatamap_t* pRootMap, void* pValue, int32_t nCount, int32_t nBytes);  // slot 34 (+0x110)
    virtual int32_t ReadUtlStringArray(const char* pname, void* pValue, int32_t nCount, int32_t nBytes);   // slot 35 (+0x118)
    virtual int32_t ReadStringSymbols(void* pValue, int32_t nCount, int32_t nBytes);                       // slot 36 (+0x120)
    virtual void ReadStringChars(char* pOut, int32_t nMaxLen, int32_t nReadLen);                           // slot 37 (+0x128)
    virtual int32_t ReadByteArray(void* pValue, int32_t nCount, int32_t nBytes);                           // slot 38 (+0x130)
    virtual int32_t ReadFloatArray(void* pValue, int32_t nCount, int32_t nBytes);                          // slot 39 (+0x138)
    virtual int32_t ReadInt64Array(void* pValue, int32_t nCount, int32_t nBytes);                          // slot 40 (+0x140)
    virtual int32_t ReadByteNamed(const char* pname, void* pValue, int32_t nCount, int32_t nBytes);        // slot 41 (+0x148)
    virtual int32_t ReadTime(const char* pname, void* pValue, int32_t nCount, int32_t nBytes);             // slot 42 (+0x150)
    virtual int32_t ReadTick(const char* pname, void* pValue, int32_t nCount, int32_t nBytes);             // slot 43 (+0x158)
    virtual int32_t ReadEntityPtr(const char* pname, void* pValue, int32_t nCount, int32_t nBytes);        // slot 44 (+0x160)
    virtual int32_t ReadEHandle(const char* pname, void* pValue, int32_t nCount, int32_t nBytes);          // slot 45 (+0x168)
    virtual int32_t ReadVMatrixNamed(const char* pname, void* pValue, int32_t nCount, int32_t nBytes);     // slot 46 (+0x170)
    virtual int32_t ReadVMatrixWorldspace(const char* pname, void* pValue, int32_t nCount, int32_t nBytes); // slot 47 (+0x178)
    virtual int32_t ReadMatrix3x4Named(const char* pname, void* pValue, int32_t nCount, int32_t nBytes);   // slot 48 (+0x180)
    virtual int32_t ReadMatrix3x4Worldspace(const char* pname, void* pValue, int32_t nCount, int32_t nBytes); // slot 49 (+0x188)
    virtual int32_t ReadUtlSymbolNamed(const char* pname, void* pValue, int32_t nCount, int32_t nBytes);   // slot 50 (+0x190), guess: name
    virtual int32_t ReadUtlSymbolLargeNamed(const char* pname, void* pValue, int32_t nCount, int32_t nBytes); // slot 51 (+0x198), guess: name
    virtual int32_t ReadUtlStringTokenNamed(const char* pname, void* pValue, int32_t nCount, int32_t nBytes); // slot 52 (+0x1a0), guess: name
    virtual int32_t ReadGlobalSymbolNamed(const char* pname, void* pValue, int32_t nCount, int32_t nBytes); // slot 53 (+0x1a8), guess: name
    virtual int32_t ReadNetworkOriginCellCoordQuantizedVector(bool bIsPosition, const char* pname, void* pValue, int32_t nCount, int32_t nBytes); // slot 54 (+0x1b0), guess: name
    virtual int32_t ReadNetworkedOriginQuantizedVector(const char* pname, void* pValue, int32_t nCount, int32_t nBytes); // slot 55 (+0x1b8), guess: name
    virtual int32_t ReadIntervalNamed(const char* pname, void* pValue, int32_t nCount, int32_t nBytes);    // slot 56 (+0x1c0), guess: name
    virtual int32_t ReadNetworkedQuantizedFloat(const char* pname, void* pValue, int32_t nCount, int32_t nBytes); // slot 57 (+0x1c8), guess: name
    virtual int32_t ReadQAngleWorldspace(const char* pname, void* pValue, int32_t nCount, int32_t nBytes); // slot 58 (+0x1d0), guess: name
    virtual void SkipFields(); // slot 59 (+0x1d8), guess: name
};

class CRestore : public CRestoreHeaderReader, public IRestoreDataReader {
public:
    CUtlVector<int32_t> m_BlockStack; // +0x48 (+0x08 from IRestoreDataReader)

    void SkipFields() override; // server:0x73d240 / client:0x6fc890 (79 B)
    void StartBlock(CRestoreBlockHeader* pHeader) override; // server:0x73d0b0 / client:0x6fc700 (244 B, 3ch)
    int32_t ReadPositionVectorNamed(const char* pname, void* pValue, int32_t nCount, int32_t nBytes) override; // server:0x740730 / client:0x6ffd80 (338 B, 3ch)
    int32_t ReadFunction(EmptyDatamap_t* pRootMap, void* pValue, int32_t nCount, int32_t nBytes) override; // server:0x7409b0 / client:0x700000 (288 B, 4ch)
    int32_t ReadEntityPtr(const char* pname, void* pValue, int32_t nCount, int32_t nBytes) override; // server:0x73f920 / client:0x6fef70 (273 B)
    int32_t ReadMatrix3x4Worldspace(const char* pname, void* pValue, int32_t nCount, int32_t nBytes) override; // server:0x73e7e0 / client:0x6fde30 (293 B, 3ch)
    int32_t ReadNetworkedOriginQuantizedVector(const char* pname, void* pValue, int32_t nCount, int32_t nBytes) override; // server:0x73f1c0 / client:0x6fe810 (1874 B)
    int32_t ReadNetworkedQuantizedFloat(const char* pname, void* pValue, int32_t nCount, int32_t nBytes) override; // server:0x73eb40 / client:0x6fe190 (1660 B)
    int32_t ReadQAngleWorldspace(const char* pname, void* pValue, int32_t nCount, int32_t nBytes) override; // server:0x740890 / client:0x6ffee0 (288 B, 3ch)
    void ReadField(const CRestoreBlockHeader& header, void* pDest, EmptyDatamap_t* pRootMap, EmptyFieldDesc_t* pField); // server:0x73fbc0 / client:0x6ff210 (2400 B)
    template <typename T>
    int32_t ReadBasicArray(T* pValue, int32_t nCount, int32_t nBytes);
};
static_assert(offsetof(CRestore, m_BlockStack) == 0x48, "CRestore::m_BlockStack");
