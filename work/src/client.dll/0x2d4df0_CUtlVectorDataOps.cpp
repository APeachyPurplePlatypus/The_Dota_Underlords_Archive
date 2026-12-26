// src: RTTI (.?AV?$CUtlVectorDataOps@V?$CNetworkUtlVectorBase@EVNetworkVar_m_NetByteVariables@CAnimGraphNetworkedVariables@@$0?0@@$07@@,
//            .?AV?$CUtlVectorDataOps@V?$CNetworkUtlVectorBase@VVector@@VNetworkVar_m_PathNodes_Position@C_PathParticleRope@@$0?0@@$02@@,
//            .?AV?$CUtlVectorDataOps@V?$CUtlVector@USaveRestoreBlockHeader_t@@V?$CUtlMemory@USaveRestoreBlockHeader_t@@H@@@@$09@@)
// Reconstructed Source 2 CUtlVectorDataOps<VecT, FieldType>::Save and ::Restore
// (primitive/vector field types + FIELD_EMBEDDED struct datamap specialization across client.dll + server.dll).
// Compiler: MSVC 14.29 (`--profile valve`)

#include <stddef.h>
#include <stdint.h>
#include "source2/interactions_data.h"
#include "source2/saverestore_element_types.h"
#include "source2/server_phys_magnet_objects.h"

enum fieldtype_t : uint8_t {
    FIELD_VOID = 0,
    FIELD_FLOAT = 1,
    FIELD_STRING = 2,
    FIELD_VECTOR = 3,
    FIELD_QUATERNION = 4,
    FIELD_INTEGER = 5,
    FIELD_BOOLEAN = 6,
    FIELD_SHORT = 7,
    FIELD_CHARACTER = 8,
    FIELD_COLOR32 = 9,
    FIELD_EMBEDDED = 10,
    FIELD_CUSTOM = 11,
    FIELD_CLASSPTR = 12,
    FIELD_EHANDLE = 13,
    FIELD_POSITION_VECTOR = 14,
    FIELD_TIME = 16,
    FIELD_TICK = 17,
    FIELD_MODELNAME = 18,
    FIELD_SOUNDNAME = 19,
    FIELD_INPUT = 20,
    FIELD_FUNCTION = 21,
    FIELD_VMATRIX = 22,
    FIELD_UINT64 = 38,
    FIELD_UINT32 = 40,
    FIELD_QANGLE = 46,
    FIELD_CSTRING = 53,
};

struct datamap_t;
class ISaveRestoreOps;

struct typedescription_t {
    fieldtype_t fieldType;
    const char* fieldName;
    int32_t fieldOffset;
    uint16_t fieldSize;
    int32_t flags;
    const char* externalName;
    ISaveRestoreOps* pSaveRestoreOps;
    int32_t fieldMeta0;
    int32_t fieldMeta1;
    datamap_t* td;
    int32_t fieldSizeInBytes;
    float fieldTolerance;
    void* pReserved0;
    uint16_t override_count;
    void* pReserved1;
    void* pReserved2;
};

static_assert(sizeof(typedescription_t) == 0x68, "typedescription_t size");
static_assert(offsetof(typedescription_t, fieldName) == 0x08, "fieldName offset");
static_assert(offsetof(typedescription_t, fieldOffset) == 0x10, "fieldOffset offset");
static_assert(offsetof(typedescription_t, fieldSize) == 0x14, "fieldSize offset");
static_assert(offsetof(typedescription_t, flags) == 0x18, "flags offset");
static_assert(offsetof(typedescription_t, externalName) == 0x20, "externalName offset");
static_assert(offsetof(typedescription_t, td) == 0x38, "td offset");
static_assert(offsetof(typedescription_t, fieldSizeInBytes) == 0x40, "fieldSizeInBytes offset");
static_assert(offsetof(typedescription_t, fieldTolerance) == 0x44, "fieldTolerance offset");
static_assert(offsetof(typedescription_t, override_count) == 0x50, "override_count offset");

struct datamap_t {
    typedescription_t* dataDesc;
    int32_t dataNumFields;
    const char* dataClassName;
    datamap_t* baseMap;
    int32_t m_nPackedSize;
    void* m_pOptimizedDataMap;
    void* m_pExtra;
};

