// src: RTTI (.?AVCSave@@, 20+ open typed field writers & block helpers in client.dll & server.dll)
// Reconstructed Source 2 CSave::Write* inline-data writers, CHAININFO array writers, Alloc/ClearBlockHeader (client.dll:0x6f7b70..0x6fb7f0).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#include <stddef.h>
#include <stdint.h>
#include <string.h>

__declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning

struct Vector3f { float x, y, z; };
struct Vector4f { float x, y, z, w; };
struct Transform32 { float m[8]; };
struct matrix3x4_t { float m[3][4]; };
struct VMatrix { float m[4][4]; };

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
static_assert(offsetof(CGameSaveRestoreInfo, m_nTickCount) == 0x314, "m_nTickCount offset");

class IAllocatorSub {
public:
    virtual void v0();
    virtual void v1();
    virtual void* Alloc(size_t nSize, const char* pszTag, int nFlags); // +0x10
    virtual void Free(void* pMem);                                     // +0x18
};

struct GlobalAllocatorHolder {
    void* m_pPrimary;
    IAllocatorSub m_Sub; // +0x08
};
extern GlobalAllocatorHolder* g_pSaveAllocator; // src: client.dll:0x111bc20

struct CSaveRestoreData {
    void* m_pBaseData;   // +0x00
    uint8_t* m_pCurrent; // +0x08
    int32_t m_nOffset;   // +0x10
    int32_t m_nSize;     // +0x14
};
static_assert(offsetof(CSaveRestoreData, m_pCurrent) == 0x08, "m_pCurrent offset");
static_assert(offsetof(CSaveRestoreData, m_nOffset) == 0x10, "m_nOffset offset");
static_assert(offsetof(CSaveRestoreData, m_nSize) == 0x14, "m_nSize offset");

class CSaveHeaderWriter {
public:
    virtual ~CSaveHeaderWriter();
    void* m_pOwner;                   // +0x08
    CSaveRestoreData* m_pSaveData;    // +0x10 (-0x30 from ISave at +0x40)
    CGameSaveRestoreInfo* m_pGlobals; // +0x18 (-0x28 from ISave at +0x40)
    void* m_pBlockHeader;             // +0x20 (-0x20 from ISave at +0x40)
    void* m_pEntityTable;
    void* m_pCurrentField;
    void* m_pGameSaveRestoreBlockSet;

    void WriteHeader(const char* pszName, int nSize); // src: client.dll:0x6fb2b0

    inline void WriteDataRaw(const void* pSrc, int nBytes) {
        CSaveRestoreData* pData = m_pSaveData;
        if (!pData) {
            return;
        }
        int nSize = pData->m_nSize;
        if (nBytes > nSize - pData->m_nOffset) {
            pData->m_nOffset = nSize;
            Warning("Save/Restore overflow!\n");
            return;
        }
        memcpy(pData->m_pCurrent, pSrc, static_cast<size_t>(nBytes));
        pData->m_pCurrent += nBytes;
        pData->m_nOffset += nBytes;
    }

    inline void WriteHeaderAndData(const char* pszName, const void* pSrc, int nBytes) {
        WriteHeader(pszName, nBytes);
        WriteDataRaw(pSrc, nBytes);
    }
};
static_assert(offsetof(CSaveHeaderWriter, m_pSaveData) == 0x10, "m_pSaveData offset");
static_assert(offsetof(CSaveHeaderWriter, m_pGlobals) == 0x18, "m_pGlobals offset");
static_assert(offsetof(CSaveHeaderWriter, m_pBlockHeader) == 0x20, "m_pBlockHeader offset");
static_assert(sizeof(CSaveHeaderWriter) == 0x40, "CSaveHeaderWriter size");

