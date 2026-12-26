// src: RTTI (.?AV?$CUtlVectorDataOps@V?$CNetworkUtlVectorBase@...@@$0...@@ in server.dll; 22 specializations, 44 functions)
// src: schema (work/schemas/server.dll.json: ActiveModelConfig_t, CAnimGraphNetworkedVariables, CBaseCombatCharacter,
//              CBaseFlex, CEntityIdentity, CPathParticleRope, CPlayerLocalData, CPointClientUIWorldPanel,
//              CPropVRHand, CRagdollProp, CSceneEntity)
// Reconstructed Source 2 CUtlVectorDataOps<CNetworkUtlVectorBase<T, NetworkVarT, -1>, FIELD_TYPE>::MakeEmpty & ::Restore.
// Compiler: MSVC 14.29.30037 (`--profile valve -- /Ob3`, ZERO /d2 flags).

#include <stddef.h>
#include <stdint.h>

class Vector {
    float x, y, z;
    bool operator!=(const Vector& other) const;
};
static_assert(sizeof(Vector) == 12, "Vector size");

class QAngle {
    float x, y, z;
};
static_assert(sizeof(QAngle) == 12, "QAngle size");

class Quaternion {
    float x, y, z, w;
};
static_assert(sizeof(Quaternion) == 16, "Quaternion size");

class CUtlSymbolLarge {
    const char* m_pString;
};
static_assert(sizeof(CUtlSymbolLarge) == 8, "CUtlSymbolLarge size");

template <typename T>
class CHandle {
public:
    uint32_t m_Index;
};
static_assert(sizeof(CHandle<void>) == 4, "CHandle size");

class CBaseEntity;
class CBaseModelEntity;
class CBaseCombatWeapon;
class CBaseFlex;
class CPostProcessingVolume;
class CBaseVRHandAttachment;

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
    FIELD_EHANDLE = 13,
    FIELD_POSITION_VECTOR = 14,
    FIELD_QANGLE = 46,
};

struct SaveRestoreFieldInfo_t {
    void* pField;
    void* pOwner;
    void* pDesc;
};

struct SaveRestoreDataMap_t;
class ISaveRestoreOps;

struct typedescription_t {
    uint8_t fieldType;                    // +0x00
    const char* fieldName;                // +0x08
    int32_t fieldOffset;                  // +0x10
    uint16_t fieldSize;                   // +0x14
    int32_t flags;                        // +0x18
    const char* externalName;             // +0x20
    ISaveRestoreOps* pSaveRestoreOps;     // +0x28
    void (*inputFunc)();                  // +0x30
    SaveRestoreDataMap_t* td;             // +0x38
    int32_t fieldSizeInBytes;             // +0x40
    float fieldTolerance;                 // +0x44
    void* override_field;                 // +0x48
    int16_t override_count;               // +0x50
    void* m_pKey;                         // +0x58
    void* m_pMetadata;                    // +0x60
};
static_assert(sizeof(typedescription_t) == 0x68, "typedescription_t size");
static_assert(offsetof(typedescription_t, fieldName) == 0x08, "fieldName offset");
static_assert(offsetof(typedescription_t, fieldOffset) == 0x10, "fieldOffset offset");
static_assert(offsetof(typedescription_t, fieldSize) == 0x14, "fieldSize offset");
static_assert(offsetof(typedescription_t, flags) == 0x18, "flags offset");
static_assert(offsetof(typedescription_t, externalName) == 0x20, "externalName offset");
static_assert(offsetof(typedescription_t, inputFunc) == 0x30, "inputFunc offset");
static_assert(offsetof(typedescription_t, td) == 0x38, "td offset");
static_assert(offsetof(typedescription_t, fieldSizeInBytes) == 0x40, "fieldSizeInBytes offset");
static_assert(offsetof(typedescription_t, fieldTolerance) == 0x44, "fieldTolerance offset");
static_assert(offsetof(typedescription_t, override_count) == 0x50, "override_count offset");

