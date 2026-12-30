#pragma once
// src: RTTI (CPredictionCopyUtlVector, CUtlVectorPredictionCopyDataOps,
//            CReferencedFieldPredictionCopyDataOps, CComponentPredictionCopyDataOps);
//      schema (work/schemas/client.dll.json CAnimationLayer, sizeof 176);
//      str `C:\buildworker\dac_rel_win64\build\src\public\tier2\fieldpath.h`
//
// Shared Source 2 client prediction copy / datamap field ops header.
// Reuses shared types from client_entities.h, tier1/utlmemory.h, tier1/utlvector.h,
// tier1_containers.h, and tier1/memstack.h with zero ODR conflicts.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "client_base_animating_controller.h"
#include "mathlib_types.h"
#include "networked_quantized_float.h"
#include "tier1/memstack.h"
#include "tier1/utldelegate.h"
#include "tier1/utlstack.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...); // src: imp:tier0.dll!Msg

// ---- Math / Animation types grounded against client.dll RTTI & schema ----

class C_BaseAnimatingOverlayController;

// src: schema - CNetworkedSequenceOperation (0x40), embedded at +0x18 in CAnimationLayer.
struct CNetworkedSequenceOperation {
    CNetworkedSequenceOperation(const CNetworkedSequenceOperation& src)
        : m_flWeight(src.m_flWeight) {
        m_pVtable = src.m_pVtable;
        m_hSequence = src.m_hSequence;
        m_flPrevCycle = src.m_flPrevCycle;
        m_flCycle = src.m_flCycle;
        m_bSequenceChangeNetworked = src.m_bSequenceChangeNetworked;
        m_bDiscontinuity = src.m_bDiscontinuity;
        m_flPrevCycleFromDiscontinuity = src.m_flPrevCycleFromDiscontinuity;
        m_flPrevCycleForAnimEventDetection = src.m_flPrevCycleForAnimEventDetection;
    }

    void* m_pVtable;
    int32_t m_hSequence;
    float m_flPrevCycle;
    float m_flCycle;
    CNetworkedQuantizedFloat m_flWeight;
    bool m_bSequenceChangeNetworked;
    bool m_bDiscontinuity;
    float m_flPrevCycleFromDiscontinuity;
    float m_flPrevCycleForAnimEventDetection;
};
static_assert(sizeof(CNetworkedSequenceOperation) == 0x40, "sequence operation size");

class C_BaseEntity;
struct AnimationOperation_t; // animation_operation.h

// src: schema (work/schemas/client.dll.json CAnimationLayer, sizeof 176, 15 fields)
class CAnimationLayer {
public:
    // Callbacks for changed network fields; the names are the strings registered with them (client.dll:0x2f8a40).
    void animationLayerOpChanged();                                                      // src: client.dll:0x5e0530
    void animationLayerOrderChanged(C_BaseEntity* pEntity, const int32_t* pNewValue);    // src: client.dll:0x5e0290 guess: parameter names
    void animationLayerCycleReset();                                                     // src: client.dll:0x5e01b0

    // The layer as one operation; its weight follows the fade in and fade out of the sequence. guess: name
    void GetOperation(AnimationOperation_t* pOperation) const; // src: client.dll:0x5e0b50
    static const int ANIM_LAYER_FIXED_WEIGHT = 0x80; // guess: name; client.dll:0x5e0b82 skips the fades when it is set
    bool IsWeightFixed() const { return (m_nFlags & ANIM_LAYER_FIXED_WEIGHT) != 0; } // guess: name

    void* m_pVtable;              // +0x00
    void* m_pOwner;               // +0x08
    void* m_pChainer;             // +0x10
    CNetworkedSequenceOperation m_op; // +0x18
    int32_t m_nOrder;             // +0x58 (prediction map, 0x5dfc70)
    CNetworkedQuantizedFloat m_flPlaybackRate; // +0x60
    bool m_bLooping;              // +0x78 (one byte is compared, client.dll:0x5e0b8d)
    int32_t m_nNewSequenceParity; // +0x7c (offset 124, span 4)
    int32_t m_nFlags;             // +0x80 (offset 128, span 4)
    uint32_t m_bSequenceFinished; // +0x84 (offset 132, span 4)
    float m_flKillRate;           // +0x88 (offset 136, span 4)
    float m_flKillDelay;          // +0x8c (offset 140, span 4)
    float m_flLayerAnimtime;      // +0x90 (offset 144, span 4)
    float m_flLayerFadeOuttime;   // +0x94 (offset 148, span 4)
    int32_t m_nActivity;          // +0x98 (offset 152, span 4)
    int32_t m_nPriority;          // +0x9c (offset 156, span 4)
    float m_flLastEventCycle;     // +0xa0 (offset 160, span 4)
    float m_flLastAccess;         // +0xa4
    C_BaseAnimatingOverlayController* m_pOverlayController; // +0xa8 src: guess - client.dll:0x62c0c3
};
static_assert(offsetof(CAnimationLayer, m_op) == 24, "CAnimationLayer::m_op offset");
static_assert(offsetof(CAnimationLayer, m_nOrder) == 88, "CAnimationLayer::m_nOrder offset");
static_assert(offsetof(CAnimationLayer, m_bLooping) == 120, "CAnimationLayer::m_bLooping offset");
static_assert(offsetof(CAnimationLayer, m_flLastAccess) == 164, "CAnimationLayer::m_flLastAccess offset");
static_assert(sizeof(CAnimationLayer) == 176, "CAnimationLayer size");

// ---- NetworkVar tag classes & network vector wrappers (RTTI exact names) ----

template <typename T, typename NetworkVarT, int N = -1>
class CNetworkUtlVectorBase { // src: RTTI CNetworkUtlVectorBase<T, NetworkVarT, -1>
public:
    typedef T ElemType_t;

    int32_t Count() const { return m_Size; }
    T* Base() { return m_Memory.Base(); }
    T& Element(int32_t i) { return m_Memory[i]; }
    void Set(int index, const T& value) {
        if (Element(index) != value) {
            NetworkVarT::NetworkStateChanged(this, index);
            Element(index) = value;
        }
    }
    int InsertMultipleBefore(int elem, int num);