static_assert(sizeof(datamap_t) == 0x38, "datamap_t size");

struct SaveRestoreFieldInfo_t {
    void* pField;
    void* pOwner;
    typedescription_t* pTypeDesc;
};

class ISave {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04();
    virtual void WriteAll(const void* pLeafObject, datamap_t* pLeafMap); // slot 5 (+0x28)
    virtual void WriteFields(const char* pszName, const void* pBaseData, datamap_t* pMap, typedescription_t* pFields, int nFieldCount); // slot 6 (+0x30)
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void v11(); virtual void v12();
    virtual void WriteInt(const int* pValue, int nCount); // slot 13 (+0x68)
};

class IRestore {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void ReadAll(void* pLeafObject, datamap_t* pLeafMap); // slot 4 (+0x20)
    virtual void ReadFields(const char* pszName, void* pBaseData, datamap_t* pMap, typedescription_t* pFields, int nFieldCount); // slot 5 (+0x28)
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16();
    virtual int ReadInt(); // slot 17 (+0x88)
};

class ISaveRestoreOps {
public:
    virtual void Save(const SaveRestoreFieldInfo_t& fieldInfo, ISave* pSave) = 0;
    virtual void Restore(const SaveRestoreFieldInfo_t& fieldInfo, IRestore* pRestore) = 0;
};

template <typename T>
struct CUtlVectorBase {
    using ElemType = T;
    int32_t m_Size;
    T* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    int Count() const { return m_Size; }
    T* Base() { return m_pMemory; }
    const T* Base() const { return m_pMemory; }
    void InsertMultipleBefore(int nElem, int nNum);

    void SetCount(int nCount) {
        int nDelta = nCount - m_Size;
        if (nDelta > 0) {
            InsertMultipleBefore(m_Size, nDelta);
        } else if (nDelta < 0) {
            m_Size = nCount;
        }
    }
};

struct Vector3f { float x, y, z; };
struct QAngle3f { float x, y, z; };
struct Quaternion4f { float x, y, z, w; };
struct Matrix3x4f { float m[3][4]; };
struct CTransform { Vector3f m_vPosition; float m_flPad; Quaternion4f m_qOrientation; };

// Ground-truth Source 2 FIELD_EMBEDDED structs (from work/schemas/client.dll.json & server.dll.json)
class IPhysicsConstraint;

// Embedded elements of 16, 40 and 4 bytes; members: public SDK (magnet physics, saverestore.cpp); names: RTTI of the CUtlVectorDataOps instances (server.dll:0x907570, 0x76fb40; 0x9637d0)
class CEntityIndex {
    int32_t m_nIndex;
};

struct Relationship_t {
    static datamap_t m_DataMap;
    uint32_t entity;
    uint32_t classType;
    uint32_t faction;
    uint32_t disposition;
    uint32_t priority;
};
static_assert(sizeof(Relationship_t) == 20, "Relationship_t size");

struct ResponseContext_t {
    static datamap_t m_DataMap;
    int64_t m_iszName;
    int64_t m_iszValue;
    uint64_t m_fExpirationTime;
};
static_assert(sizeof(ResponseContext_t) == 24, "ResponseContext_t size");

struct thinkfunc_t {
    static datamap_t m_DataMap;
    void* m_pHeader;
    uint64_t m_hFn;
    int32_t m_nContext;
    int32_t m_nNextThinkTick;
    int64_t m_nLastThinkTick;
};
static_assert(sizeof(thinkfunc_t) == 32, "thinkfunc_t size");

struct ragdollelement_t {
    static datamap_t m_DataMap;
    CTransform originParentSpace;
    uint32_t parentIndex;
    float m_flRadius;
};
static_assert(sizeof(ragdollelement_t) == 40, "ragdollelement_t size");

struct lerpdata_t {
    static datamap_t m_DataMap;
    uint32_t m_hEnt;
    uint32_t m_MoveType;
    float m_flStartTime;
    Vector3f m_vecStartOrigin;
    Quaternion4f m_qStartRot;
    int32_t m_nFXIndex;
    uint32_t m_nSound;
    uint32_t m_nSoundFlags;
};
static_assert(sizeof(lerpdata_t) == 52, "lerpdata_t size");