struct SaveRestoreDataMap_t {
    typedescription_t* dataDesc;          // +0x00
    int32_t dataNumFields;                // +0x08
    const char* dataClassName;            // +0x10
    SaveRestoreDataMap_t* baseMap;        // +0x18
    int32_t m_nPackedSize;                // +0x20
    void* m_pOptimizedDataMap;            // +0x28
    void* m_pExtra;                       // +0x30
};
static_assert(offsetof(SaveRestoreDataMap_t, dataNumFields) == 0x08, "dataNumFields offset");
static_assert(offsetof(SaveRestoreDataMap_t, dataClassName) == 0x10, "dataClassName offset");
static_assert(sizeof(SaveRestoreDataMap_t) == 0x38, "SaveRestoreDataMap_t size");

class ISave;

class IRestore {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void ReadAll(void* pLeafObject, SaveRestoreDataMap_t* pLeafMap) = 0; // +0x20
    virtual int ReadFields(const char* pName, void* pBaseData, SaveRestoreDataMap_t* pMap, typedescription_t* pFields, int fieldCount) = 0; // +0x28
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual int ReadInt() = 0; // +0x88
};

class ISaveRestoreOps {
public:
    virtual void Save(const SaveRestoreFieldInfo_t& fieldInfo, ISave* pSave) = 0;
    virtual void Restore(const SaveRestoreFieldInfo_t& fieldInfo, IRestore* pRestore) = 0;
    virtual bool IsEmpty(const SaveRestoreFieldInfo_t& fieldInfo) = 0;
    virtual void MakeEmpty(const SaveRestoreFieldInfo_t& fieldInfo) = 0;
};

struct ChangeAccessorFieldPathIndex_t {
    int16_t m_Value;
};
static_assert(sizeof(ChangeAccessorFieldPathIndex_t) == 2, "ChangeAccessorFieldPathIndex_t size");

// src: schema (work/schemas/server.dll.json CEntityIdentity, sizeof 0x78)
class CEntityIdentity {
public:
    CBaseEntity* m_pInstance;            // +0x00
    void* m_pClass;                      // +0x08
    uint32_t m_EHandle;                  // +0x10
    int32_t m_nameStringableIndex;       // +0x14
    const char* m_name;                  // +0x18
    const char* m_designerName;          // +0x20
    uint64_t m_nReserved28;              // +0x28
    uint32_t m_flags;                    // +0x30
    uint32_t m_nFlagsHigh;               // +0x34
    uint32_t m_fDataObjectTypes;         // +0x38
    int32_t m_PathIndex[5];              // +0x3c
    CEntityIdentity* m_pPrev;            // +0x50
    CEntityIdentity* m_pNext;            // +0x58
    CEntityIdentity* m_pPrevByClass;     // +0x60
    CEntityIdentity* m_pNextByClass;     // +0x68
    void* m_pId;                         // +0x70
};
static_assert(offsetof(CEntityIdentity, m_flags) == 0x30, "CEntityIdentity::m_flags offset");
static_assert(sizeof(CEntityIdentity) == 0x78, "CEntityIdentity size");

class INetworkStateLocalData {
public:
    virtual void Slot00() = 0;
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t nPathIndex) = 0; // slot 1 (+0x08)
};

class INetworkStateEntity {
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t nPathIndex) = 0; // slot 20 (+0xa0)
};

class INetworkStateAnimGraph {
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t nPathIndex) = 0; // slot 45 (+0x168)
};

class CEntityNetworkNotify : public INetworkStateEntity {
public:
    void* m_pszVScripts;            // +0x08
    CEntityIdentity* m_pEntity;     // +0x10
};
static_assert(offsetof(CEntityNetworkNotify, m_pEntity) == 0x10, "CEntityNetworkNotify::m_pEntity offset");

