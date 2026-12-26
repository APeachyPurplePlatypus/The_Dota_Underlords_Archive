// src: RTTI (.?AVCSave@@ & .?AVCRestore@@ in client.dll & server.dll;
//      str "Restore underflow!\n" @ 0xe4c110; imp:tier0.dll!Warning, imp:tier0.dll!_V_strncpy)
// Reconstructed Source 2 CSave (1 RVA x 2 DLLs) & CRestore (4 RVAs x 2 DLLs) straight-line methods:
//   CSave: WriteAll (0x7361d0 / 0x782880, 113 B).
//   CRestore: ReadString (0x6fd550 / 0x73df00, 155 B), ReadUtlStringArray (0x6fd700 / 0x73e0b0, 201 B),
//     ReadShort (0x735340 / 0x781ad0, 25 B), ReadAll (0x736160 / 0x782810, 97 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include <string.h>

extern "C" {
__declspec(dllimport) void Warning(const char* pMsg, ...);
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);
}

struct CSaveUtlString {
    char* m_pString;
    void Set(const char* pszValue); // src: client.dll:0xbf7c40
};

struct SaveTypeDescription_t;

struct SaveDataMap_t {
    SaveTypeDescription_t* dataDesc; // +0x00
    int32_t dataNumFields;           // +0x08
    const char* dataClassName;       // +0x10
    SaveDataMap_t* baseMap;          // +0x18
};
static_assert(offsetof(SaveDataMap_t, baseMap) == 0x18, "SaveDataMap_t::baseMap offset");

struct CSaveRestoreBufferData {
    char* pBaseData;       // +0x00
    char* pCurrentData;    // +0x08
    int32_t size;          // +0x10
    int32_t bufferSize;    // +0x14
    int32_t tokenCount;    // +0x18
    char** pTokens;        // +0x20
};

class CSaveRestoreBufferBase {
public:
    virtual ~CSaveRestoreBufferBase();  // +0x00 (makes base polymorphic so ISave/IRestore sits at +0x40)
    void* m_pSaveHelper;                // +0x08
    CSaveRestoreBufferData* m_pdata;    // +0x10 (ISave/IRestore -0x30)
    void* m_pTable;                     // +0x18
    void* m_pGameSaveRestore;           // +0x20
    void* m_pEntityInfo;                // +0x28
    void* m_pSymbolTable;               // +0x30
    uint8_t m_OpaqueBaseTail[0x08];     // +0x38..+0x40 // RULE-EXCEPTION: filler-member, opaque CSaveRestoreBufferBase tail before ISave/IRestore (+0x40)

    int32_t WriteAllRecursive(const void* pLeafObject, SaveDataMap_t* pLeafMap, SaveDataMap_t* pBaseMap); // src: client.dll:0x6fb090
    int32_t ReadAllRecursive(void* pLeafObject, SaveDataMap_t* pLeafMap, SaveDataMap_t* pBaseMap);        // src: client.dll:0x6fcf60

    const char* BufferPointer() const {
        if (!m_pdata) {
            return nullptr;
        }
        return m_pdata->pCurrentData;
    }

    void BufferSkipBytes(int32_t bytes) {
        CSaveRestoreBufferData* pData = m_pdata;
        if (!pData) {
            return;
        }
        int32_t avail = pData->bufferSize - pData->size;
        if (avail == 0) {
            return;
        }
        if (bytes > avail) {
            pData->size = pData->bufferSize;
            Warning("Restore underflow!\n");
            return;
        }
        pData->pCurrentData += bytes;
        pData->size += bytes;
    }
};
static_assert(sizeof(CSaveRestoreBufferBase) == 0x40, "CSaveRestoreBufferBase size");

class ISave {
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual int32_t GetWritePos(); // slot 3 (+0x18)
    virtual void SetWritePos(int32_t pos); // slot 4 (+0x20)
    virtual void v05();
    virtual int32_t WriteFields(const char* pname, const void* pBaseData, SaveDataMap_t* pMap, SaveTypeDescription_t* pFields, int32_t fieldCount); // slot 6 (+0x30)
    virtual int32_t WriteAll(const void* pLeafObject, SaveDataMap_t* pLeafMap); // slot 7 (+0x38)
};

