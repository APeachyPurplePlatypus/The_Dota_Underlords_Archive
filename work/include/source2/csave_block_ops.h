#pragma once
// src: RTTI (.?AVCSave@@ in server.dll & client.dll; vtable server.dll:0xef3760);
//      disasm server.dll:0x738010 / client.dll:0x6f7e60 (WriteUtlStringData, 3ch 191 B x2, exact-refs),
//             server.dll:0x73bab0 / client.dll:0x6fb100 (StartBlock, 5ch 244 B x2),
//             server.dll:0x738650 / client.dll:0x6f84a0 (WriteUtlString, 1ch 146 B x2),
//             server.dll:0x7385b0 / client.dll:0x6f8400 (WriteUtlSymbolLarge, 1ch 146 B x2);
//      reads frozen source2/csave_writer.h & source2/tier1/utlvector.h read-only.
// Source 2 CSave with the ISave virtual table in its shipped order. The names of the overloads without a field name end in "Data".

#include <stddef.h>
#include <stdint.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "source2/csave_writer.h"
#include "source2/tier1/utlvector.h"

struct SaveDataMapDesc_t; // csave_header_ops.h
struct EmptyFieldDesc_t;  // crestore_empty_fields.h
class CBaseEntity;

// src: public/isaverestore.h ISave (vtable server.dll:0xef3760)
class ISaveFull {
public:
    virtual void* GetGameSaveRestoreInfo();                                                            // slot 0 (+0x000)
    virtual void SetWritePos(int32_t nPos);                                                            // slot 1 (+0x008)
    virtual bool IsAsync();                                                                            // slot 2 (+0x010)
    virtual int32_t GetWritePos();                                                                     // slot 3 (+0x018)
    virtual void SetWritePosDelta(int32_t nPos);                                                       // slot 4 (+0x020)
    virtual int32_t WriteAll(const void* pLeafObject, void* pLeafMap);                                 // slot 5 (+0x028)
    virtual int32_t WriteFields(const char* pname, const void* pBaseData, void* pMap, void* pFields, int32_t fieldCount); // slot 6 (+0x030)
    virtual void StartUnnamedBlock();                                                                  // slot 7 (+0x038) SDK StartBlock() (no arguments: client.dll:0x8a8fc6)
    virtual void StartBlock(const char* pszName);                                                      // slot 8 (+0x040)
    virtual void EndBlock();                                                                           // slot 9 (+0x048)
    virtual void WriteShort(const char* pname, const int16_t* value, int32_t count);                   // slot 10 (+0x050)
    virtual void WriteShortData(const int16_t* value, int32_t count);                                  // slot 11 (+0x058)
    virtual void WriteInt(const char* pname, const int32_t* value, int32_t count);                     // slot 12 (+0x060)
    virtual void WriteIntData(const int32_t* value, int32_t count);                                    // slot 13 (+0x068)
    virtual void WriteUInt(const char* pname, const uint32_t* value, int32_t count);                   // slot 14 (+0x070)
    virtual void WriteUIntData(const uint32_t* value, int32_t count);                                  // slot 15 (+0x078)
    virtual void WriteInt64(const char* pname, const int64_t* value, int32_t count);                   // slot 16 (+0x080)
    virtual void WriteInt64Data(const int64_t* value, int32_t count);                                  // slot 17 (+0x088)
    virtual void WriteUInt64(const char* pname, const uint64_t* value, int32_t count);                 // slot 18 (+0x090)
    virtual void WriteUInt64Data(const uint64_t* value, int32_t count);                                // slot 19 (+0x098)
    virtual void WriteBool(const char* pname, const bool* value, int32_t count);                       // slot 20 (+0x0a0)
    virtual void WriteBoolData(const bool* value, int32_t count);                                      // slot 21 (+0x0a8)
    virtual void WriteFloat(const char* pname, const float* value, int32_t count);                     // slot 22 (+0x0b0)
    virtual void WriteFloatData(const float* value, int32_t count);                                    // slot 23 (+0x0b8)
    virtual void WriteDouble(const char* pname, const double* value, int32_t count);                   // slot 24 (+0x0c0)
    virtual void WriteDoubleData(const double* value, int32_t count);                                  // slot 25 (+0x0c8)
    virtual void WriteRawData(const char* pname, int32_t size, const void* pData);                     // slot 26 (+0x0d0) SDK WriteData(pname, size, pdata)
    virtual void WriteByteData(const void* value, int32_t count);                                      // slot 27 (+0x0d8)
    virtual void WriteUtlString(const char* pname, const CUtlStringSave* pValue, int32_t count);       // slot 28 (+0x0e0)
    virtual void WriteUtlSymbolLarge(const char* pname, const CUtlStringSave* pValue, int32_t count);  // slot 29 (+0x0e8)
    virtual void WriteString(const char* pname, const char* pValue);                                   // slot 30 (+0x0f0)
    virtual void WriteUtlStringData(const CUtlStringSave* pValue, int32_t count);                      // slot 31 (+0x0f8)
    virtual void WriteUtlSymbolLargeData(const CUtlStringSave* pValue, int32_t count);                 // slot 32 (+0x100)
    // Slots 33.. : a "Data" name is the overload without pname; "One" is the overload for one element by reference.
    virtual void WriteStringData(const char* pValue);                                                  // slot 33 (+0x108)
    virtual void WriteVector(const char* pname, const Vector* value, int32_t count);                   // slot 34 (+0x110)
    virtual void WriteVectorOne(const char* pname, const Vector& value);                               // slot 35 (+0x118)
    virtual void WriteVectorData(const Vector* value, int32_t count);                                  // slot 36 (+0x120)
    virtual void WriteVectorOneData(const Vector& value);                                              // slot 37 (+0x128)
    virtual void WriteVector2D(const char* pname, const Vector2D* value, int32_t count);               // slot 38 (+0x130) guess: type (8-byte element)
    virtual void WriteVector2DOne(const char* pname, const void* value);                               // slot 39 (+0x138)
    virtual void WriteVector2DData(const void* value, int32_t count);                                  // slot 40 (+0x140)
    virtual void WriteVector2DOneData(const void* value);                                              // slot 41 (+0x148)
    virtual void WriteVector4D(const char* pname, const void* value, int32_t count);                   // slot 42 (+0x150) guess: 16-byte element
    virtual void WriteVector4DOne(const char* pname, const void* value);                               // slot 43 (+0x158)
    virtual void WriteVector4DData(const void* value, int32_t count);                                  // slot 44 (+0x160)
    virtual void WriteVector4DOneData(const void* value);                                              // slot 45 (+0x168)
    virtual void WriteQuaternion(const char* pname, const Quaternion* value, int32_t count);           // slot 46 (+0x170)
    virtual void WriteQuaternionOne(const char* pname, const Quaternion& value);                       // slot 47 (+0x178)
    virtual void WriteQuaternionData(const Quaternion* value, int32_t count);                          // slot 48 (+0x180)
    virtual void WriteQuaternionOneData(const Quaternion& value);                                      // slot 49 (+0x188)
    virtual void WriteVMatrix(const char* pname, const CSaveVMatrix* value, int32_t count);            // slot 50 (+0x190)
    virtual void WriteVMatrixData(const CSaveVMatrix* value, int32_t count);                           // slot 51 (+0x198)
    virtual void WriteTransform(const char* pname, const CSaveTransform32* value, int32_t count);      // slot 52 (+0x1a0)
    virtual void WriteTransformData(const CSaveTransform32* value, int32_t count);                     // slot 53 (+0x1a8)
    virtual void VSlot54();                                                                            // slot 54 (+0x1b0) 16-byte element, named
    virtual void VSlot55();                                                                            // slot 55 (+0x1b8) 16-byte element
    virtual void WriteTimeData(const float* value, int32_t count);                                     // slot 56 (+0x1c0)
    virtual void WriteTime(const char* pname, const float* value, int32_t count);                      // slot 57 (+0x1c8)
    virtual void SaveSlot58(); virtual void SaveSlot59(); virtual void SaveSlot60();
    virtual void SaveSlot61(); virtual void SaveSlot62(); virtual void SaveSlot63(); virtual void SaveSlot64();
    virtual void WriteEntityPtrData(CBaseEntity* const* ppEntity, int32_t count);                      // slot 65 (+0x208) SDK WriteEntityPtr(ppEntity, count)
    virtual void WriteEntityPtr(const char* pname, CBaseEntity* const* ppEntity, int32_t count);       // slot 66 (+0x210)
    virtual void SaveSlot67(); virtual void SaveSlot68();
    virtual void SaveSlot69(); virtual void SaveSlot70(); virtual void SaveSlot71(); virtual void SaveSlot72();
    virtual void SaveSlot73(); virtual void SaveSlot74(); virtual void SaveSlot75(); virtual void SaveSlot76();
    virtual void SaveSlot77(); virtual void SaveSlot78();
    virtual void WriteTypedVector(uint8_t nType, const char* pname, const Vector* value, int32_t count); // slot 79 (+0x278) guess: name and first parameter (one byte, passed on)
    virtual void WriteTypedVectorData(uint8_t nType, const Vector* value, int32_t count);                // slot 80 (+0x280) guess: name; the first parameter is not read
    virtual void SaveSlot81(); virtual void SaveSlot82(); virtual void SaveSlot83(); virtual void SaveSlot84();
    virtual void SaveSlot85(); virtual void SaveSlot86(); virtual void SaveSlot87(); virtual void SaveSlot88();
    virtual void SaveSlot89(); virtual void SaveSlot90();
    virtual void SetNetworkedEntity(bool networked); // slot 91, guess: name, server.dll:0x95a271 and 0x95a2a2
};

