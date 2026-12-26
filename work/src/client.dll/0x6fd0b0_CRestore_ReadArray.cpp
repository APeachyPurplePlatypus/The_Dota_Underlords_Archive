// src: RTTI (.?AVCRestore@@, 22+ open typed reader virtuals in client.dll & server.dll)
// Reconstructed Source 2 CRestore::Read* methods (client.dll:0x6fc800..0x6ffd50 & 0x71ef80..0x71f240).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3 /fp:fast`)

#include <float.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning
extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen); // src: imp:tier0.dll!_V_strncpy

struct Vector3f { float x, y, z; };
struct Vector4f { float x, y, z, w; };
struct Transform32 { float m[8]; };
struct matrix3x4_t { float m[3][4]; };
struct VMatrix { float m[4][4]; };

struct SaveRestoreHeader_t {
    uint16_t size;
    uint16_t symbol;
};
static_assert(sizeof(SaveRestoreHeader_t) == 4, "SaveRestoreHeader_t size");

struct datamap_t {
    void* dataDesc;            // +0x00
    int32_t dataNumFields;     // +0x08
    const char* dataClassName; // +0x10
    datamap_t* baseMap;        // +0x18
};
static_assert(offsetof(datamap_t, dataNumFields) == 0x08, "dataNumFields offset");
static_assert(offsetof(datamap_t, dataClassName) == 0x10, "dataClassName offset");
static_assert(offsetof(datamap_t, baseMap) == 0x18, "baseMap offset");

struct CSaveRestoreData {
    void* m_pBaseData;   // +0x00
    uint8_t* m_pCurrent; // +0x08
    int32_t m_nOffset;   // +0x10
    int32_t m_nSize;     // +0x14

    inline void ReadBytes(void* pOutput, int nSize) {
        int nAvail = m_nSize - m_nOffset;
        if (nAvail == 0) {
            return;
        }
        if (nSize > nAvail) {
            m_nOffset = m_nSize;
            Warning("Restore underflow!\n");
            return;
        }
        if (pOutput) {
            memcpy(pOutput, m_pCurrent, static_cast<size_t>(nSize));
        }
        m_pCurrent += nSize;
        m_nOffset += nSize;
    }
};
static_assert(offsetof(CSaveRestoreData, m_pCurrent) == 0x08, "m_pCurrent offset");
static_assert(offsetof(CSaveRestoreData, m_nOffset) == 0x10, "m_nOffset offset");
static_assert(offsetof(CSaveRestoreData, m_nSize) == 0x14, "m_nSize offset");

// Source 2 CGameSaveRestoreInfo (three 256-char map/landmark name buffers followed by landmark offset, time, and tick count)
struct CGameSaveRestoreInfo {
    char m_szCurrentMapName[256];  // +0x000
    char m_szLandmarkName[256];    // +0x100
    char m_szPreviousMapName[256]; // +0x200
    Vector3f m_vecLandmarkOffset;  // +0x300
    int32_t m_nLandmarkModelIndex; // +0x30c
    float m_flTime;                // +0x310
    int32_t m_nTickCount;          // +0x314
};
static_assert(offsetof(CGameSaveRestoreInfo, m_flTime) == 0x310, "m_flTime offset");
static_assert(offsetof(CGameSaveRestoreInfo, m_nTickCount) == 0x314, "m_nTickCount offset");

class CSaveRestoreHeaderBase {
public:
    virtual ~CSaveRestoreHeaderBase();
    void* m_pOwner;                   // +0x08
    CSaveRestoreData* m_pSaveData;    // +0x10 (-0x30 from IRestore at +0x40)
    CGameSaveRestoreInfo* m_pGlobals; // +0x18 (-0x28 from IRestore at +0x40)
    void* m_pBlockHeader;             // +0x20
    void* m_pEntityTable;             // +0x28
    void* m_pCurrentField;            // +0x30
    void* m_pGameSaveRestoreBlockSet; // +0x38