struct CChainerNotifyHeader {
    CEntityNetworkNotify* m_pEntity;              // +0x00
    int16_t m_nPathIndex;                         // +0x08
};
static_assert(offsetof(CChainerNotifyHeader, m_nPathIndex) == 0x08, "CChainerNotifyHeader::m_nPathIndex offset");

template <typename T, typename TNetworkVar, int N = -1>
class CNetworkUtlVectorBase {
public:
    int32_t m_Size;
    T* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    void InsertMultipleBefore(int32_t nElem, int32_t nNum);

    void SetCount(int32_t nCount) {
        int32_t nDelta = nCount - m_Size;
        if (nDelta > 0) {
            InsertMultipleBefore(m_Size, nDelta);
        } else if (nDelta < 0) {
            m_Size = nCount;
        }
        TNetworkVar::NetworkStateChanged(this);
    }
};

template <typename TOwner, uint32_t kOffset>
struct DirectNetworkVar {
    static void NetworkStateChanged(void* pVar) {
        TOwner* pOwner = reinterpret_cast<TOwner*>(static_cast<char*>(pVar) - kOffset);
        pOwner->NetworkStateChanged(kOffset, -1, ChangeAccessorFieldPathIndex_t{-1});
    }
};

template <uint32_t kOffset>
struct ChainedNetworkVar {
    static void NetworkStateChanged(void* pVar) {
        CChainerNotifyHeader* pChainer = reinterpret_cast<CChainerNotifyHeader*>(static_cast<char*>(pVar) - kOffset);
        if (pChainer->m_pEntity && !(pChainer->m_pEntity->m_pEntity->m_flags & 0x400u) && pChainer->m_nPathIndex != -1) {
            pChainer->m_pEntity->NetworkStateChanged(kOffset, -1, ChangeAccessorFieldPathIndex_t{pChainer->m_nPathIndex});
        }
    }
};

class CPointClientUIWorldPanel {
public:
    class NetworkVar_m_vecCSSClasses : public DirectNetworkVar<INetworkStateEntity, 0x818> {};
};

class CAnimGraphNetworkedVariables {
public:
    class NetworkVar_m_NetQuaternionVariables : public DirectNetworkVar<INetworkStateAnimGraph, 0x80> {};
    class NetworkVar_m_NetVectorVariables : public DirectNetworkVar<INetworkStateAnimGraph, 0x68> {};
    class NetworkVar_m_NetFloatVariables : public DirectNetworkVar<INetworkStateAnimGraph, 0x50> {};
    class NetworkVar_m_NetIntVariables : public DirectNetworkVar<INetworkStateAnimGraph, 0x38> {};
    class NetworkVar_m_NetByteVariables : public DirectNetworkVar<INetworkStateAnimGraph, 0x20> {};
    class NetworkVar_m_NetBoolVariables : public DirectNetworkVar<INetworkStateAnimGraph, 0x08> {};
};

class ActiveModelConfig_t {
public:
    class NetworkVar_m_AssociatedEntityNames : public ChainedNetworkVar<0x30> {};
    class NetworkVar_m_AssociatedEntities : public ChainedNetworkVar<0x18> {};
};

class CPathParticleRope {
public:
    class NetworkVar_m_PathNodes_RadiusScale : public DirectNetworkVar<INetworkStateEntity, 0x500> {};
    class NetworkVar_m_PathNodes_PinEnabled : public DirectNetworkVar<INetworkStateEntity, 0x4e8> {};
    class NetworkVar_m_PathNodes_Color : public DirectNetworkVar<INetworkStateEntity, 0x4d0> {};
    class NetworkVar_m_PathNodes_TangentOut : public DirectNetworkVar<INetworkStateEntity, 0x4b8> {};
    class NetworkVar_m_PathNodes_TangentIn : public DirectNetworkVar<INetworkStateEntity, 0x4a0> {};
    class NetworkVar_m_PathNodes_Position : public DirectNetworkVar<INetworkStateEntity, 0x488> {};
};