    int32_t m_Size;            // +0x00
    CUtlMemory<T, int> m_Memory; // +0x08
};
// src: schema server.dll, RTTI network vector tags, server.dll:0x3e56d0 datamap.
class CAnimGraphNetworkedVariables {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual void SetByte(int group, int index, unsigned char value); // slot 22, server.dll:0x3e6200
    virtual void SetBool(int group, int index, bool value); // slot 23, server.dll:0x3e6170
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44();
    virtual void NetworkStateChanged(uint32_t offset, int index, int path); // slot 45, signed -1 in r9d

    class NetworkVar_m_NetBoolVariables {
    public:
        static void NetworkStateChanged(void* member, int index) {
            constexpr uint32_t offset = offsetof(CAnimGraphNetworkedVariables, m_NetBoolVariables);
            auto owner = reinterpret_cast<CAnimGraphNetworkedVariables*>(static_cast<char*>(member) - offset);
            owner->NetworkStateChanged(offset, index, -1);
        }
    };
    CNetworkUtlVectorBase<bool, NetworkVar_m_NetBoolVariables> m_NetBoolVariables;
    class NetworkVar_m_NetByteVariables {
    public:
        static void NetworkStateChanged(void* member, int index) {
            constexpr uint32_t offset = offsetof(CAnimGraphNetworkedVariables, m_NetByteVariables);
            auto owner = reinterpret_cast<CAnimGraphNetworkedVariables*>(static_cast<char*>(member) - offset);
            owner->NetworkStateChanged(offset, index, -1);
        }
    };
    CNetworkUtlVectorBase<unsigned char, NetworkVar_m_NetByteVariables> m_NetByteVariables;
    class NetworkVar_m_NetIntVariables;
    CNetworkUtlVectorBase<int, NetworkVar_m_NetIntVariables> m_NetIntVariables;
    class NetworkVar_m_NetFloatVariables;
    CNetworkUtlVectorBase<float, NetworkVar_m_NetFloatVariables> m_NetFloatVariables;
    class NetworkVar_m_NetVectorVariables;
    CNetworkUtlVectorBase<Vector, NetworkVar_m_NetVectorVariables> m_NetVectorVariables;
    class NetworkVar_m_NetQuaternionVariables;
    CNetworkUtlVectorBase<Quaternion, NetworkVar_m_NetQuaternionVariables> m_NetQuaternionVariables;

    class NetworkVar_m_PredNetBoolVariables {
    public:
        static void NetworkStateChanged(void* member, int index) {
            constexpr uint32_t offset = offsetof(CAnimGraphNetworkedVariables, m_PredNetBoolVariables);
            auto owner = reinterpret_cast<CAnimGraphNetworkedVariables*>(static_cast<char*>(member) - offset);
            owner->NetworkStateChanged(offset, index, -1);
        }
    };
    CNetworkUtlVectorBase<bool, NetworkVar_m_PredNetBoolVariables> m_PredNetBoolVariables;
    class NetworkVar_m_PredNetByteVariables {
    public:
        static void NetworkStateChanged(void* member, int index) {
            constexpr uint32_t offset = offsetof(CAnimGraphNetworkedVariables, m_PredNetByteVariables);
            auto owner = reinterpret_cast<CAnimGraphNetworkedVariables*>(static_cast<char*>(member) - offset);
            owner->NetworkStateChanged(offset, index, -1);
        }
    };
    CNetworkUtlVectorBase<unsigned char, NetworkVar_m_PredNetByteVariables> m_PredNetByteVariables;
    class NetworkVar_m_PredNetIntVariables;
    CNetworkUtlVectorBase<int, NetworkVar_m_PredNetIntVariables> m_PredNetIntVariables;
    class NetworkVar_m_PredNetFloatVariables;
    CNetworkUtlVectorBase<float, NetworkVar_m_PredNetFloatVariables> m_PredNetFloatVariables;
    class NetworkVar_m_PredNetVectorVariables;
    CNetworkUtlVectorBase<Vector, NetworkVar_m_PredNetVectorVariables> m_PredNetVectorVariables;
    class NetworkVar_m_PredNetQuaternionVariables;
    CNetworkUtlVectorBase<Quaternion, NetworkVar_m_PredNetQuaternionVariables> m_PredNetQuaternionVariables;
    float m_flLastTeleportTime;
};
static_assert(offsetof(CAnimGraphNetworkedVariables, m_NetBoolVariables) == 8, "network bool vector");
static_assert(offsetof(CAnimGraphNetworkedVariables, m_PredNetBoolVariables) == 0x98, "predicted bool vector");
static_assert(sizeof(CAnimGraphNetworkedVariables) == 304, "server schema size");
static_assert(sizeof(CNetworkUtlVectorBase<bool, CAnimGraphNetworkedVariables::NetworkVar_m_PredNetBoolVariables>) == 0x18,
              "CNetworkUtlVectorBase size");

template <typename T, typename NetworkVarT, int N = -1>
class CUtlVectorEmbeddedNetworkVar { // src: RTTI CUtlVectorEmbeddedNetworkVar<CAnimationLayer, NetworkVar_m_AnimOverlay, -1>
public:
    typedef T ElemType_t;

    int32_t Count() const { return m_Size; }
    T* Base() { return m_Memory.Base(); }
    T& Element(int32_t i) { return m_Memory[i]; }
    void SetCount(int32_t nCount);

    int32_t m_Size;            // +0x00
    CUtlMemory<T, int> m_Memory; // +0x08
};

// src: RTTI - client.dll:0x10dc958. Only the first embedded vector is needed here.
class C_BaseAnimatingOverlayController : public C_BaseAnimatingController {
public:
    class NetworkVar_m_AnimOverlay;
    CUtlVectorEmbeddedNetworkVar<CAnimationLayer, NetworkVar_m_AnimOverlay> m_AnimOverlay;
};
static_assert(offsetof(C_BaseAnimatingOverlayController, m_AnimOverlay) == 0x450, "overlay vector");
static_assert(offsetof(CAnimationLayer, m_pOverlayController) == 0xa8, "overlay controller");
static_assert(sizeof(CUtlVectorEmbeddedNetworkVar<CAnimationLayer, C_BaseAnimatingOverlayController::NetworkVar_m_AnimOverlay>) == 0x18,
              "CUtlVectorEmbeddedNetworkVar size");

