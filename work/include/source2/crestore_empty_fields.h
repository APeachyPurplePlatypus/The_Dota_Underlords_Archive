#pragma once
// src: RTTI (.?AVCRestore@@ in server.dll & client.dll; vtable server.dll:0xef31c0);
//      str "WARNING! Field %s is using the wrong FIELD_ type!\nFix this or you'll see a crash.\n";
//      disasm server.dll:0x73ce50 / client.dll:0x6fc4a0 (4ch, 604 B x2);
//      reads frozen source2/crestore_g11.h read-only (MI extension mirroring crestore_read_short_g14.h).
// Source 2 CRestore::EmptyFields header with authentic IRestore / ISaveRestoreOps / IResourceSystem slots.

#include <stddef.h>
#include <stdint.h>

#include "source2/crestore_g11.h"
#include "source2/mathlib_types.h"
#include "source2/tier1/utlhashtable.h"
#include "source2/tier1/utlstring.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);
extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);
extern int32_t RestoreFieldTypeSize(uint8_t nFieldType);

struct EmptyFieldDesc_t;

struct EmptyDatamap_t {
    EmptyFieldDesc_t* m_pDataDesc;  // +0x00
    int32_t m_nDataNumFields;       // +0x08
    const char* m_pszClassName;     // +0x10
    EmptyDatamap_t* m_pBaseMap;     // +0x18
};

struct EmptyFieldInfo_t {
    void* m_pField;
    void* m_pBaseObject;
    EmptyFieldDesc_t* m_pTypeDesc;
};

// src: public/isaverestore.h ISaveRestoreOps
class ISaveRestoreCustomOps {
public:
    virtual void Save(const EmptyFieldInfo_t& info, void* pSave) = 0;        // slot 0 (+0x00)
    virtual void Restore(const EmptyFieldInfo_t& info, void* pRestore) = 0;  // slot 1 (+0x08)
    virtual bool IsEmpty(const EmptyFieldInfo_t& info) = 0;                  // slot 2 (+0x10)
    virtual void MakeEmpty(const EmptyFieldInfo_t& info) = 0;                // slot 3 (+0x18)
};

// src: public/datamap.h typedescription_t (sizeof == 0x68 in Source 2)
struct EmptyFieldDesc_t {
    uint8_t m_nFieldType;                      // +0x00
    const char* m_pszFieldName;                // +0x08
    int32_t m_nFieldOffset;                    // +0x10
    uint16_t m_nFieldSize;                     // +0x14
    int16_t m_nFieldSizeUnits;                 // +0x16
    uint32_t m_nFlags;                         // +0x18
    int32_t m_nFieldVersion;                   // +0x1c
    const char* m_pszExternalName;             // +0x20
    ISaveRestoreCustomOps* m_pSaveRestoreOps;  // +0x28
    void* m_pInputFunc;                        // +0x30
    EmptyDatamap_t* m_pEmbeddedMap;            // +0x38
    int32_t m_nFieldSizeInBytes;               // +0x40
    float m_flFieldTolerance;                  // +0x44
    int32_t m_nFlatOffsetNormal;               // +0x48
    int32_t m_nFlatOffsetPacked;               // +0x4c
    uint32_t m_nFlatGroup;                     // +0x50
    uint32_t m_nFieldKeyFlags;                 // +0x54
    const void* m_pFieldMetadata;              // +0x58
    void* m_pSaveRestoreContext;               // +0x60
};
static_assert(offsetof(EmptyFieldDesc_t, m_nFlags) == 0x18, "EmptyFieldDesc_t::m_nFlags");
static_assert(offsetof(EmptyFieldDesc_t, m_pSaveRestoreOps) == 0x28, "EmptyFieldDesc_t::m_pSaveRestoreOps");
static_assert(offsetof(EmptyFieldDesc_t, m_pEmbeddedMap) == 0x38, "EmptyFieldDesc_t::m_pEmbeddedMap");
static_assert(offsetof(EmptyFieldDesc_t, m_nFieldSizeInBytes) == 0x40, "EmptyFieldDesc_t::m_nFieldSizeInBytes");
static_assert(sizeof(EmptyFieldDesc_t) == 0x68, "EmptyFieldDesc_t size");