class CBaseCombatCharacter {
public:
    class NetworkVar_m_hMyWeapons : public DirectNetworkVar<INetworkStateEntity, 0x940> {};
};

class CBaseFlex {
public:
    class NetworkVar_m_flexWeight : public DirectNetworkVar<INetworkStateEntity, 0x7a0> {};
};

class CRagdollProp {
public:
    class NetworkVar_m_ragAngles : public DirectNetworkVar<INetworkStateEntity, 0x800> {};
    class NetworkVar_m_ragPos : public DirectNetworkVar<INetworkStateEntity, 0x7e8> {};
};

class CPlayerLocalData {
public:
    class NetworkVar_m_PostProcessingVolumes : public DirectNetworkVar<INetworkStateLocalData, 0x1b0> {};
};

class CPropVRHand {
public:
    class NetworkVar_m_hAttachments : public DirectNetworkVar<INetworkStateEntity, 0x900> {};
};

class CSceneEntity {
public:
    class NetworkVar_m_hActorList : public DirectNetworkVar<INetworkStateEntity, 0x4f0> {};
};

template <typename TVec, int FIELD_TYPE>
class CUtlVectorDataOps : public ISaveRestoreOps {
public:
    void Save(const SaveRestoreFieldInfo_t& fieldInfo, ISave* pSave) override;
    bool IsEmpty(const SaveRestoreFieldInfo_t& fieldInfo) override;

    void Restore(const SaveRestoreFieldInfo_t& fieldInfo, IRestore* pRestore) override {
        TVec* pUtlVector = static_cast<TVec*>(fieldInfo.pField);
        typedescription_t dataDesc = {
            static_cast<uint8_t>(FIELD_TYPE),
            "elems",
            0,
            1,
            2,
            nullptr,
            nullptr,
            nullptr,
            nullptr,
            -1,
            0.0f,
            nullptr,
            0,
            nullptr,
            nullptr
        };
        SaveRestoreDataMap_t dataMap = { &dataDesc, 1, "uv", nullptr, 0, nullptr, nullptr };
        int nElems = pRestore->ReadInt();
        pUtlVector->SetCount(nElems);
        if (nElems) {
            dataDesc.fieldSize = static_cast<uint16_t>(nElems);
            dataDesc.fieldSizeInBytes = nElems * static_cast<int32_t>(sizeof(*pUtlVector->m_pMemory));
            pRestore->ReadFields("elems", pUtlVector->m_pMemory, &dataMap, &dataDesc, 1);
        }
    }

    void MakeEmpty(const SaveRestoreFieldInfo_t& fieldInfo) override {
        TVec* pUtlVector = static_cast<TVec*>(fieldInfo.pField);
        pUtlVector->SetCount(0);
    }
};

// Explicit method instantiations for all 22 server.dll CNetworkUtlVectorBase data ops (44 methods: 22 MakeEmpty + 22 Restore)
#define INSTANTIATE_NET_UTLVEC_DATAOPS(ElemT, NetVarT, FieldType)                                                     \
    template void CUtlVectorDataOps<CNetworkUtlVectorBase<ElemT, NetVarT, -1>, FieldType>::MakeEmpty(                 \
        const SaveRestoreFieldInfo_t&);                                                                               \
    template void CUtlVectorDataOps<CNetworkUtlVectorBase<ElemT, NetVarT, -1>, FieldType>::Restore(                   \
        const SaveRestoreFieldInfo_t&, IRestore*)

