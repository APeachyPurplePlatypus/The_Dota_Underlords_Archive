#pragma once
// src: RTTI .?AVCTimeOfDayDynamicKeys@@ / .?AVCTimeOfDayDynamicValues@@; schema (server.dll.json / client.dll.json:
//      CTimeOfDayDynamicKeys 0x88 [m_FloatIDs +0x08, m_VectorIDs +0x48], CTimeOfDayDynamicValues 0x118 [m_bUsed +0x12,
//      m_Floats +0x14, m_Vectors +0x54]); str "m_bUsed" / "m_Floats" / "m_Vectors" (datadesc server.dll:0x0526d0).
// The time-of-day parameters: 16 float and 16 vector slots, each found by the string token of its name.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "tier1/utlvector.h"
#include "tier1_containers.h"

const int TIME_OF_DAY_DYNAMIC_PARAMS = 16; // guess: name (extent of the four arrays)

// The arrays write an element only when it changes. src: public Source SDK 2013 public/networkvar.h, the class that CNetworkArray
// declares (operator[] and Set with memcmp); expanded in client.dll:0x27b140 and 0x27adb0. guess: name of the class, which has none there
template <typename T, int COUNT>
class CTimeOfDayNetworkArray {
public:
    const T& operator[](int i) const { return m_Value[i]; }
    void Set(int i, const T& value) {
        if (memcmp(&m_Value[i], &value, sizeof(T)) != 0)
            m_Value[i] = value;
    }

    T m_Value[COUNT];
};

class CTimeOfDayDynamicKeys {
public:
    virtual ~CTimeOfDayDynamicKeys() {}

    // guess: name (the search is inlined into CEnvTimeOfDay2::GetVector, server.dll:0x3b88f0)
    int FindVector(CUtlStringToken tok) const {
        for (int i = 0; i < TIME_OF_DAY_DYNAMIC_PARAMS; i++) {
            if (tok.m_nHashCode == m_VectorIDs[i].m_nHashCode)
                return i;
        }
        return -1;
    }
    int FindFloat(CUtlStringToken tok) const {
        for (int i = 0; i < TIME_OF_DAY_DYNAMIC_PARAMS; i++) {
            if (tok.m_nHashCode == m_FloatIDs[i].m_nHashCode)
                return i;
        }
        return -1;
    }
    // Gives a parameter a name of its own; false when no parameter has the name `slot`. guess: name; expanded in client.dll:0x27adb0
    bool RenameSlot(CUtlStringToken slot, const CUtlStringToken& name);
    void Reset(); // src: client.dll:0x27b140; the names "float0".."float15" and "vector0".."vector15". guess: name
    void LoadFromScript(struct HSCRIPT__* hScope, class IScriptVM* pVM); // src: client.dll:0x27adb0; str "TimeOfDaySlotNames". guess: name

    CTimeOfDayNetworkArray<CUtlStringToken, TIME_OF_DAY_DYNAMIC_PARAMS> m_FloatIDs;  // +0x08
    CTimeOfDayNetworkArray<CUtlStringToken, TIME_OF_DAY_DYNAMIC_PARAMS> m_VectorIDs; // +0x48
};
static_assert(offsetof(CTimeOfDayDynamicKeys, m_VectorIDs) == 0x48, "CTimeOfDayDynamicKeys::m_VectorIDs");
static_assert(sizeof(CTimeOfDayDynamicKeys) == 0x88, "CTimeOfDayDynamicKeys size");

class CTimeOfDayDynamicValues {
public:
    virtual ~CTimeOfDayDynamicValues() {}
    void Reset(); // src: client.dll:0x27b980 guess: name
    void LoadFromScript(struct HSCRIPT__* hTable, class IScriptVM* pVM, const CTimeOfDayDynamicKeys& keys); // src: client.dll:0x27b290 guess: name
    void Interpolate(const CTimeOfDayDynamicValues& target, float fraction); // client.dll:0x27b560

    // Not in the schema. The element constructor (inlined at server.dll:0x3c4a40) sets them to the same default pair as
    // a CNetworkVarChainer: the pointer at server.dll:0x1253818 and path index -1. guess: names (from CNetworkVarChainer)
    void* m_pEntity;                               // +0x08
    int16_t m_PathIndex;                           // +0x10
    bool m_bUsed;                                  // +0x12
    float m_Floats[TIME_OF_DAY_DYNAMIC_PARAMS];    // +0x14
    Vector m_Vectors[TIME_OF_DAY_DYNAMIC_PARAMS];  // +0x54
};
static_assert(offsetof(CTimeOfDayDynamicValues, m_bUsed) == 0x12, "CTimeOfDayDynamicValues::m_bUsed");
static_assert(offsetof(CTimeOfDayDynamicValues, m_Vectors) == 0x54, "CTimeOfDayDynamicValues::m_Vectors");
static_assert(sizeof(CTimeOfDayDynamicValues) == 0x118, "CTimeOfDayDynamicValues size");

// The vector member CEnvTimeOfDay2::m_DynamicValues: 9 elements in place, then the 0x30 bytes every embedded network
// vector carries (schema: m_AnimOverlay is 0x48 = CUtlVector 0x18 + 0x30).
// src: constructor client.dll:0x27c730 (+0x1120..+0x1150): default chain pointer, null, field path count 0 and
//      read-only flag false, 16-bit zero. The path members are a CFieldPath (predictioncopy.h), which only client code
//      can include. guess: class and member names
class CTimeOfDayDynamicValuesVector : public CUtlVectorFixed<CTimeOfDayDynamicValues, 9> {
public:
    void* m_pEntity;                  // +0x9e0
    void* m_pOuterOwner;              // +0x9e8
    uint16_t m_PathElements[8];       // +0x9f0
    int16_t m_nPathCount;             // +0xa00
    bool m_bPathReadOnly;             // +0xa02
    alignas(8) int16_t m_nPathIndex;  // +0xa08 (CFieldPath is 0x18 bytes with 8-byte alignment)
};
static_assert(offsetof(CTimeOfDayDynamicValuesVector, m_pEntity) == 0x9e0, "CTimeOfDayDynamicValuesVector::m_pEntity");
static_assert(offsetof(CTimeOfDayDynamicValuesVector, m_nPathIndex) == 0xa08, "CTimeOfDayDynamicValuesVector::m_nPathIndex");
static_assert(sizeof(CTimeOfDayDynamicValuesVector) == 0xa10, "CTimeOfDayDynamicValuesVector size");