    inline void BufferReadBytes(void* pOutput, int nSize) {
        if (m_pSaveData) {
            m_pSaveData->ReadBytes(pOutput, nSize);
        }
    }

    inline void BufferSkipBytes(int nSize) {
        BufferReadBytes(nullptr, nSize);
    }
};
static_assert(offsetof(CSaveRestoreHeaderBase, m_pSaveData) == 0x10, "m_pSaveData offset");
static_assert(offsetof(CSaveRestoreHeaderBase, m_pGlobals) == 0x18, "m_pGlobals offset");
static_assert(sizeof(CSaveRestoreHeaderBase) == 0x40, "CSaveRestoreHeaderBase size");

class IRestore {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4();
    virtual int ReadFields(const char* pname, void* pBaseData, datamap_t* pRootMap, void* pFields, int fieldCount); // slot 5 (+0x28)
    virtual void v6(); virtual void v7();
    virtual void ReadHeaderName(char* pName) = 0;                               // slot 8 (+0x40)
    virtual void ReadHeader(SaveRestoreHeader_t* pHeader) = 0;                  // slot 9 (+0x48)
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual const char* StringFromHeaderSymbol(int symbol);                     // slot 13 (+0x68)
    virtual void v14();
    virtual uint16_t ReadShortSingle() = 0;                                     // slot 15 (+0x78)
    virtual int ReadInt(int32_t* pValue, int count, int nBytesAvailable) = 0;   // slot 16 (+0x80)
    virtual int32_t ReadIntSingle() = 0;                                        // slot 17 (+0x88)
    virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual int ReadPositionVectorNamed(const char* pname, Vector3f* pValue, int count, int nBytesAvailable); // slot 32 (+0x100)
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38();
    virtual int ReadFloatArray(float* pValue, int count, int nBytesAvailable);  // slot 39 (+0x138)

    virtual int ReadShort(int16_t* pValue, int count, int nBytesAvailable) = 0;
    virtual int ReadByte(uint8_t* pValue, int count, int nBytesAvailable) = 0;
    virtual int ReadInt64(int64_t* pValue, int count, int nBytesAvailable) = 0;
    virtual int64_t ReadInt64Named(const char* pname, int64_t* pValue, int count, int nBytesAvailable) = 0;
    virtual int ReadByteNamed(const char* pname, uint8_t* pValue, int count, int nBytesAvailable) = 0;
    virtual int ReadDoubleNamed(const char* pname, double* pValue, int count, int nBytesAvailable) = 0;
    virtual int ReadVectorNamed(const char* pname, Vector3f* pValue, int count, int nBytesAvailable) = 0;
    virtual int ReadVector4Named(const char* pname, Vector4f* pValue, int count, int nBytesAvailable) = 0;
    virtual int ReadTransform32Named(const char* pname, Transform32* pValue, int count, int nBytesAvailable) = 0;
    virtual int ReadMatrix3x4Named(const char* pname, matrix3x4_t* pValue, int count, int nBytesAvailable) = 0;
    virtual int ReadVMatrixNamed(const char* pname, VMatrix* pValue, int count, int nBytesAvailable) = 0;
    virtual int64_t ReadInt64Single() = 0;
    virtual int ReadDoubleSingle(double* pValue) = 0;
    virtual int ReadVector4Single(Vector4f* pValue) = 0;
    virtual int ReadTime(const char* pname, float* pValue, int count, int nBytesAvailable) = 0;
    virtual int ReadTick(const char* pname, int32_t* pValue, int count, int nBytesAvailable) = 0;
    virtual int ReadPositionVectorSingle(Vector3f* pValue) = 0;
    virtual void SkipHeader() = 0;
};

