#pragma once
// src: schema (work/schemas/client.dll.json: CAnimGraphNetworkedVariables, sizeof 0xbc0, 19 fields);
//      RTTI .?AVCAnimGraphNetworkedVariables@@ (vtable client.dll:0xd79ec8); constructor client.dll:0x2a71b0.
// The history of one variable set is a ring of four frames. CAnimGraphNetworkedVariables in predictioncopy.h is only the
// scope of the network variable tag classes: do not include both headers.
#include <stddef.h>
#include <stdint.h>

#include "mathlib_types.h"
#include "tier1/utlhashmaplarge.h" // CVarBitVecBase
#include "tier1/utlvector.h"

class CAnimGraphNetworkedVariables;

// src: public tier1/bitvec.h CVarBitVec (16-bit counts)
class CVarBitVec : public CBitVecT<CVarBitVecBase<unsigned short> > {};
static_assert(sizeof(CVarBitVec) == 0x18, "CVarBitVec size");

// src: RTTI CInterpolatedVarProceduralUsingOwnerLerp<CHistoryId, CAnimGraphHistoryInterpolationHook>
class CAnimGraphHistoryInterpolationHook {
public:
    CAnimGraphHistoryInterpolationHook(CAnimGraphNetworkedVariables* pOwner); // client.dll:0x2a62a0

    CAnimGraphNetworkedVariables* m_pOwner; // +0x00
    void* m_pInterpolatedVarVTable;         // +0x08 start of the interpolated history variable
    uint64_t m_InterpolatedVar[9];          // +0x10 guess: rest of the interpolated history variable (cleared piecewise)
};
static_assert(sizeof(CAnimGraphHistoryInterpolationHook) == 0x58, "CAnimGraphHistoryInterpolationHook size");

enum AnimGraphVariableSet_t { // guess: names; order from the variable set index of the accessors
    ANIMGRAPH_VARIABLES_NET = 0,
    ANIMGRAPH_VARIABLES_PRED_NET = 1,
    ANIMGRAPH_VARIABLES_LOCAL_PRED = 2,
    ANIMGRAPH_VARIABLES_SET_COUNT = 3,
};

struct AnimGraphVariableFrame_t { // guess: name; written by client.dll:0x2a8b50
    int m_nFrame;                                 // +0x00
    double m_flRealTime;                          // +0x08 Plat_FloatTime()
    int m_nTickCount;                             // +0x10
    CUtlVector<bool> m_BoolVariables;             // +0x18
    CUtlVector<uint8_t> m_ByteVariables;          // +0x30
    CUtlVector<int> m_IntVariables;               // +0x48
    CUtlVector<float> m_FloatVariables;           // +0x60
    CUtlVector<Vector> m_VectorVariables;         // +0x78
    CUtlVector<Quaternion> m_QuaternionVariables; // +0x90

    ~AnimGraphVariableFrame_t(); // client.dll:0x2a7640
};
static_assert(offsetof(AnimGraphVariableFrame_t, m_FloatVariables) == 0x60, "AnimGraphVariableFrame_t::m_FloatVariables");
static_assert(sizeof(AnimGraphVariableFrame_t) == 0xa8, "AnimGraphVariableFrame_t size");

struct AnimGraphVariableHistory_t { // guess: name
    enum { FRAME_COUNT = 4 };

    AnimGraphVariableHistory_t();  // client.dll:0x2a7370
    ~AnimGraphVariableHistory_t(); // client.dll:0x2a7500

    const AnimGraphVariableFrame_t& Frame(unsigned int nFrame) const { return m_Frames[nFrame & (FRAME_COUNT - 1)]; }

    // guess: name; marks in m_FloatBits the float variables that differ between two frames
    void FindChangedFloatVariables(const AnimGraphVariableFrame_t& from, const AnimGraphVariableFrame_t& to); // client.dll:0x2d1700

    AnimGraphVariableFrame_t m_Frames[FRAME_COUNT]; // +0x000
    CVarBitVec m_BoolBits;       // +0x2a0 guess: names; one bit vector per variable type
    CVarBitVec m_ByteBits;       // +0x2b8
    CVarBitVec m_IntBits;        // +0x2d0
    CVarBitVec m_FloatBits;      // +0x2e8
    CVarBitVec m_VectorBits;     // +0x300
    CVarBitVec m_QuaternionBits; // +0x318
};
static_assert(offsetof(AnimGraphVariableHistory_t, m_BoolBits) == 0x2a0, "AnimGraphVariableHistory_t::m_BoolBits");
static_assert(sizeof(AnimGraphVariableHistory_t) == 0x330, "AnimGraphVariableHistory_t size");