struct RestoreResourceBinding_t {
    void* m_pData;              // +0x00
    void* m_pExt;               // +0x08
    uint32_t m_nFlags;          // +0x10
    int32_t m_nFlagsHi;         // +0x14
    // volatile: Source 2 CInterlockedInt atomic refcount decremented by _InterlockedDecrement (server.dll:0x73cf97)
    volatile long m_nRefCount;  // +0x18
};
static_assert(offsetof(RestoreResourceBinding_t, m_nFlags) == 0x10, "RestoreResourceBinding_t::m_nFlags");
static_assert(offsetof(RestoreResourceBinding_t, m_nRefCount) == 0x18, "RestoreResourceBinding_t::m_nRefCount");

// src: public/resourcesystem/iresourcesystem.h
class IResourceSystemEmpty {
public:
    virtual void QueryInterface() = 0;                                                                   // slot 0 (+0x00)
    virtual void Init() = 0;                                                                             // slot 1 (+0x08)
    virtual void DestroyBinding(RestoreResourceBinding_t* pBinding) = 0;                                 // slot 2 (+0x10)
    virtual void OnLevelShutdown() = 0;                                                                  // slot 3 (+0x18)
    virtual void TrackBindingRelease(RestoreResourceBinding_t* pBinding, int32_t nMode, void* pSlot) = 0; // slot 4 (+0x20)
};
extern IResourceSystemEmpty* g_pRestoreResourceSystem;

// src: public/isaverestore.h IRestore (vtable server.dll:0xef31c0, 67 virtual slots)
class IRestoreEmptyFields {
public:
    virtual void* GetGameSaveRestoreInfo();                                                            // slot 0 (+0x000)
    virtual void SetReadPos(int32_t nPos);                                                             // slot 1 (+0x008)
    virtual int32_t GetReadPos();                                                                      // slot 2 (+0x010)
    virtual int32_t GetReadPosDelta();                                                                 // slot 3 (+0x018)
    virtual void ReadAll(void* pLeafObject, void* pLeafMap);                                           // slot 4 (+0x020)
    virtual void ReadFields(const char* pszName, void* pBaseData, void* pMap, void* pFields, int32_t nFields); // slot 5 (+0x028)
    virtual void EmptyFieldsServer(void* pBaseData, EmptyFieldDesc_t* pFields, int32_t fieldCount);    // slot 6 (+0x030)
    virtual void SkipHeader();                                                                         // slot 7 (+0x038)
    virtual void StartBlockName(char* pszBlockName);                                                   // slot 8 (+0x040)
    virtual void StartBlock(CRestoreBlockHeader* pHeader);                                             // slot 9 (+0x048)
    virtual void EndBlock();                                                                           // slot 10 (+0x050)
    virtual void ReadHeader(CRestoreBlockHeader* pHeader);                                             // slot 11 (+0x058)
    virtual int32_t GetCurrentBlockSize();                                                             // slot 12 (+0x060)
    virtual void DoReadAll(void* pLeafObject, void* pLeafMap, void* pStartMap);                        // slot 13 (+0x068)
    virtual int32_t ReadShortArray(int16_t* pValue, int32_t nCount, int32_t nBytes);                   // slot 14 (+0x070)
    virtual int16_t ReadShort();                                                                       // slot 15 (+0x078)
    virtual int32_t ReadIntArray(int32_t* pValue, int32_t nCount, int32_t nBytes);                     // slot 16 (+0x080)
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
    virtual int32_t ReadData(char* pData, int32_t nSize, int32_t nBytes);                              // slot 38 (+0x130)
    virtual int32_t ReadDataBuffer(char* pData, int32_t nSize, int32_t nBytes);                        // slot 39 (+0x138)
    virtual void ReadNamedShort(const char* pszName, int16_t* pValue, int32_t nCount);                 // slot 40 (+0x140)
    virtual void ReadNamedInt(const char* pszName, int32_t* pValue, int32_t nCount);                   // slot 41 (+0x148)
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
    virtual void PrecacheMode(bool bMode);                                                             // slot 61 (+0x1e8)
    virtual int32_t GetGlobalMode();                                                                   // slot 62 (+0x1f0)
    virtual void SetGlobalMode(int32_t nGlobal);                                                       // slot 63 (+0x1f8)
    virtual float GetCurTime();                                                                        // slot 64 (+0x200)
    virtual int32_t GetCurTick();                                                                      // slot 65 (+0x208)
    virtual bool IsGameRestore();                                                                      // slot 66 (+0x210)
    virtual void EmptyFieldsClient(void* pBaseData, EmptyFieldDesc_t* pFields, int32_t fieldCount);    // server/client variant hook
};

