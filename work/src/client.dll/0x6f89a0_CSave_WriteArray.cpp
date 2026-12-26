// src: RTTI (.?AVCSave@@, 8+ identical-shape named array writer virtuals in client.dll & server.dll)
// Reconstructed Source 2 CSave::Write*(const char* pname, const T* value, int count) (client.dll:0x6f89a0, 75 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29`)

#include <stddef.h>
#include <stdint.h>
#include <string.h>

__declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning

struct Vector3f { float x, y, z; };
struct Vector4f { float x, y, z, w; };
struct QAngle3f { float x, y, z; };
struct Transform32 { float m[8]; };
struct matrix3x4_t { float m[3][4]; };
struct VMatrix { float m[4][4]; };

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
    void* m_pOwner;
    CSaveRestoreData* m_pSaveData; // +0x10 (offset -0x30 from ISave at +0x40)
    void* m_pSymbolTable;
    void* m_pBlockHeader;
    void* m_pEntityTable;
    void* m_pCurrentField;
    void* m_pGameSaveRestoreBlockSet;

    void WriteHeader(const char* pszName, int nSize); // src: client.dll:0x6fb2b0

    inline void WriteData(const void* pSrc, int nBytes) {
        CSaveRestoreData* pData = m_pSaveData;
        if (!pData) {
            return;
        }
        int nSize = pData->m_nSize;
        if (nBytes > nSize - pData->m_nOffset) {
            pData->m_nOffset = nSize;
            Warning("Save/Restore overflow!");
            return;
        }
        memcpy(pData->m_pCurrent, pSrc, static_cast<size_t>(nBytes));
        pData->m_pCurrent += nBytes;
        pData->m_nOffset += nBytes;
    }
};
static_assert(offsetof(CSaveHeaderWriter, m_pSaveData) == 0x10, "m_pSaveData offset");
static_assert(sizeof(CSaveHeaderWriter) == 0x40, "CSaveHeaderWriter size");

class ISave {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57();
    virtual void WriteTickData(const int32_t* value, int count) = 0;              // slot 58 (+0x1d0) client.dll:0x6fb6b0: subtracts the base tick, -1 becomes 0x7ffffffc (see CRestore::ReadTick)
    virtual void v59();
    virtual void WritePositionVectorData(const QAngle3f* value, int count) = 0;  // slot 60 (+0x1e0)
    virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68();
    virtual void WriteVMatrixData(const VMatrix* value, int count) = 0;          // slot 69 (+0x228)
    virtual void v70(); virtual void v71();
    virtual void WriteMatrix3x4Data(const matrix3x4_t* value, int count) = 0;    // slot 72 (+0x240)
    virtual void v73();
    virtual void WriteMatrix3x4WorldData(const matrix3x4_t* value, int count) = 0; // slot 74 (+0x250)
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78();
    virtual void v79(); virtual void v80(); virtual void v81();
    virtual void WriteVectorData(const Vector3f* value, int count) = 0;          // slot 82 (+0x290)
    virtual void v83();
    virtual void WriteQwordsData(const int64_t* value, int count) = 0;           // slot 84 (+0x2a0) guess: name; 8-byte elements of unknown type
    virtual void v85();
    virtual void WriteInt32Data(const int32_t* value, int count) = 0;            // slot 86 (+0x2b0)

    virtual void WriteTick(const char* pname, const int32_t* value, int count) = 0;
    virtual void WritePositionVector(const char* pname, const QAngle3f* value, int count) = 0;
    virtual void WriteVMatrix(const char* pname, const VMatrix* value, int count) = 0;
    virtual void WriteMatrix3x4(const char* pname, const matrix3x4_t* value, int count) = 0;
    virtual void WriteMatrix3x4World(const char* pname, const matrix3x4_t* value, int count) = 0;
    virtual void WriteVector(const char* pname, const Vector3f* value, int count) = 0;
    virtual void WriteQwords(const char* pname, const int64_t* value, int count) = 0;
    virtual void WriteInt32(const char* pname, const int32_t* value, int count) = 0;

    virtual void WriteByteData(const uint8_t* value, int count) = 0;
    virtual void WriteShortData(const int16_t* value, int count) = 0;
    virtual void WriteVector4Data(const Vector4f* value, int count) = 0;
    virtual void WriteTransform32Data(const Transform32* value, int count) = 0;
};