struct handposepair_t {
    static datamap_t m_DataMap;
    Matrix3x4f m_matHandOffset[2];
    Vector3f m_vMaxExtentOrigin[2];
    Vector3f m_vMinExtentOrigin[2];
    Vector3f m_vRotationAxisEndpoints[2];
    float m_flHandPoseParams[6];
    const char* m_poseSequenceName;
    int32_t m_nUseRange;
    float m_flUseAnglesRange;
    float m_flPivotMin;
    float m_flPivotMax;
    float m_flRotateMin;
    float m_flRotateMax;
    bool m_bHasExtent;
    bool m_bHasRotation;
    bool m_bAllowFlip;
    bool m_bConformFingers;
    bool m_bSqueezable;
    bool m_bSqueezeTarget;
    bool m_bGlobal;
    bool m_bHandPoseEntityData;
};
static_assert(sizeof(handposepair_t) == 232, "handposepair_t size");

template <typename VecT, fieldtype_t FieldType>
class CUtlVectorDataOps : public ISaveRestoreOps {
public:
    virtual void Save(const SaveRestoreFieldInfo_t& fieldInfo, ISave* pSave) override {
        VecT* pVec = static_cast<VecT*>(fieldInfo.pField);

        typedescription_t dataDesc = {
            FieldType, "elems", 0, 1, 2, nullptr, nullptr, 0, 0, nullptr, -1, 0.0f, nullptr, 0, nullptr, nullptr,
        };
        datamap_t dataMap = {
            &dataDesc, 1, "uv", nullptr, 0, nullptr, nullptr,
        };

        int nElems = pVec->Count();
        pSave->WriteInt(&nElems, 1);
        if (nElems != 0) {
            dataDesc.fieldSize = static_cast<uint16_t>(nElems);
            dataDesc.fieldSizeInBytes = nElems * static_cast<int32_t>(sizeof(*pVec->Base()));
            pSave->WriteFields("elems", pVec->Base(), &dataMap, &dataDesc, 1);
        }
    }

    virtual void Restore(const SaveRestoreFieldInfo_t& fieldInfo, IRestore* pRestore) override {
        VecT* pVec = static_cast<VecT*>(fieldInfo.pField);

        typedescription_t dataDesc = {
            FieldType, "elems", 0, 1, 2, nullptr, nullptr, 0, 0, nullptr, -1, 0.0f, nullptr, 0, nullptr, nullptr,
        };
        datamap_t dataMap = {
            &dataDesc, 1, "uv", nullptr, 0, nullptr, nullptr,
        };

        int nElems = pRestore->ReadInt();
        pVec->SetCount(nElems);
        if (nElems != 0) {
            dataDesc.fieldSize = static_cast<uint16_t>(nElems);
            dataDesc.fieldSizeInBytes = nElems * static_cast<int32_t>(sizeof(*pVec->Base()));
            pRestore->ReadFields("elems", pVec->Base(), &dataMap, &dataDesc, 1);
        }
    }
};

template <typename VecT>
class CUtlVectorDataOps<VecT, FIELD_EMBEDDED> : public ISaveRestoreOps {
public:
    virtual void Save(const SaveRestoreFieldInfo_t& fieldInfo, ISave* pSave) override {
        VecT* pVec = static_cast<VecT*>(fieldInfo.pField);

        typedescription_t dataDesc = {
            FIELD_EMBEDDED, "elems", 0, 1, 2, nullptr, nullptr, 0, 0, &VecT::ElemType::m_DataMap, -1, 0.0f, nullptr, 0, nullptr, nullptr,
        };
        datamap_t dataMap = {
            &dataDesc, 1, "uv", nullptr, 0, nullptr, nullptr,
        };

        int nElems = pVec->Count();
        pSave->WriteInt(&nElems, 1);
        dataDesc.fieldSizeInBytes = 0;
        for (int i = 0; i < nElems; ++i) {
            pSave->WriteAll(&pVec->Base()[i], &dataMap);
        }
    }