// ---- CFieldPath (public/tier2/fieldpath.h) ----

struct CFieldPath { // src: str `C:\buildworker\dac_rel_win64\build\src\public\tier2\fieldpath.h`, sizeof 0x18
    union {
        uint16_t* m_pElements;
        uint16_t m_InlineElements[8];
    };
    int16_t m_nCount;
    bool m_bReadOnly;

    CFieldPath() : m_nCount(0), m_bReadOnly(false) {}

    // forceinline: Valve public/tier2/fieldpath.h FORCEINLINE CFieldPath::operator= inlined in PredictionCopy ctors
    __forceinline CFieldPath& operator=(const CFieldPath& other) {
        if (&other != this) {
            m_bReadOnly = false;
            Path_SetCount(other.m_nCount);
            if (other.m_nCount > 0) {
                const uint16_t* pSrc = other.m_bReadOnly ? other.m_pElements : other.m_InlineElements;
                memmove(m_InlineElements, pSrc, static_cast<size_t>(other.m_nCount) * sizeof(uint16_t));
            }
        }
        return *this;
    }

    // forceinline: Valve public/tier2/fieldpath.h FORCEINLINE CFieldPath::Path_SetCount
    __forceinline void Path_SetCount(int16_t nCount) {
        if (nCount <= 6) {
            m_nCount = nCount;
        } else {
            UTL_ERROR("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier2\\fieldpath.h", 0x1d3, "CFieldPath::Path_SetCount",
                      "Path_SetCount failed, depth already == DEFAULT_MAX_PATH_DEPTH(%d)", 6);
        }
    }

    CUtlStringSave ToString() const; // src: client.dll:0xc22c10
};
static_assert(sizeof(CFieldPath) == 0x18, "CFieldPath size");

// ---- Optimized datamap & prediction copy interfaces ----

class IPredictionCopyDataOps;

// src: public/datamap.h typedescription_t (0x68: the stride of datamap_t::dataDesc at client.dll:0x31b9ed)
struct typedescription_t {
    uint8_t m_FieldType;                // +0x00
    const char* m_pszFieldName;         // +0x08
    int32_t m_nRawOffset;               // +0x10
    uint16_t m_nFieldSize;              // +0x14
    int32_t m_nFlags;                   // +0x18
    const char* m_pszExternalName;      // +0x20
    void* m_pSaveRestoreOps;            // +0x28
    void* m_pInputFunc;                 // +0x30
    datamap_t* m_pEmbeddedMap;          // +0x38
    int32_t m_nFieldSizeInBytes;        // +0x40
    float m_flFieldTolerance;           // +0x44
    union { // public Source SDK: int fieldOffset[TD_OFFSET_COUNT]
        struct {
            int32_t m_nFieldOffset;     // +0x48
            int32_t m_nPackedOffset;    // +0x4c
        };
        int32_t m_nOffsets[2];
    };
    uint16_t m_nOverrideCount;          // +0x50
    IPredictionCopyDataOps* m_pPredOps; // +0x58
    datamap_t* m_pSubMap;               // +0x60
};
static_assert(sizeof(typedescription_t) == 0x68, "typedescription_t size");

struct optimized_field_t : typedescription_t { // src: client.dll:0x2d9800, 0x254b60, sizeof 0x70
    void* m_pExtra;                     // +0x68
};
static_assert(offsetof(optimized_field_t, m_nFlags) == 0x18, "optimized_field_t::m_nFlags offset");
static_assert(offsetof(optimized_field_t, m_nFieldSizeInBytes) == 0x40, "optimized_field_t::m_nFieldSizeInBytes offset");
static_assert(offsetof(optimized_field_t, m_nFieldOffset) == 0x48, "optimized_field_t::m_nFieldOffset offset");
static_assert(offsetof(optimized_field_t, m_pPredOps) == 0x58, "optimized_field_t::m_pPredOps offset");
static_assert(sizeof(optimized_field_t) == 0x70, "optimized_field_t size");

// public Source SDK predictioncopy.h; the two flattened lists of a data map. guess: PC_COPYTYPE_COUNT
enum { TD_OFFSET_NORMAL = 0, TD_OFFSET_PACKED, TD_OFFSET_COUNT }; // public Source SDK datamap.h
enum { PC_NON_NETWORKED_ONLY = 0, PC_NETWORKED_ONLY, PC_COPYTYPE_COUNT, PC_EVERYTHING = PC_COPYTYPE_COUNT };

// src: public Source SDK datamap.h flattenedoffsets_t, datamapinfo_t; client.dll:0x319da0 compares both vectors and the two sizes
struct datarun_t { // stride 0x14; the length is printed by client.dll:0x31a0c0, the offset by 0x31a0b2
    int m_nStartFlatField;  // +0x00
    int m_nEndFlatField;    // +0x04 last field, inclusive (client.dll:0x31a032)
    int m_nLength;          // +0x08
    int m_nStartOffset[2];  // +0x0c normal, packed (TD_OFFSET_COUNT)
};
static_assert(sizeof(datarun_t) == 0x14, "datarun_t size");
struct flattenedoffsets_t {
    CUtlVector<typedescription_t> m_Flattened; // +0x00
    CUtlVector<typedescription_t> m_Flattened18; // +0x18 guess: a second list, not in the public SDK
    int m_nPackedSize;                         // +0x30
    int m_nPackedStartOffset;                  // +0x34

    ~flattenedoffsets_t(); // client.dll:0x29bf80 (the body of two vectors; called at 0x3245b1)
};
struct datamapinfo_t {
    flattenedoffsets_t m_Flat;                 // +0x00
    CUtlVector<datarun_t> m_CopyRuns;          // +0x38
};
static_assert(sizeof(datamapinfo_t) == 0x50, "datamapinfo_t size");

struct optimized_datamap_t {
    datamapinfo_t m_Info[PC_COPYTYPE_COUNT];     // +0x00
    CUtlVector<optimized_field_t> m_CustomFields; // +0xa0 guess: name