class ISave {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual int GetWritePos() const;             // slot 3 (+0x18)
    virtual void SetWritePos(int pos);           // slot 4 (+0x20)
    virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26();
    virtual void WriteRawBytes(const void* pSrc, int nBytes); // slot 27 (+0xd8)
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32();
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52();
    virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56();
    virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68();
    virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72();
    virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76();
    virtual void v77(); virtual void v78(); virtual void v79();
    virtual void WriteVectorFlaggedData(bool bFlag, const Vector3f* value, int count); // slot 80 (+0x280)

    virtual void AllocBlockHeader(size_t nSize) = 0;
    virtual void ClearBlockHeader() = 0;
    virtual void WriteStringData(const char* pstring) = 0;
    virtual void WriteRawNamed(const char* pname, int size, const char* pdata) = 0;
    virtual void WriteShort(const char* pname, const int16_t* value, int count) = 0;
    virtual void WriteInt(const char* pname, const int32_t* value, int count) = 0;
    virtual void WriteInt64(const char* pname, const int64_t* value, int count) = 0;
    virtual void WriteBool(const char* pname, const bool* value, int count) = 0;
    virtual void WriteString(const char* pname, const char* pstring) = 0;
    virtual void WriteVectorInline(const char* pname, const Vector3f* value, int count) = 0;
    virtual void WriteDoubleInline(const char* pname, const double* value, int count) = 0;
    virtual void WriteVector4Inline(const char* pname, const Vector4f* value, int count) = 0;
    virtual void WriteTransform32Inline(const char* pname, const Transform32* value, int count) = 0;
    virtual void WriteVMatrixInline(const char* pname, const VMatrix* value, int count) = 0;
    virtual void WriteVMatrixDataLoop(const VMatrix* value, int count) = 0;
    virtual void WriteMatrix3x4DataLoop(const matrix3x4_t* value, int count) = 0;
    virtual void WriteVectorFlagged(bool bFlag, const char* pname, const Vector3f* value, int count) = 0;
    virtual void WriteVectorFlaggedDataImpl(bool bFlag, const Vector3f* value, int count) = 0;
    virtual void WriteTickData(const int32_t* value, int count) = 0;
    virtual void WritePositionVectorDataLoop(const Vector3f* value, int count) = 0;
};

class CSave : public CSaveHeaderWriter, public ISave {
public:
    // client.dll:0x6f7b70 (46 B)
    virtual void AllocBlockHeader(size_t nSize) override {
        m_pBlockHeader = g_pSaveAllocator->m_Sub.Alloc(nSize, "CSave", 0);
    }

    // client.dll:0x6f7ba0 (63 B)
    virtual void ClearBlockHeader() override {
        if (m_pBlockHeader) {
            g_pSaveAllocator->m_Sub.Free(m_pBlockHeader);
        }
        m_pBlockHeader = nullptr;
    }

    // client.dll:0x6f7de0 (80 B + CHAININFO)
    virtual void WriteStringData(const char* pstring) override {
        WriteDataRaw(pstring, static_cast<int>(strlen(pstring)) + 1);
    }

    // client.dll:0x6f80d0 (123 B)
    virtual void WriteRawNamed(const char* pname, int size, const char* pdata) override {
        WriteHeaderAndData(pname, pdata, size);
    }

    // client.dll:0x6f8150 (127 B, stride 2)
    virtual void WriteShort(const char* pname, const int16_t* value, int count) override {
        WriteHeaderAndData(pname, value, count * static_cast<int>(sizeof(int16_t)));
    }

    // client.dll:0x6f81d0 (131 B, stride 4)
    virtual void WriteInt(const char* pname, const int32_t* value, int count) override {
        WriteHeaderAndData(pname, value, count * static_cast<int>(sizeof(int32_t)));
    }

    // client.dll:0x6f8260 (131 B, stride 8)
    virtual void WriteInt64(const char* pname, const int64_t* value, int count) override {
        WriteHeaderAndData(pname, value, count * static_cast<int>(sizeof(int64_t)));
    }

    // client.dll:0x6f82f0 (123 B, stride 1)
    virtual void WriteBool(const char* pname, const bool* value, int count) override {
        WriteHeaderAndData(pname, value, count);
    }