class CResourceNameTable;

// src: server.dll:0xa57b21..0xa57b5a (0x10 B entry: classname, saveentityindex, restoreentityindex); guess: name
struct SaveRestoreLookupEntry_t {
    CUtlString m_sClassName;          // +0x00
    int32_t m_nSaveEntityIndex;       // +0x08
    int32_t m_nRestoreEntityIndex;    // +0x0c
};
static_assert(sizeof(SaveRestoreLookupEntry_t) == 0x10, "SaveRestoreLookupEntry_t size");

// Landmark transform / CRestoreLookupTable payload at CGameSaveRestoreInfo::m_pFieldCache (+0x358);
// src: server.dll:0x7280e8..0x728178 (ctor, sizeof 0xa8), 0xa57910..0xa57b8f (table rebuild),
//      0x72bc8f..0x72bced (landmark assignment); guess: name
struct SaveRestoreLandmarkTransform_t {
    CUtlVector<SaveRestoreLookupEntry_t> m_vecEntries;     // +0x00 (0x18 B)
    CUtlHashtable<int32_t, int32_t> m_SaveToRestoreMap;    // +0x18 (0x20 B, m_nMinSize=0x20 at +0x2c, m_bSizeLocked at +0x30)
    CUtlString m_sLandmarkName;                            // +0x38 (0x08 B)
    matrix3x4_t m_matLandmarkToWorld;                      // +0x40 (0x30 B)
    matrix3x4_t m_matWorldToLandmark;                      // +0x70 (0x30 B)
    bool m_bHasLandmark;                                   // +0xa0 (0x01 B)
};
static_assert(offsetof(SaveRestoreLandmarkTransform_t, m_SaveToRestoreMap) == 0x18, "m_SaveToRestoreMap");
static_assert(offsetof(SaveRestoreLandmarkTransform_t, m_sLandmarkName) == 0x38, "m_sLandmarkName");
static_assert(offsetof(SaveRestoreLandmarkTransform_t, m_matLandmarkToWorld) == 0x40, "m_matLandmarkToWorld");
static_assert(offsetof(SaveRestoreLandmarkTransform_t, m_matWorldToLandmark) == 0x70, "m_matWorldToLandmark");
static_assert(offsetof(SaveRestoreLandmarkTransform_t, m_bHasLandmark) == 0xa0, "m_bHasLandmark");
static_assert(sizeof(SaveRestoreLandmarkTransform_t) == 0xa8, "SaveRestoreLandmarkTransform_t size");

extern void AngleMatrix(const QAngle& angles, const Vector& position, matrix3x4_t& matrix); // src: server.dll:0xb889b0
extern void QuaternionMatrix(const Quaternion& q, const Vector& pos, matrix3x4_t& matrix); // src: server.dll:0xb8da10
extern void ConcatTransforms(const matrix3x4_t& in1, const matrix3x4_t& in2, matrix3x4_t& out); // src: server.dll:0xb8ad30
extern void MatrixQuaternion(const matrix3x4_t& mat, Quaternion& q); // src: server.dll:0xb8cdc0
extern void MatrixAngles(const matrix3x4_t& matrix, QAngle& angles); // src: server.dll:0xb8c030
extern const char* ResourceNameTable_GetString(const CResourceNameTable* pTable, int32_t nIndex); // src: server.dll:0xbd0a40; guess: name
extern Vector vec3_invalid; // src: server.dll:0x1134bf0
extern const QAngle vec3_angle; // src: server.dll:0x12557b0

// MI mirrors CRestore (CRestoreHeaderReader 0x40 B + secondary interface at +0x40).
class CRestoreEmptyFields : public CRestoreHeaderReader, public IRestoreEmptyFields {
public:
    CUtlVector<int32_t> m_BlockStack; // +0x48
    int32_t m_bGlobal;                // +0x60

    void EmptyFieldsServer(void* pBaseData, EmptyFieldDesc_t* pFields, int32_t fieldCount) override; // server.dll:0x73ce50 (4ch, 604 B)
    void EmptyFieldsClient(void* pBaseData, EmptyFieldDesc_t* pFields, int32_t fieldCount) override; // client.dll:0x6fc4a0 (4ch, 604 B)
};
static_assert(offsetof(CRestoreEmptyFields, m_bGlobal) == 0x60, "CRestoreEmptyFields::m_bGlobal");