class CSave : public CSaveRestoreBufferBase, public ISave {
public:
    virtual int32_t WriteAll(const void* pLeafObject, SaveDataMap_t* pLeafMap) override;
};

// client.dll:0x7361d0 (113 B), server.dll:0x782880 (113 B)
int32_t CSave::WriteAll(const void* pLeafObject, SaveDataMap_t* pLeafMap) {
    if (pLeafMap->baseMap) {
        if (!WriteAllRecursive(pLeafObject, pLeafMap, pLeafMap->baseMap)) {
            return 0;
        }
    }
    return WriteFields(pLeafMap->dataClassName, pLeafObject, pLeafMap, pLeafMap->dataDesc, pLeafMap->dataNumFields);
}

class IRestore {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual int32_t ReadFields(const char* pname, void* pBaseData, SaveDataMap_t* pMap, SaveTypeDescription_t* pFields, int32_t fieldCount); // slot 5 (+0x28)
    virtual void ReadAll(void* pLeafObject, SaveDataMap_t* pLeafMap); // slot 6 (+0x30)
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void ReadShortInto(int16_t* pOut); // slot 11 (+0x58)
    virtual void ReadString(char* pDest, int32_t nSizeDest, int32_t nSizeSrc);
    virtual int32_t ReadUtlStringArray(const char* pname, CSaveUtlString* pStrings, int32_t count, int32_t nBytes);
    virtual uint16_t ReadShort();
};

class CRestore : public CSaveRestoreBufferBase, public IRestore {
public:
    virtual void ReadString(char* pDest, int32_t nSizeDest, int32_t nSizeSrc) override;
    virtual int32_t ReadUtlStringArray(const char* pname, CSaveUtlString* pStrings, int32_t count, int32_t nBytes) override;
    virtual uint16_t ReadShort() override;
    virtual void ReadAll(void* pLeafObject, SaveDataMap_t* pLeafMap) override;
};

// client.dll:0x6fd550 (155 B), server.dll:0x73df00 (155 B)
void CRestore::ReadString(char* pDest, int32_t nSizeDest, int32_t nSizeSrc) {
    CSaveRestoreBufferData* pData = m_pdata;
    const char* pSrc;
    if (!pData) {
        pSrc = nullptr;
    } else {
        pSrc = pData->pCurrentData;
    }
    if (nSizeSrc == 0) {
        nSizeSrc = static_cast<int32_t>(strlen(pSrc)) + 1;
    }
    if (pData) {
        int32_t avail = pData->bufferSize - pData->size;
        if (avail != 0) {
            if (nSizeSrc > avail) {
                pData->size = pData->bufferSize;
                Warning("Restore underflow!\n");
            } else {
                pData->pCurrentData += nSizeSrc;
                pData->size += nSizeSrc;
            }
        }
    }
    _V_strncpy(pDest, pSrc, nSizeDest);
}

// client.dll:0x6fd700 (201 B), server.dll:0x73e0b0 (201 B)
int32_t CRestore::ReadUtlStringArray(const char* pname, CSaveUtlString* pStrings, int32_t count, int32_t nBytes) {
    (void)pname;
    const char* pCur = BufferPointer();
    const char* pEnd = pCur + nBytes;
    int32_t i = 0;
    for (; i < count && pCur < pEnd; ++i) {
        pStrings[i].Set(pCur);
        while (*pCur != '\0') {
            ++pCur;
        }
        ++pCur;
    }
    BufferSkipBytes(nBytes);
    return i;
}

// client.dll:0x735340 (25 B), server.dll:0x781ad0 (25 B)
uint16_t CRestore::ReadShort() {
    int16_t val;
    ReadShortInto(&val);
    return static_cast<uint16_t>(val);
}

// client.dll:0x736160 (97 B), server.dll:0x782810 (97 B)
void CRestore::ReadAll(void* pLeafObject, SaveDataMap_t* pLeafMap) {
    if (pLeafMap->baseMap) {
        if (!ReadAllRecursive(pLeafObject, pLeafMap, pLeafMap->baseMap)) {
            return;
        }
    }
    ReadFields(pLeafMap->dataClassName, pLeafObject, pLeafMap, pLeafMap->dataDesc, pLeafMap->dataNumFields);
}