    // client.dll:0x6f8370 (144 B)
    virtual void WriteString(const char* pname, const char* pstring) override {
        int nLen = static_cast<int>(strlen(pstring)) + 1;
        WriteHeaderAndData(pname, pstring, nLen);
    }

    // client.dll:0x6f8550 (130 B, stride 12)
    virtual void WriteVectorInline(const char* pname, const Vector3f* value, int count) override {
        WriteHeader(pname, count * static_cast<int>(sizeof(Vector3f)));
        WriteDataRaw(value, count * static_cast<int>(sizeof(Vector3f)));
    }

    // client.dll:0x6f85f0 (131 B, stride 8)
    virtual void WriteDoubleInline(const char* pname, const double* value, int count) override {
        WriteHeader(pname, count * static_cast<int>(sizeof(double)));
        WriteDataRaw(value, count * static_cast<int>(sizeof(double)));
    }

    // client.dll:0x6f8690 (129 B, stride 16)
    virtual void WriteVector4Inline(const char* pname, const Vector4f* value, int count) override {
        WriteHeader(pname, count * static_cast<int>(sizeof(Vector4f)));
        WriteDataRaw(value, count * static_cast<int>(sizeof(Vector4f)));
    }

    // client.dll:0x6f8ab0 (129 B, stride 32)
    virtual void WriteTransform32Inline(const char* pname, const Transform32* value, int count) override {
        WriteHeader(pname, count * static_cast<int>(sizeof(Transform32)));
        WriteDataRaw(value, count * static_cast<int>(sizeof(Transform32)));
    }

    // client.dll:0x6f87a0 (129 B, stride 64)
    virtual void WriteVMatrixInline(const char* pname, const VMatrix* value, int count) override {
        WriteHeader(pname, count * static_cast<int>(sizeof(VMatrix)));
        WriteDataRaw(value, count * static_cast<int>(sizeof(VMatrix)));
    }

    // client.dll:0x6f8830 (19 B + 122 B CHAININFO + epilogue)
    virtual void WriteVMatrixDataLoop(const VMatrix* value, int count) override {
        for (int i = 0; i < count; ++i) {
            WriteDataRaw(&value[i], static_cast<int>(sizeof(VMatrix)));
        }
    }

    // client.dll:0x6f8910 (15 B + 117 B CHAININFO + epilogue)
    virtual void WriteMatrix3x4DataLoop(const matrix3x4_t* value, int count) override {
        for (int i = 0; i < count; ++i) {
            WriteDataRaw(&value[i], static_cast<int>(sizeof(matrix3x4_t)));
        }
    }

    // client.dll:0x6f8bc0 (99 B -> +0x280)
    virtual void WriteVectorFlagged(bool bFlag, const char* pname, const Vector3f* value, int count) override {
        WriteHeader(pname, count * static_cast<int>(sizeof(Vector3f)));
        WriteVectorFlaggedData(bFlag, value, count);
    }

    // client.dll:0x6f8b40 (75 B + CHAININFO)
    virtual void WriteVectorFlaggedDataImpl(bool, const Vector3f* value, int count) override {
        WriteDataRaw(value, count * static_cast<int>(sizeof(Vector3f)));
    }

    // client.dll:0x6fb6b0 (19 B + 94 B CHAININFO + epilogue)
    virtual void WriteTickData(const int32_t* value, int count) override {
        int baseTick = m_pGlobals->m_nTickCount;
        for (int i = 0; i < count; ++i) {
            int32_t v = (value[i] == -1) ? 0x7ffffffc : (value[i] - baseTick);
            WriteRawBytes(&v, sizeof(v));
        }
    }

    // client.dll:0x6fb7a0 (15 B + 63 B CHAININFO + epilogue)
    virtual void WritePositionVectorDataLoop(const Vector3f* value, int count) override {
        for (int i = 0; i < count; ++i) {
            WriteRawBytes(&value[i], sizeof(Vector3f));
        }
    }
};

CSave* CreateSaveFields() {
    return new CSave();
}
