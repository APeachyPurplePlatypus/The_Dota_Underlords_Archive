#pragma once
// src: RTTI (.?AVCSave@@ in client.dll & server.dll);
//      reads frozen source2/csave_writer.h & source2/entity2saverestore.h read-only
//      (avoids conflicting with opus56c's header claim on source2/csave_block_ops.h).
// Standalone CSave::WriteTime interface matching the ISave vtable layout (WriteByteData @ 27, WriteTime @ 57).

#include <stddef.h>
#include <stdint.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "source2/csave_writer.h"

class CSaveHeaderTimeExt : public CSaveHeaderWriter {
public:
    void WriteHeader(const char* pname, int32_t size); // src: client.dll:0x6fb2b0, server.dll:0x73bc60
};

// src: public/isaverestore.h ISave (vtable server.dll:0xef3760)
class ISaveTime {
public:
    virtual void* GetGameSaveRestoreInfo();                                                           // slot 0 (+0x000)
    virtual void SetWritePos(int32_t nPos);                                                           // slot 1 (+0x008)
    virtual bool IsAsync();                                                                           // slot 2 (+0x010)
    virtual int32_t GetWritePos();                                                                    // slot 3 (+0x018)
    virtual void SetWritePosDelta(int32_t nPos);                                                      // slot 4 (+0x020)
    virtual int32_t WriteAll(const void* pLeafObject, void* pLeafMap);                                // slot 5 (+0x028)
    virtual int32_t WriteFields(const char* pname, const void* pBaseData, void* pMap, void* pFields, int32_t fieldCount); // slot 6 (+0x030)
    virtual void WriteAllContext(const void* pLeafObject, void* pLeafMap);                            // slot 7 (+0x038)
    virtual void StartBlock(const char* pszName);                                                     // slot 8 (+0x040)
    virtual void EndBlock();                                                                          // slot 9 (+0x048)
    virtual void WriteShort(const char* pname, const int16_t* value, int32_t count);                  // slot 10 (+0x050)
    virtual void WriteShortData(const int16_t* value, int32_t count);                                 // slot 11 (+0x058)
    virtual void WriteInt(const char* pname, const int32_t* value, int32_t count);                    // slot 12 (+0x060)
    virtual void WriteIntData(const int32_t* value, int32_t count);                                   // slot 13 (+0x068)
    virtual void WriteUInt(const char* pname, const uint32_t* value, int32_t count);                  // slot 14 (+0x070)
    virtual void WriteUIntData(const uint32_t* value, int32_t count);                                 // slot 15 (+0x078)
    virtual void WriteInt64(const char* pname, const int64_t* value, int32_t count);                  // slot 16 (+0x080)
    virtual void WriteInt64Data(const int64_t* value, int32_t count);                                 // slot 17 (+0x088)
    virtual void WriteUInt64(const char* pname, const uint64_t* value, int32_t count);                // slot 18 (+0x090)
    virtual void WriteUInt64Data(const uint64_t* value, int32_t count);                               // slot 19 (+0x098)
    virtual void WriteBool(const char* pname, const bool* value, int32_t count);                      // slot 20 (+0x0a0)
    virtual void WriteBoolData(const bool* value, int32_t count);                                     // slot 21 (+0x0a8)
    virtual void WriteFloat(const char* pname, const float* value, int32_t count);                    // slot 22 (+0x0b0)
    virtual void WriteFloatData(const float* value, int32_t count);                                   // slot 23 (+0x0b8)
    virtual void WriteDouble(const char* pname, const double* value, int32_t count);                  // slot 24 (+0x0c0)
    virtual void WriteDoubleData(const double* value, int32_t count);                                 // slot 25 (+0x0c8)
    virtual void WriteRawData(const char* pname, const void* value, int32_t count);                   // slot 26 (+0x0d0)
    virtual void WriteByteData(const void* pdata, int32_t size);                                      // slot 27 (+0x0d8)
    virtual void WriteUtlString(const char* pname, const CUtlStringSave* pValue, int32_t count);      // slot 28 (+0x0e0)
    virtual void WriteUtlSymbolLarge(const char* pname, const CUtlStringSave* pValue, int32_t count); // slot 29 (+0x0e8)
    virtual void WriteString(const char* pname, const char* pValue);                                  // slot 30 (+0x0f0)
    virtual void WriteUtlStringData(const CUtlStringSave* pValue, int32_t count);                     // slot 31 (+0x0f8)
    virtual void WriteUtlSymbolLargeData(const CUtlStringSave* pValue, int32_t count);                // slot 32 (+0x100)
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void WriteTime(const char* pname, const float* value, int32_t count);                     // slot 57 (+0x1c8)
};

// MI mirrors CSave (CSaveHeaderWriter 0x40 B + secondary ISave interface at +0x40).
class CSaveTimeOps : public CSaveHeaderTimeExt, public ISaveTime {
public:
    void WriteTime(const char* pname, const float* data, int32_t count) override; // client.dll:0x6fb430, server.dll:0x73bde0 (3ch, 287 B)
};