class CSave : public CSaveHeaderWriter, public ISave {
public:
    virtual void WriteTickData(const int32_t* value, int count) override {
        WriteData(value, count * static_cast<int>(sizeof(int32_t)));
    }
    virtual void WritePositionVectorData(const QAngle3f* value, int count) override {
        WriteData(value, count * static_cast<int>(sizeof(QAngle3f)));
    }
    virtual void WriteVMatrixData(const VMatrix* value, int count) override {
        WriteData(value, count * static_cast<int>(sizeof(VMatrix)));
    }
    virtual void WriteMatrix3x4Data(const matrix3x4_t* value, int count) override {
        WriteData(value, count * static_cast<int>(sizeof(matrix3x4_t)));
    }
    virtual void WriteMatrix3x4WorldData(const matrix3x4_t* value, int count) override;
    virtual void WriteVectorData(const Vector3f* value, int count) override {
        WriteData(value, count * static_cast<int>(sizeof(Vector3f)));
    }
    virtual void WriteQwordsData(const int64_t* value, int count) override {
        WriteData(value, count * static_cast<int>(sizeof(int64_t)));
    }
    virtual void WriteInt32Data(const int32_t* value, int count) override {
        WriteData(value, count * static_cast<int>(sizeof(int32_t)));
    }
    virtual void WriteByteData(const uint8_t* value, int count) override {
        WriteData(value, count);
    }
    virtual void WriteShortData(const int16_t* value, int count) override {
        WriteData(value, count * static_cast<int>(sizeof(int16_t)));
    }
    virtual void WriteVector4Data(const Vector4f* value, int count) override {
        WriteData(value, count * static_cast<int>(sizeof(Vector4f)));
    }
    virtual void WriteTransform32Data(const Transform32* value, int count) override {
        WriteData(value, count * static_cast<int>(sizeof(Transform32)));
    }

    // client.dll:0x6fb660 (75 B, 4-byte stride -> +0x1d0)
    virtual void WriteTick(const char* pname, const int32_t* value, int count) override {
        WriteHeader(pname, count * static_cast<int>(sizeof(int32_t)));
        WriteTickData(value, count);
    }

    // client.dll:0x6fb750 (75 B, 12-byte stride -> +0x1e0)
    virtual void WritePositionVector(const char* pname, const QAngle3f* value, int count) override {
        WriteHeader(pname, count * static_cast<int>(sizeof(QAngle3f)));
        WritePositionVectorData(value, count);
    }

    // client.dll:0x6f88c0 (72 B, 64-byte stride -> +0x228)
    virtual void WriteVMatrix(const char* pname, const VMatrix* value, int count) override {
        WriteHeader(pname, count * static_cast<int>(sizeof(VMatrix)));
        WriteVMatrixData(value, count);
    }

    // client.dll:0x6f89a0 (75 B, 48-byte stride -> +0x240)
    virtual void WriteMatrix3x4(const char* pname, const matrix3x4_t* value, int count) override {
        WriteHeader(pname, count * static_cast<int>(sizeof(matrix3x4_t)));
        WriteMatrix3x4Data(value, count);
    }

    // client.dll:0x6f89f0 (75 B, 48-byte stride -> +0x250)
    virtual void WriteMatrix3x4World(const char* pname, const matrix3x4_t* value, int count) override {
        WriteHeader(pname, count * static_cast<int>(sizeof(matrix3x4_t)));
        WriteMatrix3x4WorldData(value, count);
    }

    // client.dll:0x6f8ee0 (75 B, 12-byte stride -> +0x290)
    virtual void WriteVector(const char* pname, const Vector3f* value, int count) override {
        WriteHeader(pname, count * static_cast<int>(sizeof(Vector3f)));
        WriteVectorData(value, count);
    }

    // client.dll:0x6f9210 (75 B, 8-byte stride -> +0x2a0)
    virtual void WriteQwords(const char* pname, const int64_t* value, int count) override {
        WriteHeader(pname, count * static_cast<int>(sizeof(int64_t)));
        WriteQwordsData(value, count);
    }

    // client.dll:0x6f91c0 (75 B, 4-byte stride -> +0x2b0)
    virtual void WriteInt32(const char* pname, const int32_t* value, int count) override {
        WriteHeader(pname, count * static_cast<int>(sizeof(int32_t)));
        WriteInt32Data(value, count);
    }
};

CSave* CreateSave() {
    return new CSave();
}