    ~optimized_datamap_t(); // client.dll:0x3244d0
};
static_assert(offsetof(optimized_datamap_t, m_CustomFields) == 0xa0, "optimized_datamap_t::m_CustomFields offset");

struct PredictionCopyOverride_t { // guess: names; stride 0x10 (client.dll:0x31ae33)
    CUtlString m_strFieldName;  // +0x00
    uint64_t m_nUnk08;          // +0x08 guess: not read by a reconstructed function
};
static_assert(sizeof(PredictionCopyOverride_t) == 0x10, "PredictionCopyOverride_t size");

// src: str "CPredictionCopyBuilder::BuildPackedFlattenedOffsetsForList" (client.dll:0x324000); public Source SDK predictioncopy.h
class CPredictionCopyBuilder {
public:
    datamap_t* m_pRootMap; // +0x00
    bool m_bForceRebuild;  // +0x08 guess: name (when set, the steps are printed, client.dll:0x31ad7b, 0x32406c)

    void Optimize(datamap_t* pMap); // client.dll:0x31ad30; guess: name
    // guess: names of the steps of Optimize
    void BuildFlattenedLists(datamap_t* pMap);                                  // client.dll:0x31af80
    void CollectOverrides(datamap_t* pMap, CUtlVector<PredictionCopyOverride_t>& overrides); // client.dll:0x31b850
    bool ApplyOverride(datamap_t* pMap, const char* pszFieldName, const PredictionCopyOverride_t& override); // client.dll:0x31ba60
    void BuildPackedOffsets(datamap_t* pMap, int& nOffset);                     // client.dll:0x31b330
    datamap_t* CollapseMutations(datamap_t* pMap); // client.dll:0x31b670; guess: name
    int BuildPackedFlattenedOffsetsForList(int nOffset, CUtlVector<typedescription_t>& list); // client.dll:0x324000
};
typedef CPredictionCopyBuilder CDataMapOptimizer; // the name before the string was found

// guess: names; true when two descriptions differ
bool operator!=(const typedescription_t& a, const typedescription_t& b); // src: client.dll:0xc22e30
bool operator!=(const datamap_t& a, const datamap_t& b);                 // src: client.dll:0x319da0

// src: public Source SDK predictioncopy.h CPredictionCopy::PrepareDataMap
inline void PrepareDataMap(datamap_t* pMap) {
    CDataMapOptimizer optimizer;
    optimizer.m_pRootMap = pMap;
    optimizer.m_bForceRebuild = false;
    optimizer.Optimize(pMap);
}

struct FindFieldResult_t { // src: client.dll:0x319a90 return struct (16B)
    void* m_pField;
    void* m_pObject;
};
static_assert(sizeof(FindFieldResult_t) == 0x10, "FindFieldResult_t size");

extern FindFieldResult_t PredictionCopy_FindField(const void* pQuery, datamap_t* pMap, void* pObj); // src: client.dll:0x319a90

typedef IPredictionCopyable IPredictionCopyBuffer; // the older name in the sources

struct PredictionSide_t {
    IPredictionCopyBuffer* m_pBuffer;
    void* m_pSideData;
};

struct PredictionFieldDesc_t {
    datamap_t* m_pMap;          // +0x00 (its class name is printed, client.dll:0x319601)
    optimized_field_t* m_pField; // +0x08
    int m_nElement;             // +0x10 guess: name; element of an array, printed as "[%d]" unless -1 (client.dll:0x319604)
};
static_assert(offsetof(PredictionFieldDesc_t, m_nElement) == 0x10, "PredictionFieldDesc_t::m_nElement");

struct PackedArrayHeader_t {
    int32_t m_nCount;
    int32_t m_nOffset;
};

struct PackedRefHeader_t { // src: client.dll:0x253fa0, 0x254c70
    int32_t m_nOffset;
    bool m_bExists;
};

class Vector;

class CPredictionCopy { // src: client.dll:0x3211a0 (+0x08 m_pDestBuffer, +0x24/+0x28 offset indices, +0x38 m_pszOperation, +0x90 m_bPerformCopy, +0x91 m_bSpew)
public:
    // src: public Source SDK predictioncopy.h (difftype_t, optype_t, the constructor and the members with their names)
    enum difftype_t { DIFFERS = 0, IDENTICAL, WITHINTOLERANCE };
    enum optype_t {
        TRANSFERDATA_COPYONLY = 0,         // data copying only (uses runs)
        TRANSFERDATA_ERRORCHECK_NOSPEW,    // checks for errors, returns after first error found
        TRANSFERDATA_ERRORCHECK_SPEW,      // checks for errors, reports all errors to console
        TRANSFERDATA_ERRORCHECK_DESCRIBE,  // used by hud_pdump, dumps values, etc, for all fields
    };
    typedef CUtlDelegate<void(const CFieldPath*, const char*, const char*, const char*, const char*, int, const char*)> DescribeFunc_t;
    typedef CUtlDelegate<bool(const PredictionFieldDesc_t*, CUtlString*)> ElementNameFunc_t; // guess: name

    // Expanded in client.dll:0x326a20, 0x7cb2b0, 0x7cbfd0, 0x7cc560.
    CPredictionCopy(int type, IPredictionCopyable* dest, IPredictionCopyable* src, optype_t opType)
        : m_nDestStorageType(0), m_nSrcStorageType(0), m_nDestOffsetIndex(0), m_nSrcOffsetIndex(0), m_nErrorCount(0), m_nEntIndex(-1),
          m_pWatchField(nullptr), m_pOperation(nullptr), m_bPerformCopy(false), m_bSpew(false) {
        static const int s_nTypeMasks[] = { 1, 2, 3 }; // PC_NON_NETWORKED_ONLY, PC_NETWORKED_ONLY, PC_EVERYTHING; client.dll:0xda8e00
        m_OpType = opType;
        m_nType = type;
        m_nTypeMask = s_nTypeMasks[type];
        m_pDestBuffer = dest;
        m_pSrcBuffer = src;
        m_nDestStorageType = dest->GetStorageType();
        m_nSrcStorageType = src->GetStorageType();
        m_nDestOffsetIndex = m_nDestStorageType == 1 ? TD_OFFSET_PACKED : TD_OFFSET_NORMAL;
        m_nSrcOffsetIndex = m_nSrcStorageType == 1 ? TD_OFFSET_PACKED : TD_OFFSET_NORMAL;
    }
    void SetDescribeFunc(const DescribeFunc_t& func) { m_FnDescribe = func; }          // guess: name; client.dll:0x326af6
    void SetElementNameFunc(const ElementNameFunc_t& func) { m_FnElementName = func; } // guess: name; client.dll:0x7cb421