INSTANTIATE_NET_UTLVEC_DATAOPS(CUtlSymbolLarge, CPointClientUIWorldPanel::NetworkVar_m_vecCSSClasses, FIELD_STRING);
INSTANTIATE_NET_UTLVEC_DATAOPS(Quaternion, CAnimGraphNetworkedVariables::NetworkVar_m_NetQuaternionVariables, FIELD_QUATERNION);
INSTANTIATE_NET_UTLVEC_DATAOPS(Vector, CAnimGraphNetworkedVariables::NetworkVar_m_NetVectorVariables, FIELD_VECTOR);
INSTANTIATE_NET_UTLVEC_DATAOPS(float, CAnimGraphNetworkedVariables::NetworkVar_m_NetFloatVariables, FIELD_FLOAT);
INSTANTIATE_NET_UTLVEC_DATAOPS(int32_t, CAnimGraphNetworkedVariables::NetworkVar_m_NetIntVariables, FIELD_INTEGER);
INSTANTIATE_NET_UTLVEC_DATAOPS(uint8_t, CAnimGraphNetworkedVariables::NetworkVar_m_NetByteVariables, FIELD_CHARACTER);
INSTANTIATE_NET_UTLVEC_DATAOPS(bool, CAnimGraphNetworkedVariables::NetworkVar_m_NetBoolVariables, FIELD_BOOLEAN);
INSTANTIATE_NET_UTLVEC_DATAOPS(CUtlSymbolLarge, ActiveModelConfig_t::NetworkVar_m_AssociatedEntityNames, FIELD_STRING);
INSTANTIATE_NET_UTLVEC_DATAOPS(CHandle<CBaseModelEntity>, ActiveModelConfig_t::NetworkVar_m_AssociatedEntities, FIELD_EHANDLE);
INSTANTIATE_NET_UTLVEC_DATAOPS(float, CPathParticleRope::NetworkVar_m_PathNodes_RadiusScale, FIELD_FLOAT);
INSTANTIATE_NET_UTLVEC_DATAOPS(bool, CPathParticleRope::NetworkVar_m_PathNodes_PinEnabled, FIELD_BOOLEAN);
INSTANTIATE_NET_UTLVEC_DATAOPS(Vector, CPathParticleRope::NetworkVar_m_PathNodes_Color, FIELD_VECTOR);
INSTANTIATE_NET_UTLVEC_DATAOPS(Vector, CPathParticleRope::NetworkVar_m_PathNodes_TangentOut, FIELD_VECTOR);
INSTANTIATE_NET_UTLVEC_DATAOPS(Vector, CPathParticleRope::NetworkVar_m_PathNodes_TangentIn, FIELD_VECTOR);
INSTANTIATE_NET_UTLVEC_DATAOPS(Vector, CPathParticleRope::NetworkVar_m_PathNodes_Position, FIELD_VECTOR);
INSTANTIATE_NET_UTLVEC_DATAOPS(CHandle<CBaseCombatWeapon>, CBaseCombatCharacter::NetworkVar_m_hMyWeapons, FIELD_EHANDLE);
INSTANTIATE_NET_UTLVEC_DATAOPS(float, CBaseFlex::NetworkVar_m_flexWeight, FIELD_FLOAT);
INSTANTIATE_NET_UTLVEC_DATAOPS(QAngle, CRagdollProp::NetworkVar_m_ragAngles, FIELD_QANGLE);
INSTANTIATE_NET_UTLVEC_DATAOPS(Vector, CRagdollProp::NetworkVar_m_ragPos, FIELD_POSITION_VECTOR);
INSTANTIATE_NET_UTLVEC_DATAOPS(CHandle<CPostProcessingVolume>, CPlayerLocalData::NetworkVar_m_PostProcessingVolumes, FIELD_EHANDLE);
INSTANTIATE_NET_UTLVEC_DATAOPS(CHandle<CBaseVRHandAttachment>, CPropVRHand::NetworkVar_m_hAttachments, FIELD_EHANDLE);
INSTANTIATE_NET_UTLVEC_DATAOPS(CHandle<CBaseFlex>, CSceneEntity::NetworkVar_m_hActorList, FIELD_EHANDLE);
#undef INSTANTIATE_NET_UTLVEC_DATAOPS
