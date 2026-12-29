#pragma once
// src: RTTI (.?AVCSave@@ : .?AVCSaveRestoreShared@@, .?AVISave@@ at +0x40; .?AVCRestore@@ : .?AVCSaveRestoreShared@@,
//      .?AVIRestore@@ at +0x40; server.dll & client.dll), deleting destructors server.dll:0x737b80 / 0x73cdd0 (0x68 bytes);
//      public Source SDK 2013 game/shared/saverestore.h (class names, m_BlockStartStack).
// The two classes with their real bases. The older headers csave_writer.h / csave_block_ops.h / crestore_g11.h declare the
// interface slots under other base names; do not include them together with this one.

#include <stddef.h>
#include <stdint.h>

#include "source2/saverestore_shared_g12.h"
#include "source2/tier1/utlvector.h"

struct CGameSaveRestoreInfo;

// The data methods in front of the destructor (ISave slots 0..92) are not declared here.
class ISave {
public:
    virtual ~ISave() {} // slot 93 (server.dll:0x781a3c, adjustor thunk)
};

// src: public/isaverestore.h IRestore (vtable server.dll:0xef31c0, 68 virtual slots; slot 61 verified at 0x781ab0 / 0x8ea5da)
class IRestore {
public:
    virtual void SetReadPos(int32_t nPos);                                                             // slot 0 (+0x000)
    virtual int32_t GetReadPos();                                                                      // slot 1 (+0x008)
    virtual int32_t GetReadPosDelta();                                                                 // slot 2 (+0x010)
    virtual void SkipHeader();                                                                         // slot 3 (+0x018)
    virtual int32_t ReadAll(void* pLeafObject, void* pLeafMap);                                        // slot 4 (+0x020)
    virtual int32_t ReadFields(const char* pszName, void* pBaseData, void* pMap, void* pFields, int32_t nFields); // slot 5 (+0x028)
    virtual void EmptyFields(void* pBaseData, void* pFields, int32_t fieldCount);                      // slot 6 (+0x030)
    virtual void StartBlockName(char* pszBlockName);                                                   // slot 7 (+0x038)
    virtual void StartBlock(void* pHeader);                                                            // slot 8 (+0x040)
    virtual void EndBlock();                                                                           // slot 9 (+0x048)
    virtual void ReadHeader(void* pHeader);                                                            // slot 10 (+0x050)
    virtual int32_t GetCurrentBlockSize();                                                             // slot 11 (+0x058)
    virtual void DoReadAll(void* pLeafObject, void* pLeafMap, void* pStartMap);                        // slot 12 (+0x060)
    virtual int32_t ReadShortArray(int16_t* pValue, int32_t nCount, int32_t nBytes);                   // slot 13 (+0x068)
    virtual int16_t ReadShort();                                                                       // slot 14 (+0x070)
    virtual int32_t ReadIntArray(int32_t* pValue, int32_t nCount, int32_t nBytes);                     // slot 15 (+0x078)
    virtual int32_t ReadIntData(int32_t* pValue, int32_t nCount, int32_t nFlags);                      // slot 16 (+0x080)
    virtual int32_t ReadInt();                                                                         // slot 17 (+0x088)
    virtual int32_t ReadBoolArray(bool* pValue, int32_t nCount, int32_t nBytes);                       // slot 18 (+0x090)
    virtual bool ReadBool();                                                                           // slot 19 (+0x098)
    virtual int32_t ReadInt64Array(int64_t* pValue, int32_t nCount, int32_t nBytes);                   // slot 20 (+0x0a0)
    virtual int64_t ReadInt64();                                                                       // slot 21 (+0x0a8)
    virtual int32_t ReadUInt64Array(uint64_t* pValue, int32_t nCount, int32_t nBytes);                 // slot 22 (+0x0b0)
    virtual uint64_t ReadUInt64();                                                                     // slot 23 (+0x0b8)
    virtual int32_t ReadFloatArray(float* pValue, int32_t nCount, int32_t nBytes);                     // slot 24 (+0x0c0)
    virtual float ReadFloat();                                                                         // slot 25 (+0x0c8)
    virtual int32_t ReadVectorArray(void* pValue, int32_t nCount, int32_t nBytes);                     // slot 26 (+0x0d0)
    virtual void ReadVector(void* pValue);                                                             // slot 27 (+0x0d8)
    virtual int32_t ReadQuaternionArray(void* pValue, int32_t nCount, int32_t nBytes);                 // slot 28 (+0x0e0)
    virtual void ReadQuaternion(void* pValue);                                                         // slot 29 (+0x0e8)
    virtual int32_t ReadVMatrixArray(void* pValue, int32_t nCount, int32_t nBytes);                    // slot 30 (+0x0f0)
    virtual void ReadVMatrix(void* pValue);                                                            // slot 31 (+0x0f8)
    virtual int32_t ReadPositionVectorArray(void* pValue, int32_t nCount, int32_t nBytes);             // slot 32 (+0x100)
    virtual void ReadPositionVector(void* pValue);                                                     // slot 33 (+0x108)
    virtual void ReadFunction(void* pDatamap, void** ppValue, int32_t nCount, int32_t nBytes);         // slot 34 (+0x110)
    virtual int32_t ReadUtlStringArray(const char* pszName, void* pValue, int32_t nCount, int32_t nBytes); // slot 35 (+0x118)
    virtual int32_t ReadStringSymbols(const char* pszName, void* pValue, int32_t nCount, int32_t nBytes);  // slot 36 (+0x120)
    virtual void ReadString(char* pOut, int32_t nMaxLen, int32_t nReadLen);                            // slot 37 (+0x128)
    virtual int32_t ReadDataBuffer(char* pData, int32_t nSize, int32_t nBytes);                        // slot 38 (+0x130)
    virtual void ReadNamedShort(const char* pszName, int16_t* pValue, int32_t nCount);                 // slot 39 (+0x138)
    virtual void ReadNamedInt(const char* pszName, int32_t* pValue, int32_t nCount);                   // slot 40 (+0x140)
    virtual void ReadData(const char* pszName, void* pData, int32_t nSize, int32_t nBytesAvailable);   // slot 41 (+0x148)
    virtual int32_t ReadTime(const char* pszName, float* pValue, int32_t nCount, int32_t nBytes);      // slot 42 (+0x150)
    virtual int32_t ReadTick(const char* pszName, int32_t* pValue, int32_t nCount, int32_t nBytes);    // slot 43 (+0x158)
    virtual void ReadEntityPtr(void** ppValue, int32_t nCount, int32_t nBytes);                        // slot 44 (+0x160)
    virtual void ReadEHandle(void* pValue, int32_t nCount, int32_t nBytes);                            // slot 45 (+0x168)
    virtual void ReadVMatrixWorldspace(void* pValue, int32_t nCount, int32_t nBytes);                  // slot 46 (+0x170)
    virtual void ReadVMatrixField(void* pValue, int32_t nCount, int32_t nBytes);                       // slot 47 (+0x178)
    virtual void ReadMatrix3x4Worldspace(void* pValue, int32_t nCount, int32_t nBytes);                // slot 48 (+0x180)
    virtual void ReadMatrix3x4Field(void* pValue, int32_t nCount, int32_t nBytes);                     // slot 49 (+0x188)
    virtual void ReadNamedFloat(const char* pszName, float* pValue, int32_t nCount);                   // slot 50 (+0x190)
    virtual void ReadNamedBool(const char* pszName, bool* pValue, int32_t nCount);                     // slot 51 (+0x198)
    virtual void ReadNamedVector(const char* pszName, void* pValue, int32_t nCount);                   // slot 52 (+0x1a0)
    virtual void ReadNamedQuaternion(const char* pszName, void* pValue, int32_t nCount);               // slot 53 (+0x1a8)
    virtual void ReadNamedPositionVector(const char* pszName, void* pValue, int32_t nCount);           // slot 54 (+0x1b0)
    virtual void ReadNamedData(const char* pszName, char* pData, int32_t nSize);                       // slot 55 (+0x1b8)
    virtual void ReadNamedVectorField(const char* pszName, void* pValue, int32_t nCount);              // slot 56 (+0x1c0)
    virtual void ReadNamedString(const char* pszName, char* pOut, int32_t nMaxLen);                    // slot 57 (+0x1c8)
    virtual void ReadQAngleField(void* pValue, int32_t nCount, int32_t nBytes);                        // slot 58 (+0x1d0)
    virtual void SkipBlock();                                                                          // slot 59 (+0x1d8)
    virtual bool GetPrecacheMode();                                                                    // slot 60 (+0x1e0)
    virtual CGameSaveRestoreInfo* GetGameSaveRestoreInfo();                                            // slot 61 (+0x1e8)
    virtual int32_t GetGlobalMode();                                                                   // slot 62 (+0x1f0)
    virtual void SetAsyncInfo(bool bFlag, const char* pszLabel);                                       // slot 63 (+0x1f8)
    virtual float GetCurTime();                                                                        // slot 64 (+0x200)
    virtual void SetNetworkedEntity(bool bNetworked);                                                  // slot 65 (+0x208)
    virtual bool IsGameRestore();                                                                      // slot 66 (+0x210)
    virtual ~IRestore() {}                                                                             // slot 67 (+0x218, server.dll:0x781a48 adjustor thunk)
};

class CSave : public CSaveRestoreShared, public ISave {
public:
    ~CSave() override; // server.dll:0x737bc0 (298 B)

    CUtlVector<int32_t> m_BlockStartStack; // +0x48
    bool m_bAsync;                         // +0x60 public SDK name, guess: position (the object is 0x68 bytes)
};
static_assert(offsetof(CSave, m_BlockStartStack) == 0x48, "CSave::m_BlockStartStack");
static_assert(sizeof(CSave) == 0x68, "CSave size");

class CRestore : public CSaveRestoreShared, public IRestore {
public:
    CRestore();
    // the implicit destructor is server.dll:0x7271b0 (277 B)

    CUtlVector<int32_t> m_BlockEndStack; // +0x48
    bool m_precache;                     // +0x60 public SDK name, guess: position (the object is 0x68 bytes)
};
static_assert(offsetof(CRestore, m_BlockEndStack) == 0x48, "CRestore::m_BlockEndStack");
static_assert(sizeof(CRestore) == 0x68, "CRestore size");