    int TransferData(const char* operation, int entindex, datamap_t* dmap); // src: client.dll:0x322aa0

    optype_t m_OpType;
    int32_t m_nType;
    IPredictionCopyBuffer* m_pDestBuffer; // +0x08
    IPredictionCopyBuffer* m_pSrcBuffer;  // +0x10
    int32_t m_nDestStorageType; // +0x18 guess: name
    int32_t m_nSrcStorageType;  // +0x1c guess: name
    int32_t m_nTypeMask;        // +0x20 guess: name; bit 0 the fields without network, bit 1 the networked ones
    int32_t m_nDestOffsetIndex; // +0x24
    int32_t m_nSrcOffsetIndex;  // +0x28
    // src: public Source SDK predictioncopy.h (m_nErrorCount, m_nEntIndex, m_FnDescribe, m_FieldStack); client.dll:0x319560, 0x319830
    int32_t m_nErrorCount;      // +0x2c
    int32_t m_nEntIndex;        // +0x30
    CUtlString m_strOperation;  // +0x38 guess: name; printed as the operation (client.dll:0x319560)
    DescribeFunc_t m_FnDescribe;                     // +0x40
    ElementNameFunc_t m_FnElementName;               // +0x50 guess: name
    CUtlStack<const typedescription_t*> m_FieldStack; // +0x60
    const typedescription_t* m_pWatchField;          // +0x80
    const char* m_pOperation;                        // +0x88 (client.dll:0x319c00)
    bool m_bPerformCopy;
    bool m_bSpew;

    // src: guess - client.dll:0x321950, LTCG eliminates argument 3 in r8
    void CompareData(const CFieldPath* path, int flags, datamap_t* map, void* dst, void* src);
    void TransferData(const CFieldPath* pPath, datamap_t* pMap, void* pDst, void* pSrc); // src: client.dll:0x3211a0

    // src: public Source SDK predictioncopy.h CPredictionCopy
    void ReportFieldsDiffer(const PredictionFieldDesc_t* pField, const char* fmt, ...); // client.dll:0x319560
    void DescribeFields(const CFieldPath* pPath, const PredictionFieldDesc_t* pField, difftype_t dt, const char* pszType, const char* fmt, ...); // client.dll:0x319830
    void DescribeVector(const CFieldPath* pPath, const PredictionFieldDesc_t* pField, difftype_t dt, const Vector& outValue, const Vector& inValue); // client.dll:0x318db0
    void DescribeQuaternion(const CFieldPath* pPath, const PredictionFieldDesc_t* pField, difftype_t dt, const Quaternion& outValue, const Quaternion& inValue); // client.dll:0x318f20
    void DescribeEHandle(const CFieldPath* pPath, const PredictionFieldDesc_t* pField, difftype_t dt, const CEntityHandle* pOut, const CEntityHandle* pIn); // client.dll:0x319100
    // guess: overloads for the cell coordinate vector, whose plain value is its first member
    difftype_t CompareVector(const PredictionFieldDesc_t* pField, const CNetworkOriginCellCoordQuantizedVector* pOut, const CNetworkOriginCellCoordQuantizedVector* pIn, int nCount); // client.dll:0x318c80
    void DescribeVector(const CFieldPath* pPath, const PredictionFieldDesc_t* pField, difftype_t dt, const CNetworkOriginCellCoordQuantizedVector& outValue, const CNetworkOriginCellCoordQuantizedVector& inValue); // client.dll:0x3193a0
};
static_assert(offsetof(CPredictionCopy, m_pDestBuffer) == 0x08, "CPredictionCopy::m_pDestBuffer offset");
static_assert(offsetof(CPredictionCopy, m_nDestOffsetIndex) == 0x24, "CPredictionCopy::m_nDestOffsetIndex offset");
static_assert(offsetof(CPredictionCopy, m_FieldStack) == 0x60, "CPredictionCopy::m_FieldStack offset");
static_assert(offsetof(CPredictionCopy, m_strOperation) == 0x38, "CPredictionCopy::m_strOperation offset");
static_assert(offsetof(CPredictionCopy, m_bPerformCopy) == 0x90, "CPredictionCopy::m_bPerformCopy offset");
static_assert(offsetof(CPredictionCopy, m_bSpew) == 0x91, "CPredictionCopy::m_bSpew offset");
static_assert(sizeof(CPredictionCopy) == 0x98, "CPredictionCopy size"); // client.dll:0x7cb34d

struct PredictionCopyContext_t { // src: client.dll:0x253fa0, 0x785990
    PredictionSide_t m_Dst;
    PredictionSide_t m_Src;
    PredictionFieldDesc_t m_FieldDesc;
    CPredictionCopy* m_pCopy;
};
static_assert(offsetof(PredictionCopyContext_t, m_Src) == 0x10, "PredictionCopyContext_t::m_Src offset");
static_assert(offsetof(PredictionCopyContext_t, m_FieldDesc) == 0x20, "PredictionCopyContext_t::m_FieldDesc offset");
static_assert(offsetof(PredictionCopyContext_t, m_pCopy) == 0x38, "PredictionCopyContext_t::m_pCopy offset");

class IPredictionCopyDataOps { // src: RTTI IPredictionCopyDataOps vtable (8 slots, client.dll:0xd77028)
public:
    virtual void TransferData(const CFieldPath* pPath, datamap_t* pMap, PredictionCopyContext_t* pCtx) = 0; // slot 0 (+0x00)
    virtual int CompareData(const CFieldPath*, datamap_t*, PredictionCopyContext_t*) = 0;                                                                          // slot 1 (+0x08)
    virtual void DescribeData() = 0;                                                                         // slot 2 (+0x10)
    virtual int32_t ComputePackedSize(datamap_t* pMap, void* pObj, void* pField) = 0;                        // slot 3 (+0x18)
    virtual void v4();                                                                                       // slot 4 (+0x20)
    virtual void v5();                                                                                       // slot 5 (+0x28)
    virtual FindFieldResult_t FindField(const void* pQuery, datamap_t* pMap, void* pObj, void* pField) = 0;  // slot 6 (+0x30)
    virtual void v7();                                                                                       // slot 7 (+0x38)
};