class CRestore : public CSaveRestoreHeaderBase, public IRestore {
public:
    template <typename T>
    inline int ReadArrayImpl(T* pValue, int count, int nBytesAvailable) {
        int nBytes = count * static_cast<int>(sizeof(T));
        if (nBytesAvailable != 0) {
            nBytes = (nBytes < nBytesAvailable) ? nBytes : nBytesAvailable;
        }
        BufferReadBytes(pValue, nBytes);
        if (nBytes < nBytesAvailable) {
            BufferSkipBytes(nBytesAvailable - nBytes);
        }
        return static_cast<int>(nBytes / sizeof(T));
    }

    // client.dll:0x6fd0b0, server.dll:0x73da60 (225 B, stride 4)
    virtual int ReadInt(int32_t* pValue, int count, int nBytesAvailable) override {
        return ReadArrayImpl(pValue, count, nBytesAvailable);
    }

    // client.dll:0x6fcfd0, server.dll:0x73d980 (220 B, stride 2)
    virtual int ReadShort(int16_t* pValue, int count, int nBytesAvailable) override {
        return ReadArrayImpl(pValue, count, nBytesAvailable);
    }

    // client.dll:0x6fd290, server.dll:0x73dc40 (215 B, stride 1)
    virtual int ReadByte(uint8_t* pValue, int count, int nBytesAvailable) override {
        return ReadArrayImpl(pValue, count, nBytesAvailable);
    }

    // client.dll:0x6fd380, server.dll:0x73dd30 (225 B, stride 8)
    virtual int ReadInt64(int64_t* pValue, int count, int nBytesAvailable) override {
        return ReadArrayImpl(pValue, count, nBytesAvailable);
    }

    // client.dll:0x6fd1a0, server.dll:0x73db50 (228 B, named stride 8 returning int64_t)
    virtual int64_t ReadInt64Named(const char*, int64_t* pValue, int count, int nBytesAvailable) override {
        return ReadArrayImpl(pValue, count, nBytesAvailable);
    }

    // client.dll:0x6fd470, server.dll:0x73de20 (216 B, named stride 1)
    virtual int ReadByteNamed(const char*, uint8_t* pValue, int count, int nBytesAvailable) override {
        return ReadArrayImpl(pValue, count, nBytesAvailable);
    }

    // client.dll:0x6fd8d0, server.dll:0x73e280 (226 B, named stride 8 returning int)
    virtual int ReadDoubleNamed(const char*, double* pValue, int count, int nBytesAvailable) override {
        return ReadArrayImpl(pValue, count, nBytesAvailable);
    }

    // client.dll:0x71f070 (239 B, named stride 12)
    virtual int ReadVectorNamed(const char*, Vector3f* pValue, int count, int nBytesAvailable) override {
        return ReadArrayImpl(pValue, count, nBytesAvailable);
    }

    // client.dll:0x6fda30, server.dll:0x73e3e0 (224 B, named stride 16)
    virtual int ReadVector4Named(const char*, Vector4f* pValue, int count, int nBytesAvailable) override {
        return ReadArrayImpl(pValue, count, nBytesAvailable);
    }

    // client.dll:0x71f160 (223 B, named stride 32)
    virtual int ReadTransform32Named(const char*, Transform32* pValue, int count, int nBytesAvailable) override {
        return ReadArrayImpl(pValue, count, nBytesAvailable);
    }

    // client.dll:0x6fdd40, server.dll:0x73e6f0 (240 B, named stride 48)
    virtual int ReadMatrix3x4Named(const char*, matrix3x4_t* pValue, int count, int nBytesAvailable) override {
        return ReadArrayImpl(pValue, count, nBytesAvailable);
    }

    // client.dll:0x6fdb10, server.dll:0x73e4c0 (224 B, named stride 64)
    virtual int ReadVMatrixNamed(const char*, VMatrix* pValue, int count, int nBytesAvailable) override {
        return ReadArrayImpl(pValue, count, nBytesAvailable);
    }

    // client.dll:0x6fc800, server.dll:0x73d1b0 (70 B)
    virtual void ReadHeaderName(char* pName) override {
        SaveRestoreHeader_t hdr;
        ReadHeader(&hdr);
        const char* pszSym = StringFromHeaderSymbol(hdr.symbol);
        _V_strncpy(pName, pszSym, 32);
    }