    virtual void Restore(const SaveRestoreFieldInfo_t& fieldInfo, IRestore* pRestore) override {
        VecT* pVec = static_cast<VecT*>(fieldInfo.pField);

        typedescription_t dataDesc = {
            FIELD_EMBEDDED, "elems", 0, 1, 2, nullptr, nullptr, 0, 0, &VecT::ElemType::m_DataMap, -1, 0.0f, nullptr, 0, nullptr, nullptr,
        };
        datamap_t dataMap = {
            &dataDesc, 1, "uv", nullptr, 0, nullptr, nullptr,
        };

        int nElems = pRestore->ReadInt();
        pVec->SetCount(nElems);
        dataDesc.fieldSizeInBytes = 0;
        for (int i = 0; i < nElems; ++i) {
            pRestore->ReadAll(&pVec->Base()[i], &dataMap);
        }
    }
};

template class CUtlVectorDataOps<CUtlVectorBase<uint8_t>, FIELD_CHARACTER>;
template class CUtlVectorDataOps<CUtlVectorBase<bool>, FIELD_BOOLEAN>;
template class CUtlVectorDataOps<CUtlVectorBase<int16_t>, FIELD_SHORT>;
template class CUtlVectorDataOps<CUtlVectorBase<int32_t>, FIELD_INTEGER>;
template class CUtlVectorDataOps<CUtlVectorBase<CEntityIndex>, FIELD_INTEGER>;
template class CUtlVectorDataOps<CUtlVectorBase<float>, FIELD_FLOAT>;
template class CUtlVectorDataOps<CUtlVectorBase<uint32_t>, FIELD_UINT32>;
template class CUtlVectorDataOps<CUtlVectorBase<CEntityHandle>, FIELD_EHANDLE>;
template class CUtlVectorDataOps<CUtlVectorBase<CUtlSymbolLarge>, FIELD_STRING>;
template class CUtlVectorDataOps<CUtlVectorBase<char*>, FIELD_CSTRING>;
template class CUtlVectorDataOps<CUtlVectorBase<uint64_t>, FIELD_UINT64>;
template class CUtlVectorDataOps<CUtlVectorBase<Vector3f>, FIELD_VECTOR>;
template class CUtlVectorDataOps<CUtlVectorBase<Vector3f>, FIELD_POSITION_VECTOR>;
template class CUtlVectorDataOps<CUtlVectorBase<QAngle3f>, FIELD_QANGLE>;
template class CUtlVectorDataOps<CUtlVectorBase<Quaternion4f>, FIELD_QUATERNION>;
template class CUtlVectorDataOps<CUtlVectorBase<Matrix3x4f>, FIELD_VMATRIX>;

// FIELD_EMBEDDED across all Source 2 embedded struct sizes
template class CUtlVectorDataOps<CUtlVectorBase<globalentity_t>, FIELD_EMBEDDED>;
template class CUtlVectorDataOps<CUtlVectorBase<prevent_interaction_t>, FIELD_EMBEDDED>;
template class CUtlVectorDataOps<CUtlVectorBase<magnetted_objects_t>, FIELD_EMBEDDED>;
template class CUtlVectorDataOps<CUtlVectorBase<SaveRestoreBlockHeader_t>, FIELD_EMBEDDED>;
template class CUtlVectorDataOps<CUtlVectorBase<Relationship_t>, FIELD_EMBEDDED>;
template class CUtlVectorDataOps<CUtlVectorBase<ResponseContext_t>, FIELD_EMBEDDED>;
template class CUtlVectorDataOps<CUtlVectorBase<thinkfunc_t>, FIELD_EMBEDDED>;
template class CUtlVectorDataOps<CUtlVectorBase<ragdollelement_t>, FIELD_EMBEDDED>;
template class CUtlVectorDataOps<CUtlVectorBase<lerpdata_t>, FIELD_EMBEDDED>;
template class CUtlVectorDataOps<CUtlVectorBase<interactions_data_t>, FIELD_EMBEDDED>;
template class CUtlVectorDataOps<CUtlVectorBase<handposepair_t>, FIELD_EMBEDDED>;
template class CUtlVectorDataOps<CUtlVectorBase<modifiedconvars_t>, FIELD_EMBEDDED>;