// ---- Accessor helpers (client.dll:0x613600, 0x254dd0) ----

struct CComponentAccessor { // src: client.dll:0x613600 (388B)
    int32_t m_nStorageType;
    IPredictionCopyBuffer* m_pBuffer;
    optimized_field_t* m_pField;
    int32_t* m_pPackedOffset;
    CFieldPath m_Path;
    bool m_bSpew;

    CComponentAccessor(const CFieldPath* pPath, const PredictionFieldDesc_t* pDesc, const PredictionSide_t* pSide, bool bSpew);
};
static_assert(offsetof(CComponentAccessor, m_Path) == 0x20, "CComponentAccessor::m_Path offset");
static_assert(offsetof(CComponentAccessor, m_bSpew) == 0x38, "CComponentAccessor::m_bSpew offset");

template <typename T>
class CReferencedFieldAccessor { // src: client.dll:0x254dd0 (412B ctor), 0x254c70/0x786130 (SetExists), 0x253fa0/0x785990 (TransferData)
public:
    datamap_t* m_pMap;                  // +0x00
    int32_t m_nStorageType;             // +0x08
    T** m_pFieldPtr;                    // +0x10
    IPredictionCopyBuffer* m_pBuffer;   // +0x18
    optimized_field_t* m_pField;        // +0x20
    PackedRefHeader_t* m_pPackedHeader; // +0x28
    CFieldPath m_Path;                  // +0x30
    bool m_bSpew;                       // +0x48

    CReferencedFieldAccessor(const CFieldPath* pPath, datamap_t* pMap, const PredictionFieldDesc_t* pDesc, const PredictionSide_t* pSide, bool bSpew);

    // forceinline: CReferencedFieldAccessor::Exists inlined in TransferData (0x253fa0, 0x785990)
    __forceinline bool Exists() const {
        if (m_nStorageType == 1) {
            return m_pPackedHeader->m_bExists;
        }
        if (!m_pFieldPtr) {
            return false;
        }
        return *m_pFieldPtr != nullptr;
    }

    // forceinline: CReferencedFieldAccessor::GetPtr inlined in TransferData (0x253fa0, 0x785990)
    __forceinline void* GetPtr() const {
        if (!Exists()) {
            return nullptr;
        }
        if (m_nStorageType == 1) {
            uint8_t* pPtr = static_cast<uint8_t*>(m_pBuffer->GetBasePtr()) + m_pPackedHeader->m_nOffset;
            if (m_bSpew) {
                Msg("%s at offset %lld start of referenced\n",
                    m_Path.ToString().Get(),
                    static_cast<ptrdiff_t>(pPtr - static_cast<uint8_t*>(m_pBuffer->GetBasePtr())));
            }
            return pPtr;
        }
        return *m_pFieldPtr;
    }

    void SetExists(bool bExists, bool bDeferAlloc); // src: client.dll:0x254c70, 0x786130

    // forceinline: CReferencedFieldAccessor::CopyFrom inlined in TransferData (0x253fa0, 0x785990)
    __forceinline void CopyFrom(const void* pSrc) {
        if (m_nStorageType == 1) {
            int32_t nBytes = 0;
            datamap_t* pMap = m_pMap;
            if (pMap) {
                if (!pMap->m_pOptimizedDataMap) {
                    CDataMapOptimizer opt = { pMap, false };
                    opt.Optimize(pMap);
                }
                nBytes = ((pMap->m_nPackedSize + 3) / 4) * 4;
            }
            void* pDst = static_cast<uint8_t*>(m_pBuffer->GetBasePtr()) + m_pPackedHeader->m_nOffset;
            memcpy(pDst, pSrc, static_cast<size_t>(nBytes));
        } else {
            void* pDst = *m_pFieldPtr;
            int32_t nBytes = 0;
            datamap_t* pMap = m_pMap;
            if (pMap) {
                if (!pMap->m_pOptimizedDataMap) {
                    CDataMapOptimizer opt = { pMap, false };
                    opt.Optimize(pMap);
                }
                nBytes = ((pMap->m_nPackedSize + 3) / 4) * 4;
            }
            memcpy(pDst, pSrc, static_cast<size_t>(nBytes));
        }
    }
};
static_assert(offsetof(CReferencedFieldAccessor<CGameSceneNode>, m_Path) == 0x30, "CReferencedFieldAccessor::m_Path offset");
static_assert(offsetof(CReferencedFieldAccessor<CGameSceneNode>, m_bSpew) == 0x48, "CReferencedFieldAccessor::m_bSpew offset");
static_assert(sizeof(CReferencedFieldAccessor<CGameSceneNode>) == 0x50, "CReferencedFieldAccessor size");

// ---- Vector resize helpers (reusing tier1/utlvector.h CUtlVector without modifying it) ----

namespace PredictionCopyDetail {
    template <typename T>
    // forceinline: CUtlVector<T>::SetCount inlined in CPredictionCopyUtlVector::SetCount (0x2e7530..0x2e96d0)
    __forceinline void SetVectorCount(CUtlVector<T, CUtlMemory<T, int>>* pVec, int32_t nCount) {
        int32_t nDelta = nCount - pVec->m_Size;
        if (nDelta > 0) {
            pVec->InsertMultipleBefore(pVec->m_Size, nDelta);
        } else if (nDelta < 0) {
            pVec->m_Size = nCount;
        }
    }