    // client.dll:0x6fcdb0, server.dll:0x73d760 (132 B)
    virtual void ReadHeader(SaveRestoreHeader_t* pHeader) override {
        if (pHeader) {
            pHeader->size = ReadShortSingle();
            pHeader->symbol = ReadShortSingle();
        } else {
            BufferSkipBytes(sizeof(SaveRestoreHeader_t));
        }
    }

    // client.dll:0x6fce40 (92 B)
    virtual uint16_t ReadShortSingle() override {
        uint16_t tmp = 0;
        BufferReadBytes(&tmp, sizeof(tmp));
        return tmp;
    }

    // client.dll:0x6fcea0, server.dll:0x73d850 (84 B)
    virtual int32_t ReadIntSingle() override {
        int32_t tmp = 0;
        BufferReadBytes(&tmp, sizeof(tmp));
        return tmp;
    }

    // client.dll:0x6fcf00, server.dll:0x73d8b0 (85 B)
    virtual int64_t ReadInt64Single() override {
        int64_t tmp = 0;
        BufferReadBytes(&tmp, sizeof(tmp));
        return tmp;
    }

    // client.dll:0x6fd860, server.dll:0x73e210 (101 B)
    virtual int ReadDoubleSingle(double* pValue) override {
        BufferReadBytes(pValue, sizeof(double));
        return 1;
    }

    // client.dll:0x6fd9c0, server.dll:0x73e370 (101 B)
    virtual int ReadVector4Single(Vector4f* pValue) override {
        BufferReadBytes(pValue, sizeof(Vector4f));
        return 1;
    }

    // client.dll:0x6ffb70 (358 B)
    virtual int ReadTime(const char*, float* pValue, int count, int nBytesAvailable) override {
        float baseTime = m_pGlobals->m_flTime;
        int nRead = ReadFloatArray(pValue, count, nBytesAvailable);
        for (int i = nRead - 1; i >= 0; --i) {
            if (pValue[i] == -FLT_MAX * 0.5f) {
                pValue[i] = 0.0f;
            } else if (pValue[i] != -FLT_MAX && pValue[i] != FLT_MAX) {
                pValue[i] += baseTime;
            }
        }
        return nRead;
    }

    // client.dll:0x6ffce0 (106 B)
    virtual int ReadTick(const char*, int32_t* pValue, int count, int nBytesAvailable) override {
        int baseTick = m_pGlobals->m_nTickCount + 1;
        int nRead = ReadInt(pValue, count, nBytesAvailable);
        for (int i = nRead - 1; i >= 0; --i) {
            if (pValue[i] != 0x7ffffffc) {
                pValue[i] += baseTick;
            } else {
                pValue[i] = -1;
            }
        }
        return nRead;
    }

    // client.dll:0x6ffd50 (42 B)
    virtual int ReadPositionVectorSingle(Vector3f* pValue) override {
        return ReadPositionVectorNamed("position", pValue, 1, sizeof(Vector3f));
    }

    // client.dll:0x6fc850 (20 B)
    virtual void SkipHeader() override {
        char szName[32];
        ReadHeaderName(szName);
    }

    int DoReadAll(void* pLeafObject, datamap_t* pLeafMap, datamap_t* pCurMap);
};

// client.dll:0x6fcf60 (107 B)
int CRestore::DoReadAll(void* pLeafObject, datamap_t* pLeafMap, datamap_t* pCurMap) {
    if (pCurMap->baseMap) {
        int status = DoReadAll(pLeafObject, pLeafMap, pCurMap->baseMap);
        if (!status) {
            return 0;
        }
    }
    return ReadFields(pCurMap->dataClassName, pLeafObject, pLeafMap, pCurMap->dataDesc, pCurMap->dataNumFields);
}

CRestore* CreateRestore() {
    return new CRestore();
}
