// src: RTTI (.?AV?$CInterpolatedVar@VVector@@@@,
//            .?AV?$CInterpolatedVar@VQAngle@@@@,
//            .?AV?$CInterpolatedVarArrayBase@UMeshGroupMaskInfo_t@@$0A@$00V?$CGlobalInterpolationLerpFuncs@UMeshGroupMaskInfo_t@@@@@@)
// Reconstructed Source 2 CInterpolatedVarArrayBase<T> additional methods:
//   - client.dll:0x30a990 (103 B) GetInterpolationFraction()
//   - client.dll:0x30a6d0 (319 B) CompareInterpolatedValue()
// Compiler: MSVC 14.29 (`--profile valve`)

#include <malloc.h>
#include <stddef.h>
#include <stdint.h>

struct Vector3f { float x, y, z; };
struct QAngle3f { float x, y, z; };
struct EnableRenderingInfo_t {
    uint16_t m_nGroupBits;
    uint8_t m_bEnabled;
};
struct MeshGroupMaskInfo_t {
    uint64_t m_nMask;
};

struct InterpSampleState {
    uint64_t m_Field0;
    uint32_t m_Field1;
    uint64_t m_Field2;
    uint32_t m_Field3;
    uint64_t m_Field4;
    uint32_t m_Field5;
    union {
        uint64_t m_Field6;
        struct {
            uint32_t m_nField6Lo;
            float m_flFraction;
        };
    };
    uint16_t m_Field7;

    InterpSampleState()
        : m_Field0(0), m_Field1(0), m_Field2(0), m_Field3(0)
        , m_Field4(0), m_Field5(0), m_Field6(0), m_Field7(0)
    {}
};
static_assert(offsetof(InterpSampleState, m_flFraction) == 0x34, "m_flFraction offset");

struct InterpQueryOut {
    int32_t m_nStatus;
    int32_t m_nReserved;
};

class IInterpolatedVar {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void CopyCurrentValue(void* pOut); // slot 36 (+0x120)
};

template <typename T>
extern bool AreValuesClose(const T& a, const T& b, float flTolerance);

template <typename T>
class CInterpolatedVarArrayBase : public IInterpolatedVar {
public:
    T* m_pValue;
    void* m_pHistory;
    int32_t m_nHistoryCount;
    int32_t m_nLastNetworkedTick;
    uint8_t m_nType;
    uint8_t m_nMaxCountBits;
    uint8_t m_nFlags;
    int8_t m_nDebugIndex;

    bool InternalSample(int nMode, InterpSampleState* pState, float flCurrentTime, int nInterpFlags, InterpQueryOut* pOut);
    void InternalLerp(int nMode, T* pOut, float flCurrentTime, const InterpSampleState* pState);

    // client.dll:0x30a990 (103 B)
    float GetInterpolationFraction(int nMode, float flCurrentTime, int nInterpFlags) {
        InterpSampleState state;
        InterpQueryOut out;
        if (!InternalSample(nMode, &state, flCurrentTime, nInterpFlags, &out)) {
            return 1.0f;
        }
        return state.m_flFraction;
    }

    // client.dll:0x30a6d0 (319 B)
    bool CompareInterpolatedValue(int nMode, float flCurrentTime, int nInterpFlags) {
        int nCount = m_nMaxCountBits & 0x3F;
        T* pCur = m_pValue;
        size_t nBytes = (static_cast<size_t>(nCount) * sizeof(T) + 31) & ~static_cast<size_t>(15);
        T* pTemp = reinterpret_cast<T*>((reinterpret_cast<uintptr_t>(_alloca(nBytes)) + 16) & ~static_cast<uintptr_t>(15));
        InterpSampleState state;
        InterpQueryOut out;
        if (!InternalSample(nMode, &state, flCurrentTime, nInterpFlags, &out)) {
            CopyCurrentValue(pTemp);
        } else {
            InternalLerp(nMode, pTemp, flCurrentTime, &state);
        }
        for (int i = 0; i < (m_nMaxCountBits & 0x3F); ++i) {
            if (!AreValuesClose(pCur[i], pTemp[i], 0.001f)) {
                return false;
            }
        }
        return true;
    }
};

template class CInterpolatedVarArrayBase<Vector3f>;
template class CInterpolatedVarArrayBase<QAngle3f>;
template float CInterpolatedVarArrayBase<EnableRenderingInfo_t>::GetInterpolationFraction(int nMode, float flCurrentTime, int nInterpFlags); // server.dll:0xb2c10
template float CInterpolatedVarArrayBase<MeshGroupMaskInfo_t>::GetInterpolationFraction(int nMode, float flCurrentTime, int nInterpFlags);   // server.dll:0x7abe60