// src: public SDK game/shared/saverestore.h (BufferField, WriteHeader)
class CSave : public CSaveHeaderWriter, public ISaveFull {
public:
    CUtlVector<int32_t> m_BlockStartStack; // +0x48

    // +0x18 holds the game save/restore info (m_flTime read by CSave::WriteTime, client.dll:0x6fb430);
    // csave_writer.h declares the member as m_pSymbolTable.
    CGameSaveRestoreInfo* GetGameSaveRestoreInfoData() const { return static_cast<CGameSaveRestoreInfo*>(m_pSymbolTable); }

    void WriteHeader(const char* pname, int32_t size);                                                    // server.dll:0x73bc60, client.dll:0x6fb2b0
    int32_t DoWriteAll(const void* pLeafObject, SaveDataMapDesc_t* pLeafMap, SaveDataMapDesc_t* pCurMap); // server.dll:0x73ba40, client.dll:0x6fb090
    bool ShouldSaveField(const void* pData, const EmptyFieldDesc_t* pField);                              // server.dll:0x73b630, client.dll:0x6fac80

    void BufferField(const char* pname, int32_t size, const void* pData)
    {
        WriteHeader(pname, size);
        CSaveHeaderWriter::WriteData(pData, size);
    }

    void StartBlock(const char* pszName) override;
    void WriteShort(const char* pname, const int16_t* value, int32_t count) override;
    void WriteShortData(const int16_t* value, int32_t count) override;
    void WriteInt(const char* pname, const int32_t* value, int32_t count) override;
    void WriteIntData(const int32_t* value, int32_t count) override;
    void WriteInt64(const char* pname, const int64_t* value, int32_t count) override;
    void WriteInt64Data(const int64_t* value, int32_t count) override;
    void WriteBool(const char* pname, const bool* value, int32_t count) override;
    void WriteBoolData(const bool* value, int32_t count) override;
    void WriteRawData(const char* pname, int32_t size, const void* pData) override;
    void WriteUtlString(const char* pname, const CUtlStringSave* pValue, int32_t count) override;
    void WriteUtlSymbolLarge(const char* pname, const CUtlStringSave* pValue, int32_t count) override;
    void WriteString(const char* pname, const char* pValue) override;
    void WriteUtlStringData(const CUtlStringSave* pValue, int32_t count) override;
    void WriteStringData(const char* pValue) override;
    void WriteVector(const char* pname, const Vector* value, int32_t count) override;
    void WriteVectorData(const Vector* value, int32_t count) override;
    void WriteVector2D(const char* pname, const Vector2D* value, int32_t count) override;
    void WriteQuaternion(const char* pname, const Quaternion* value, int32_t count) override;
    void WriteQuaternionData(const Quaternion* value, int32_t count) override;
    void WriteVMatrix(const char* pname, const CSaveVMatrix* value, int32_t count) override;
    void WriteVMatrixData(const CSaveVMatrix* value, int32_t count) override;
    void WriteTransform(const char* pname, const CSaveTransform32* value, int32_t count) override;
    void WriteTransformData(const CSaveTransform32* value, int32_t count) override;
    void WriteTimeData(const float* value, int32_t count) override;
    void WriteTime(const char* pname, const float* value, int32_t count) override;
    void WriteEntityPtrData(CBaseEntity* const* ppEntity, int32_t count) override;
    void WriteEntityPtr(const char* pname, CBaseEntity* const* ppEntity, int32_t count) override;
    void WriteTypedVector(uint8_t nType, const char* pname, const Vector* value, int32_t count) override;
    void WriteTypedVectorData(uint8_t nType, const Vector* value, int32_t count) override;
};
static_assert(offsetof(CSave, m_BlockStartStack) == 0x48, "CSave::m_BlockStartStack");