class CAnimGraphNetworkedVariables {
public:
    CAnimGraphNetworkedVariables(); // client.dll:0x2a71b0

    // guess: method names; variable set index, then variable index
    virtual void SetBoolVariableCount(int nSet, int nCount);       // slot 0
    virtual void SetByteVariableCount(int nSet, int nCount);       // slot 1
    virtual void SetIntVariableCount(int nSet, int nCount);        // slot 2
    virtual void SetFloatVariableCount(int nSet, int nCount);      // slot 3
    virtual void SetVectorVariableCount(int nSet, int nCount);     // slot 4
    virtual void SetQuaternionVariableCount(int nSet, int nCount); // slot 5
    virtual bool GetBoolVariable(int nSet, int nIndex, bool bInterpolate, bool bLatestFrame) const;             // slot 6
    virtual uint8_t GetByteVariable(int nSet, int nIndex, bool bInterpolate, bool bLatestFrame) const;          // slot 7
    virtual int GetIntVariable(int nSet, int nIndex, bool bInterpolate, bool bLatestFrame) const;               // slot 8
    virtual float GetFloatVariable(int nSet, int nIndex, bool bInterpolate, bool bLatestFrame) const;           // slot 9
    virtual Vector GetVectorVariable(int nSet, int nIndex, bool bInterpolate, bool bLatestFrame) const;         // slot 10
    virtual Quaternion GetQuaternionVariable(int nSet, int nIndex, bool bInterpolate, bool bLatestFrame) const; // slot 11

    void ResetHistory();                                          // client.dll:0x2a8ac0
    void StoreHistoryFrame(int nSet, unsigned int nSlot, int nFrame); // client.dll:0x2a8b50

    CUtlVector<bool> m_NetBoolVariables;                   // +0x008
    CUtlVector<uint8_t> m_NetByteVariables;                // +0x020
    CUtlVector<int> m_NetIntVariables;                     // +0x038
    CUtlVector<float> m_NetFloatVariables;                 // +0x050
    CUtlVector<Vector> m_NetVectorVariables;               // +0x068
    CUtlVector<Quaternion> m_NetQuaternionVariables;       // +0x080
    CUtlVector<bool> m_PredNetBoolVariables;               // +0x098
    CUtlVector<uint8_t> m_PredNetByteVariables;            // +0x0b0
    CUtlVector<int> m_PredNetIntVariables;                 // +0x0c8
    CUtlVector<float> m_PredNetFloatVariables;             // +0x0e0
    CUtlVector<Vector> m_PredNetVectorVariables;           // +0x0f8
    CUtlVector<Quaternion> m_PredNetQuaternionVariables;   // +0x110
    CUtlVector<bool> m_LocalPredBoolVariables;             // +0x128
    CUtlVector<uint8_t> m_LocalPredByteVariables;          // +0x140
    CUtlVector<int> m_LocalPredIntVariables;               // +0x158
    CUtlVector<float> m_LocalPredFloatVariables;           // +0x170
    CUtlVector<Vector> m_LocalPredVectorVariables;         // +0x188
    CUtlVector<Quaternion> m_LocalPredQuaternionVariables; // +0x1a0
    // The members below are not in the schema: names are guesses from the accessors.
    CAnimGraphHistoryInterpolationHook m_InterpolationHook;                    // +0x1b8
    AnimGraphVariableHistory_t m_History[ANIMGRAPH_VARIABLES_SET_COUNT];      // +0x210
    int m_nLastStoredFrame;       // +0xba0
    int m_nLatestFrame;           // +0xba4
    double m_flInterpolatedFrame; // +0xba8
    bool m_bUsePredictedValues;   // +0xbb0
    float m_flLastTeleportTime;   // +0xbb4 schema
    bool m_bHistoryFlags[4];      // +0xbb8 guess: only [1] is known (set by ResetHistory)
};
static_assert(offsetof(CAnimGraphNetworkedVariables, m_LocalPredQuaternionVariables) == 0x1a0, "m_LocalPredQuaternionVariables");
static_assert(offsetof(CAnimGraphNetworkedVariables, m_History) == 0x210, "m_History");
static_assert(offsetof(CAnimGraphNetworkedVariables, m_flLastTeleportTime) == 0xbb4, "m_flLastTeleportTime");
static_assert(sizeof(CAnimGraphNetworkedVariables) == 0xbc0, "CAnimGraphNetworkedVariables size");