    // forceinline: CUtlVector<uint8_t>::SetCount inlined in 0x2e8ee0 & 0x2e8d20 (GrowVector out-of-line + ShiftElementsRight inline)
    __forceinline void SetVectorCount(CUtlVector<uint8_t, CUtlMemory<uint8_t, int>>* pVec, int32_t nCount) {
        int32_t nDelta = nCount - pVec->m_Size;
        if (nDelta > 0) {
            int32_t nOld = pVec->m_Size;
            pVec->GrowVector(nDelta);
            pVec->ShiftElementsRight(nOld, nDelta);
        } else if (nDelta < 0) {
            pVec->m_Size = nCount;
        }
    }

    template <typename T, typename NetworkVarT, int N>
    // forceinline: CNetworkUtlVectorBase<T>::SetCount inlined in 0x7e8200
    __forceinline void SetVectorCount(CNetworkUtlVectorBase<T, NetworkVarT, N>* pVec, int32_t nCount) {
        int32_t nDelta = nCount - pVec->m_Size;
        if (nDelta > 0) {
            pVec->InsertMultipleBefore(pVec->m_Size, nDelta);
        } else if (nDelta < 0) {
            pVec->m_Size = nCount;
        }
    }

    template <typename T, typename NetworkVarT, int N>
    // forceinline: CUtlVectorEmbeddedNetworkVar::SetCount out-of-line call in 0x613930
    __forceinline void SetVectorCount(CUtlVectorEmbeddedNetworkVar<T, NetworkVarT, N>* pVec, int32_t nCount) {
        pVec->SetCount(nCount);
    }

    // forceinline: ComputeDataMapPackedSize inlined in ComputePackedSize across UtlVec/RefField ops
    static __forceinline int32_t ComputeDataMapPackedSize(datamap_t* pMap, void* pObj) {
        optimized_datamap_t* pOpt = pMap->m_pOptimizedDataMap;
        if (!pOpt) {
            CDataMapOptimizer opt = { pMap, false };
            opt.Optimize(pMap);
            pOpt = pMap->m_pOptimizedDataMap;
        }
        int32_t nSize = ((pMap->m_nPackedSize + 3) / 4) * 4;
        for (int32_t i = 0; i < pOpt->m_CustomFields.Count(); ++i) {
            optimized_field_t* pF = &pOpt->m_CustomFields[i];
            if ((pF->m_nFlags & 0x200) == 0 && pF->m_FieldType == 11) {
                void* pFieldPtr = static_cast<uint8_t*>(pObj) + pF->m_nFieldOffset;
                if (pF->m_pPredOps) {
                    int32_t nSub = pF->m_pPredOps->ComputePackedSize(pF->m_pSubMap, pObj, pFieldPtr);
                    nSize += ((nSub + 3) / 4) * 4;
                }
            }
        }
        return nSize > 4 ? nSize : 4;
    }
}

// ---- CPredictionCopyUtlVector<VecT, FieldType> ----
// src: RTTI client.dll:0x2e7530..0x2ea1b0, 0x613930..0x613d80, 0x7e8200..0x7e82c0
template <typename VecT, int FieldType>
class CPredictionCopyUtlVector {
public:
    CPredictionCopyUtlVector(const CFieldPath* pPath, datamap_t* pMap, const PredictionFieldDesc_t* pDesc, const PredictionSide_t* pSide, bool bSpew);

    virtual int32_t GetCount() const { // src: client.dll:0x2e79a0 (114B)
        if (m_nStorageType == 1) {
            if (m_bSpew) {
                Msg("%s reading array count %d\n", m_Path.ToString().Get(), m_pPackedHeader->m_nCount);
            }
            return m_pPackedHeader->m_nCount;
        }
        return m_pVector->Count();
    }

    // Slots 1 and 2 hold the same address: the const and the plain overload are folded. guess: name
    virtual const typename VecT::ElemType_t* GetElement(int32_t nIndex) const;
    virtual typename VecT::ElemType_t* GetElement(int32_t nIndex); // src: client.dll:0x2e8fd0, 0x2e7e40, 0x2e75f0, 0x2e8610, 0x6139d0

    virtual void SetCount(int32_t nCount) { // src: client.dll:0x2e7530, 0x2e7d80, 0x2e8550, 0x2e8ee0, 0x2e96d0, 0x613930, 0x7e8200
        if (m_nStorageType == 1) {
            int32_t nOff = m_pBuffer->GetWriteOffset();
            if (m_bSpew) {
                Msg("%s writing array count %d\n", m_Path.ToString().Get(), nCount);
            }
            m_pPackedHeader->m_nCount = nCount;
            m_pPackedHeader->m_nOffset = nOff;
        } else {
            PredictionCopyDetail::SetVectorCount(m_pVector, nCount);
        }
    }

    virtual void CopyElementsFrom(const void* pSrc, int32_t nCount, bool bDeferCopy) { // src: client.dll:0x2e8d20, 0x2e7380, 0x2e7bd0, 0x2e83a0, 0x2e9530, 0x613790
        if (m_nStorageType == 1) {
            datamap_t* pMap = m_pMap;
            int32_t nElemSize;
            if (pMap) {
                if (!pMap->m_pOptimizedDataMap) {
                    CDataMapOptimizer opt = { pMap, false };
                    opt.Optimize(pMap);
                }
                nElemSize = ((pMap->m_nPackedSize + 3) / 4) * 4;
            } else {
                nElemSize = (FieldType == 10) ? 0 : static_cast<int32_t>(sizeof(typename VecT::ElemType_t));
            }
            int32_t nBytes = nElemSize * nCount;
            int32_t nOffset = 0;
            if (nBytes > 0) {
                if (!bDeferCopy) {
                    void* pDst = m_pBuffer->Alloc(nBytes, 0, 0);
                    nOffset = static_cast<int32_t>(reinterpret_cast<uintptr_t>(pDst) - reinterpret_cast<uintptr_t>(m_pBuffer->GetBasePtr()));
                    memcpy(pDst, pSrc, static_cast<size_t>(nBytes));
                } else {
                    nOffset = m_pBuffer->GetWriteOffset();
                }
            }
            if (m_bSpew) {
                Msg("%s copying array count %d\n", m_Path.ToString().Get(), nCount);
            }
            m_pPackedHeader->m_nCount = nCount;
            m_pPackedHeader->m_nOffset = nOffset;
        } else {
            PredictionCopyDetail::SetVectorCount(m_pVector, nCount);
            if (nCount > 0) {
                datamap_t* pMap = m_pMap;
                int32_t nElemSize;
                if (pMap) {
                    if (!pMap->m_pOptimizedDataMap) {
                        CDataMapOptimizer opt = { pMap, false };
                        opt.Optimize(pMap);
                    }
                    nElemSize = ((pMap->m_nPackedSize + 3) / 4) * 4;
                } else {
                    nElemSize = (FieldType == 10) ? 0 : static_cast<int32_t>(sizeof(typename VecT::ElemType_t));
                }
                memcpy(m_pVector->Base(), pSrc, static_cast<size_t>(nElemSize * nCount));
            }
        }
    }

    datamap_t* m_pMap;                    // +0x08
    int32_t m_nStorageType;               // +0x10
    VecT* m_pVector;                      // +0x18
    IPredictionCopyBuffer* m_pBuffer;     // +0x20
    optimized_field_t* m_pField;          // +0x28
    PackedArrayHeader_t* m_pPackedHeader; // +0x30
    CFieldPath m_Path;                    // +0x38
    bool m_bSpew;                         // +0x50
};
static_assert(sizeof(CPredictionCopyUtlVector<CUtlVector<Quaternion, CUtlMemory<Quaternion, int>>, 3>) == 0x58,
              "CPredictionCopyUtlVector size");

template <typename VecT, int FieldType>
CPredictionCopyUtlVector<VecT, FieldType>::CPredictionCopyUtlVector(
    const CFieldPath* pPath, datamap_t* pMap, const PredictionFieldDesc_t* pDesc, const PredictionSide_t* pSide, bool bSpew) {
    m_Path = *pPath;
    m_pMap = pMap;
    m_bSpew = bSpew;
    m_nStorageType = pSide->m_pBuffer->GetStorageType();
    m_pBuffer = pSide->m_pBuffer;
    if (m_nStorageType == 1) {
        m_pField = pDesc->m_pField;
        m_pVector = nullptr;
        m_pPackedHeader = static_cast<PackedArrayHeader_t*>(m_pBuffer->GetFieldPtr(&m_Path, m_pField->m_nFieldSizeInBytes));
    } else {
        m_pVector = static_cast<VecT*>(pSide->m_pSideData);
        m_pField = nullptr;
        m_pPackedHeader = nullptr;
    }
}

// ---- CUtlVectorPredictionCopyDataOps<VecT, FieldType> ----
// src: RTTI client.dll:0x2d9760, 0x2dbbe0, 0x2de130, 0x2df4d0, 0x612a80, 0x612bd0
template <typename VecT, int FieldType>
class CUtlVectorPredictionCopyDataOps : public IPredictionCopyDataOps {
public:
    virtual void TransferData(const CFieldPath*, datamap_t*, PredictionCopyContext_t*) override;
    virtual int CompareData(const CFieldPath*, datamap_t*, PredictionCopyContext_t*) override;
    virtual void DescribeData() override;

    virtual int32_t ComputePackedSize(datamap_t* pMap, void* pObj, void* pField) override {
        VecT* pVec = static_cast<VecT*>(pField);
        if (pMap) {
            int32_t nTotal = 0;
            for (int32_t i = 0; i < pVec->Count(); ++i) {
                nTotal += PredictionCopyDetail::ComputeDataMapPackedSize(pMap, &pVec->Element(i));
            }
            return nTotal;
        }
        return (FieldType == 10) ? 0 : (pVec->Count() * static_cast<int32_t>(sizeof(typename VecT::ElemType_t)));
    }

    virtual FindFieldResult_t FindField(const void* pQuery, datamap_t* pMap, void* pObj, void* pField) override {
        if (pMap) {
            VecT* pVec = static_cast<VecT*>(pField);
            for (int32_t i = 0; i < pVec->Count(); ++i) {
                FindFieldResult_t res = PredictionCopy_FindField(pQuery, pMap, &pVec->Element(i));
                if (res.m_pField) {
                    return res;
                }
            }
        }
        FindFieldResult_t empty = { nullptr, nullptr };
        return empty;
    }
};

// ---- CReferencedFieldPredictionCopyDataOps<T, FieldType> ----
// src: RTTI client.dll:0x253fa0/0x785990 (931B 3-chunk TransferData), 0x254af0 (244B 5-chunk), 0x254c10 (88B)
template <typename T, int FieldType>
class CReferencedFieldPredictionCopyDataOps : public IPredictionCopyDataOps {
public:
    virtual void TransferData(const CFieldPath* pPath, datamap_t* pMap, PredictionCopyContext_t* pCtx) override {
        CReferencedFieldAccessor<T> src(pPath, pMap, &pCtx->m_FieldDesc, &pCtx->m_Src, pCtx->m_pCopy->m_bSpew);
        CReferencedFieldAccessor<T> dst(pPath, pMap, &pCtx->m_FieldDesc, &pCtx->m_Dst, pCtx->m_pCopy->m_bSpew);
        bool bSrcExists = src.Exists();
        dst.SetExists(bSrcExists, pMap != nullptr);
        if (bSrcExists) {
            if (pMap) {
                pCtx->m_pCopy->TransferData(pPath, pMap, dst.GetPtr(), src.GetPtr());
            } else {
                dst.CopyFrom(src.GetPtr());
            }
        }
    }
    virtual int CompareData(const CFieldPath*, datamap_t*, PredictionCopyContext_t*) override;
    virtual void DescribeData() override;

    virtual int32_t ComputePackedSize(datamap_t* pMap, void* pObj, void* pField) override {
        T* pRef = *static_cast<T**>(pField);
        if (!pRef || !pMap) {
            return 0;
        }
        return PredictionCopyDetail::ComputeDataMapPackedSize(pMap, pRef);
    }

    virtual FindFieldResult_t FindField(const void* pQuery, datamap_t* pMap, void* pObj, void* pField) override {
        T* pRef = *static_cast<T**>(pField);
        if (pRef && pMap) {
            FindFieldResult_t res = PredictionCopy_FindField(pQuery, pMap, pRef);
            if (res.m_pField) {
                return res;
            }
        }
        FindFieldResult_t empty = { nullptr, nullptr };
        return empty;
    }
};
